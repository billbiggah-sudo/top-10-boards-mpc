// Tg12345Vintage.cpp — EMI TG12345-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "TG12345 Vintage Soul" mastering chain from the Top 10
//   Boards presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: tape saturation -> channel strip ->
//   colour compressor -> maximizer. Load it on your mix bus or Main Output.
//   It is "in the style of" the EMI TG12345 (Abbey Road) — original DSP,
//   not an official EMI / Abbey Road product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> TAPE (drive 0.25, mix 0.25 — light tape only, not a full
//          lo-fi wash)
//      -> STRIP (HPF 30 Hz, LF +1.5 dB @ 100 Hz, Mid -1 dB @ 300 Hz,
//          HF flat @ 12 kHz — keep it dark, VCA comp -18 dB / 2:1 /
//          15 ms / 300 ms)
//      -> COLOR COMP (tanh drive 0.35 + bus compressor -14 dB / 2:1 /
//          60 ms / 200 ms)
//      -> MAXIMIZER (threshold -5 dB, ceiling -1 dBFS, 5 ms lookahead,
//          soft knee, 316 ms release, LF mono 100 Hz — keeps the
//          vintage low end centred)
//      -> Master fader -> out
//
// DSP lives in Ssl4000Dsp.h + Ssl4000ConsoleDsp.h + Top10BoardsDsp.h
// (copied into src/ — AGENTS.md: split DSP into headers under src/).
// No shared ColorComp stage exists in Top10BoardsDsp.h, so the colour
// compressor (tanh drive + BusCompressor) is implemented locally below
// as ColorComp — it is not a shared DSP change.
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "Tg12345Vintage", vendor "Fleet Warzone", uid "FwTG"
//   = MPC_FOURCC('F','w','T','G'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the EMI TG12345.
// "EMI" / "TG12345" / "Abbey Road" are trademarks of their owners.
// Do not sell this as an official EMI / Abbey Road product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"

// ColorComp (local to this plugin — no shared stage exists): tanh colour
// drive into a BusCompressor for glue.
struct ColorComp {
    void prepare(double sr) { bus_.prepare(sr); }
    void reset() { bus_.reset(); }
    void processBlock(float* l, float* r, int n, float drive,
                      const ssl4000::BusCompParams& bp) {
        const float d = 1.0f + drive * 3.0f;
        const float norm = ssl4000::fastTanh(d);
        if (drive > 0.001f) {
            for (int i = 0; i < n; ++i) {
                l[i] = ssl4000::fastTanh(l[i] * d) / norm;
                r[i] = ssl4000::fastTanh(r[i] * d) / norm;
            }
        }
        bus_.setParams(bp);
        bus_.processBlock(l, r, n);
    }
private:
    ssl4000::BusCompressor bus_;
};

