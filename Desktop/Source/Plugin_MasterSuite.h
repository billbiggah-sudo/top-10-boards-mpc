#pragma once
// MasterSuite — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/MasterSuite/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"
#include "MasterSuiteDsp.h"


class MasterSuiteProcessor : public BoardsProcessor {
public:
    MasterSuiteProcessor();
    float getDynGrDb() const override;
    float getMaxGrDb() const override;
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    mastersuite::MasterChain chain_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MasterSuiteProcessor)
};
