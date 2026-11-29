// TridentASilky — Desktop processor. Generated: see header note.
#include "Plugin_TridentASilky.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_TridentASilky = {
    "TridentASilky",
    "FwTA",
    "TRIDENT A - SILKY",
    "TRIDENT A SILKY MASTERING CHAIN",
    (juce::uint32)0xff50a8a0,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "eqpLow", "EQP Low", -6.0f, 6.0f, 1.0f, "dB", 0, "" },
        { "eqpLowMid", "EQP Low Mid", -6.0f, 6.0f, -1.0f, "dB", 0, "" },
        { "eqpHighMid", "EQP High Mid", -6.0f, 6.0f, 1.0f, "dB", 0, "" },
        { "eqpHigh", "EQP High", -6.0f, 6.0f, 2.0f, "dB", 0, "" },
        { "eqpWarmth", "EQP Warmth", 0.0f, 1.0f, 0.15f, "", 0, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 400.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -20.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 15.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 1, "" },
        { "enhSub", "Enh Sub", 0.0f, 1.0f, 0.2f, "", 0, "" },
        { "enhGlue", "Enh Glue", 0.0f, 1.0f, 0.2f, "", 0, "" },
        { "enhHarm", "Enh Harm", 0.0f, 1.0f, 0.1f, "", 0, "" },
        { "enhAir", "Enh Air", 0.0f, 1.0f, 0.4f, "", 0, "" },
        { "enhSide", "Enh Side", 0.0f, 1.0f, 0.45f, "", 0, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 400.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 1.0f, -1.0f, 1.0f, 2.0f, 0.15f, 30.0f, 1.0f, -1.0f, 400.0f, 1.0f, -20.0f, 2.0f, 15.0f, 300.0f, 0.2f, 0.2f, 0.1f, 0.4f, 0.45f, -5.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
        { "Safe High", { 0.0f, 1.0f, -1.0f, 1.0f, 1.0f, 0.15f, 30.0f, 1.0f, -1.0f, 400.0f, 1.0f, -20.0f, 2.0f, 15.0f, 300.0f, 0.2f, 0.2f, 0.1f, 0.4f, 0.45f, -5.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
        { "Airier", { 0.0f, 1.0f, -1.0f, 1.0f, 2.0f, 0.15f, 30.0f, 1.0f, -1.0f, 400.0f, 1.0f, -20.0f, 2.0f, 15.0f, 300.0f, 0.2f, 0.2f, 0.1f, 0.55f, 0.45f, -5.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
        { "Gentler", { 0.0f, 1.0f, -1.0f, 1.0f, 2.0f, 0.15f, 30.0f, 1.0f, -1.0f, 400.0f, 1.0f, -20.0f, 2.0f, 15.0f, 300.0f, 0.2f, 0.2f, 0.1f, 0.4f, 0.45f, -4.0f, -1.0f, 400.0f, 80.0f, 0.0f } },
    },
    {
        { "TUBE EQ", {
            { "eqpLow", "LOW" },
            { "eqpLowMid", "LOW-MID" },
            { "eqpHighMid", "HIGH-MID" },
            { "eqpHigh", "HIGH" },
            { "eqpWarmth", "WARMTH" },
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
        { 0, 30.0f, nullptr, 0.0f, nullptr, 1.0f },
        { 2, 60.0f, "eqpLow", 0.0f, nullptr, 0.9f },
        { 1, 300.0f, "eqpLowMid", 0.0f, nullptr, 1.0f },
        { 1, 3000.0f, "eqpHighMid", 0.0f, nullptr, 1.0f },
        { 3, 12000.0f, "eqpHigh", 0.0f, nullptr, 0.9f },
    },
};

TridentASilkyProcessor::TridentASilkyProcessor() : BoardsProcessor(kSpec_TridentASilky) {}

float TridentASilkyProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float TridentASilkyProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void TridentASilkyProcessor::prepareChain(double sampleRate) {
    eqp_.prepare(sampleRate);
    strip_.prepare(sampleRate);
    enh_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void TridentASilkyProcessor::resetChain() {
    eqp_.reset(); strip_.reset(); enh_.reset(); max_.reset();
}

void TridentASilkyProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: tube-style EQP
    top10::EqpParams qp;
    qp.hpFreq = 30.0f;
    qp.lowGainDb = getF("eqpLow");
    qp.lowMidGainDb = getF("eqpLowMid"); qp.lowMidFreq = 300.0f;
    qp.highMidGainDb = getF("eqpHighMid"); qp.highMidFreq = 3000.0f;
    qp.highGainDb = getF("eqpHigh"); qp.highFreq = 12000.0f;
    qp.warmth = getF("eqpWarmth");
    qp.outDb = 0.0f;
    eqp_.setParams(qp);
    eqp_.processBlock(outL, outR, n);

    // --- Stage 2: channel strip
    ssl4000::Params p;
    p.drive = 0.0f; p.inputTrimDb = 0.0f;
    p.hpfOn = true; p.hpfFreq = getF("hpfFreq");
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
    return new TridentASilkyProcessor();
}