class Tg12345Vintage : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kTapeDrive,     // 1
        kTapeMix,       // 2
        kHpfFreq,       // 3
        kLfGain,        // 4
        kMidGain,       // 5
        kMidFreq,       // 6
        kHfGain,        // 7
        kCompThr,       // 8
        kCompRatio,     // 9
        kCompAttack,    // 10
        kCompRelease,   // 11
        kColorDrive,    // 12
        kColorThr,      // 13
        kColorRatio,    // 14
        kColorAttack,   // 15
        kColorRelease,  // 16
        kLimThr,        // 17
        kLimCeil,       // 18
        kLimRelease,    // 19
        kLimLfMono,     // 20
        kBypass,        // 21
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "Tg12345Vintage";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'T', 'G'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    Tg12345Vintage() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("tapeDrive", "Tape Drive", 0.0f, 1.0f, 0.25f, "", 2));
        addParam(floatParam("tapeMix", "Tape Mix", 0.0f, 1.0f, 0.25f, "", 2));
        addParam(logParam("hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 0));
        addParam(floatParam("lfGain", "LF Gain", -15.0f, 15.0f, 1.5f, "dB", 1));
        addParam(floatParam("midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 1));
        addParam(logParam("midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 0));
        addParam(floatParam("hfGain", "HF Gain", -15.0f, 15.0f, 0.0f, "dB", 1));
        addParam(floatParam("compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0));
        addParam(floatParam("compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 1));
        addParam(logParam("compAttack", "Comp Attack", 0.1f, 30.0f, 15.0f, "ms", 1));
        addParam(logParam("compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 0));
        addParam(floatParam("colorDrive", "Color Drive", 0.0f, 1.0f, 0.35f, "", 2));
        addParam(floatParam("colorThr", "Color Thr", -20.0f, 20.0f, -14.0f, "dB", 0));
        addParam(floatParam("colorRatio", "Color Ratio", 2.0f, 10.0f, 2.0f, ":1", 0));
        addParam(logParam("colorAttack", "Color Attack", 0.1f, 300.0f, 60.0f, "ms", 0));
        addParam(logParam("colorRelease", "Color Release", 50.0f, 1200.0f, 200.0f, "ms", 0));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 100.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("Tg12345Vintage: parameter count mismatch");

        // Programs are plain values in parameter order (22 values each).
        // Order: Master, Tape Drive, Tape Mix, HPF Freq, LF Gain, Mid Gain,
        //   Mid Freq, HF Gain, Comp Thr, Comp Ratio, Comp Attack, Comp Release,
        //   Color Drive, Color Thr, Color Ratio, Color Attack, Color Release,
        //   Lim Thr, Lim Ceil, Lim Release, Lim LF Mono, Bypass
        addProgram("Default",     {0, 0.25f, 0.25f, 30, 1.5f, -1, 300, 0, -18, 2, 15, 300, 0.35f, -14, 2, 60, 200, -5, -1, 316, 100, 0});
        addProgram("Cleaner Tape",{0, 0.25f, 0.15f, 30, 1.5f, -1, 300, 0, -18, 2, 15, 300, 0.35f, -14, 2, 60, 200, -5, -1, 316, 100, 0});
        addProgram("Dustier",     {0, 0.25f, 0.40f, 30, 1.5f, -1, 300, 0, -18, 2, 15, 300, 0.35f, -14, 2, 60, 200, -5, -1, 316, 100, 0});
        addProgram("Gentler",     {0, 0.25f, 0.25f, 30, 1.5f, -1, 300, 0, -18, 2, 15, 300, 0.35f, -14, 2, 60, 200, -4, -1, 316, 100, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        tape_.prepare(sampleRate);
        strip_.prepare(sampleRate);
        color_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        tape_.reset(); strip_.reset(); color_.reset(); max_.reset();
    }

    void process(mpc::ProcessContext& ctx) override {
        const float* inL = ctx.inputs[0];
        const float* inR = ctx.numInputs > 1 ? ctx.inputs[1] : ctx.inputs[0];
        float* outL = ctx.outputs[0];
        float* outR = ctx.numOutputs > 1 ? ctx.outputs[1] : ctx.outputs[0];
        // Processing is in place on the MPC: copy input to output first
        // when the buffers differ, then run the chain in place.
        if (outL != inL || outR != inR) {
            for (int i = 0; i < ctx.numFrames; ++i) { outL[i] = inL[i]; outR[i] = inR[i]; }
        }
        if (getBool(kBypass)) return; // dry passthrough

        // --- Stage 1: tape saturation (light — not a full lo-fi wash)
        top10::TapeParams tp;
        tp.drive = get(kTapeDrive);
        tp.mix = get(kTapeMix);
        tp.outDb = 0.0f;
        tape_.setParams(tp);
        tape_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 2: channel strip (HF left flat — keep it dark)
        ssl4000::Params p;
        p.drive = 0.0f; p.inputTrimDb = 0.0f;
        p.hpfOn = true; p.hpfFreq = get(kHpfFreq);
        p.lpfOn = false;
        p.eqOn = true; p.eqType = 0;
        p.lfGainDb = get(kLfGain); p.lfFreq = 100.0f; p.lfMode = 0;
        p.lmfGainDb = get(kMidGain); p.lmfFreq = get(kMidFreq);
        p.hmfGainDb = 0.0f; p.hmfFreq = 3000.0f;
        p.hfGainDb = get(kHfGain); p.hfFreq = 12000.0f; p.hfMode = 0;
        p.gateOn = false;
        p.compOn = true; p.compThresholdDb = get(kCompThr); p.compRatio = get(kCompRatio);
        p.compAttackMs = get(kCompAttack); p.compReleaseMs = get(kCompRelease);
        p.compMakeupDb = 0.0f; p.dynBeforeEq = false;
        p.outputDb = 0.0f; p.bypass = false;
        strip_.setParams(p);
        strip_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 3: colour compressor (tanh drive + bus comp)
        ssl4000::BusCompParams cp;
        cp.on = true;
        cp.thresholdDb = get(kColorThr);
        cp.ratio = get(kColorRatio);
        cp.attackMs = get(kColorAttack);
        cp.releaseMs = get(kColorRelease);
        cp.autoRelease = false;
        cp.makeupDb = 0.0f;
        color_.processBlock(outL, outR, ctx.numFrames, get(kColorDrive), cp);

        // --- Stage 4: maximizer (LF mono 100 Hz keeps vintage lows centred)
        top10::MaximizerParams mp;
        mp.thresholdDb = get(kLimThr);
        mp.ceilingDb = get(kLimCeil);
        mp.lookaheadMs = 5.0f;
        mp.softKnee = true;
        mp.releaseMs = get(kLimRelease);
        mp.lfMonoFreq = get(kLimLfMono);
        max_.setParams(mp);
        max_.processBlock(outL, outR, ctx.numFrames);

        // --- Master fader
        const float master = ssl4000::dbToLin(get(kMaster));
        for (int i = 0; i < ctx.numFrames; ++i) {
            outL[i] = ssl4000::clampf(outL[i] * master, -2.0f, 2.0f);
            outR[i] = ssl4000::clampf(outR[i] * master, -2.0f, 2.0f);
        }
    }

private:
    top10::Tape tape_;
    ssl4000::ChannelStrip strip_;
    ColorComp color_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(Tg12345Vintage)
