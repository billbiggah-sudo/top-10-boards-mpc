// Tg12345Vintage — Desktop processor. Generated: see header note.
#include "Plugin_Tg12345Vintage.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_Tg12345Vintage = {
    "Tg12345Vintage",
    "FwTG",
    "TG12345 - VINTAGE",
    "TG12345 VINTAGE MASTERING CHAIN",
    (juce::uint32)0xffc8a060,
    false,
    false,
    5.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "tapeDrive", "Tape Drive", 0.0f, 1.0f, 0.25f, "", 0, "" },
        { "tapeMix", "Tape Mix", 0.0f, 1.0f, 0.25f, "", 0, "" },
        { "hpfFreq", "HPF Freq", 30.0f, 300.0f, 30.0f, "Hz", 1, "" },
        { "lfGain", "LF Gain", -15.0f, 15.0f, 1.5f, "dB", 0, "" },
        { "midGain", "Mid Gain", -15.0f, 15.0f, -1.0f, "dB", 0, "" },
        { "midFreq", "Mid Freq", 200.0f, 2000.0f, 300.0f, "Hz", 1, "" },
        { "hfGain", "HF Gain", -15.0f, 15.0f, 0.0f, "dB", 0, "" },
        { "compThr", "Comp Thr", -40.0f, 20.0f, -18.0f, "dB", 0, "" },
        { "compRatio", "Comp Ratio", 1.0f, 20.0f, 2.0f, ":1", 0, "" },
        { "compAttack", "Comp Attack", 0.1f, 30.0f, 15.0f, "ms", 1, "" },
        { "compRelease", "Comp Release", 100.0f, 1200.0f, 300.0f, "ms", 1, "" },
        { "colorDrive", "Color Drive", 0.0f, 1.0f, 0.35f, "", 0, "" },
        { "colorThr", "Color Thr", -20.0f, 20.0f, -14.0f, "dB", 0, "" },
        { "colorRatio", "Color Ratio", 2.0f, 10.0f, 2.0f, ":1", 0, "" },
        { "colorAttack", "Color Attack", 0.1f, 300.0f, 60.0f, "ms", 1, "" },
        { "colorRelease", "Color Release", 50.0f, 1200.0f, 200.0f, "ms", 1, "" },
        { "limThr", "Lim Thr", -20.0f, 0.0f, -5.0f, "dB", 0, "" },
        { "limCeil", "Lim Ceil", -3.0f, 0.0f, -1.0f, "dB", 0, "" },
        { "limRelease", "Lim Release", 50.0f, 1000.0f, 316.0f, "ms", 1, "" },
        { "limLfMono", "Lim LF Mono", 0.0f, 200.0f, 100.0f, "Hz", 0, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Default", { 0.0f, 0.25f, 0.25f, 30.0f, 1.5f, -1.0f, 300.0f, 0.0f, -18.0f, 2.0f, 15.0f, 300.0f, 0.35f, -14.0f, 2.0f, 60.0f, 200.0f, -5.0f, -1.0f, 316.0f, 100.0f, 0.0f } },
        { "Cleaner Tape", { 0.0f, 0.25f, 0.15f, 30.0f, 1.5f, -1.0f, 300.0f, 0.0f, -18.0f, 2.0f, 15.0f, 300.0f, 0.35f, -14.0f, 2.0f, 60.0f, 200.0f, -5.0f, -1.0f, 316.0f, 100.0f, 0.0f } },
        { "Dustier", { 0.0f, 0.25f, 0.4f, 30.0f, 1.5f, -1.0f, 300.0f, 0.0f, -18.0f, 2.0f, 15.0f, 300.0f, 0.35f, -14.0f, 2.0f, 60.0f, 200.0f, -5.0f, -1.0f, 316.0f, 100.0f, 0.0f } },
        { "Gentler", { 0.0f, 0.25f, 0.25f, 30.0f, 1.5f, -1.0f, 300.0f, 0.0f, -18.0f, 2.0f, 15.0f, 300.0f, 0.35f, -14.0f, 2.0f, 60.0f, 200.0f, -4.0f, -1.0f, 316.0f, 100.0f, 0.0f } },
    },
    {
        { "TAPE", {
            { "tapeDrive", "DRIVE" },
            { "tapeMix", "MIX" },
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
        { "COLOUR COMP", {
            { "colorDrive", "DRIVE" },
            { "colorThr", "THRESHOLD" },
            { "colorRatio", "RATIO" },
            { "colorAttack", "ATTACK" },
            { "colorRelease", "RELEASE" },
        }, 2 },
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

Tg12345VintageProcessor::Tg12345VintageProcessor() : BoardsProcessor(kSpec_Tg12345Vintage) {}

float Tg12345VintageProcessor::getStripGrDb() const { return strip_.getGainReductionDb(); }

float Tg12345VintageProcessor::getMaxGrDb() const { return max_.getGainReductionDb(); }

float Tg12345VintageProcessor::getBusGrDb() const { return color_.getGainReductionDb(); }

void Tg12345VintageProcessor::prepareChain(double sampleRate) {
    tape_.prepare(sampleRate);
    strip_.prepare(sampleRate);
    color_.prepare(sampleRate);
    max_.prepare(sampleRate);
}

void Tg12345VintageProcessor::resetChain() {
    tape_.reset(); strip_.reset(); color_.reset(); max_.reset();
}

void Tg12345VintageProcessor::processChain(float* outL, float* outR, int n) {
    // --- Stage 1: tape saturation (light — not a full lo-fi wash)
    top10::TapeParams tp;
    tp.drive = getF("tapeDrive");
    tp.mix = getF("tapeMix");
    tp.outDb = 0.0f;
    tape_.setParams(tp);
    tape_.processBlock(outL, outR, n);

    // --- Stage 2: channel strip (HF left flat — keep it dark)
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

    // --- Stage 3: colour compressor (tanh drive + bus comp)
    ssl4000::BusCompParams cp;
    cp.on = true;
    cp.thresholdDb = getF("colorThr");
    cp.ratio = getF("colorRatio");
    cp.attackMs = getF("colorAttack");
    cp.releaseMs = getF("colorRelease");
    cp.autoRelease = false;
    cp.makeupDb = 0.0f;
    color_.processBlock(outL, outR, n, getF("colorDrive"), cp);

    // --- Stage 4: maximizer (LF mono 100 Hz keeps vintage lows centred)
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
    return new Tg12345VintageProcessor();
}
