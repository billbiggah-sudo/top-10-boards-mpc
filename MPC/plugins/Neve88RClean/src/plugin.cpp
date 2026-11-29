// Neve88RClean.cpp — Neve 88R-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "Modern R&B Clean" mastering chain from the Top 10
//   Boards presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: visual EQ -> channel strip ->
//   stereophonic enhancer -> maximizer. Load it on your mix bus or Main
//   Output. It is "in the style of" the Neve 88R — original DSP, not
//   an official Neve product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> EQ4 (HP 30 Hz, +1 dB @ 120 Hz, -1 dB @ 350 Hz,
//          high shelf +1 dB @ 12 kHz)
//      -> STRIP (HPF 30 Hz, LF +1 dB @ 100 Hz, Mid -0.5 dB @ 300 Hz,
//          HF +1 dB @ 12 kHz, VCA comp -18 dB / 2:1 / 10 ms / 250 ms)
//      -> ENHANCER (sub 0.25, glue 0.25, harmonics 0.10, air 0.30,
//          side mix 0.40, compensation -1 dB)
//      -> MAXIMIZER (threshold -6 dB, ceiling -1 dBFS, 5 ms lookahead,
//          soft knee, 316 ms release, LF mono 80 Hz)
//      -> Master fader -> out
//
// DSP lives in Ssl4000Dsp.h + Ssl4000ConsoleDsp.h + Top10BoardsDsp.h
// (copied into src/ — AGENTS.md: split DSP into headers under src/).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "Neve88RClean", vendor "Fleet Warzone", uid "Fw8R"
//   = MPC_FOURCC('F','w','8','R'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the Neve 88R.
// "Neve" is a trademark of its owner. Do not sell this as an official
// Neve product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"

class Neve88RClean : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kEqHpFreq,      // 1
        kEqB2Gain,      // 2
        kEqB3Gain,      // 3
        kEqHsGain,      // 4
        kHpfOn,         // 5
        kHpfFreq,       // 6
        kLfGain,        // 7
        kMidGain,       // 8
        kMidFreq,       // 9
        kHfGain,        // 10
        kCompThr,       // 11
        kCompRatio,     // 12
        kCompAttack,    // 13
        kCompRelease,   // 14
        kEnhSub,        // 15
        kEnhGlue,       // 16
        kEnhHarm,       // 17
        kEnhAir,        // 18
        kEnhSide,       // 19
        kLimThr,        // 20
        kLimCeil,       // 21
        kLimRelease,    // 22
        kLimLfMono,     // 23
        kBypass,        // 24
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "Neve88RClean";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', '8', 'R'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    Neve88RClean() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(logParam("eqHpFreq", "EQ HP Freq", 20.0f, 100.0f, 30.0f, "Hz", 0));
        addParam(floatParam("eqB2Gain", "EQ 120 Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("eqB3Gain", "EQ 350 Gain", -15.0f, 15.0f, -1.0f, "dB", 1));
        addParam(floatParam("eqHsGain", "EQ 12k Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(boolParam("hpfOn", "HPF", true));
        addParam(logParam("hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 0));
        addParam(floatParam("lfGain", "LF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("midGain", "Mid Gain", -15.0f, 15.0f, -0.5f, "dB", 1));
        addParam(logParam("midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 0));
        addParam(floatParam("hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0));
        addParam(floatParam("compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 1));
        addParam(logParam("compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1));
        addParam(logParam("compRelease", "Comp Release", 100.0f, 1200.0f, 250.0f, "ms", 0));
        addParam(floatParam("enhSub", "Enh Sub", 0.0f, 1.0f, 0.25f, "", 2));
        addParam(floatParam("enhGlue", "Enh Glue", 0.0f, 1.0f, 0.25f, "", 2));
        addParam(floatParam("enhHarm", "Enh Harm", 0.0f, 1.0f, 0.10f, "", 2));
        addParam(floatParam("enhAir", "Enh Air", 0.0f, 1.0f, 0.30f, "", 2));
        addParam(floatParam("enhSide", "Enh Side", 0.0f, 1.0f, 0.40f, "", 2));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("Neve88RClean: parameter count mismatch");

        // Programs are plain values in parameter order (25 values each).
        // Order: Master, EQ HP Freq, EQ 120 Gain, EQ 350 Gain, EQ 12k Gain,
        //   HPF, HPF Freq, LF Gain, Mid Gain, Mid Freq, HF Gain,
        //   Comp Thr, Comp Ratio, Comp Attack, Comp Release,
        //   Enh Sub, Enh Glue, Enh Harm, Enh Air, Enh Side,
        //   Lim Thr, Lim Ceil, Lim Release, Lim LF Mono, Bypass
        addProgram("Default",  {0, 30, 1, -1, 1, 1, 30, 1, -0.5f, 300, 1, -18, 2, 10, 250, 0.25f, 0.25f, 0.10f, 0.30f, 0.40f, -6, -1, 316, 80, 0});
        addProgram("More Air", {0, 30, 1, -1, 1, 1, 30, 1, -0.5f, 300, 1, -18, 2, 10, 250, 0.25f, 0.25f, 0.10f, 0.45f, 0.40f, -6, -1, 316, 80, 0});
        addProgram("Less Boxy",{0, 30, 1, -2, 1, 1, 30, 1, -0.5f, 300, 1, -18, 2, 10, 250, 0.25f, 0.25f, 0.10f, 0.30f, 0.40f, -6, -1, 316, 80, 0});
        addProgram("Gentler",  {0, 30, 1, -1, 1, 1, 30, 1, -0.5f, 300, 1, -18, 2, 10, 250, 0.25f, 0.25f, 0.10f, 0.30f, 0.40f, -4, -1, 316, 80, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        eq4_.prepare(sampleRate);
        strip_.prepare(sampleRate);
        enh_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        eq4_.reset(); strip_.reset(); enh_.reset(); max_.reset();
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

        // --- Stage 1: visual EQ4
        top10::Eq4Params ep;
        ep.hpFreq = get(kEqHpFreq);
        ep.b2GainDb = get(kEqB2Gain); ep.b2Freq = 120.0f;
        ep.b3GainDb = get(kEqB3Gain); ep.b3Freq = 350.0f;
        ep.hsGainDb = get(kEqHsGain); ep.hsFreq = 12000.0f;
        ep.outDb = 0.0f;
        eq4_.setParams(ep);
        eq4_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 2: channel strip
        ssl4000::Params p;
        p.drive = 0.0f; p.inputTrimDb = 0.0f;
        p.hpfOn = getBool(kHpfOn); p.hpfFreq = get(kHpfFreq);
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

        // --- Stage 3: stereophonic enhancer
        top10::EnhancerParams hp;
        hp.sub = get(kEnhSub);
        hp.glue = get(kEnhGlue);
        hp.harmonics = get(kEnhHarm);
        hp.air = get(kEnhAir);
        hp.sideMix = get(kEnhSide);
        hp.compDb = -1.0f;
        enh_.setParams(hp);
        enh_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 4: maximizer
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
    top10::Eq4 eq4_;
    ssl4000::ChannelStrip strip_;
    top10::Enhancer enh_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(Neve88RClean)
