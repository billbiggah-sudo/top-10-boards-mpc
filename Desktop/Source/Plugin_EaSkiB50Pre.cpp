// EaSkiB50Pre — Desktop processor. Generated: see header note.
#include "Plugin_EaSkiB50Pre.h"
#include "BoardsEditor.h"

static const PluginSpec kSpec_EaSkiB50Pre = {
    "EaSkiB50Pre",
    "FwB5",
    "EA-SKI B-50 STYLE PREAMP",
    "CLASS A DISCRETE  -  500-SERIES",
    (juce::uint32)0xffe8a33d,
    true,
    false,
    0.0f,
    {
        { "master", "Master", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "gain", "Gain", 0.0f, 60.0f, 30.0f, "dB", 0, "" },
        { "low", "Low", -15.0f, 15.0f, 0.0f, "dB", 0, "" },
        { "high", "High", -15.0f, 15.0f, 0.0f, "dB", 0, "" },
        { "output", "Output", -12.0f, 12.0f, 0.0f, "dB", 0, "" },
        { "phat", "PHAT", 0.0f, 1.0f, 0.0f, "", 2, "" },
        { "phase", "Phase", 0.0f, 1.0f, 0.0f, "", 2, "" },
        { "pad", "Pad", 0.0f, 1.0f, 0.0f, "", 2, "" },
        { "z", "Z", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "eq", "EQ", 0.0f, 1.0f, 1.0f, "", 2, "" },
        { "bypass", "Bypass", 0.0f, 1.0f, 0.0f, "", 2, "" },
    },
    {
        { "Clean", { 0.0f, 20.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f } },
        { "PHAT Vocals", { 0.0f, 30.0f, 2.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f } },
        { "Drum Machine", { 0.0f, 35.0f, 1.5f, 0.5f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f } },
        { "Driven", { 0.0f, 50.0f, 0.0f, -0.5f, -3.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f } },
    },
    {
        { "PREAMP", {
            { "low", "LOW" },
            { "high", "HIGH" },
            { "gain", "GAIN" },
            { "output", "OUTPUT" },
        }, 0 },
        { "SWITCHES", {
            { "phat", "PHAT" },
            { "phase", "PHASE" },
            { "pad", "-10dB" },
            { "z", "Z" },
            { "eq", "EQ" },
        }, 0 },
    },
    {
    },
};

EaSkiB50PreProcessor::EaSkiB50PreProcessor() : BoardsProcessor(kSpec_EaSkiB50Pre) {}

void EaSkiB50PreProcessor::prepareChain(double sampleRate) {
    pre_.prepare(sampleRate);
}

void EaSkiB50PreProcessor::resetChain() {
    pre_.reset();
}

void EaSkiB50PreProcessor::processChain(float* outL, float* outR, int n) {
    b50::B50Params p;
    p.pad = getB("pad");
    p.zHi = getB("z");
    p.gainDb = getF("gain");
    p.phat = getB("phat");
    p.lowGainDb = getF("low");
    p.highGainDb = getF("high");
    p.eqOn = getB("eq");
    p.outputDb = getF("output");
    p.phase = getB("phase");
    pre_.setParams(p);
    pre_.processBlock(outL, outR, n);

    // --- Master fader
    const float master = ssl4000::dbToLin(getF("master"));
    for (int i = 0; i < n; ++i) {
        outL[i] = ssl4000::clampf(outL[i] * master, -2.0f, 2.0f);
        outR[i] = ssl4000::clampf(outR[i] * master, -2.0f, 2.0f);
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new EaSkiB50PreProcessor();
}
