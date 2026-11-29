// MasterSuite.cpp — Ozone-STYLE MASTERING SUITE for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   A single stereo mastering chain "in the style of" iZotope Ozone:
//   input trim + HPF, 4-band mastering EQ, single-band dynamics,
//   harmonic exciter, mid/side imager, brickwall maximizer, dither.
//   It is NOT iZotope Ozone and NOT affiliated with iZotope. Ozone's
//   algorithms — IRC limiter modes, Master Assistant, spectral shaping,
//   codec preview — are proprietary and not published, so none of them
//   are in here. The three limiter characters (Modern / Vintage /
//   Transparent) are our own, built from knee and release behaviour,
//   NOT iZotope's IRC modes. The EQ frequencies are our musical
//   defaults for mastering (LF shelf 80 Hz, mids 300 Hz / 3 kHz, HF
//   shelf 12 kHz). Load it on the mix bus or Main Output, last in the
//   chain, and drive the Maximizer threshold for loudness.
//
// Signal flow (stereo, per block):
//   in -> INPUT trim -> LF shelf (80 Hz) -> Eq4: HPF (20..120 Hz, off
//   at 0) + LM peak (300 Hz) + HM peak (3 kHz) + HF shelf (12 kHz)
//   -> DYNAMICS (single-band mastering comp, soft knee, slow by
//   default, direct release) -> EXCITER (Tape / Tube / Warm)
//   -> IMAGER (mid/side width + LF mono) -> MAXIMIZER (lookahead
//   brickwall limiter, 5 ms lookahead, ceiling -3..0 dB)
//   -> DITHER (16-bit TPDF, toggle) -> Master fader -> out
//
// DSP lives in MasterSuiteDsp.h (this folder) on top of the shared
// core (Top10BoardsDsp.h / Ssl4000Dsp.h, copied into src/ — AGENTS.md:
// split DSP into headers under src/).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "MasterSuite", vendor "Fleet Warzone", uid "FwM1"
//   = MPC_FOURCC('F','w','M','1'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" iZotope Ozone.
// "iZotope" and "Ozone" are trademarks of iZotope, Inc. Do not sell
// this as an official iZotope product.

#include "mpc_plugin.h"
#include "MasterSuiteDsp.h"

