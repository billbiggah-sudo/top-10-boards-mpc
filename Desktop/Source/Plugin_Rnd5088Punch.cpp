// Rnd5088Punch — Desktop processor. Generated: see header note.
#include "Plugin_Rnd5088Punch.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Rnd5088Punch = {
    "Rnd5088Punch",
    "Fw50",
    "RND 5088 - PUNCH",
    "5088 PUNCH MASTERING CHAIN",
    (juce::uint32)0xffc03030,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "bankLp", "Bank LP", 0.0f, 1.0f, 0.1f, "", 0, "" },
        { "bankBp", "Bank Mid", 0.0f, 1.0f, 0.05f, "", 0, "" },
        { "bankHp", "Bank HP", 0.0f, 1.0f, 0.05f, "", 0, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.5f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 1, "" },
        { "enhSub", "Enh Sub", 0.0f, 1.0f, 0.35f, "", 0, "" },
        { "enhGlue", "Enh Glue", 0.0f, 1.0f, 0.3f, "", 0, "" },
        { "enhHarm", "Enh Harm", 0.0f, 1.0f, 0.15f, "", 0, "" },
        { "enhAir", "Enh Air", 0.0f, 1.0f, 0.3f, "", 0, "" },
        { "enhSide", "Enh Side", 0.0f, 1.0f, 0.5f, "", 0, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 0.1f, 0.05f, 0.05f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 0.35f, 0.3f, 0.15f, 0.3f, 0.5f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "More 808", { 0.0f, 0.1f, 0.05f, 0.05f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 0.5f, 0.3f, 0.15f, 0.3f, 0.5f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Calmer Bank", { 0.0f, 0.0f, 0.0f, 0.0f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 0.35f, 0.3f, 0.15f, 0.3f, 0.5f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Gentler", { 0.0f, 0.1f, 0.05f, 0.05f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 0.35f, 0.3f, 0.15f, 0.3f, 0.5f, -4.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
    },
    {
        { "FILTER BANK", {
            { "bankLp", "LOW" },
            { "bankBp", "MID" },
            { "bankHp", "HIGH" },
        }, 0 },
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
    },
};

Rnd5088PunchProcessor::Rnd5088PunchProcessor() : BoardsProcessor(kSpec_Rnd5088Punch) {}

float Rnd5088PunchProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Rnd5088PunchProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void Rnd5088PunchProcessor::prepareChain(double sampleRate) {
    bank_.prepare(sampleRate);
    strip_.prepare(sampleRate);
    enh_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Rnd5088PunchProcessor::resetChain() {
    bank_.reset(); strip_.reset(); enh_.reset(); max_.reset();
}

void Rnd5088PunchProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: multiband filter bank (gentle tone shaper)
    top10::FilterBankParams fp;
    fp.lpDrive = getF("bankLp"); fp.lpLevelDb = 0.0f;
    fp.bpDrive = getF("bankBp"); fp.bpLevelDb = 0.0f;
    fp.hpDrive = getF("bankHp"); fp.hpLevelDb = 0.0f;
    fp.outDb = 0.0f;
    bank_.setParams(fp);
    bank_.processBlock(outL, outR, n);

    // --- Stage 2: channel strip
    ssl4000::Params p;
    p.drive = 0.0f; p.inputTrimDb = 0.0f;
    p.hpfOn = true; p.hpfFreq = getF("hpfFreq");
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
    return new Rnd5088PunchProcessor();
}
