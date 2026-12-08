// Rhythm Slicer v2.0.0 - Automated Rhythm Slice for Akai MPC Sample
// Continuous Speed (0 = dry pass, 1..97% = 1..36 Hz live slice, 98..100% = 2-bar Auto-Prog riser),
// resonant SVF Cutoff & Reso filter envelope, 6 stereo Pan Modes (Auto L/R, Random, Wave, Center,
// Left, Right), Shape (pluck -> swell), and built-in tempo-synced stereo ping-pong Space (echo+reverb).
// SPDX-License-Identifier: MIT

#include "mpc_plugin.h"
#include "dsp/delay_line.h"
#include "dsp/math.h"
#include "dsp/onepole.h"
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

// Tiny fixed-delay all-pass diffuser for turning ping-pong echoes into a lush stereo wash.
struct AllpassDiffuser
{
    std::vector<float> buf;
    int idx = 0;

    void prepare(int samples)
    {
        buf.assign(static_cast<size_t>(std::max(16, samples)), 0.0f);
        idx = 0;
    }

    void reset()
    {
        std::fill(buf.begin(), buf.end(), 0.0f);
        idx = 0;
    }

    float process(float x, float coeff)
    {
        if (buf.empty()) return x;
        const float d = buf[static_cast<size_t>(idx)];
        const float y = -x * coeff + d;
        buf[static_cast<size_t>(idx)] = x + d * coeff;
        if (++idx >= static_cast<int>(buf.size())) idx = 0;
        return y;
    }
};

enum PanMode
{
    kPanAutoLR = 0,
    kPanRandom,
    kPanWave,
    kPanCenter,
    kPanLeft,
    kPanRight,
    kNumPanModes
};

inline std::vector<std::string> panModeNames()
{
    return {"Auto L/R", "Random", "Wave", "Center", "Left", "Right"};
}

} // namespace

class RhythmSlicer : public mpc::Plugin
{
public:
    enum ParamIndex
    {
        kSpeed = 0, // 0% = off, 1..97% = smooth 1..36 Hz slice rate, 98..100% = Auto-Prog riser
        kCutoff,    // 120..18000 Hz resonant low-pass cutoff
        kSpace,     // 0..100 % tempo-synced stereo ping-pong echo + diffuse reverb wash
        kPanMode,   // Auto L/R, Random, Wave, Center, Left, Right
        kReso,      // 0..100 % SVF resonance + rhythmic filter-envelope pluck
        kShape,     // 15..100 % sharp staccato chops -> smooth breathing swells
        kNumParams
    };

