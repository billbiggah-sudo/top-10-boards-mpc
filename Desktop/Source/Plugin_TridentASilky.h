#pragma once
// TridentASilky — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/TridentASilky/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"



class TridentASilkyProcessor : public BoardsProcessor {
public:
    TridentASilkyProcessor();
    float getStripGrDb() const override;
    float getMaxGrDb() const override;
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    top10::Eqp eqp_;
    ssl4000::ChannelStrip strip_;
    top10::Enhancer enh_;
    top10::Maximizer max_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TridentASilkyProcessor)
};
