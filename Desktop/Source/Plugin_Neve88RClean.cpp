// Neve88RClean — Desktop processor. Generated: see header note.
#include "Plugin_Neve88RClean.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Neve88RClean = {
    "Neve88RClean",
    "Fw8R",
    "NEVE 88R - CLEAN",
    "88R CLEAN MASTERING CHAIN",
    (juce::uint32)0xff9ab0c0,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "eqHpFreq", "EQ HP Freq", 20.0f, 100.0f, 30.0f, "Hz", 1, "" },
        { "eqB2Gain", "EQ 120 Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "eqB3Gain", "EQ 350 Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "eqHsGain", "EQ 12k Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "hpfOn", "HPF", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -0.5f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 250.0f, "ms", 1, "" },
        { "enhSub", "Enh Sub", 0.0f, 1.0f, 0.25f, "", 0, "" },
        { "enhGlue", "Enh Glue", 0.0f, 1.0f, 0.25f, "", 0, "" },
        { "enhHarm", "Enh Harm", 0.0f, 1.0f, 0.1f, "", 0, "" },
        { "enhAir", "Enh Air", 0.0f, 1.0f, 0.3f, "", 0, "" },
        { "enhSide", "Enh Side", 0.0f, 1.0f, 0.4f, "", 0, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 30.0f, 1.0f, -1.0f, 1.0f, 1.0f, 30.0f, 1.0f, -0.5f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 250.0f, 0.25f, 0.25f, 0.1f, 0.3f, 0.4f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "More Air", { 0.0f, 30.0f, 1.0f, -1.0f, 1.0f, 1.0f, 30.0f, 1.0f, -0.5f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 250.0f, 0.25f, 0.25f, 0.1f, 0.45f, 0.4f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Less Boxy", { 0.0f, 30.0f, 1.0f, -2.0f, 1.0f, 1.0f, 30.0f, 1.0f, -0.5f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 250.0f, 0.25f, 0.25f, 0.1f, 0.3f, 0.4f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Gentler", { 0.0f, 30.0f, 1.0f, -1.0f, 1.0f, 1.0f, 30.0f, 1.0f, -0.5f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 250.0f, 0.25f, 0.25f, 0.1f, 0.3f, 0.4f, -4.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
    },
    {
        { "EQ", {
            { "eqHpFreq", "HP" },
            { "eqB2Gain", "120 Hz" },
            { "eqB3Gain", "350 Hz" },
            { "eqHsGain", "12k" },
        }, 0 },
        { "STRIP", {
            { "hpfOn", "HPF" },
            { "hpfFreq", "HPF FREQ" },
            { "lfGain", "LF" },
            { "midGain", "MID" },
            { "midFreq", "MID FREQ" },
            { "hfGain", "HF" },
            { "compThr", "THRESHOLD" },
            { "compRatio", "RATIO" },
            { "compAttack", "ATTACK" },
            { "compRelease", "RELEASE" },
        }, 1 },
        { "ENHANCER", {
            { "enhSub", "SUB" },
            { "enhGlue", "GLUE" },
            { "enhHarm", "HARMONICS" },
            { "enhAir", "AIR" },
            { "enhSide", "SIDE" },
        }, 0 },
        { "LIMITER", {
            { "limThr", "THRESHOLD" },
            { "limCeil", "CEILING" },
            { "limRelease", "RELEASE" },
            { "limLfMono", "LF MONO" },
        }, 3 },
    },
    {
        { 0, 0.0f, nullptr, 0.0f, "eqHpFreq", 1.0f },
        { 1, 120.0f, "eqB2Gain", 0.0f, nullptr, 1.0f },
        { 1, 350.0f, "eqB3Gain", 0.0f, nullptr, 1.0f },
        { 3, 12000.0f, "eqHsGain", 0.0f, nullptr, 0.9f },
    },
};

Neve88RCleanProcessor::Neve88RCleanProcessor() : BoardsProcessor(kSpec_Neve88RClean) {}

float Neve88RCleanProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Neve88RCleanProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void Neve88RCleanProcessor::prepareChain(double sampleRate) {
    eq4_.prepare(sampleRate);
    strip_.prepare(sampleRate);
    enh_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Neve88RCleanProcessor::resetChain() {
    eq4_.reset(); strip_.reset(); enh_.reset(); max_.reset();
}

void Neve88RCleanProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: visual EQ4
    top10::Eq4Params ep;
    ep.hpFreq = getF("eqHpFreq");
    ep.b2GainDb = getF("eqB2Gain"); ep.b2Freq = 120.0f;
    ep.b3GainDb = getF("eqB3Gain"); ep.b3Freq = 350.0f;
    ep.hsGainDb = getF("eqHsGain"); ep.hsFreq = 12000.0f;
    ep.outDb = 0.0f;
    eq4_.setParams(ep);
    eq4_.processBlock(outL, outR, n);

    // --- Stage 2: channel strip
    ssl4000::Params p;
    p.drive = 0.0f; p.inputTrimDb = 0.0f;
    p.hpfOn = getB("hpfOn"); p.hpfFreq = getF("hpfFreq");
    p.lpfOn = false;
    p.eqOn = true; p.eqType = 0;
    p.lfGainDb = getF("lfGain"); p.lfFreq = 100.0f; p.lfMode = 0;
    p.lmfGainDb = getF("midGain"); p.lmfFreq = getF("midFreq");
    p.hmfGainDb = 0.0f; p.hmfFreq = 3000.0f;
    p.hfGainDb = getF("hfGain"); p.hfFreq = 12000.0f; p.hfMode = 0;
    p.gateOn = false;
    p.compOn = true; p.compThresholdDb = getF("compThr"); p.compRatio = getF("compRatio");
    p.compAttackMs = getF("compAttack"); p.compReleaseMs = getF("compRelease");
    p.compMakeupDb = 0.0f; p.dynBeforeEq = false;
    p.outputDb = 0.0f; p.bypass = false;
    strip_.setParams(p);
    strip_.processBlock(outL, outR, n);

    // --- Stage 3: stereophonic enhancer
    top10::EnhancerParams hp;
    hp.sub = getF("enhSub");
    hp.glue = getF("enhGlue");
    hp.harmonics = getF("enhHarm");
    hp.air = getF("enhAir");
    hp.sideMix = getF("enhSide");
    hp.compDb = -1.0f;
    enh_.setParams(hp);
    enh_.processBlock(outL, outR, n);

    // --- Stage 4: maximizer
    top10::MaximizerParams mp;
    mp.thresholdDb = getF("limThr");
    mp.ceilingDb = getF("limCeil");
    mp.lookaheadMs = 5.0f;
    mp.softKnee = true;
    mp.releaseMs = getF("limRelease");
    mp.lfMonoFreq = getF("limLfMono");
    max_.setParams(mp);
    max_.processBlock(outL, outR, n);

    // --- Master fader
    const float master = ssl4000::dbToLin(getF("master"));
    for (int i = 0; i < n; ++i) {
        outL[i] = ssl4000::clampf(outL[i] * master, -2.0f, 2.0f);
        outR[i] = ssl4000::clampf(outR[i] * master, -2.0f, 2.0f);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new Neve88RCleanProcessor();
}
