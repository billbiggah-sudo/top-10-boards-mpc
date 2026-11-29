// Ssl4000GMaster.cpp — SSL 4000 G-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "Dre Big & Clean" mastering chain from the Top 10 Boards
//   presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: channel strip -> bus compressor ->
//   para EQ -> maximizer. Load it on your mix bus or Main Output.
//   It is NOT the Ssl4000Console board (that is the 8-channel mixing
//   console); this is the dedicated 4-stage mastering chain for the
//   4000 G sound: big, clean, punchy, glued.
//   It is "in the style of" the SSL 4000 G — original DSP, not an
//   official SSL product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> STRIP (HPF 30 Hz, LF +1.5 dB @ 100 Hz, Mid -1 dB @ 300 Hz,
//          HF +1 dB @ 12 kHz, VCA comp -18 dB / 2:1 / 10 ms / 300 ms)
//      -> BUS COMP (2:1, 30 ms attack, Auto release, ~1-2 dB GR)
//      -> PARA EQ (low cut 30 Hz, +0.5 dB @ 3 kHz, +1 dB @ 12 kHz)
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
//   name "Ssl4000GMaster", vendor "Fleet Warzone", uid "FwG4"
//   = MPC_FOURCC('F','w','G','4'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//   Manufacturer used here is Fleet Warzone (Bill's brand — same as the
//   Ssl4000Console board and Ssl4000Channel strip). If you want a different
//   manufacturer, change it in plugin.json, PluginInfo and the output
//   folder name together, before anyone saves a project with it.
//
// Licence note: original DSP "in the style of" the SSL 4000 G.
// "SSL" / "Solid State Logic" are trademarks of their owners.
// Do not sell this as an official SSL product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"

class Ssl4000GMaster : public mpc::Plugin {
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
        kBusOn,         // 11
        kBusThr,        // 12
        kBusRatio,      // 13
        kBusAttack,     // 14
        kBusAuto,       // 15
        kEq3k,          // 16
        kEq12k,         // 17
        kLimThr,        // 18
        kLimCeil,       // 19
        kLimRelease,    // 20
        kLimLfMono,     // 21
        kBypass,        // 22
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "Ssl4000GMaster";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'G', '4'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    Ssl4000GMaster() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(boolParam("hpfOn", "HPF", true));
        addParam(logParam("hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 0));
        addParam(floatParam("lfGain", "LF Gain", -15.0f, 15.0f, 1.5f, "dB", 1));
        addParam(floatParam("midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 1));
        addParam(logParam("midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 0));
        addParam(floatParam("hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0));
        addParam(floatParam("compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 1));
        addParam(logParam("compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1));
        addParam(logParam("compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 0));
        addParam(boolParam("busOn", "Bus Comp", true));
        addParam(floatParam("busThr", "Bus Thr", -20.0f, 20.0f, -10.0f, "dB", 0));
        addParam(floatParam("busRatio", "Bus Ratio", 2.0f, 10.0f, 2.0f, ":1", 0));
        addParam(logParam("busAttack", "Bus Attack", 0.1f, 30.0f, 30.0f, "ms", 1));
        addParam(boolParam("busAuto", "Bus Auto", true));
        addParam(floatParam("eq3k", "3k Gain", -15.0f, 15.0f, 0.5f, "dB", 1));
        addParam(floatParam("eq12k", "12k Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("Ssl4000GMaster: parameter count mismatch");

        // Programs are plain values in parameter order (23 values each).
        // Order: Master, HPF, HPF Freq, LF Gain, Mid Gain, Mid Freq,
        //   HF Gain, Comp Thr, Comp Ratio, Comp Attack, Comp Release,
        //   Bus Comp, Bus Thr, Bus Ratio, Bus Attack, Bus Auto,
        //   3k Gain, 12k Gain, Lim Thr, Lim Ceil, Lim Release,
        //   Lim LF Mono, Bypass
        addProgram("Default",    {0, 1, 30, 1.5f, -1, 300, 1, -18, 2, 10, 300, 1, -10, 2, 30, 1, 0.5f, 1, -6, -1, 316, 80, 0});
        addProgram("Louder",     {0, 1, 30, 1.5f, -1, 300, 1, -18, 2, 10, 300, 1, -10, 2, 30, 1, 0.5f, 1, -8, -1, 316, 80, 0});
        addProgram("808 Weight", {0, 1, 30, 3, -1, 300, 1, -18, 2, 10, 300, 1, -10, 2, 30, 1, 0.5f, 1, -6, -1, 316, 80, 0});
        addProgram("Gentler",    {0, 1, 30, 1.5f, -1, 300, 1, -18, 2, 10, 300, 1, -6, 2, 30, 1, 0.5f, 1, -4, -1, 316, 80, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        strip_.prepare(sampleRate);
        bus_.prepare(sampleRate);
        para_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        strip_.reset(); bus_.reset(); para_.reset(); max_.reset();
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
        p.hfGainDb = get(kHfGain); p.hfFreq = 12000.0f; p.hfMode = 0;
        p.gateOn = false;
        p.compOn = true; p.compThresholdDb = get(kCompThr); p.compRatio = get(kCompRatio);
        p.compAttackMs = get(kCompAttack); p.compReleaseMs = get(kCompRelease);
        p.compMakeupDb = 0.0f; p.dynBeforeEq = false;
        p.outputDb = 0.0f; p.bypass = false;
        strip_.setParams(p);
        strip_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 2: bus compressor
        ssl4000::BusCompParams bp;
        bp.on = getBool(kBusOn);
        bp.thresholdDb = get(kBusThr);
        bp.ratio = get(kBusRatio);
        bp.attackMs = get(kBusAttack);
        bp.releaseMs = 300.0f;
        bp.autoRelease = getBool(kBusAuto);
        bp.makeupDb = 0.0f;
        bus_.setParams(bp);
        bus_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 3: para EQ (low cut + 3 kHz + 12 kHz)
        top10::Eq4Params ep;
        ep.hpFreq = 30.0f;
        ep.b2GainDb = 0.0f; ep.b2Freq = 120.0f;
        ep.b3GainDb = get(kEq3k); ep.b3Freq = 3000.0f;
        ep.hsGainDb = get(kEq12k); ep.hsFreq = 12000.0f;
        ep.outDb = 0.0f;
        para_.setParams(ep);
        para_.processBlock(outL, outR, ctx.numFrames);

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
    ssl4000::BusCompressor bus_;
    top10::Eq4 para_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(Ssl4000GMaster)
