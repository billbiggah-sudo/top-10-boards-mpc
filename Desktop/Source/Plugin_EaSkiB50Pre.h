#pragma once
// EaSkiB50Pre — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/EaSkiB50Pre/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"
#include "B50Preamp.h"


class EaSkiB50PreProcessor : public BoardsProcessor {
public:
    EaSkiB50PreProcessor();
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    b50::B50Preamp pre_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EaSkiB50PreProcessor)
};
