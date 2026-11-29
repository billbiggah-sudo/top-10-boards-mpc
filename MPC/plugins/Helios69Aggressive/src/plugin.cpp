// Helios69Aggressive.cpp — Helios Type 69-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "Helios 69 Aggressive Trap" mastering chain from the Top 10
//   Boards presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: visual EQ4 -> soft clipper ->
//   VCA compressor -> maximizer. Load it on your mix bus or Main Output.
//   It is "in the style of" the Helios Type 69 — original DSP, not an
//   official Helios product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> EQ4 (HP 35 Hz, +1.5 dB @ 100 Hz, +1.5 dB @ 2.5 kHz,
//          +1 dB HS @ 12 kHz)
//      -> CLIPPER (drive 0.20, shape 0.5 medium, mix 1.0 — catch peaks
//          only, back off if the snare dulls)
//      -> VCA COMP = bus compressor (-16 dB / 4:1 / 3 ms / 120 ms,
//          aim 2–3 dB GR — fast and punchy)
//      -> MAXIMIZER (threshold -7 dB, ceiling -1 dBFS, 3 ms lookahead,
//          HARD knee, 200 ms release, LF mono 80 Hz — the loudest
//          preset in the set, use it on purpose)
//      -> Master fader -> out
//
// DSP lives in Ssl4000Dsp.h + Ssl4000ConsoleDsp.h + Top10BoardsDsp.h
// (copied into src/ — AGENTS.md: split DSP into headers under src/).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "Helios69Aggressive", vendor "Fleet Warzone", uid "FwH9"
//   = MPC_FOURCC('F','w','H','9'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the Helios Type 69.
// "Helios" is a trademark of its owner. Do not sell this as an official
// Helios product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"

class Helios69Aggressive : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kEqHp,          // 1
        kEqB2,          // 2
        kEqB3,          // 3
        kEqHs,          // 4
        kClipDrive,     // 5
        kClipShape,     // 6
        kVcaThr,        // 7
        kVcaRatio,      // 8
        kVcaAttack,     // 9
        kVcaRelease,    // 10
        kLimThr,        // 11
        kLimCeil,       // 12
        kLimRelease,    // 13
        kLimLfMono,     // 14
        kBypass,        // 15
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "Helios69Aggressive";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'H', '9'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    Helios69Aggressive() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(logParam("eqHp", "EQ HP", 20.0f, 100.0f, 35.0f, "Hz", 0));
        addParam(floatParam("eqB2", "EQ 100Hz", -15.0f, 15.0f, 1.5f, "dB", 1));
        addParam(floatParam("eqB3", "EQ 2.5k", -15.0f, 15.0f, 1.5f, "dB", 1));
        addParam(floatParam("eqHs", "EQ 12k", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("clipDrive", "Clip Drive", 0.0f, 1.0f, 0.20f, "", 2));
        addParam(floatParam("clipShape", "Clip Shape", 0.0f, 1.0f, 0.5f, "", 2));
        addParam(floatParam("vcaThr", "VCA Thr", -40.0f, 20.0f, -16.0f, "dB", 0));
        addParam(floatParam("vcaRatio", "VCA Ratio", 1.0f, 20.0f, 4.0f, ":1", 1));
        addParam(logParam("vcaAttack", "VCA Attack", 0.1f, 30.0f, 3.0f, "ms", 1));
        addParam(logParam("vcaRelease", "VCA Release", 50.0f, 1200.0f, 120.0f, "ms", 0));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -7.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 200.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("Helios69Aggressive: parameter count mismatch");

        // Programs are plain values in parameter order (16 values each).
        // Order: Master, EQ HP, EQ 100Hz, EQ 2.5k, EQ 12k,
        //   Clip Drive, Clip Shape, VCA Thr, VCA Ratio, VCA Attack, VCA Release,
        //   Lim Thr, Lim Ceil, Lim Release, Lim LF Mono, Bypass
        addProgram("Default",     {0, 35, 1.5f, 1.5f, 1, 0.20f, 0.5f, -16, 4, 3, 120, -7, -1, 200, 80, 0});
        addProgram("Less Crunch", {0, 35, 1.5f, 1.5f, 1, 0.10f, 0.5f, -16, 4, 3, 120, -7, -1, 200, 80, 0});
        addProgram("More Body",   {0, 35, 1.5f, 1.5f, 1, 0.20f, 0.5f, -16, 4, 10, 120, -7, -1, 200, 80, 0});
        addProgram("Loudest",     {0, 35, 1.5f, 1.5f, 1, 0.20f, 0.5f, -16, 4, 3, 120, -8, -1, 200, 80, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        eq_.prepare(sampleRate);
        clip_.prepare(sampleRate);
        vca_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        eq_.reset(); clip_.reset(); vca_.reset(); max_.reset();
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

        // --- Stage 1: visual EQ4 (mid-forward)
        top10::Eq4Params ep;
        ep.hpFreq = get(kEqHp);
        ep.b2GainDb = get(kEqB2); ep.b2Freq = 100.0f;
        ep.b3GainDb = get(kEqB3); ep.b3Freq = 2500.0f;
        ep.hsGainDb = get(kEqHs); ep.hsFreq = 12000.0f;
        ep.outDb = 0.0f;
        eq_.setParams(ep);
        eq_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 2: soft clipper (catch peaks only)
        top10::ClipperParams cp;
        cp.drive = get(kClipDrive);
        cp.shape = get(kClipShape);
        cp.mix = 1.0f;
        cp.outDb = 0.0f;
        clip_.setParams(cp);
        clip_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 3: VCA compressor (fast, punchy)
        ssl4000::BusCompParams vp;
        vp.on = true;
        vp.thresholdDb = get(kVcaThr);
        vp.ratio = get(kVcaRatio);
        vp.attackMs = get(kVcaAttack);
        vp.releaseMs = get(kVcaRelease);
        vp.autoRelease = false;
        vp.makeupDb = 0.0f;
        vca_.setParams(vp);
        vca_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 4: maximizer (HARD knee — the loudest preset in the set)
        top10::MaximizerParams mp;
        mp.thresholdDb = get(kLimThr);
        mp.ceilingDb = get(kLimCeil);
        mp.lookaheadMs = 3.0f;
        mp.softKnee = false;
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
    top10::Eq4 eq_;
    top10::Clipper clip_;
    ssl4000::BusCompressor vca_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(Helios69Aggressive)
