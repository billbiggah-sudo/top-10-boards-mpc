#pragma once
// Neve8078Warm — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/Neve8078Warm/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"
#include "ColorComp.h"


class Neve8078WarmProcessor : public BoardsProcessor {
public:
    Neve8078WarmProcessor();
    float getStripGrDb() const override;
    float getMaxGrDb() const override;
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    ssl4000::ChannelStrip strip_;
    top10::Eqp eqp_;
    neve8078::ColorComp color_;
    top10::Maximizer max_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Neve8078WarmProcessor)
};
