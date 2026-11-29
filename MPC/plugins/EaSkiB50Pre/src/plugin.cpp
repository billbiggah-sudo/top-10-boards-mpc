// EaSkiB50Pre.cpp — EA-SKI B-50-style DISCRETE MIC PREAMP for MPC standalone
// SPDX-License-Identifier: MIT
// Verified against the MPC Plugin SDK in ~/workspace/mpc-ssl4000/sdk/
//   framework/mpc_plugin.h, docs/plugin-folder-format.md, docs/host-contract.md
//   docs/knob-fx.md, AGENTS.md (SDK house rules)
//
// What it is — and what it honestly is not:
//   "In the style of" the EA-SKI B-50 "THE DREAM MIC PRE" (E-A-SKI /
//   David Hilbe, T.H.E. Company): a discrete 500-series mic preamp
//   with EQ — British input transformer, American output transformer,
//   built for microphones and drum machines. An official B-50 plugin
//   for MPC is being made by DeAnalog with the designers and has no
//   release date yet ("comes out when they say it's ready"). This is
//   NOT that plugin and NOT a 1:1 model — no official circuit specs
//   or EQ frequencies are published. The EQ frequencies here are our
//   musical defaults (LOW shelf ~100 Hz, HIGH shelf ~10 kHz) and the
//   transformer colour is a gentle tanh saturation that grows with
//   GAIN. Not affiliated with E-A-SKI, T.H.E. Company or DeAnalog.
//
// Signal flow (stereo, per block):
//   in -> PAD (-10 dB) -> Z impedance (Lo = gentle 12 kHz roll-off,
//          Hi = open) -> discrete GAIN stage (0..60 dB, level lift
//          + transformer tanh saturation) -> PHAT (low-end weight,
//          +3 dB shelf @ 120 Hz) -> 2-band EQ (LOW shelf @ 100 Hz,
//          HIGH shelf @ 10 kHz, EQ in/out) -> OUTPUT trim (-12..+12 dB)
//          -> PHASE invert -> Master fader -> out
//
//   Load it on a vocal or drum-machine track, or on the mix bus for
//   whole-beat transformer weight. For line-level tracks start with
//   GAIN around 10–20 dB; for mic-level sources go higher. The OUTPUT
//   trim compensates after driving the gain hard.
//
// DSP lives in B50Preamp.h (this folder) on top of the shared core
// (Top10BoardsDsp.h / Ssl4000Dsp.h, copied into src/ — AGENTS.md:
// split DSP into headers under src/).
// No allocation, locks, logging or I/O in process(). Coefficients are
// updated once per block, not per sample. Drive uses fastTanh, not std::tanh.
//
// Identity — permanent once users have projects:
//   name "EaSkiB50Pre", vendor "Fleet Warzone", uid "FwB5"
//   = MPC_FOURCC('F','w','B','5'). Parameter 0 is Master (master volume),
//   harmless: the host nudges parameter 0 on every load.
//   Do NOT reorder parameters — append new ones at the end.
//
// Licence note: original DSP "in the style of" the EA-SKI B-50.
// "EA-SKI" and "B-50" are trademarks of their owners. Do not sell this
// as an official B-50 product.

#include "mpc_plugin.h"
#include "B50Preamp.h"

class EaSkiB50Pre : public mpc::Plugin {
public:
    // Parameter order is permanent. See header note.
    enum Params {
        kMaster,        // 0 — master fader, harmless nudge target
        kGain,          // 1 — discrete gain, 0..60 dB
        kLow,           // 2 — LOW shelf @ 100 Hz, -15..+15 dB
        kHigh,          // 3 — HIGH shelf @ 10 kHz, -15..+15 dB
        kOutput,        // 4 — output trim, -12..+12 dB
        kPhat,          // 5 — PHAT low-end weight
        kPhase,         // 6 — phase invert
        kPad,           // 7 — -10 dB input pad
        kZ,             // 8 — impedance: false = Lo, true = Hi
        kEq,            // 9 — EQ in/out
        kBypass,        // 10
        kNumParams
    };

    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name = "EaSkiB50Pre";
        i.vendor = "Fleet Warzone";
        i.uniqueId = MPC_FOURCC('F', 'w', 'B', '5'); // == "uid" in plugin.json
        i.version = 1000; // 1.0.0
        i.isInstrument = false; // effect
        i.numInputs = 2;
        i.numOutputs = 2;
        return i;
    }

    EaSkiB50Pre() : mpc::Plugin(makeInfo()) {
        using namespace mpc;
        addParam(floatParam("master", "Master", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(floatParam("gain", "Gain", 0.0f, 60.0f, 30.0f, "dB", 0));
        addParam(floatParam("low", "Low", -15.0f, 15.0f, 0.0f, "dB", 1));
        addParam(floatParam("high", "High", -15.0f, 15.0f, 0.0f, "dB", 1));
        addParam(floatParam("output", "Output", -12.0f, 12.0f, 0.0f, "dB", 1));
        addParam(boolParam("phat", "PHAT", false));
        addParam(boolParam("phase", "Phase", false));
        addParam(boolParam("pad", "Pad", false));
        addParam(boolParam("z", "Z", true));
        addParam(boolParam("eq", "EQ", true));
        addParam(boolParam("bypass", "Bypass", false));
        if (numParams() != kNumParams) mpc::log("EaSkiB50Pre: parameter count mismatch");

        // Programs are plain values in parameter order (11 values each).
        // Order: Master, Gain, Low, High, Output, PHAT, Phase, Pad, Z, EQ, Bypass
        addProgram("Clean",        {0, 20, 0, 0, 0, 0, 0, 0, 1, 1, 0});
        addProgram("PHAT Vocals",  {0, 30, 2, 1, 0, 1, 0, 0, 1, 1, 0});
        addProgram("Drum Machine", {0, 35, 1.5f, 0.5f, -1, 1, 0, 0, 0, 1, 0});
        addProgram("Driven",       {0, 50, 0, -0.5f, -3, 0, 0, 0, 0, 1, 0});
    }

    void prepare(double sampleRate, int /*maxBlockSize*/) override {
        pre_.prepare(sampleRate);
    }
    void reset() override {
        pre_.reset();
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

        b50::B50Params p;
        p.pad = getBool(kPad);
        p.zHi = getBool(kZ);
        p.gainDb = get(kGain);
        p.phat = getBool(kPhat);
        p.lowGainDb = get(kLow);
        p.highGainDb = get(kHigh);
        p.eqOn = getBool(kEq);
        p.outputDb = get(kOutput);
        p.phase = getBool(kPhase);
        pre_.setParams(p);
        pre_.processBlock(outL, outR, ctx.numFrames);

        // --- Master fader
        const float master = ssl4000::dbToLin(get(kMaster));
        for (int i = 0; i < ctx.numFrames; ++i) {
            outL[i] = ssl4000::clampf(outL[i] * master, -2.0f, 2.0f);
            outR[i] = ssl4000::clampf(outR[i] * master, -2.0f, 2.0f);
        }
    }

private:
    b50::B50Preamp pre_;
};

MPC_PLUGIN_ENTRY(EaSkiB50Pre)
