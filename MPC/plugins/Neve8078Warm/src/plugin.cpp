// Neve8078Warm.cpp — Neve 8078-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "Warm Soul" mastering chain from the Top 10 Boards
//   presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: channel strip -> tube-style EQP ->
//   colour compressor -> maximizer. Load it on your mix bus or Main Output.
//   It is "in the style of" the Neve 8078 — original DSP, not an
//   official Neve product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> STRIP (HPF 30 Hz, LF +2 dB @ 100 Hz, Mid -1 dB @ 250 Hz,
//          HF +0.5 dB @ 10 kHz, VCA comp -20 dB / 2:1 / 10 ms / 300 ms)
//      -> EQP (HPF 30 Hz, low +1 dB net [boost +2 / atten -1],
//          low-mid -1 dB @ 250 Hz, high-mid +0.5 dB @ 2 kHz,
//          high +1 dB @ 10 kHz, tube warmth 0.30)
//      -> COLOR COMP (tanh drive 0.30 + bus comp -14 dB / 2:1 /
//          80 ms / 180 ms — the glue + colour here)
//      -> MAXIMIZER (threshold -5 dB, ceiling -1 dBFS, 5 ms lookahead,
//          soft knee, 316 ms release, LF mono 80 Hz)
//      -> Master fader -> out
//
// DSP lives in Ssl4000Dsp.h + Ssl4000ConsoleDsp.h + Top10BoardsDsp.h
// (copied into src/ — AGENTS.md: split DSP into headers under src/),
// plus the local ColorComp.h (tanh drive + shared BusCompressor — the
// shared DSP core has no Colour Compressor stage).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "Neve8078Warm", vendor "Fleet Warzone", uid "Fw87"
//   = MPC_FOURCC('F','w','8','7'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the Neve 8078.
// "Neve" is a trademark of its owner. Do not sell this as an official
// Neve product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"
#include "ColorComp.h"

