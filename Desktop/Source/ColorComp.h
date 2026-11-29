// ColorComp.h — local stage for Neve8078Warm only (not in shared DSP/).
// The shared DSP core has no "Color Compressor" stage, so it is built
// here from existing blocks: a tanh colour drive (fastTanh, no std::tanh
// per sample) in front of the shared SSL-style BusCompressor.
// Preset values (Top 10 Boards #2, Slot 3): drive 0.30, bus comp
// threshold -14 dB, ratio 2:1, attack 80 ms, release 180 ms.
// Header-only, C++17, no allocation / locks / logging / I/O in process.
#pragma once
#include "Ssl4000ConsoleDsp.h"

namespace neve8078 {

class ColorComp {
public:
    void prepare(double sr) { bus_.prepare(sr); }
    void reset() { bus_.reset(); }
    void setDrive(float d) { drive_ = ssl4000::clampf(d, 0.0f, 1.0f); }
    void setBusComp(const ssl4000::BusCompParams& p) { bus_.setParams(p); }
    void setOn(bool on) { on_ = on; }
    void processBlock(float* l, float* r, int n) {
        if (!on_) return;
        const float d = 1.0f + drive_ * 3.0f;
        const float norm = ssl4000::fastTanh(d);
        if (drive_ > 0.001f) {
            for (int i = 0; i < n; ++i) {
                l[i] = ssl4000::fastTanh(l[i] * d) / norm;
                r[i] = ssl4000::fastTanh(r[i] * d) / norm;
            }
        }
        bus_.processBlock(l, r, n);
    }
private:
    ssl4000::BusCompressor bus_;
    float drive_ = 0.30f;
    bool on_ = true;
};

} // namespace neve8078
