// Rhythm Slicer v1.1.0 - BPM-synced rhythmic gate, progressive 1/8->1/128 stutter riser,
// alternating L/R auto-pan, and resonant filter envelope.
// Transforms sustained samples, chords, vocals, or loops while keeping the beat moving.
// SPDX-License-Identifier: MIT

#include "mpc_plugin.h"
#include "dsp/math.h"
#include "dsp/smoother.h"
#include "dsp/svf.h"
#include "dsp/tempo.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

using namespace mpc::dsp;

namespace {

// mode:
//   0 = 16-step 1-bar mask
//   1 = straight 1-bar pulse (stepsPerBar = 8, 16, 32, 64, 12)
//   2 = Progressive 2-bar (8 beats): 1/8 -> 1/16 -> 1/32 -> 1/64 -> 1/128
//   3 = Auto-Pan (no mute gaps, sinusoidal L/R bounce + pulsing filter)
//   4 = Prog 4-Bar (16 beats): 1/4 -> 1/8 -> 1/16 -> 1/32 -> 1/64 -> 1/128
struct SlicePattern
{
    const char* name;
    int stepsPerBar;
    uint8_t mode;
    uint8_t steps[16];
};

static const SlicePattern kPatterns[] = {
    {"Trance Gate", 16, 0, {1,0,1,1, 0,1,0,1, 1,0,1,0, 1,1,0,1}},
    {"1/8 Pulse",    8, 1, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"1/16 Chop",   16, 1, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"1/32 Roll",   32, 1, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"1/64 Buzz",   64, 1, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"1/8T Bounce", 12, 1, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"Progressive", 16, 2, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"Prog 4-Bar",  16, 4, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
    {"House Pump",  16, 0, {0,0,1,1, 0,0,1,1, 0,0,1,1, 0,0,1,1}},
    {"UKG Skip",    16, 0, {1,0,0,1, 0,0,1,0, 0,1,0,0, 1,0,1,0}},
    {"Tresillo",    16, 0, {1,0,0,1, 0,0,1,0, 1,0,0,1, 0,0,1,0}},
    {"Broken Beat", 16, 0, {1,1,0,1, 0,1,1,0, 1,0,1,1, 0,0,1,0}},
    {"Swell Pump",  16, 0, {0,1,2,2, 2,1,0,0, 0,1,2,2, 2,1,0,0}},
    {"Auto-Pan",     8, 3, {1,1,1,1, 1,1,1,1, 1,1,1,1, 1,1,1,1}},
};
constexpr int kNumPatterns = static_cast<int>(sizeof(kPatterns) / sizeof(kPatterns[0]));

inline std::vector<std::string> patternNames()
{
    std::vector<std::string> v;
    v.reserve(kNumPatterns);
    for (int i = 0; i < kNumPatterns; ++i) v.push_back(kPatterns[i].name);
    return v;
}

} // namespace

class RhythmSlicer : public mpc::Plugin
{
public:
    enum ParamIndex
    {
        kPattern = 0, // 14 BPM-synced patterns including Progressive 1/8->1/128
        kCutoff,      // 120..18000 Hz resonant low-pass base cutoff
        kDepth,       // 0..100 % dry/wet transformation depth
        kPan,         // 0..100 % alternating Left/Right stereo auto-pan width
        kShape,       // 10..100 % sharp percussive plucks -> smooth breathing swells
        kReso,        // 0..100 % filter resonance + rhythmic filter-envelope punch
        kNumParams
    };

