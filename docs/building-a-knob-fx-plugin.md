# Building a custom Knob FX plugin (Beat Stutter walkthrough)

On firmware `1.4.0.8`, the MPC Sample runs native 64-bit ARM (`aarch64`) C++17 VST2 effects as **Knob FX** using Akai's MIT-licensed [MPC Plugin Builder SDK](https://github.com/inmusic-software/mpc-plugin-builder-sdk). You do not need JUCE, Steinberg VST2 headers, Windows, or macOS. Everything builds on Linux with Python 3.9+ and the SDK's built-in Zig cross-compiler.

This walkthrough builds a **Beat Stutter** buffer-freeze effect mapped to the MPC Sample's 6 knob slots (3 normal + 3 with `SHIFT`). If you want a **live rhythmic slicer / trance gate** that keeps the beat moving forward with alternating Left/Right auto-pan and a resonant filter envelope (ShaperBox / Boss Slicer style), see the ready-to-build [Rhythm Slicer](../plugins/Rhythm%20Slicer/README.md) plugin included in this repository.

## 1. Design the 6 knobs first

The MPC Sample has no custom touch UI for third-party plugins. Users only touch **6 parameters** (`knobs[0..2]` and `shiftKnobs[0..2]`). Any extra parameter stays frozen at its program-0 default, so put every performance control directly on those 6 knobs:

| Physical knob | Normal (`knobs`) | With `SHIFT` (`shiftKnobs`) |
| --- | --- | --- |
| **K1** | **Stutter** (Off / On, grabs and repeats the slice) | **Pitch** (-12 to +12 semitones playback speed) |
| **K2** | **Rate** (`1/64` to `1/1`, tempo-synced to BPM) | **Filter** (400 Hz to 18 kHz low-pass tone) |
| **K3** | **Gate** (15% choppy to 100% full slice) | **Mix** (0% dry to 100% wet) |

## 2. Clone the SDK and scaffold the project on Linux

```bash
git clone https://github.com/inmusic-software/mpc-plugin-builder-sdk.git
cd mpc-plugin-builder-sdk

python3 tools/new_plugin.py "Beat Stutter" --vendor "YourName" --kind effect
```

This creates `plugins/Beat Stutter/` containing `plugin.json` and `src/BeatStutter.cpp`.

## 3. Configure `plugin.json` for Knob FX

Open `plugins/Beat Stutter/plugin.json` and map the 0-based parameter indices (`knobs` and `shiftKnobs`) plus `shortName` (12 characters max, displayed on the MPC Sample screen). Notice `Rate` stays at index `0` while `Stutter` is at index `1` (mapped to K1), because the MPC host toggles parameter `0` (`0 -> 1 -> 0`) during `prepare()`:

```json
{
  "name": "Beat Stutter",
  "manufacturer": "YourName",
  "version": "1.0.0",
  "format": "vst2",
  "kind": "effect",
  "uid": "YrSt",
  "numInputs": 2,
  "numOutputs": 2,
  "category": "Effect",
  "shortName": "Beat Stutter",
  "knobs": [
    { "parameter": 1, "label": "Stutter" },
    { "parameter": 0, "label": "Rate" },
    { "parameter": 2, "label": "Gate" }
  ],
  "shiftKnobs": [
    { "parameter": 3, "label": "Pitch" },
    { "parameter": 4, "label": "Filter" },
    { "parameter": 5, "label": "Mix" }
  ],
  "file32": "VST/beat-stutter-arm32.so",
  "file64": "VST/beat-stutter-arm64.so",
  "description": "Tempo-synced 6-knob beat stutter with gate, pitch shift, and low-pass filter.",
  "license": "MIT"
}
```

Keep `uid` (`YrSt` here) unique across your plugins and identical to `MPC_FOURCC('Y', 'r', 'S', 't')` in C++.

## 4. Write the Beat Stutter DSP (`src/BeatStutter.cpp`)

