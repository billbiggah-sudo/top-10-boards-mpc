// Api1608Punch.cpp — API 1608-style MASTERING CHAIN for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   This is the "Punch Trap" mastering chain from the Top 10 Boards
//   presets (~/workspace/mpc-ssl4000/top-10-boards-mastering-presets.md),
//   built as a single stereo insert: channel strip -> VCA compressor ->
//   soft clipper -> maximizer. Load it on your mix bus or Main Output.
//   It is "in the style of" the API 1608 — original DSP, not an
//   official API product, not a 1:1 emulation.
//
// Signal flow (stereo, per block):
//   in -> STRIP (HPF 40 Hz, LF +1 dB @ 80 Hz, Mid +1 dB @ 2 kHz,
//          HF +1 dB @ 12 kHz, VCA comp -16 dB / 3:1 / 5 ms / 150 ms)
//      -> VCA COMP (bus comp -18 dB / 4:1 / 5 ms / 150 ms — fast, punchy)
//      -> CLIPPER (tanh drive 0.15, shape 0 smooth, mix 1.0 — peaks only)
//      -> MAXIMIZER (threshold -6 dB, ceiling -1 dBFS, 3 ms lookahead,
//          HARD knee, 200 ms release, LF mono 80 Hz)
//      -> Master fader -> out
//
// DSP lives in Ssl4000Dsp.h + Ssl4000ConsoleDsp.h + Top10BoardsDsp.h
// (copied into src/ — AGENTS.md: split DSP into headers under src/).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "Api1608Punch", vendor "Fleet Warzone", uid "FwA1"
//   = MPC_FOURCC('F','w','A','1'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the API 1608.
// "API" is a trademark of its owner. Do not sell this as an official
// API product.

#include "mpc_plugin.h"
#include "Top10BoardsDsp.h"

class Api1608Punch : public mpc::Plugin {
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
        kVcaOn,         // 11
        kVcaThr,        // 12
        kVcaRatio,      // 13
        kVcaAttack,     // 14
        kVcaRelease,    // 15
        kClipDrive,     // 16
        kClipShape,     // 17
        kClipMix,       // 18
        kLimThr,        // 19
        kLimCeil,       // 20
        kLimRelease,    // 21
        kLimLfMono,     // 22
        kBypass,        // 23
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "Api1608Punch";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'A', '1'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    Api1608Punch() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(boolParam("hpfOn", "HPF", true));
        addParam(logParam("hpfFreq", "HPF Freq", 30.0f, 300.0f, 40.0f, "Hz", 0));
        addParam(floatParam("lfGain", "LF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("midGain", "Mid Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(logParam("midFreq", "Mid Freq", 200.0f, 4000.0f, 2000.0f, "Hz", 0));
        addParam(floatParam("hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 1));
        addParam(floatParam("compThr", "Comp Thr", -40.0f, 20.0f, -16.0f, "dB", 0));
        addParam(floatParam("compRatio", "Comp Ratio", 1.0f, 20.0f, 3.0f, ":1", 1));
        addParam(logParam("compAttack", "Comp Attack", 0.1f, 30.0f, 5.0f, "ms", 1));
        addParam(logParam("compRelease", "Comp Release", 100.0f, 1200.0f, 150.0f, "ms", 0));
        addParam(boolParam("vcaOn", "VCA Comp", true));
        addParam(floatParam("vcaThr", "VCA Thr", -20.0f, 20.0f, -18.0f, "dB", 0));
        addParam(floatParam("vcaRatio", "VCA Ratio", 2.0f, 10.0f, 4.0f, ":1", 0));
        addParam(logParam("vcaAttack", "VCA Attack", 0.1f, 30.0f, 5.0f, "ms", 1));
        addParam(logParam("vcaRelease", "VCA Release", 100.0f, 1200.0f, 150.0f, "ms", 0));
        addParam(floatParam("clipDrive", "Clip Drive", 0.0f, 1.0f, 0.15f, "", 2));
        addParam(floatParam("clipShape", "Clip Shape", 0.0f, 1.0f, 0.0f, "", 2));
        addParam(floatParam("clipMix", "Clip Mix", 0.0f, 1.0f, 1.0f, "", 2));
        addParam(floatParam("limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0));
        addParam(floatParam("limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 1));
        addParam(logParam("limRelease", "Lim Release", 50.0f, 1000.0f, 200.0f, "ms", 0));
        addParam(floatParam("limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("Api1608Punch: parameter count mismatch");

        // Programs are plain values in parameter order (24 values each).
        // Order: Master, HPF, HPF Freq, LF Gain, Mid Gain, Mid Freq,
        //   HF Gain, Comp Thr, Comp Ratio, Comp Attack, Comp Release,
        //   VCA Comp, VCA Thr, VCA Ratio, VCA Attack, VCA Release,
        //   Clip Drive, Clip Shape, Clip Mix,
        //   Lim Thr, Lim Ceil, Lim Release, Lim LF Mono, Bypass
        addProgram("Default",    {0, 1, 40, 1, 1, 2000, 1, -16, 3, 5, 150, 1, -18, 4, 5, 150, 0.15f, 0, 1, -6, -1, 200, 80, 0});
        addProgram("Snappier",   {0, 1, 40, 1, 1, 2000, 1, -16, 3, 5, 150, 1, -18, 4, 3, 150, 0.15f, 0, 1, -6, -1, 200, 80, 0});
        addProgram("Harder Clip",{0, 1, 40, 1, 1, 2000, 1, -16, 3, 5, 150, 1, -18, 4, 5, 150, 0.25f, 0, 1, -6, -1, 200, 80, 0});
        addProgram("Cleaner",    {0, 1, 40, 1, 1, 2000, 1, -16, 3, 5, 150, 1, -18, 4, 5, 150, 0.10f, 0, 1, -5, -1, 200, 80, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        strip_.prepare(sampleRate);
        vca_.prepare(sampleRate);
        clip_.prepare(sampleRate);
        max_.prepare(sampleRate);
    }
    void reset() override {
        strip_.reset(); vca_.reset(); clip_.reset(); max_.reset();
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
        p.lfGainDb = get(kLfGain); p.lfFreq = 80.0f; p.lfMode = 0;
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

        // --- Stage 2: VCA compressor (fast, punchy)
        ssl4000::BusCompParams bp;
        bp.on = getBool(kVcaOn);
        bp.thresholdDb = get(kVcaThr);
        bp.ratio = get(kVcaRatio);
        bp.attackMs = get(kVcaAttack);
        bp.releaseMs = get(kVcaRelease);
        bp.autoRelease = false;
        bp.makeupDb = 0.0f;
        vca_.setParams(bp);
        vca_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 3: soft clipper (catch peaks only)
        top10::ClipperParams cp;
        cp.drive = get(kClipDrive);
        cp.shape = get(kClipShape);
        cp.mix = get(kClipMix);
        cp.outDb = 0.0f;
        clip_.setParams(cp);
        clip_.processBlock(outL, outR, ctx.numFrames);

        // --- Stage 4: maximizer, HARD knee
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
    ssl4000::ChannelStrip strip_;
    ssl4000::BusCompressor vca_;
    top10::Clipper clip_;
    top10::Maximizer max_;
};

MPC_PLUGIN_ENTRY(Api1608Punch)