    RhythmSlicer() : mpc::Plugin(makeInfo())
    {
        using namespace mpc;
        addParam(choiceParam("pattern", "Pattern", patternNames(), 6)); // Default: Progressive!
        addParam(logParam   ("cutoff",  "Cutoff",  120.0f, 18000.0f, 2400.0f, "Hz", 0));
        addParam(floatParam ("depth",   "Depth",     0.0f,   100.0f,   90.0f, "%",  0));
        addParam(floatParam ("pan",     "Pan",       0.0f,   100.0f,   80.0f, "%",  0));
        addParam(floatParam ("shape",   "Shape",    10.0f,   100.0f,   50.0f, "%",  0));
        addParam(floatParam ("reso",    "Reso",      0.0f,   100.0f,   45.0f, "%",  0));

        // Program 0 loads by default on MPC Sample.
        addProgram("Progressive", { 6.0f, 2400.0f, 90.0f, 80.0f, 50.0f, 45.0f});
        addProgram("Prog 4-Bar",  { 7.0f, 1800.0f, 95.0f, 85.0f, 45.0f, 55.0f});
        addProgram("Trance Gate", { 0.0f, 2600.0f, 85.0f, 75.0f, 55.0f, 45.0f});
        addProgram("Vocal Chop",  { 2.0f, 3200.0f, 95.0f, 85.0f, 40.0f, 55.0f});
        addProgram("House Pump",  { 8.0f, 4200.0f, 90.0f, 45.0f, 80.0f, 35.0f});
        addProgram("Liquid Pan",  {13.0f, 2200.0f, 80.0f, 90.0f, 75.0f, 40.0f});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override
    {
        sr_ = sampleRate > 1000.0 ? sampleRate : 44100.0;
        svfL_.setSampleRate(sr_);
        svfR_.setSampleRate(sr_);
        svfL_.setDrive(1.25f);
        svfR_.setDrive(1.25f);
        cutoffSmooth_.setTime(15.0f, sr_);
        depthSmooth_.setTime(15.0f, sr_);
        panSmooth_.setTime(3.5f, sr_);  // fast enough for crisp L/R bounce at 1/64 and 1/128
        gateSmooth_.setTime(0.8f, sr_); // ~35 samples: click-free yet razor sharp at 1/128
        reset();
    }

    void reset() override
    {
        svfL_.reset();
        svfR_.reset();
        freeBeats_ = 0.0;
        lastStepIndex_ = -1;
        panFlip_ = 1.0f;
        cutoffSmooth_.snap(get(kCutoff));
        depthSmooth_.snap(get(kDepth) * 0.01f);
        panSmooth_.snap(0.0f);
        gateSmooth_.snap(1.0f);
        ctrlCounter_ = 0;
    }

    void process(mpc::ProcessContext& ctx) override
    {
        if (ctx.numFrames <= 0 || ctx.outputs == nullptr || ctx.numOutputs <= 0)
            return;

        const int patIdx = clamp(getInt(kPattern), 0, kNumPatterns - 1);
        const SlicePattern& pat = kPatterns[patIdx];
        const float bpm = safeBpm(ctx.transport.bpm);
        const double beatsPerSample = static_cast<double>(bpm) / (60.0 * sr_);
        const float panWidth = clamp(get(kPan) * 0.01f, 0.0f, 1.0f);
        const float shape01 = clamp((get(kShape) - 10.0f) / 90.0f, 0.0f, 1.0f);
        const float reso01 = clamp(get(kReso) * 0.01f, 0.0f, 1.0f);

        // Resonance capped safely at 0.78 so SVF stays musical and never self-oscillates.
        const float svfReso = 0.06f + reso01 * 0.72f;
        // Filter envelope sweeps upward up to +3.5 octaves on each active slice.
        const float envOctaves = reso01 * 3.5f;

        cutoffSmooth_.setTarget(get(kCutoff));
        depthSmooth_.setTarget(get(kDepth) * 0.01f);

        // Lock tightly to host song position when playing; free-run smoothly when auditioning pads.
        double beatPos = freeBeats_;
        const bool hostSynced = ctx.transport.playing && ctx.transport.ppqValid;
        if (hostSynced)
        {
            beatPos = ctx.transport.ppqPos;
            if (beatPos < 0.0) beatPos = 0.0;
        }

        const float* inL = (ctx.inputs != nullptr && ctx.numInputs > 0) ? ctx.inputs[0] : nullptr;
        const float* inR = (ctx.inputs != nullptr && ctx.numInputs > 1) ? ctx.inputs[1] : inL;
        float* outL = ctx.outputs[0];
        float* outR = (ctx.numOutputs > 1) ? ctx.outputs[1] : nullptr;

        for (int i = 0; i < ctx.numFrames; ++i)
        {
            const float dryL = inL ? inL[i] : 0.0f;
            const float dryR = inR ? inR[i] : 0.0f;

            int stepIndex = 0;
            float stepPhase = 0.0f;
            uint8_t stepState = 1;
            float progLift = 0.0f; // progressive filter rise [0..1] for modes 2 and 4

            if (pat.mode == 2)
            {
                // Progressive (2 bars = 8 beats):
                // Beats 0..2:    1/8   (2 slices/beat = 4 hits)
                // Beats 2..4:    1/16  (4 slices/beat = 8 hits)
                // Beats 4..5.5:  1/32  (8 slices/beat = 12 hits)
                // Beats 5.5..7:  1/64  (16 slices/beat = 24 hits)
                // Beats 7..8:    1/128 (32 slices/beat = 32 hits)
                double b = std::fmod(beatPos, 8.0);
                if (b < 0.0) b += 8.0;
                progLift = static_cast<float>(b / 8.0);

                double sp = 0.0;
                int offset = 0;
                if (b < 2.0)      { sp = b * 2.0;          offset = 0;   }
                else if (b < 4.0) { sp = (b - 2.0) * 4.0;  offset = 10;  }
                else if (b < 5.5) { sp = (b - 4.0) * 8.0;  offset = 30;  }
                else if (b < 7.0) { sp = (b - 5.5) * 16.0; offset = 60;  }
                else              { sp = (b - 7.0) * 32.0; offset = 100; }

                stepIndex = offset + static_cast<int>(sp);
                stepPhase = static_cast<float>(sp - std::floor(sp));
                stepState = 1;
            }
            else if (pat.mode == 4)
            {
                // Prog 4-Bar (4 bars = 16 beats):
                // Beats  0..4:  1/4   (1 slice/beat)
                // Beats  4..8:  1/8   (2 slices/beat)
                // Beats  8..11: 1/16  (4 slices/beat)
                // Beats 11..13: 1/32  (8 slices/beat)
                // Beats 13..14.5: 1/64 (16 slices/beat)
                // Beats 14.5..16: 1/128 (32 slices/beat)
                double b = std::fmod(beatPos, 16.0);
                if (b < 0.0) b += 16.0;
                progLift = static_cast<float>(b / 16.0);

                double sp = 0.0;
                int offset = 0;
                if (b < 4.0)       { sp = b * 1.0;           offset = 0;   }
                else if (b < 8.0)  { sp = (b - 4.0) * 2.0;   offset = 10;  }
                else if (b < 11.0) { sp = (b - 8.0) * 4.0;   offset = 30;  }
                else if (b < 13.0) { sp = (b - 11.0) * 8.0;  offset = 60;  }
                else if (b < 14.5) { sp = (b - 13.0) * 16.0; offset = 100; }
                else               { sp = (b - 14.5) * 32.0; offset = 150; }

                stepIndex = offset + static_cast<int>(sp);
                stepPhase = static_cast<float>(sp - std::floor(sp));
                stepState = 1;
            }
            else
            {
                // 1-bar (4 beats) patterns.
                double barBeats = std::fmod(beatPos, 4.0);
                if (barBeats < 0.0) barBeats += 4.0;
                const double normBar = barBeats * 0.25;

                const double sp = normBar * static_cast<double>(pat.stepsPerBar);
                stepIndex = static_cast<int>(sp) % pat.stepsPerBar;
                stepPhase = static_cast<float>(sp - std::floor(sp));
                if (pat.mode == 0)
                    stepState = pat.steps[stepIndex & 15];
                else
                    stepState = 1;
            }

            // Flip stereo side every time a new active slice triggers.
            if (stepIndex != lastStepIndex_)
            {
                lastStepIndex_ = stepIndex;
                if (stepState == 1)
                    panFlip_ = -panFlip_;
            }

            // Compute rhythmic gate envelope & filter envelope for this sample.
            float targetGate = 0.0f;
            float filterEnv = 0.0f;

            if (pat.mode == 3)
            {
                double barBeats = std::fmod(beatPos, 4.0);
                if (barBeats < 0.0) barBeats += 4.0;
                const float lfo = 0.5f - 0.5f * std::cos(static_cast<float>(barBeats) * 2.0f * kPi);
                targetGate = 1.0f;
                filterEnv = lfo;
                const float sinePan = std::sin(static_cast<float>(barBeats * 0.5) * 2.0f * kPi);
                panSmooth_.setTarget(sinePan * panWidth);
            }
            else
            {
                if (stepState == 0)
                {
                    targetGate = 0.0f;
                    filterEnv = 0.0f;
                }
                else if (stepState == 2)
                {
                    targetGate = 1.0f;
                    filterEnv = 0.65f;
                }
                else
                {
                    const float gateDuty = 0.22f + shape01 * 0.76f;
                    const float atkFrac  = 0.02f + shape01 * 0.24f;
                    if (stepPhase < atkFrac)
                    {
                        const float u = stepPhase / atkFrac;
                        targetGate = u;
                        filterEnv = u;
                    }
                    else if (stepPhase < gateDuty)
                    {
                        const float u = (stepPhase - atkFrac) / std::max(0.01f, gateDuty - atkFrac);
                        const float decayPow = 2.2f - shape01 * 1.5f;
                        targetGate = std::pow(1.0f - u * (0.85f - shape01 * 0.55f), decayPow);
                        filterEnv = std::pow(1.0f - u, 1.8f);
                    }
                    else
                    {
                        targetGate = 0.0f;
                        filterEnv = 0.0f;
                    }
                }
                panSmooth_.setTarget(panFlip_ * panWidth);
            }

            gateSmooth_.setTarget(targetGate);
            const float envGate = gateSmooth_.process();
            const float baseCutoff = cutoffSmooth_.process();
            const float depth = depthSmooth_.process();
            const float panPos = panSmooth_.process();

            // Update resonant SVF every 8 samples (smooth modulation, low A55 CPU).
            if ((ctrlCounter_++ & 7) == 0)
            {
                // In Progressive modes, add up to +1.8 octaves of natural rising tension across the build.
                const float liftOctaves = progLift * (0.6f + reso01 * 1.2f);
                const float modCutoff = clamp(
                    baseCutoff * std::pow(2.0f, filterEnv * envOctaves + liftOctaves),
                    80.0f, 19500.0f);
                svfL_.set(modCutoff, svfReso);
                svfR_.set(modCutoff, svfReso);
            }

            // Filter + gate the stereo signal.
            float wetL = svfL_.process(dryL, SVF::Mode::Lowpass) * envGate;
            float wetR = svfR_.process(dryR, SVF::Mode::Lowpass) * envGate;

            // Stereo-aware equal-power pan so both mono and stereo samples bounce cleanly L/R.
            const float monoWet = 0.5f * (wetL + wetR);
            const float panMix = std::fabs(panPos);
            const float angle = (panPos * 0.5f + 0.5f) * (kPi * 0.5f);
            const float pL = std::cos(angle) * 1.41421356f;
            const float pR = std::sin(angle) * 1.41421356f;

            const float srcL = wetL + (monoWet - wetL) * (panMix * 0.5f);
            const float srcR = wetR + (monoWet - wetR) * (panMix * 0.5f);
            wetL = softClip(srcL * pL);
            wetR = softClip(srcR * pR);

            if (outL) outL[i] = dryL + (wetL - dryL) * depth;
            if (outR) outR[i] = dryR + (wetR - dryR) * depth;

            beatPos += beatsPerSample;
        }

        if (hostSynced)
            freeBeats_ = beatPos;
        else
            freeBeats_ = std::fmod(beatPos, 64.0);
    }

private:
    static mpc::PluginInfo makeInfo()
    {
        mpc::PluginInfo info;
        info.name         = "Rhythm Slicer";
        info.vendor       = "mattaereal";
        info.uniqueId     = MPC_FOURCC('M', 'q', 'M', '8');
        info.version      = 1100; // 1.1.0.0
        info.isInstrument = false;
        info.numInputs    = 2;
        info.numOutputs   = 2;
        info.tailSamples  = 1;
        return info;
    }

    double sr_ = 44100.0;
    double freeBeats_ = 0.0;
    int lastStepIndex_ = -1;
    float panFlip_ = 1.0f;
    unsigned ctrlCounter_ = 0;

    SVF svfL_, svfR_;
    Smoother cutoffSmooth_;
    Smoother depthSmooth_;
    Smoother panSmooth_;
    Smoother gateSmooth_;
};

MPC_PLUGIN_ENTRY(RhythmSlicer)