class Neve8078Warm : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kHpfOn,         // 1
        kHpfFreq,       // 2
        kLfGain,        // 3
        kMidGain,       // 4
        kMidFreq,       // 5
        kHfGain,        // 6
        kCompThr,       // 7
        kCompRatio,     // 8
        kCompAttack,    // 9
        kCompRelease,   // 10
        kEqpLowGain,    // 11
        kEqpLowMid,     // 12
        kEqpHighMid,    // 13
        kEqpHighGain,   // 14
        kWarmth,        // 15
        kColorOn,       // 16
        kColorDrive,    // 17
        kColorThr,      // 18
        kColorRatio,    // 19
        kColorAttack,   // 20
        kColorRelease,  // 21
        kLimThr,        // 22
        kLimCeil,       // 23
        kLimRelease,    // 24
        kLimLfMono,     // 25
        kBypass,        // 26
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "Neve8078Warm";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', '8', '7'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    Neve8078Warm() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(boolParam("hpfOn", "HPF", true));
        addParam(logParam("hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 0));
        addParam(floatParam("lfGain", "LF Gain", -15.0f, 15.0f, 2.0f, "dB", 1));
        addParam(floatParam("midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 1));
        addParam(logParam("midFreq", "Mid Freq", 200.0f, 2000.0f, 250.0f, "Hz", 0));
        addParam(floatParam("hfGain", "HF Gain", -15.0f, 15.0f, 0.5f, "dB", 1));
        addParam(floatParam("compThr", "Comp Thr", -40.0f, 20.0f, -20.0f, "dB", 0));
        addParam(floatParam("compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 1));
        addParam(logParam("compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1));
        addParam(logParam("compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 0));
        addParam(floatParam("eqpLowGain", "EQP Low", -6.0f, 6.0f, 1.0f, "dB", 1));
        addParam(floatParam("eqpLowMid", "EQP Low Mid", -15.0f, 15.0f, -1.0f, "dB", 1));
        addParam(floatParam("eqpHighMid", "EQP High Mid", -15.0f, 15.0f, 0.5f, "dB", 1));
        addParam(floatParam("eqpHighGain", "EQP High", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("warmth", "Warmth", 0.0f, 1.0f, 0.30f, "", 2));
        addParam(boolParam("colorOn", "Color Comp", true));
        addParam(floatParam("colorDrive", "Color Drive", 0.0f, 1.0f, 0.30f, "", 2));
        addParam(floatParam("colorThr", "Color Thr", -20.0f, 20.0f, -14.0f, "dB", 0));
        addParam(floatParam("colorRatio", "Color Ratio", 2.0f, 10.0f, 2.0f, ":1", 0));
        addParam(logParam("colorAttack", "Color Attack", 0.1f, 300.0f, 80.0f, "ms", 0));
        addParam(logParam("colorRelease", "Color Release", 100.0f, 1200.0f, 180.0f, "ms", 0));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("Neve8078Warm: parameter count mismatch");

        // Programs are plain values in parameter order (27 values each).
        // Order: Master, HPF, HPF Freq, LF Gain, Mid Gain, Mid Freq,
        //   HF Gain, Comp Thr, Comp Ratio, Comp Attack, Comp Release,
        //   EQP Low, EQP Low Mid, EQP High Mid, EQP High, Warmth,
        //   Color Comp, Color Drive, Color Thr, Color Ratio, Color Attack,
        //   Color Release, Lim Thr, Lim Ceil, Lim Release, Lim LF Mono, Bypass
        addProgram("Default",  {0, 1, 30, 2, -1, 250, 0.5f, -20, 2, 10, 300, 1, -1, 0.5f, 1, 0.30f, 1, 0.30f, -14, 2, 80, 180, -5, -1, 316, 80, 0});
        addProgram("Warmer",   {0, 1, 30, 2, -1, 250, 0.5f, -20, 2, 10, 300, 1, -1, 0.5f, 1, 0.50f, 1, 0.30f, -14, 2, 80, 180, -5, -1, 316, 80, 0});
        addProgram("More Glue",{0, 1, 30, 2, -1, 250, 0.5f, -20, 2, 10, 300, 1, -1, 0.5f, 1, 0.30f, 1, 0.45f, -14, 2, 80, 180, -5, -1, 316, 80, 0});
        addProgram("Gentler",  {0, 1, 30, 2, -1, 250, 0.5f, -20, 2, 10, 300, 1, -1, 0.5f, 1, 0.30f, 1, 0.30f, -14, 2, 80, 180, -4, -1, 316, 80, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        strip_.prepare(sampleRate);
        eqp_.prepare(sampleRate);
        color_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        strip_.reset(); eqp_.reset(); color_.reset(); max_.reset();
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

        // --- Stage 1: channel strip
        ssl4000::Params p;
        p.drive = 0.0f; p.inputTrimDb = 0.0f;
        p.hpfOn = getBool(kHpfOn); p.hpfFreq = get(kHpfFreq);
        p.lpfOn = false;
        p.eqOn = true; p.eqType = 0;
        p.lfGainDb = get(kLfGain); p.lfFreq = 100.0f; p.lfMode = 0;
        p.lmfGainDb = get(kMidGain); p.lmfFreq = get(kMidFreq);
        p.hmfGainDb = 0.0f; p.hmfFreq = 3000.0f;
        p.hfGainDb = get(kHfGain); p.hfFreq = 10000.0f; p.hfMode = 0;
        p.gateOn = false;
        p.compOn = true; p.compThresholdDb = get(kCompThr); p.compRatio = get(kCompRatio);
        p.compAttackMs = get(kCompAttack); p.compReleaseMs = get(kCompRelease);
        p.compMakeupDb = 0.0f; p.dynBeforeEq = false;
        p.outputDb = 0.0f; p.bypass = false;
        strip_.setParams(p);
        strip_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 2: tube-style EQP
        top10::EqpParams ep;
        ep.hpFreq = 30.0f;
        ep.lowGainDb = get(kEqpLowGain);
        ep.lowMidGainDb = get(kEqpLowMid); ep.lowMidFreq = 250.0f;
        ep.highMidGainDb = get(kEqpHighMid); ep.highMidFreq = 2000.0f;
        ep.highGainDb = get(kEqpHighGain); ep.highFreq = 10000.0f;
        ep.warmth = get(kWarmth);
        ep.outDb = 0.0f;
        eqp_.setParams(ep);
        eqp_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 3: colour compressor (tanh drive + bus comp)
        color_.setOn(getBool(kColorOn));
        color_.setDrive(get(kColorDrive));
        ssl4000::BusCompParams bp;
        bp.on = true;
        bp.thresholdDb = get(kColorThr);
        bp.ratio = get(kColorRatio);
        bp.attackMs = get(kColorAttack);
        bp.releaseMs = get(kColorRelease);
        bp.autoRelease = false;
        bp.makeupDb = 0.0f;
        color_.setBusComp(bp);
        color_.processBlock(outL, outR, ctx.numFrames);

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
    ssl4000::ChannelStrip strip_;
    top10::Eqp eqp_;
    neve8078::ColorComp color_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(Neve8078Warm)
