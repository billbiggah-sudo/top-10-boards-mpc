#pragma once
// Ssl4000GMaster — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/Ssl4000GMaster/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"



class Ssl4000GMasterProcessor : public BoardsProcessor {
public:
    Ssl4000GMasterProcessor();
    float getStripGrDb() const override;
    float getBusGrDb() const override;
    float getMaxGrDb() const override;
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    ssl4000::ChannelStrip strip_;
    ssl4000::BusCompressor bus_;
    top10::Eq4 para_;
    top10::Maximizer max_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Ssl4000GMasterProcessor)
};
