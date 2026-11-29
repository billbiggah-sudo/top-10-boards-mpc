// Ssl4000GMaster — Desktop processor. Generated: see header note.
#include "Plugin_Ssl4000GMaster.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Ssl4000GMaster = {
    "Ssl4000GMaster",
    "FwG4",
    "SSL 4000 G - DRE BIG & CLEAN",
    "4000 G MASTERING CHAIN",
    (juce::uint32)0xffd02020,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "hpfOn", "HPF", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.5f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 10.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 1, "" },
        { "busOn", "Bus Comp", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "busThr", "Bus Thr", -20.0f, 20.0f, -10.0f, "dB", 0, "" },
        { "busRatio", "Bus Ratio", 2.0f, 10.0f, 2.0f, ":1", 0, "" },
        { "busAttack", "Bus Attack", 0.1f, 30.0f, 30.0f, "ms", 1, "" },
        { "busAuto", "Bus Auto", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "eq3k", "3k Gain", -15.0f, 15.0f, 0.5f, "dB", 0, "" },
        { "eq12k", "12k Gain", -15.0f, 15.0f, 1.0f, "dB", 0, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -6.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 80.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 1.0f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 1.0f, -10.0f, 2.0f, 30.0f, 1.0f, 0.5f, 1.0f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Louder", { 0.0f, 1.0f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 1.0f, -10.0f, 2.0f, 30.0f, 1.0f, 0.5f, 1.0f, -8.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "808 Weight", { 0.0f, 1.0f, 30.0f, 3.0f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 1.0f, -10.0f, 2.0f, 30.0f, 1.0f, 0.5f, 1.0f, -6.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
        { "Gentler", { 0.0f, 1.0f, 30.0f, 1.5f, -1.0f, 300.0f, 1.0f, -18.0f, 2.0f, 10.0f, 300.0f, 1.0f, -6.0f, 2.0f, 30.0f, 1.0f, 0.5f, 1.0f, -4.0f, -1.0f, 316.0f, 80.0f, 0.0f } },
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
        { "BUS COMP", {
            { "busOn", "BUS COMP" },
            { "busThr", "THRESHOLD" },
            { "busRatio", "RATIO" },
            { "busAttack", "ATTACK" },
            { "busAuto", "AUTO REL" },
        }, 2 },
        { "EQ", {
            { "eq3k", "3K" },
            { "eq12k", "12K" },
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

Ssl4000GMasterProcessor::Ssl4000GMasterProcessor() : BoardsProcessor(kSpec_Ssl4000GMaster) {}

float Ssl4000GMasterProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Ssl4000GMasterProcessor::getBusGrDb() const { return bus_.getGainReductionDb(); }

float Ssl4000GMasterProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

void Ssl4000GMasterProcessor::prepareChain(double sampleRate) {
    strip_.prepare(sampleRate);
    bus_.prepare(sampleRate);
    para_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Ssl4000GMasterProcessor::resetChain() {
    strip_.reset(); bus_.reset(); para_.reset(); max_.reset();
}

void Ssl4000GMasterProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: channel strip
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

    // --- Stage 2: bus compressor
    ssl4000::BusCompParams bp;
    bp.on = getB("busOn");
    bp.thresholdDb = getF("busThr");
    bp.ratio = getF("busRatio");
    bp.attackMs = getF("busAttack");
    bp.releaseMs = 300.0f;
    bp.autoRelease = getB("busAuto");
    bp.makeupDb = 0.0f;
    bus_.setParams(bp);
    bus_.processBlock(outL, outR, n);

    // --- Stage 3: para EQ (low cut + 3 kHz + 12 kHz)
    top10::Eq4Params ep;
    ep.hpFreq = 30.0f;
    ep.b2GainDb = 0.0f; ep.b2Freq = 120.0f;
    ep.b3GainDb = getF("eq3k"); ep.b3Freq = 3000.0f;
    ep.hsGainDb = getF("eq12k"); ep.hsFreq = 12000.0f;
    ep.outDb = 0.0f;
    para_.setParams(ep);
    para_.processBlock(outL, outR, n);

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
    return new Ssl4000GMasterProcessor();
}
