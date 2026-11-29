// Api1608Punch — Desktop processor. Generated: see header note.
#include "Plugin_Api1608Punch.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Api1608Punch = {
    "Api1608Punch",
    "FwA1",
    "API 1608 - PUNCH",
    "1608 PUNCH MASTERING CHAIN",
    (juce::uint32)0xff4a90d9,
    false,
    false,
    3.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hpfOn", "HPF", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 40.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 4000.0f, 2000.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -16.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 3.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 5.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 150.0f, "ms", 1, "" },
        { "vcaOn", "VCA Comp", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "vcaThr", "VCA Thr", -20.0f, 20.0f, -18.0f, "dB", 0, "" },
        { "vcaRatio", "VCA Ratio", 2.0f, 10.0f, 4.0f, ":1", 0, "" },
        { "vcaAttack", "VCA Attack", 0.1f, 30.0f, 5.0f, "ms", 1, "" },
        { "vcaRelease", "VCA Release", 100.0f, 1200.0f, 150.0f, "ms", 1, "" },
        { "clipDrive", "Clip Drive", 0.0f, 1.0f, 0.15f, "", 0, "" },
        { "clipShape", "Clip Shape", 0.0f, 1.0f, 0.0f, "", 0, "" },
        { "clipMix", "Clip Mix", 0.0f, 1.0f, 1.0f, "", 0, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 200.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 1.0f, 40.0f, 1.0f, 1.0f, 2000.0f, 1.0f, -16.0f, 3.0f, 5.0f, 150.0f, 1.0f, -18.0f, 4.0f, 5.0f, 150.0f, 0.15f, 0.0f, 1.0f, -6.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
        { "Snappier", { 0.0f, 1.0f, 40.0f, 1.0f, 1.0f, 2000.0f, 1.0f, -16.0f, 3.0f, 5.0f, 150.0f, 1.0f, -18.0f, 4.0f, 3.0f, 150.0f, 0.15f, 0.0f, 1.0f, -6.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
        { "Harder Clip", { 0.0f, 1.0f, 40.0f, 1.0f, 1.0f, 2000.0f, 1.0f, -16.0f, 3.0f, 5.0f, 150.0f, 1.0f, -18.0f, 4.0f, 5.0f, 150.0f, 0.25f, 0.0f, 1.0f, -6.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
        { "Cleaner", { 0.0f, 1.0f, 40.0f, 1.0f, 1.0f, 2000.0f, 1.0f, -16.0f, 3.0f, 5.0f, 150.0f, 1.0f, -18.0f, 4.0f, 5.0f, 150.0f, 0.1f, 0.0f, 1.0f, -5.0f, -1.0f, 200.0f, 80.0f, 0.0f } },
    },
    {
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
        { "VCA COMP", {
            { "vcaOn", "VCA COMP" },
            { "vcaThr", "THRESHOLD" },
            { "vcaRatio", "RATIO" },
            { "vcaAttack", "ATTACK" },
            { "vcaRelease", "RELEASE" },
        }, 2 },
        { "CLIPPER", {
            { "clipDrive", "DRIVE" },
            { "clipShape", "SHAPE" },
            { "clipMix", "MIX" },
        }, 0 },
        { "LIMITER", {
            { "limThr", "THRESHOLD" },
            { "limCeil", "CEILING" },
            { "limRelease", "RELEASE" },
            { "limLfMono", "LF MONO" },
        }, 3 },
    },
    {
    },
};

Api1608PunchProcessor::Api1608PunchProcessor() : BoardsProcessor(kSpec_Api1608Punch) {}

float Api1608PunchProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Api1608PunchProcessor::getBusGrDb() const { return vca_.getGainReductionDb(); }

float Api1608PunchProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void Api1608PunchProcessor::prepareChain(double sampleRate) {
    strip_.prepare(sampleRate);
    vca_.prepare(sampleRate);
    clip_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Api1608PunchProcessor::resetChain() {
    strip_.reset(); vca_.reset(); clip_.reset(); max_.reset();
}

void Api1608PunchProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: channel strip
    ssl4000::Params p;
    p.drive = 0.0f; p.inputTrimDb = 0.0f;
    p.hpfOn = getB("hpfOn"); p.hpfFreq = getF("hpfFreq");
    p.lpfOn = false;
    p.eqOn = true; p.eqType = 0;
    p.lfGainDb = getF("lfGain"); p.lfFreq = 80.0f; p.lfMode = 0;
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

    // --- Stage 2: VCA compressor (fast, punchy)
    ssl4000::BusCompParams bp;
    bp.on = getB("vcaOn");
    bp.thresholdDb = getF("vcaThr");
    bp.ratio = getF("vcaRatio");
    bp.attackMs = getF("vcaAttack");
    bp.releaseMs = getF("vcaRelease");
    bp.autoRelease = false;
    bp.makeupDb = 0.0f;
    vca_.setParams(bp);
    vca_.processBlock(outL, outR, n);

    // --- Stage 3: soft clipper (catch peaks only)
    top10::ClipperParams cp;
    cp.drive = getF("clipDrive");
    cp.shape = getF("clipShape");
    cp.mix = getF("clipMix");
    cp.outDb = 0.0f;
    clip_.setParams(cp);
    clip_.processBlock(outL, outR, n);

    // --- Stage 4: maximizer, HARD knee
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
    return new Api1608PunchProcessor();
}