A good stutter effect follows four hard rules for the MPC Sample's PREEMPT_RT audio thread:

1. **Zero heap allocation in `process()`.** Pre-allocate the stereo ring buffer once inside `prepare()`.
2. **Always de-click slice loops and toggle edges.** Apply a short 3 ms ramp at slice boundaries plus a 5 ms engage crossfade so latching or releasing mid-drum-hit never clicks.
3. **Sync to host tempo cleanly.** Use `ctx.transport.bpm` with `mpc::dsp::beatsToSamples()` from `dsp/tempo.h` (which falls back to 120 BPM if the host transport is stopped).
4. **Stay light on four Cortex-A55 cores.** A ring buffer + linear interpolation + one-pole low-pass uses under 2% of one core.

Replace the generated `src/BeatStutter.cpp` with:

```cpp
// Beat Stutter - a 6-knob tempo-synced stutter Knob FX for Akai MPC Sample
// SPDX-License-Identifier: MIT

#include "mpc_plugin.h"
#include "dsp/math.h"
#include "dsp/onepole.h"
#include "dsp/smoother.h"
#include "dsp/tempo.h"

#include <algorithm>
#include <cmath>
#include <vector>

using namespace mpc::dsp;

class BeatStutter : public mpc::Plugin
{
public:
    enum ParamIndex
    {
        kRate = 0,   // kept at index 0 so host prepare() nudge has zero side effects
        kStutter,    // Off / On: latches the latest tempo-synced slice
        kGate,       // 15..100 % active slice length per repeat
        kPitch,      // -12..+12 semitones playback speed
        kFilter,     // 400..18000 Hz low-pass filter on the stuttered signal
        kMix,        // 0..100 % wet/dry
        kNumParams
    };

    BeatStutter() : mpc::Plugin(makeInfo())
    {
        using namespace mpc;
        addParam(choiceParam("rate",    "Rate",    divisionNames(), kDivisionSixteenth));
        addParam(boolParam  ("stutter", "Stutter", false));
        addParam(floatParam ("gate",    "Gate",     15.0f,   100.0f,    85.0f, "%",  0));
        addParam(floatParam ("pitch",   "Pitch",   -12.0f,    12.0f,     0.0f, "st", 1));
        addParam(logParam   ("filter",  "Filter",  400.0f, 18000.0f, 16000.0f, "Hz", 0));
        addParam(floatParam ("mix",     "Mix",       0.0f,   100.0f,   100.0f, "%",  0));

        // Program 0 is loaded by MPC Sample on startup.
        addProgram("1/16 Stutter", {static_cast<float>(kDivisionSixteenth), 0.0f, 85.0f,  0.0f, 16000.0f, 100.0f});
        addProgram("1/32 Choppy",  {static_cast<float>(kDivisionSixteenth - 2), 0.0f, 55.0f, 0.0f, 12000.0f, 100.0f});
        addProgram("Tape Drop",    {static_cast<float>(kDivisionEighth),    0.0f, 95.0f, -5.0f,  4500.0f, 100.0f});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override
    {
        sr_ = sampleRate > 1000.0 ? sampleRate : 44100.0;
        bufSize_ = static_cast<int>(sr_ * 4.0) + 16;
        bufL_.assign(static_cast<size_t>(bufSize_), 0.0f);
        bufR_.assign(static_cast<size_t>(bufSize_), 0.0f);
        mixSmooth_.setTime(15.0f, sr_);
        engageSmooth_.setTime(5.0f, sr_);
        reset();
    }

    void reset() override
    {
        std::fill(bufL_.begin(), bufL_.end(), 0.0f);
        std::fill(bufR_.begin(), bufR_.end(), 0.0f);
        writePos_ = 0;
        latched_ = false;
        sliceStart_ = 0;
        sliceLen_ = 1024;
        readPhase_ = 0.0;
        lpL_.reset();
        lpR_.reset();
        mixSmooth_.snap(get(kMix) * 0.01f);
        engageSmooth_.snap(0.0f);
    }

    void process(mpc::ProcessContext& ctx) override
    {
        if (ctx.numFrames <= 0 || ctx.outputs == nullptr || ctx.numOutputs <= 0)
            return;
        if (bufSize_ <= 16)
            prepare(ctx.sampleRate, ctx.numFrames);

        const bool active = getBool(kStutter);
        const float sliceF = beatsToSamples(divisionBeats(getInt(kRate)), ctx.transport.bpm, ctx.sampleRate);
        const int targetLen = static_cast<int>(clamp(sliceF, 64.0f, static_cast<float>(bufSize_ - 4)));
        const float gateFrac = clamp(get(kGate) * 0.01f, 0.15f, 1.0f);
        const double pitchRatio = std::pow(2.0, static_cast<double>(get(kPitch)) / 12.0);
        const float fadeSamples = std::max(32.0f, static_cast<float>(ctx.sampleRate * 0.003)); // 3 ms de-click

        lpL_.setCutoff(get(kFilter), ctx.sampleRate);
        lpR_.setCutoff(get(kFilter), ctx.sampleRate);
        mixSmooth_.setTarget(get(kMix) * 0.01f);
        engageSmooth_.setTarget(active ? 1.0f : 0.0f);

        const float* inL = (ctx.inputs != nullptr && ctx.numInputs > 0) ? ctx.inputs[0] : nullptr;
        const float* inR = (ctx.inputs != nullptr && ctx.numInputs > 1) ? ctx.inputs[1] : inL;
        float* outL = ctx.outputs[0];
        float* outR = (ctx.numOutputs > 1) ? ctx.outputs[1] : nullptr;

        for (int i = 0; i < ctx.numFrames; ++i)
        {
            const float dryL = inL ? inL[i] : 0.0f;
            const float dryR = inR ? inR[i] : 0.0f;
            const float mix = mixSmooth_.process();
            const float engage = engageSmooth_.process();

            if (!active)
            {
                bufL_[static_cast<size_t>(writePos_)] = dryL;
                bufR_[static_cast<size_t>(writePos_)] = dryR;
                writePos_ = (writePos_ + 1) % bufSize_;
                if (engage < 0.0005f)
                {
                    latched_ = false;
                    if (outL) outL[i] = dryL;
                    if (outR) outR[i] = dryR;
                    continue;
                }
            }

            if (active && !latched_)
            {
                sliceLen_ = targetLen;
                sliceStart_ = (writePos_ - sliceLen_ + bufSize_) % bufSize_;
                readPhase_ = 0.0;
                latched_ = true;
            }
            else if (latched_ && targetLen != sliceLen_)
            {
                sliceLen_ = targetLen;
                if (readPhase_ >= static_cast<double>(sliceLen_))
                    readPhase_ = std::fmod(readPhase_, static_cast<double>(sliceLen_));
            }

            float wetL = dryL;
            float wetR = dryR;
            if (latched_)
            {
                const float gateLen = std::max(fadeSamples * 2.0f, static_cast<float>(sliceLen_) * gateFrac);
                float env = 1.0f;
                if (readPhase_ >= gateLen)
                    env = 0.0f;
                else if (readPhase_ < fadeSamples)
                    env = static_cast<float>(readPhase_) / fadeSamples;
                else if (readPhase_ > gateLen - fadeSamples)
                    env = (gateLen - static_cast<float>(readPhase_)) / fadeSamples;

                const int idx0 = (sliceStart_ + static_cast<int>(readPhase_)) % bufSize_;
                const int idx1 = (idx0 + 1) % bufSize_;
                const float frac = static_cast<float>(readPhase_ - std::floor(readPhase_));

                wetL = (bufL_[static_cast<size_t>(idx0)] + (bufL_[static_cast<size_t>(idx1)] - bufL_[static_cast<size_t>(idx0)]) * frac) * env;
                wetR = (bufR_[static_cast<size_t>(idx0)] + (bufR_[static_cast<size_t>(idx1)] - bufR_[static_cast<size_t>(idx0)]) * frac) * env;
                wetL = lpL_.process(wetL);
                wetR = lpR_.process(wetR);

                readPhase_ += pitchRatio;
                if (readPhase_ >= static_cast<double>(sliceLen_))
                    readPhase_ -= static_cast<double>(sliceLen_);
            }

            const float blend = mix * engage;
            if (outL) outL[i] = dryL + (wetL - dryL) * blend;
            if (outR) outR[i] = dryR + (wetR - dryR) * blend;
        }
    }

private:
    static mpc::PluginInfo makeInfo()
    {
        mpc::PluginInfo info;
        info.name         = "Beat Stutter";
        info.vendor       = "YourName";
        info.uniqueId     = MPC_FOURCC('Y', 'r', 'S', 't');
        info.version      = 1000;
        info.isInstrument = false;
        info.numInputs    = 2;
        info.numOutputs   = 2;
        info.tailSamples  = 1;
        return info;
    }

    double sr_ = 44100.0;
    int bufSize_ = 0;
    std::vector<float> bufL_, bufR_;
    int writePos_ = 0;
    bool latched_ = false;
    int sliceStart_ = 0;
    int sliceLen_ = 1024;
    double readPhase_ = 0.0;
    OnePoleLP lpL_, lpR_;
    Smoother mixSmooth_;
    Smoother engageSmooth_;
};

MPC_PLUGIN_ENTRY(BeatStutter)
```