    RhythmSlicer() : mpc::Plugin(makeInfo())
    {
        using namespace mpc;
        addParam(floatParam ("speed",   "Speed",     0.0f,   100.0f,   36.0f, "%",  0));
        addParam(logParam   ("cutoff",  "Cutoff",  120.0f, 18000.0f, 2800.0f, "Hz", 0));
        addParam(floatParam ("space",   "Space",     0.0f,   100.0f,   35.0f, "%",  0));
        addParam(choiceParam("panmode", "Pan Mode", panModeNames(), kPanAutoLR));
        addParam(floatParam ("reso",    "Reso",      0.0f,   100.0f,   40.0f, "%",  0));
        addParam(floatParam ("shape",   "Shape",    15.0f,   100.0f,   55.0f, "%",  0));

        // Program 0 loads by default on MPC Sample: instant musical groove + warm filter + lush space.
        addProgram("Default Slice", { 36.0f, 2800.0f, 35.0f, 0.0f, 40.0f, 55.0f});
        addProgram("Vocal Cloud",   { 48.0f, 2400.0f, 65.0f, 1.0f, 45.0f, 40.0f});
        addProgram("Auto Riser",    {100.0f, 1800.0f, 55.0f, 0.0f, 55.0f, 45.0f});
        addProgram("Tight Dry",     { 52.0f, 6500.0f,  0.0f, 0.0f, 30.0f, 35.0f});
        addProgram("Liquid Wave",   { 24.0f, 2000.0f, 70.0f, 2.0f, 50.0f, 85.0f});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override
    {
        sr_ = sampleRate > 1000.0 ? sampleRate : 44100.0;

        svfL_.setSampleRate(sr_);
        svfR_.setSampleRate(sr_);
        svfL_.setDrive(1.2f);
        svfR_.setDrive(1.2f);

        // Up to 2.5 s per channel covers dotted 1/4 at 60 BPM.
        const int maxDelay = static_cast<int>(sr_ * 2.5) + 16;
        delayL_.prepare(maxDelay);
        delayR_.prepare(maxDelay);

        // Short prime-length stereo all-pass diffusers scaled to sample rate.
        const double s = sr_ / 44100.0;
        apL1_.prepare(static_cast<int>(149 * s));
        apL2_.prepare(static_cast<int>(263 * s));
        apR1_.prepare(static_cast<int>(167 * s));
        apR2_.prepare(static_cast<int>(293 * s));

        cutoffSmooth_.setTime(15.0f, sr_);
        spaceSmooth_.setTime(20.0f, sr_);
        speedSmooth_.setTime(25.0f, sr_);
        panSmooth_.setTime(3.5f, sr_);
        gateSmooth_.setTime(0.8f, sr_); // click-free yet sharp up to 36 Hz / 1/128
        echoTimeL_.setTime(60.0f, sr_);
        echoTimeR_.setTime(60.0f, sr_);

        reset();
    }

    void reset() override
    {
        svfL_.reset();
        svfR_.reset();
        delayL_.reset();
        delayR_.reset();
        apL1_.reset();
        apL2_.reset();
        apR1_.reset();
        apR2_.reset();
        echoLpL_.reset();
        echoLpR_.reset();
        echoHpL_.reset();
        echoHpR_.reset();

        slicePhase_ = 0.0;
        wavePhase_ = 0.0;
        freeBeats_ = 0.0;
        lastAutoStep_ = -1;
        panTarget_ = 0.0f;
        panFlip_ = 1.0f;
        rngState_ = 0x9E3779B9u;
        ctrlCounter_ = 0;

        cutoffSmooth_.snap(get(kCutoff));
        spaceSmooth_.snap(get(kSpace) * 0.01f);
        speedSmooth_.snap(get(kSpeed));
        panSmooth_.snap(0.0f);
        gateSmooth_.snap(1.0f);
    }

    void process(mpc::ProcessContext& ctx) override
    {
        if (ctx.numFrames <= 0 || ctx.outputs == nullptr || ctx.numOutputs <= 0)
            return;

        const float speedPct = clamp(get(kSpeed), 0.0f, 100.0f);
        const int panMode = clamp(getInt(kPanMode), 0, kNumPanModes - 1);
        const float reso01 = clamp(get(kReso) * 0.01f, 0.0f, 1.0f);
        const float shape01 = clamp((get(kShape) - 15.0f) / 85.0f, 0.0f, 1.0f);
        const float bpm = safeBpm(ctx.transport.bpm);
        const double beatsPerSample = static_cast<double>(bpm) / (60.0 * sr_);

        const float svfReso = 0.06f + reso01 * 0.72f;
        const float envOctaves = reso01 * 3.2f;

        speedSmooth_.setTarget(speedPct);
        cutoffSmooth_.setTarget(get(kCutoff));
        spaceSmooth_.setTarget(get(kSpace) * 0.01f);

        // Asymmetric dotted-1/8th (L) + 1/4th (R) tempo-synced stereo ping-pong echo.
        const float maxD = static_cast<float>(delayL_.maxDelay());
        const float dL = clamp(beatsToSamples(0.75f, bpm, sr_), 64.0f, maxD);
        const float dR = clamp(beatsToSamples(1.00f, bpm, sr_), 64.0f, maxD);
        echoTimeL_.setTarget(dL);
        echoTimeR_.setTarget(dR);

        // Warm tone-shaping inside the Space feedback loop so tails never muddy the mix.
        echoLpL_.setCutoff(4400.0f, sr_);
        echoLpR_.setCutoff(4400.0f, sr_);
        echoHpL_.setCutoff(190.0f, sr_);
        echoHpR_.setCutoff(190.0f, sr_);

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

            const float spd = speedSmooth_.process();
            const float baseCutoff = cutoffSmooth_.process();
            const float space01 = spaceSmooth_.process();
            const float curDelayL = echoTimeL_.process();
            const float curDelayR = echoTimeR_.process();

            bool sliceTriggered = false;
            float stepPhase = 0.0f;
            float targetGate = 1.0f;
            float filterEnv = 0.0f;
            float progLift = 0.0f;

            if (spd < 1.0f)
            {
                // Speed at 0%: clean pass-through on the gate (Cutoff + Space still work smoothly).
                targetGate = 1.0f;
                filterEnv = 0.0f;
                lastAutoStep_ = -1;
            }
            else if (spd >= 98.0f)
            {
                // Speed at max (98..100%): 2-bar BPM-synced Auto-Prog riser (1/8 -> 1/16 -> 1/32 -> 1/64 -> 1/128).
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

                const int idx = offset + static_cast<int>(sp);
                stepPhase = static_cast<float>(sp - std::floor(sp));
                if (idx != lastAutoStep_)
                {
                    lastAutoStep_ = idx;
                    sliceTriggered = true;
                }
            }
            else
            {
                // Smooth continuous slice frequency from 1.0 Hz up to 36.0 Hz.
                // Mild curve (power 1.65) keeps slow/mid musical chops spacious and sweeps smoothly into buzz.
                const float norm = (spd - 1.0f) / 97.0f;
                const float freqHz = 1.0f + 35.0f * std::pow(norm, 1.65f);
                slicePhase_ += static_cast<double>(freqHz) / sr_;
                if (slicePhase_ >= 1.0)
                {
                    slicePhase_ -= std::floor(slicePhase_);
                    sliceTriggered = true;
                }
                stepPhase = static_cast<float>(slicePhase_);
                lastAutoStep_ = -1;
            }

            // Compute slice gate + filter pluck envelope when slicing is active.
            if (spd >= 1.0f)
            {
                const float gateDuty = 0.22f + shape01 * 0.76f;
                const float atkFrac  = 0.02f + shape01 * 0.22f;
                if (stepPhase < atkFrac)
                {
                    const float u = stepPhase / atkFrac;
                    targetGate = u;
                    filterEnv = u;
                }
                else if (stepPhase < gateDuty)
                {
                    const float u = (stepPhase - atkFrac) / std::max(0.01f, gateDuty - atkFrac);
                    const float decayPow = 2.1f - shape01 * 1.4f;
                    targetGate = std::pow(1.0f - u * (0.82f - shape01 * 0.55f), decayPow);
                    filterEnv = std::pow(1.0f - u, 1.7f);
                }
                else
                {
                    targetGate = 0.0f;
                    filterEnv = 0.0f;
                }
            }

            // Advance smooth stereo wave LFO (~0.25 cycles/beat).
            wavePhase_ += beatsPerSample * 0.25;
            if (wavePhase_ >= 1.0) wavePhase_ -= 1.0;

            // Update stereo pan target according to Pan Mode.
            switch (panMode)
            {
                case kPanAutoLR:
                    if (sliceTriggered) panFlip_ = -panFlip_;
                    panTarget_ = (spd < 1.0f) ? 0.0f : (panFlip_ * 0.85f);
                    break;
                case kPanRandom:
                    if (sliceTriggered) panTarget_ = nextRandomPan() * 0.92f;
                    if (spd < 1.0f) panTarget_ = 0.0f;
                    break;
                case kPanWave:
                    panTarget_ = std::sin(static_cast<float>(wavePhase_) * 2.0f * kPi) * 0.90f;
                    break;
                case kPanLeft:
                    panTarget_ = -0.92f;
                    break;
                case kPanRight:
                    panTarget_ = 0.92f;
                    break;
                case kPanCenter:
                default:
                    panTarget_ = 0.0f;
                    break;
            }

            gateSmooth_.setTarget(targetGate);
            panSmooth_.setTarget(panTarget_);
            const float envGate = gateSmooth_.process();
            const float panPos = panSmooth_.process();

            // Update resonant SVF every 8 samples.
            if ((ctrlCounter_++ & 7) == 0)
            {
                const float liftOctaves = progLift * (0.6f + reso01 * 1.2f);
                const float modCutoff = clamp(
                    baseCutoff * std::pow(2.0f, filterEnv * envOctaves + liftOctaves),
                    80.0f, 19500.0f);
                svfL_.set(modCutoff, svfReso);
                svfR_.set(modCutoff, svfReso);
            }

            // 1. Resonant filter + rhythmic slice gate.
            float sigL = svfL_.process(dryL, SVF::Mode::Lowpass) * envGate;
            float sigR = svfR_.process(dryR, SVF::Mode::Lowpass) * envGate;

            // 2. Stereo-aware equal-power panner.
            const float monoSig = 0.5f * (sigL + sigR);
            const float panAbs = std::fabs(panPos);
            const float angle = (panPos * 0.5f + 0.5f) * (kPi * 0.5f);
            const float pL = std::cos(angle) * 1.41421356f;
            const float pR = std::sin(angle) * 1.41421356f;
            const float panInL = sigL + (monoSig - sigL) * (panAbs * 0.55f);
            const float panInR = sigR + (monoSig - sigR) * (panAbs * 0.55f);
            sigL = softClip(panInL * pL);
            sigR = softClip(panInR * pR);

            // 3. Built-in Space: tempo-synced stereo ping-pong echo + all-pass reverb diffusion.
            float finalL = sigL;
            float finalR = sigR;
            if (space01 > 0.001f)
            {
                const float fb = 0.22f + space01 * 0.46f;     // 0.22 .. 0.68 safe lush feedback
                const float diffCoeff = 0.25f + space01 * 0.35f; // gentle echo -> cloudy reverb wash
                const float sendLevel = space01 * 0.72f;

                float delL = delayL_.readLinear(curDelayL);
                float delR = delayR_.readLinear(curDelayR);

                // Warm band-limited ping-pong feedback + stereo diffusion.
                delL = softClip(echoLpL_.process(echoHpL_.process(delL)));
                delR = softClip(echoLpR_.process(echoHpR_.process(delR)));

                const float diffL = apL2_.process(apL1_.process(delL, diffCoeff), diffCoeff * 0.85f);
                const float diffR = apR2_.process(apR1_.process(delR, diffCoeff), diffCoeff * 0.85f);

                // Cross-feed L -> R and R -> L for wide stereo bounce.
                delayL_.write(sigL + diffR * fb);
                delayR_.write(sigR + diffL * fb);

                finalL = softClip(sigL + diffL * sendLevel);
                finalR = softClip(sigR + diffR * sendLevel);
            }
            else
            {
                // Keep delay lines fed with silence when Space == 0% so tails decay cleanly.
                delayL_.write(0.0f);
                delayR_.write(0.0f);
            }

            if (outL) outL[i] = finalL;
            if (outR) outR[i] = finalR;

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
        info.version      = 2000; // 2.0.0.0
        info.isInstrument = false;
        info.numInputs    = 2;
        info.numOutputs   = 2;
        info.tailSamples  = 0;    // echo/reverb tail depends on Space
        return info;
    }

    float nextRandomPan()
    {
        uint32_t x = rngState_;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        rngState_ = x;
        // Map to [-1.0, +1.0], biased slightly away from dead center so hops are noticeable.
        const float u = static_cast<float>(x & 0xFFFFu) / 32767.5f - 1.0f;
        return u >= 0.0f ? (0.25f + u * 0.75f) : (-0.25f + u * 0.75f);
    }

    double sr_ = 44100.0;
    double slicePhase_ = 0.0;
    double wavePhase_ = 0.0;
    double freeBeats_ = 0.0;
    int lastAutoStep_ = -1;
    float panTarget_ = 0.0f;
    float panFlip_ = 1.0f;
    uint32_t rngState_ = 0x9E3779B9u;
    unsigned ctrlCounter_ = 0;

    SVF svfL_, svfR_;
    DelayLine delayL_, delayR_;
    AllpassDiffuser apL1_, apL2_, apR1_, apR2_;
    OnePoleLP echoLpL_, echoLpR_;
    OnePoleHP echoHpL_, echoHpR_;

    Smoother cutoffSmooth_;
    Smoother spaceSmooth_;
    Smoother speedSmooth_;
    Smoother panSmooth_;
    Smoother gateSmooth_;
    Smoother echoTimeL_;
    Smoother echoTimeR_;
};

MPC_PLUGIN_ENTRY(RhythmSlicer)
