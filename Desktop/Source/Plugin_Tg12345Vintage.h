#pragma once
// Tg12345Vintage — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/Tg12345Vintage/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"


struct ColorComp {
    void prepare(double sr) { bus_.prepare(sr); }
    void reset() { bus_.reset(); }
    float getGainReductionDb() const { return bus_.getGainReductionDb(); }
    void processBlock(float* l, float* r, int n, float drive,
                      const ssl4000::BusCompParams& bp) {
        const float d = 1.0f + drive * 3.0f;
        const float norm = ssl4000::fastTanh(d);
        if (drive > 0.001f) {
            for (int i = 0; i < n; ++i) {
                l[i] = ssl4000::fastTanh(l[i] * d) / norm;
                r[i] = ssl4000::fastTanh(r[i] * d) / norm;
            }
        }
        bus_.setParams(bp);
        bus_.processBlock(l, r, n);
    }
private:
    ssl4000::BusCompressor bus_;
};
class Tg12345VintageProcessor : public BoardsProcessor {
public:
    Tg12345VintageProcessor();
    float getStripGrDb() const override;
    float getMaxGrDb() const override;
    float getBusGrDb() const override;
protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
    top10::Tape tape_;
    ssl4000::ChannelStrip strip_;
    ColorComp color_;
    top10::Maximizer max_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Tg12345VintageProcessor)
};
