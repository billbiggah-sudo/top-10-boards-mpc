// Helios69Aggressive — Desktop processor. Generated: see header note.
#include "Plugin_Helios69Aggressive.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Helios69Aggressive = {
    "Helios69Aggressive",
    "FwH9",
    "HELIOS 69 - AGGRESSIVE",
    "69 AGGRESSIVE MASTERING CHAIN",
    (juce::uint32)0xffe06020,
    false,
    false,
    3.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "eqHp", "EQ HP", 20.0f, 100.0f, 35.0f, "Hz", 1, "" },
        { "eqB2", "EQ 100Hz", -15.0f, 15.0f, 1.5f, "dB", 0, "" },
        { "eqB3", "EQ 2.5k", -15.0f, 15.0f, 1.5f, "dB", 0, "" },
        { "eqHs", "EQ 12k", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "clipDrive", "Clip Drive", 0.0f, 1.0f, 0.2f, "", 0, "" },
        { "clipShape", "Clip Shape", 0.0f, 1.0f, 0.5f, "", 0, "" },
        { "vcaThr", "VCA Thr", -40.0f, 20.0f, -16.0f, "dB", 0, "" },
        { "vcaRatio", "VCA Ratio", 1.0f, 20.0f, 4.0f, ":1", 0, "" },
        { "vcaAttack", "VCA Attack", 0.1f, 30.0f, 3.0f, "ms", 1, "" },
        { "vcaRelease", "VCA Release", 50.0f, 1200.0f, 120.0f, "ms", 1, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -7.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 200.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 35.0f, 1.5f, 1.5f, 1.0f, 0.2f, 0.5f, -16.0f, 4.0f, 3.0f, 120.0f, -7.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
        { "Less Crunch", { 0.0f, 35.0f, 1.5f, 1.5f, 1.0f, 0.1f, 0.5f, -16.0f, 4.0f, 3.0f, 120.0f, -7.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
        { "More Body", { 0.0f, 35.0f, 1.5f, 1.5f, 1.0f, 0.2f, 0.5f, -16.0f, 4.0f, 10.0f, 120.0f, -7.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
        { "Loudest", { 0.0f, 35.0f, 1.5f, 1.5f, 1.0f, 0.2f, 0.5f, -16.0f, 4.0f, 3.0f, 120.0f, -8.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
    },
    {
        { "EQ", {
            { "eqHp", "HP" },
            { "eqB2", "100 Hz" },
            { "eqB3", "2.5k" },
            { "eqHs", "12k" },
        }, 0 },
        { "CLIPPER", {
            { "clipDrive", "DRIVE" },
            { "clipShape", "SHAPE" },
        }, 0 },
        { "VCA COMP", {
            { "vcaThr", "THRESHOLD" },
            { "vcaRatio", "RATIO" },
            { "vcaAttack", "ATTACK" },
            { "vcaRelease", "RELEASE" },
        }, 2 },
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
        { 1, 2500.0f, "eqB3", 0.0f, nullptr, 1.0f },
        { 3, 12000.0f, "eqHs", 0.0f, nullptr, 0.9f },
    },
};

Helios69AggressiveProcessor::Helios69AggressiveProcessor() : BoardsProcessor(kSpec_Helios69Aggressive) {}

float Helios69AggressiveProcessor::getBusGrDb() const { return vca_.getGainReductionDb(); }

float Helios69AggressiveProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void Helios69AggressiveProcessor::prepareChain(double sampleRate) {
    eq_.prepare(sampleRate);
    clip_.prepare(sampleRate);
    vca_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Helios69AggressiveProcessor::resetChain() {
    eq_.reset(); clip_.reset(); vca_.reset(); max_.reset();
}

void Helios69AggressiveProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: visual EQ4 (mid-forward)
    top10::Eq4Params ep;
    ep.hpFreq = getF("eqHp");
    ep.b2GainDb = getF("eqB2"); ep.b2Freq = 100.0f;
    ep.b3GainDb = getF("eqB3"); ep.b3Freq = 2500.0f;
    ep.hsGainDb = getF("eqHs"); ep.hsFreq = 12000.0f;
    ep.outDb = 0.0f;
    eq_.setParams(ep);
    eq_.processBlock(outL, outR, n);

    // --- Stage 2: soft clipper (catch peaks only)
    top10::ClipperParams cp;
    cp.drive = getF("clipDrive");
    cp.shape = getF("clipShape");
    cp.mix = 1.0f;
    cp.outDb = 0.0f;
    clip_.setParams(cp);
    clip_.processBlock(outL, outR, n);

    // --- Stage 3: VCA compressor (fast, punchy)
    ssl4000::BusCompParams vp;
    vp.on = true;
    vp.thresholdDb = getF("vcaThr");
    vp.ratio = getF("vcaRatio");
    vp.attackMs = getF("vcaAttack");
    vp.releaseMs = getF("vcaRelease");
    vp.autoRelease = false;
    vp.makeupDb = 0.0f;
    vca_.setParams(vp);
    vca_.processBlock(outL, outR, n);

    // --- Stage 4: maximizer (HARD knee — the loudest preset in the set)
    top10::MaximizerParams mp;
    mp.thresholdDb = getF("limThr");
    mp.ceilingDb = getF("limCeil");
    mp.lookaheadMs = 3.0f;
    mp.softKnee = false;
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
    return new Helios69AggressiveProcessor();
}
