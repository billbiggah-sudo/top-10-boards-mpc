// Harrison32CGlue — Desktop processor. Generated: see header note.
#include "Plugin_Harrison32CGlue.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Harrison32CGlue = {
    "Harrison32CGlue",
    "Fw32",
    "HARRISON 32C - GLUE",
    "32C GLUE MASTERING CHAIN",
    (juce::uint32)0xffd08030,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hpfFreq", "HPF Freq", 25.0f, 300.0f, 25.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.5f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 0.5f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 20.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 400.0f, "ms", 1, "" },
        { "colorDrive", "Color Drive", 0.0f, 1.0f, 0.25f, "", 0, "" },
        { "colorThr", "Color Thr", -20.0f, 20.0f, -14.0f, "dB", 0, "" },
        { "colorRatio", "Color Ratio", 2.0f, 10.0f, 2.0f, ":1", 0, "" },
        { "colorAttack", "Color Attack", 0.1f, 300.0f, 100.0f, "ms", 1, "" },
        { "colorRelease", "Color Release", 50.0f, 1200.0f, 250.0f, "ms", 1, "" },
        { "eqHp", "EQ HP", 20.0f, 100.0f, 25.0f, "Hz", 1, "" },
        { "eqB2", "EQ 100Hz", -15.0f, 15.0f, 0.5f, "dB", 0, "" },
        { "eqB3", "EQ 500Hz", -15.0f, 15.0f, -0.5f, "dB", 0, "" },
        { "eqHs", "EQ 10k", -15.0f, 15.0f, 0.5f, "dB", 0, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 400.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 25.0f, 1.5f, -1.0f, 300.0f, 0.5f, -18.0f, 2.0f, 20.0f, 400.0f, 0.25f, -14.0f, 2.0f, 100.0f, 250.0f, 25.0f, 0.5f, -0.5f, 0.5f, -5.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
        { "Smoother", { 0.0f, 25.0f, 1.5f, -1.0f, 300.0f, 0.5f, -18.0f, 2.0f, 20.0f, 400.0f, 0.25f, -14.0f, 2.0f, 100.0f, 400.0f, 25.0f, 0.5f, -0.5f, 0.5f, -5.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
        { "More Movement", { 0.0f, 25.0f, 1.5f, -1.0f, 300.0f, 0.5f, -18.0f, 2.0f, 20.0f, 400.0f, 0.25f, -14.0f, 2.0f, 100.0f, 150.0f, 25.0f, 0.5f, -0.5f, 0.5f, -5.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
        { "Gentler", { 0.0f, 25.0f, 1.5f, -1.0f, 300.0f, 0.5f, -18.0f, 2.0f, 20.0f, 400.0f, 0.25f, -14.0f, 2.0f, 100.0f, 250.0f, 25.0f, 0.5f, -0.5f, 0.5f, -4.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
    },
    {
        { "STRIP", {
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
        { "COLOUR COMP", {
            { "colorDrive", "DRIVE" },
            { "colorThr", "THRESHOLD" },
            { "colorRatio", "RATIO" },
            { "colorAttack", "ATTACK" },
            { "colorRelease", "RELEASE" },
        }, 2 },
        { "EQ", {
            { "eqHp", "HP" },
            { "eqB2", "100 Hz" },
            { "eqB3", "500 Hz" },
            { "eqHs", "10k" },
        }, 0 },
        { "LIMITER", {
            { "limThr", "THRESHOLD" },
            { "limCeil", "CEILING" },
            { "limRelease", "RELEASE" },
            { "limLfMono", "LF MONO" },
        }, 3 },
    },
    {
        { 0, 0.0f, nullptr, 0.0f, "eqHp", 1.0f },
        { 1, 100.0f, "eqB2", 0.0f, nullptr, 1.0f },
        { 1, 500.0f, "eqB3", 0.0f, nullptr, 1.0f },
        { 3, 10000.0f, "eqHs", 0.0f, nullptr, 0.9f },
    },
};

Harrison32CGlueProcessor::Harrison32CGlueProcessor() : BoardsProcessor(kSpec_Harrison32CGlue) {}

float Harrison32CGlueProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Harrison32CGlueProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

float Harrison32CGlueProcessor::getBusGrDb() const { return color_.getGainReductionDb(); }

void Harrison32CGlueProcessor::prepareChain(double sampleRate) {
    strip_.prepare(sampleRate);
    color_.prepare(sampleRate);
    eq_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Harrison32CGlueProcessor::resetChain() {
    strip_.reset(); color_.reset(); eq_.reset(); max_.reset();
}

void Harrison32CGlueProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: channel strip
    ssl4000::Params p;
    p.drive = 0.0f; p.inputTrimDb = 0.0f;
    p.hpfOn = true; p.hpfFreq = getF("hpfFreq");
    p.lpfOn = false;
    p.eqOn = true; p.eqType = 0;
    p.lfGainDb = getF("lfGain"); p.lfFreq = 90.0f; p.lfMode = 0;
    p.lmfGainDb = getF("midGain"); p.lmfFreq = getF("midFreq");
    p.hmfGainDb = 0.0f; p.hmfFreq = 3000.0f;
    p.hfGainDb = getF("hfGain"); p.hfFreq = 10000.0f; p.hfMode = 0;
    p.gateOn = false;
    p.compOn = true; p.compThresholdDb = getF("compThr"); p.compRatio = getF("compRatio");
    p.compAttackMs = getF("compAttack"); p.compReleaseMs = getF("compRelease");
    p.compMakeupDb = 0.0f; p.dynBeforeEq = false;
    p.outputDb = 0.0f; p.bypass = false;
    strip_.setParams(p);
    strip_.processBlock(outL, outR, n);

    // --- Stage 2: colour compressor (tanh drive + bus comp)
    ssl4000::BusCompParams cp;
    cp.on = true;
    cp.thresholdDb = getF("colorThr");
    cp.ratio = getF("colorRatio");
    cp.attackMs = getF("colorAttack");
    cp.releaseMs = getF("colorRelease");
    cp.autoRelease = false;
    cp.makeupDb = 0.0f;
    color_.processBlock(outL, outR, n, getF("colorDrive"), cp);

    // --- Stage 3: visual EQ4
    top10::Eq4Params ep;
    ep.hpFreq = getF("eqHp");
    ep.b2GainDb = getF("eqB2"); ep.b2Freq = 100.0f;
    ep.b3GainDb = getF("eqB3"); ep.b3Freq = 500.0f;
    ep.hsGainDb = getF("eqHs"); ep.hsFreq = 10000.0f;
    ep.outDb = 0.0f;
    eq_.setParams(ep);
    eq_.processBlock(outL, outR, n);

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
    return new Harrison32CGlueProcessor();
}
