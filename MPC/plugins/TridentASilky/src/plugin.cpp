// TridentASilky.cpp — Trident A Range-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "Trident A Silky R&B" mastering chain from the Top 10 Boards
//   presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: tube-style EQP -> channel strip ->
//   stereophonic enhancer -> maximizer. Load it on your mix bus or Main Output.
//   It is "in the style of" the Trident A Range — original DSP, not an
//   official Trident product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> EQP (HPF 30 Hz, low +1 dB @ 60 Hz, low-mid -1 dB @ 300 Hz,
//          high-mid +1 dB @ 3 kHz, high +2 dB @ 12 kHz, warmth 0.15)
//      -> STRIP (HPF 30 Hz, LF +1 dB @ 100 Hz, Mid -1 dB @ 400 Hz,
//          HF +1 dB @ 12 kHz, VCA comp -20 dB / 2:1 / 15 ms / 300 ms)
//      -> ENHANCER (sub 0.20, glue 0.20, harmonics 0.10, air 0.40,
//          side mix 0.45, comp -1 dB)
//      -> MAXIMIZER (threshold -5 dB, ceiling -1 dBFS, 5 ms lookahead,
//          soft knee, 400 ms release, LF mono 80 Hz)
//      -> Master fader -> out
//
// DSP lives in Ssl4000Dsp.h + Ssl4000ConsoleDsp.h + Top10BoardsDsp.h
// (copied into src/ — AGENTS.md: split DSP into headers under src/).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "TridentASilky", vendor "Fleet Warzone", uid "FwTA"
//   = MPC_FOURCC('F','w','T','A'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the Trident A Range.
// "Trident" is a trademark of its owner. Do not sell this as an official
// Trident product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"

class TridentASilky : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kEqpLow,        // 1
        kEqpLowMid,     // 2
        kEqpHighMid,    // 3
        kEqpHigh,       // 4
        kEqpWarmth,     // 5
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
        i.name = "TridentASilky";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'T', 'A'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    TridentASilky() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("eqpLow", "EQP Low", -6.0f, 6.0f, 1.0f, "dB", 1));
        addParam(floatParam("eqpLowMid", "EQP Low Mid", -6.0f, 6.0f, -1.0f, "dB", 1));
        addParam(floatParam("eqpHighMid", "EQP High Mid", -6.0f, 6.0f, 1.0f, "dB", 1));
        addParam(floatParam("eqpHigh", "EQP High", -6.0f, 6.0f, 2.0f, "dB", 1));
        addParam(floatParam("eqpWarmth", "EQP Warmth", 0.0f, 1.0f, 0.15f, "", 2));
        addParam(logParam("hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 0));
        addParam(floatParam("lfGain", "LF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 1));
        addParam(logParam("midFreq", "Mid Freq", 200.0f, 2000.0f, 400.0f, "Hz", 0));
        addParam(floatParam("hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("compThr", "Comp Thr", -40.0f, 20.0f, -20.0f, "dB", 0));
        addParam(floatParam("compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 1));
        addParam(logParam("compAttack", "Comp Attack", 0.1f, 30.0f, 15.0f, "ms", 1));
        addParam(logParam("compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 0));
        addParam(floatParam("enhSub", "Enh Sub", 0.0f, 1.0f, 0.20f, "", 2));
        addParam(floatParam("enhGlue", "Enh Glue", 0.0f, 1.0f, 0.20f, "", 2));
        addParam(floatParam("enhHarm", "Enh Harm", 0.0f, 1.0f, 0.10f, "", 2));
        addParam(floatParam("enhAir", "Enh Air", 0.0f, 1.0f, 0.40f, "", 2));
        addParam(floatParam("enhSide", "Enh Side", 0.0f, 1.0f, 0.45f, "", 2));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 400.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("TridentASilky: parameter count mismatch");

        // Programs are plain values in parameter order (25 values each).
        // Order: Master, EQP Low, EQP Low Mid, EQP High Mid, EQP High,
        //   EQP Warmth, HPF Freq, LF Gain, Mid Gain, Mid Freq, HF Gain,
        //   Comp Thr, Comp Ratio, Comp Attack, Comp Release,
        //   Enh Sub, Enh Glue, Enh Harm, Enh Air, Enh Side,
        //   Lim Thr, Lim Ceil, Lim Release, Lim LF Mono, Bypass
        addProgram("Default",   {0, 1, -1, 1, 2, 0.15f, 30, 1, -1, 400, 1, -20, 2, 15, 300, 0.20f, 0.20f, 0.10f, 0.40f, 0.45f, -5, -1, 400, 80, 0});
        addProgram("Safe High", {0, 1, -1, 1, 1, 0.15f, 30, 1, -1, 400, 1, -20, 2, 15, 300, 0.20f, 0.20f, 0.10f, 0.40f, 0.45f, -5, -1, 400, 80, 0});
        addProgram("Airier",    {0, 1, -1, 1, 2, 0.15f, 30, 1, -1, 400, 1, -20, 2, 15, 300, 0.20f, 0.20f, 0.10f, 0.55f, 0.45f, -5, -1, 400, 80, 0});
        addProgram("Gentler",   {0, 1, -1, 1, 2, 0.15f, 30, 1, -1, 400, 1, -20, 2, 15, 300, 0.20f, 0.20f, 0.10f, 0.40f, 0.45f, -4, -1, 400, 80, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        eqp_.prepare(sampleRate);
        strip_.prepare(sampleRate);
        enh_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        eqp_.reset(); strip_.reset(); enh_.reset(); max_.reset();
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

        // --- Stage 1: tube-style EQP
        top10::EqpParams qp;
        qp.hpFreq = 30.0f;
        qp.lowGainDb = get(kEqpLow);
        qp.lowMidGainDb = get(kEqpLowMid); qp.lowMidFreq = 300.0f;
        qp.highMidGainDb = get(kEqpHighMid); qp.highMidFreq = 3000.0f;
        qp.highGainDb = get(kEqpHigh); qp.highFreq = 12000.0f;
        qp.warmth = get(kEqpWarmth);
        qp.outDb = 0.0f;
        eqp_.setParams(qp);
        eqp_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 2: channel strip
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
    top10::Eqp eqp_;
    ssl4000::ChannelStrip strip_;
    top10::Enhancer enh_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(TridentASilky)
