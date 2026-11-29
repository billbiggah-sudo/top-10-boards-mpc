// Neve8078Warm — Desktop processor. Generated: see header note.
#include "Plugin_Neve8078Warm.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Neve8078Warm = {
    "Neve8078Warm",
    "Fw87",
    "NEVE 8078 - WARM SOUL",
    "8078 WARM MASTERING CHAIN",
    (juce::uint32)0xffd8a24a,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hpfOn", "HPF", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 2.0f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 250.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 0.5f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -20.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 1, "" },
        { "eqpLowGain", "EQP Low", -6.0f, 6.0f, 1.0f, "dB", 0, "" },
        { "eqpLowMid", "EQP Low Mid", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "eqpHighMid", "EQP High Mid", -15.0f, 15.0f, 0.5f, "dB", 0, "" },
        { "eqpHighGain", "EQP High", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "warmth", "Warmth", 0.0f, 1.0f, 0.3f, "", 0, "" },
        { "colorOn", "Color Comp", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "colorDrive", "Color Drive", 0.0f, 1.0f, 0.3f, "", 0, "" },
        { "colorThr", "Color Thr", -20.0f, 20.0f, -14.0f, "dB", 0, "" },
        { "colorRatio", "Color Ratio", 2.0f, 10.0f, 2.0f, ":1", 0, "" },
        { "colorAttack", "Color Attack", 0.1f, 300.0f, 80.0f, "ms", 1, "" },
        { "colorRelease", "Color Release", 100.0f, 1200.0f, 180.0f, "ms", 1, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 1.0f, 30.0f, 2.0f, -1.0f, 250.0f, 0.5f, -20.0f, 2.0f, 10.0f, 300.0f, 1.0f, -1.0f, 0.5f, 1.0f, 0.3f, 1.0f, 0.3f, -14.0f, 2.0f, 80.0f, 180.0f, -5.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Warmer", { 0.0f, 1.0f, 30.0f, 2.0f, -1.0f, 250.0f, 0.5f, -20.0f, 2.0f, 10.0f, 300.0f, 1.0f, -1.0f, 0.5f, 1.0f, 0.5f, 1.0f, 0.3f, -14.0f, 2.0f, 80.0f, 180.0f, -5.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "More Glue", { 0.0f, 1.0f, 30.0f, 2.0f, -1.0f, 250.0f, 0.5f, -20.0f, 2.0f, 10.0f, 300.0f, 1.0f, -1.0f, 0.5f, 1.0f, 0.3f, 1.0f, 0.45f, -14.0f, 2.0f, 80.0f, 180.0f, -5.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Gentler", { 0.0f, 1.0f, 30.0f, 2.0f, -1.0f, 250.0f, 0.5f, -20.0f, 2.0f, 10.0f, 300.0f, 1.0f, -1.0f, 0.5f, 1.0f, 0.3f, 1.0f, 0.3f, -14.0f, 2.0f, 80.0f, 180.0f, -4.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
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
        { "TUBE EQ", {
            { "eqpLowGain", "LOW SHELF" },
            { "eqpLowMid", "LOW-MID" },
            { "eqpHighMid", "HIGH-MID" },
            { "eqpHighGain", "HIGH SHELF" },
            { "warmth", "WARMTH" },
        }, 0 },
        { "COLOUR COMP", {
            { "colorOn", "COLOUR COMP" },
            { "colorDrive", "DRIVE" },
            { "colorThr", "THRESHOLD" },
            { "colorRatio", "RATIO" },
            { "colorAttack", "ATTACK" },
            { "colorRelease", "RELEASE" },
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
        { 2, 60.0f, "eqpLowGain", 0.0f, nullptr, 0.9f },
        { 1, 250.0f, "eqpLowMid", 0.0f, nullptr, 1.0f },
        { 1, 2000.0f, "eqpHighMid", 0.0f, nullptr, 1.0f },
        { 3, 10000.0f, "eqpHighGain", 0.0f, nullptr, 0.9f },
    },
};

Neve8078WarmProcessor::Neve8078WarmProcessor() : BoardsProcessor(kSpec_Neve8078Warm) {}

float Neve8078WarmProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Neve8078WarmProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void Neve8078WarmProcessor::prepareChain(double sampleRate) {
    strip_.prepare(sampleRate);
    eqp_.prepare(sampleRate);
    color_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Neve8078WarmProcessor::resetChain() {
    strip_.reset(); eqp_.reset(); color_.reset(); max_.reset();
}

void Neve8078WarmProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: channel strip
    ssl4000::Params p;
    p.drive = 0.0f; p.inputTrimDb = 0.0f;
    p.hpfOn = getB("hpfOn"); p.hpfFreq = getF("hpfFreq");
    p.lpfOn = false;
    p.eqOn = true; p.eqType = 0;
    p.lfGainDb = getF("lfGain"); p.lfFreq = 100.0f; p.lfMode = 0;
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

    // --- Stage 2: tube-style EQP
    top10::EqpParams ep;
    ep.hpFreq = 30.0f;
    ep.lowGainDb = getF("eqpLowGain");
    ep.lowMidGainDb = getF("eqpLowMid"); ep.lowMidFreq = 250.0f;
    ep.highMidGainDb = getF("eqpHighMid"); ep.highMidFreq = 2000.0f;
    ep.highGainDb = getF("eqpHighGain"); ep.highFreq = 10000.0f;
    ep.warmth = getF("warmth");
    ep.outDb = 0.0f;
    eqp_.setParams(ep);
    eqp_.processBlock(outL, outR, n);

    // --- Stage 3: colour compressor (tanh drive + bus comp)
    color_.setOn(getB("colorOn"));
    color_.setDrive(getF("colorDrive"));
    ssl4000::BusCompParams bp;
    bp.on = true;
    bp.thresholdDb = getF("colorThr");
    bp.ratio = getF("colorRatio");
    bp.attackMs = getF("colorAttack");
    bp.releaseMs = getF("colorRelease");
    bp.autoRelease = false;
    bp.makeupDb = 0.0f;
    color_.setBusComp(bp);
    color_.processBlock(outL, outR, n);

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
    return new Neve8078WarmProcessor();
}