class MasterSuite : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kInput,         // 1 — input trim, -12..+12 dB
        kHpfFreq,       // 2 — HPF freq, 0 = off, else 20..120 Hz
        kLfGain,        // 3 — LF shelf @ 80 Hz, -12..+12 dB
        kLmGain,        // 4 — LM peak @ 300 Hz, -12..+12 dB
        kHmGain,        // 5 — HM peak @ 3 kHz, -12..+12 dB
        kHfGain,        // 6 — HF shelf @ 12 kHz, -12..+12 dB
        kDynThr,        // 7 — dynamics threshold, -40..0 dB
        kDynRatio,      // 8 — dynamics ratio, 1..10
        kDynAttack,     // 9 — dynamics attack, 0.1..100 ms
        kDynRelease,    // 10 — dynamics release, 50..1000 ms
        kDynMakeup,     // 11 — dynamics makeup, 0..+12 dB
        kExcAmt,        // 12 — exciter amount, 0..100 %
        kExcMode,       // 13 — exciter mode: 0 Tape, 1 Tube, 2 Warm
        kWidth,         // 14 — stereo width, 0..200 %
        kLfMono,        // 15 — LF mono freq, 0 = off, else 60..200 Hz
        kMaxThr,        // 16 — maximizer threshold, -20..0 dB
        kMaxCeil,       // 17 — maximizer ceiling, -3..0 dB
        kMaxRelease,    // 18 — maximizer release, 50..1000 ms
        kMaxChar,       // 19 — maximizer character: 0 Modern, 1 Vintage, 2 Transparent
        kDither,        // 20 — 16-bit dither on/off
        kBypass,        // 21
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "MasterSuite";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'M', '1'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    MasterSuite() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("input", "Input", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("hpfreq", "HPF Freq", 0.0f, 120.0f, 0.0f, "Hz", 0));
        addParam(floatParam("lfgain", "LF Gain", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("lmgain", "LM Gain", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("hmgain", "HM Gain", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("hfgain", "HF Gain", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("dynthr", "Dyn Thr", -40.0f, 0.0f, -18.0f, "dB", 1));
        addParam(floatParam("dynratio", "Dyn Ratio", 1.0f, 10.0f, 2.0f, ":1", 1));
        addParam(floatParam("dynattack", "Dyn Attack", 0.1f, 100.0f, 30.0f, "ms", 1));
        addParam(floatParam("dynrelease", "Dyn Release", 50.0f, 1000.0f, 300.0f, "ms", 0));
        addParam(floatParam("dynmakeup", "Dyn Makeup", 0.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("excamt", "Exciter Amt", 0.0f, 100.0f, 0.0f, "%", 0));
        addParam(choiceParam("excmode", "Exciter Mode", {"Tape", "Tube", "Warm"}, 0));
        addParam(floatParam("width", "Width", 0.0f, 200.0f, 100.0f, "%", 0));
        addParam(floatParam("lfmono", "LF Mono", 0.0f, 200.0f, 120.0f, "Hz", 0));
        addParam(floatParam("maxthr", "Max Thr", -20.0f, 0.0f, -6.0f, "dB", 1));
        addParam(floatParam("maxceil", "Max Ceiling", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(floatParam("maxrelease", "Max Release", 50.0f, 1000.0f, 316.0f, "ms", 0));
        addParam(choiceParam("maxchar", "Max Character", {"Modern", "Vintage", "Transparent"}, 0));
        addParam(boolParam("dither", "Dither", false));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("MasterSuite: parameter count mismatch");

        // Programs are plain values in parameter order (22 values each).
        // Order: Master, Input, HPF, LF, LM, HM, HF, DynThr, DynRatio,
        // DynAtk, DynRel, DynMakeup, ExcAmt, ExcMode, Width, LFMono,
        // MaxThr, MaxCeil, MaxRel, MaxChar, Dither, Bypass
        addProgram("Streaming Loud", {0, 0, 30, 0.5f, 0, 0.5f, 1, -18, 2, 30, 300, 1, 15, 0, 110, 120, -8, -1, 316, 0, 0, 0});
        addProgram("Clean Master",   {0, 0, 30, 0, 0, 0, 0.5f, -24, 1.5f, 50, 400, 0, 0, 0, 100, 120, -3, -1, 316, 2, 1, 0});
        addProgram("Warm Vinyl",     {0, 0, 20, 1.5f, 0.5f, -0.5f, -0.5f, -16, 2, 40, 500, 1, 25, 2, 105, 150, -5, -1, 500, 1, 0, 0});
        addProgram("Punchy Trap",    {0, 0, 40, 1, -1, 1, 1.5f, -14, 3, 10, 200, 2, 30, 1, 115, 120, -7, -0.5f, 200, 0, 0, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        chain_.prepare(sampleRate);
    }
    void reset() override {
        chain_.reset();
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

        mastersuite::MasterParams p;
        p.inputDb = get(kInput);
        p.hpfFreq = get(kHpfFreq);
        p.lfGainDb = get(kLfGain);
        p.lmGainDb = get(kLmGain);
        p.hmGainDb = get(kHmGain);
        p.hfGainDb = get(kHfGain);
        p.dynThr = get(kDynThr);
        p.dynRatio = get(kDynRatio);
        p.dynAttackMs = get(kDynAttack);
        p.dynReleaseMs = get(kDynRelease);
        p.dynMakeupDb = get(kDynMakeup);
        p.exciterAmt = get(kExcAmt) / 100.0f;
        p.exciterMode = getInt(kExcMode);
        p.width = get(kWidth) / 100.0f;
        p.lfMonoFreq = get(kLfMono);
        p.maxThr = get(kMaxThr);
        p.maxCeil = get(kMaxCeil);
        p.maxReleaseMs = get(kMaxRelease);
        p.maxChar = getInt(kMaxChar);
        p.dither = getBool(kDither);
        chain_.setParams(p);
        chain_.processBlock(outL, outR, ctx.numFrames);

        // --- Master fader
        const float master = ssl4000::dbToLin(get(kMaster));
        for (int i = 0; i < ctx.numFrames; ++i) {
            outL[i] = ssl4000::clampf(outL[i] * master, -2.0f, 2.0f);
            outR[i] = ssl4000::clampf(outR[i] * master, -2.0f, 2.0f);
        }
    }

private:
    mastersuite::MasterChain chain_;
};

MPC_PLUGIN_ENTRY(MasterSuite)