## 5. Build and validate on Linux

Run `tools/build.py`. On the first run, it fetches the pinned Zig toolchain into `.sdk-tools/zigenv` (~50 MB) and compiles against `aarch64-linux-gnu.2.31` with `-mcpu=cortex_a55` so the binary never leaks host `glibc` symbols:

```bash
# Build native + arm32 + arm64 + deployable folder and run validator
python3 tools/build.py "plugins/Beat Stutter" --no-ui

# Or build 64-bit ARM for MPC Sample only (faster iteration)
python3 tools/build.py "plugins/Beat Stutter" --target arm64 --no-ui
```

Run the validator manually any time to verify `VSTPluginMain`, architecture, and `glibc <= 2.39`:

```bash
python3 tools/validate.py "plugins/Beat Stutter"
```

You can also audition the plugin locally on Linux before touching the SD card by building the desktop target (`python3 tools/build.py "plugins/Beat Stutter" --target desktop` -> copy `build/desktop/...` to `~/.vst` for Reaper/Carla) or running the SDK's `host_sim` (`docs/install-and-test.md` in the SDK repo).

## 6. Deploy to your MPC Sample

1. Mount your microSD card via **SD Card Access** (see [Linux setup](linux-setup.md#mounting-the-microsd-card-through-the-mpc-sd-card-access)).
2. Copy the built folder directly into `VST2 Plugins/`:
   ```bash
   cp -r "plugins/Beat Stutter/build/YourName - VST - Beat Stutter" "/mnt/VST2 Plugins/"
   sync && sudo umount /mnt
   ```
3. Exit **SD Card Access** and cold-reboot the MPC Sample (plugins scan at boot).
4. Open **Knob FX** and scroll to the bottom for **Beat Stutter**.

## Ideas to extend this Stutter plugin

- **Reverse mode:** replace `Pitch` or add negative pitch values (`-1.0` step) that walk `readPhase_` backwards from `sliceLen_ - 1` down to `0` for instant reverse stutters.
- **Tape-stop decay:** multiply `pitchRatio` by `0.99995` per sample while latched so the stutter slows down like a turntable brake.
- **Auto-retrigger on beat boundaries:** watch `ctx.transport.ppq` (`ppqToStep()` in `dsp/tempo.h`) to re-latch a fresh slice every bar while keeping `Stutter` on.
