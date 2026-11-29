#pragma once
// Rnd5088Punch — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/Rnd5088Punch/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"



class Rnd5088PunchProcessor : public BoardsProcessor {
public:
    Rnd5088PunchProcessor();
    float getStripGrDb() const override;
    float getMaxGrDb() const override;
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    top10::FilterBank bank_;
    ssl4000::ChannelStrip strip_;
    top10::Enhancer enh_;
    top10::Maximizer max_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Rnd5088PunchProcessor)
};
