// MasterSuite — Desktop processor. Generated: see header note.
#include "Plugin_MasterSuite.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_MasterSuite = {
    "MasterSuite",
    "FwM1",
    "MASTER SUITE",
    "IN THE STYLE OF OZONE",
    (juce::uint32)0xffe02030,
    false,
    true,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "input", "Input", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hpfreq", "HPF Freq", 0.0f, 120.0f, 0.0f, "Hz", 0, "" },
        { "lfgain", "LF Gain", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "lmgain", "LM Gain", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hmgain", "HM Gain", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hfgain", "HF Gain", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "dynthr", "Dyn Thr", -40.0f, 0.0f, -18.0f, "dB", 0, "" },
        { "dynratio", "Dyn Ratio", 1.0f, 10.0f, 2.0f, ":1", 0, "" },
        { "dynattack", "Dyn Attack", 0.1f, 100.0f, 30.0f, "ms", 0, "" },
        { "dynrelease", "Dyn Release", 50.0f, 1000.0f, 300.0f, "ms", 0, "" },
        { "dynmakeup", "Dyn Makeup", 0.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "excamt", "Exciter Amt", 0.0f, 100.0f, 0.0f, "%", 0, "" },
        { "excmode", "Exciter Mode", 0.0f, 2.0f, 0.0f, "", 3, "Tape|Tube|Warm" },
        { "width", "Width", 0.0f, 200.0f, 100.0f, "%", 0, "" },
        { "lfmono", "LF Mono", 0.0f, 200.0f, 120.0f, "Hz", 0, "" },
        { "maxthr", "Max Thr", -20.0f, 0.0f, -6.0f, "dB", 0, "" },
        { "maxceil", "Max Ceiling", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "maxrelease", "Max Release", 50.0f, 1000.0f, 316.0f, "ms", 0, "" },
        { "maxchar", "Max Character", 0.0f, 2.0f, 0.0f, "", 3, "Modern|Vintage|Transparent" },
        { "dither", "Dither", 0.0f, 1.0f, 0.0f, "", 2, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Streaming Loud", { 0.0f, 0.0f, 30.0f, 0.5f, 0.0f, 0.5f, 1.0f, -18.0f, 2.0f, 30.0f, 300.0f, 1.0f, 15.0f, 0.0f, 110.0f, 120.0f, -8.0f, -1.0f, 316.0f, 0.0f, 0.0f, 0.0f } },
        { "Clean Master", { 0.0f, 0.0f, 30.0f, 0.0f, 0.0f, 0.0f, 0.5f, -24.0f, 1.5f, 50.0f, 400.0f, 0.0f, 0.0f, 0.0f, 100.0f, 120.0f, -3.0f, -1.0f, 316.0f, 2.0f, 1.0f, 0.0f } },
        { "Warm Vinyl", { 0.0f, 0.0f, 20.0f, 1.5f, 0.5f, -0.5f, -0.5f, -16.0f, 2.0f, 40.0f, 500.0f, 1.0f, 25.0f, 2.0f, 105.0f, 150.0f, -5.0f, -1.0f, 500.0f, 1.0f, 0.0f, 0.0f } },
        { "Punchy Trap", { 0.0f, 0.0f, 40.0f, 1.0f, -1.0f, 1.0f, 1.5f, -14.0f, 3.0f, 10.0f, 200.0f, 2.0f, 30.0f, 1.0f, 115.0f, 120.0f, -7.0f, -0.5f, 200.0f, 0.0f, 0.0f, 0.0f } },
    },
    {
        { "EQ", {
            { "hpfreq", "HPF" },
            { "lfgain", "LF" },
            { "lmgain", "LM" },
            { "hmgain", "HM" },
            { "hfgain", "HF" },
        }, 0 },
        { "DYNAMICS", {
            { "dynthr", "THRESHOLD" },
            { "dynratio", "RATIO" },
            { "dynattack", "ATTACK" },
            { "dynrelease", "RELEASE" },
            { "dynmakeup", "MAKEUP" },
        }, 4 },
        { "EXCITER", {
            { "excamt", "AMOUNT" },
            { "excmode", "MODE" },
        }, 0 },
        { "IMAGER", {
            { "width", "WIDTH" },
            { "lfmono", "LF MONO" },
        }, 0 },
        { "MAXIMIZER", {
            { "maxthr", "THRESHOLD" },
            { "maxceil", "CEILING" },
            { "maxrelease", "RELEASE" },
            { "maxchar", "CHARACTER" },
        }, 3 },
    },
    {
        { 2, 80.0f, "lfgain", 0.0f, nullptr, 0.9f },
        { 0, 0.0f, nullptr, 0.0f, "hpfreq", 1.0f },
        { 1, 300.0f, "lmgain", 0.0f, nullptr, 1.0f },
        { 1, 3000.0f, "hmgain", 0.0f, nullptr, 1.0f },
        { 3, 12000.0f, "hfgain", 0.0f, nullptr, 0.9f },
    },
};

MasterSuiteProcessor::MasterSuiteProcessor() : BoardsProcessor(kSpec_MasterSuite) {}

float MasterSuiteProcessor::getDynGrDb() const { return chain_.getDynReductionDb(); }

float MasterSuiteProcessor::getMaxGrDb() const { return chain_.getMaxReductionDb(); }

void MasterSuiteProcessor::prepareChain(double sampleRate) {
    chain_.prepare(sampleRate);
}

void MasterSuiteProcessor::resetChain() {
    chain_.reset();
}

void MasterSuiteProcessor::processChain(float* outL, float* outR, int n) {
    mastersuite::MasterParams p;
    p.inputDb = getF("input");
    p.hpfFreq = getF("hpfreq");
    p.lfGainDb = getF("lfgain");
    p.lmGainDb = getF("lmgain");
    p.hmGainDb = getF("hmgain");
    p.hfGainDb = getF("hfgain");
    p.dynThr = getF("dynthr");
    p.dynRatio = getF("dynratio");
    p.dynAttackMs = getF("dynattack");
    p.dynReleaseMs = getF("dynrelease");
    p.dynMakeupDb = getF("dynmakeup");
    p.exciterAmt = getF("excamt") / 100.0f;
    p.exciterMode = (int) getF("excmode");
    p.width = getF("width") / 100.0f;
    p.lfMonoFreq = getF("lfmono");
    p.maxThr = getF("maxthr");
    p.maxCeil = getF("maxceil");
    p.maxReleaseMs = getF("maxrelease");
    p.maxChar = (int) getF("maxchar");
    p.dither = getB("dither");
    chain_.setParams(p);
    chain_.processBlock(outL, outR, n);

    // --- Master fader
    const float master = ssl4000::dbToLin(getF("master"));
    for (int i = 0; i < n; ++i) {
        outL[i] = ssl4000::clampf(outL[i] * master, -2.0f, 2.0f);
        outR[i] = ssl4000::clampf(outR[i] * master, -2.0f, 2.0f);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new MasterSuiteProcessor();
}
