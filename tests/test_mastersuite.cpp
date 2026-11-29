// test_mastersuite.cpp — standalone g++ checks for the MasterSuite chain
//   g++ -O2 -std=c++17 -IDSP -IMPC/plugins/MasterSuite/src tests/test_mastersuite.cpp -o /tmp/test_mastersuite
//   /tmp/test_mastersuite
// Checks: silence, finite output, EQ moves the spectrum the right way,
// compressor reduces gain above threshold, exciter adds harmonics, imager
// widens the side signal, maximizer never exceeds the ceiling, dither
// toggle does not change level.
// SPDX-License-Identifier: MIT
#include "MasterSuiteDsp.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <vector>

static int failures = 0;
#define CHECK(cond, msg) do { \
    if (cond) { printf("PASS %s\n", msg); } \
    else { printf("FAIL %s\n", msg); ++failures; } \
} while (0)

static constexpr int SR = 44100;

static std::vector<float> sine(float freq, float amp, int n) {
    std::vector<float> b(n);
    for (int i = 0; i < n; ++i)
        b[i] = amp * std::sin(2.0f * 3.14159265f * freq * (float)i / SR);
    return b;
}
static double rmsTail(const std::vector<float>& b) {
    double s = 0;
    size_t from = b.size() / 2;
    for (size_t i = from; i < b.size(); ++i) s += (double)b[i] * b[i];
    return std::sqrt(s / (b.size() - from));
}
static float peakTail(const std::vector<float>& b) {
    float m = 0;
    for (size_t i = b.size() / 2; i < b.size(); ++i) m = std::max(m, std::abs(b[i]));
    return m;
}
static bool finiteVec(const std::vector<float>& b) {
    for (float x : b) if (!std::isfinite(x)) return false;
    return true;
}
// Goertzel magnitude at one frequency (tail half only).
static double goertzel(const std::vector<float>& b, float freq) {
    const double w = 2.0 * 3.141592653589793 * freq / SR;
    const double c = 2.0 * std::cos(w);
    double s1 = 0, s2 = 0;
    for (size_t i = b.size() / 2; i < b.size(); ++i) {
        double s = (double)b[i] + c * s1 - s2;
        s2 = s1; s1 = s;
    }
    const double n = (double)(b.size() - b.size() / 2);
    return std::sqrt(s1 * s1 + s2 * s2 - c * s1 * s2) * 2.0 / n;
}
// Run the chain on stereo buffers; returns L output.
static std::vector<float> run(const std::vector<float>& inL, const std::vector<float>& inR,
                              const mastersuite::MasterParams& p) {
    mastersuite::MasterChain ch;
    ch.prepare(SR);
    std::vector<float> l = inL, r = inR;
    ch.setParams(p);
    ch.processBlock(l.data(), r.data(), (int)l.size());
    return l;
}

int main() {
    const int N = SR; // 1 second
    mastersuite::MasterParams base; // flat, comp threshold -18, maximizer -6/-1

    // 1. Silence in = silence out, finite.
    {
        std::vector<float> z(N, 0.0f);
        auto out = run(z, z, base);
        double peak = 0;
        for (float x : out) peak = std::max(peak, (double)std::abs(x));
        CHECK(peak == 0.0, "silence in = silence out");
        CHECK(finiteVec(out), "silence output finite");
    }
    // 2. Loud noise stays finite and bounded.
    {
        std::vector<float> n(N);
        uint32_t s = 0xabcdef;
        for (int i = 0; i < N; ++i) {
            s = s * 1664525u + 1013904223u;
            n[i] = 2.0f * ((float)(s >> 9) / 8388608.0f - 1.0f);
        }
        auto out = run(n, n, base);
        CHECK(finiteVec(out), "loud noise output finite");
        CHECK(peakTail(out) <= 1.0f, "loud noise peak within ceiling range");
    }
    // 3. EQ: LF +12 boosts 60 Hz, HF +12 boosts 12 kHz, HPF cuts 30 Hz.
    // (Neutral dynamics/maximizer here — the boost must not be eaten
    //  by the comp or limiter before we measure it.)
    {
        mastersuite::MasterParams eqbase = base;
        eqbase.dynThr = 0.0f; eqbase.dynRatio = 1.0f;
        eqbase.maxThr = 0.0f; eqbase.maxCeil = 0.0f;
        auto in60 = sine(60, 0.5f, N);
        auto flat = run(in60, in60, eqbase);
        mastersuite::MasterParams p = eqbase; p.lfGainDb = 12.0f;
        auto boosted = run(in60, in60, p);
        CHECK(rmsTail(boosted) > rmsTail(flat) * 1.8, "LF shelf +12 boosts 60 Hz");
        auto in12k = sine(12000, 0.5f, N);
        auto flat12 = run(in12k, in12k, eqbase);
        p = eqbase; p.hfGainDb = 12.0f;
        auto boosted12 = run(in12k, in12k, p);
        CHECK(rmsTail(boosted12) > rmsTail(flat12) * 1.8, "HF shelf +12 boosts 12 kHz");
        auto in30 = sine(30, 0.5f, N);
        p = eqbase; p.hpfFreq = 120.0f;
        auto hped = run(in30, in30, p);
        CHECK(rmsTail(hped) < rmsTail(flat) * 0.5, "HPF 120 Hz cuts 30 Hz");
    }
    // 4. Compressor reduces gain above threshold.
    {
        auto in = sine(440, 0.9f, N); // -0.9 dBFS, above -18 dB threshold
        mastersuite::MasterParams hot = base; hot.dynThr = -40.0f; hot.dynRatio = 10.0f;
        mastersuite::MasterParams mild = base; mild.dynThr = 0.0f; mild.dynRatio = 1.0f;
        auto outHot = run(in, in, hot);
        auto outMild = run(in, in, mild);
        CHECK(rmsTail(outHot) < rmsTail(outMild) * 0.7, "dynamics comp reduces loud signal");
    }
    // 5. Exciter adds harmonics (2nd harmonic of 1 kHz grows).
    {
        auto in = sine(1000, 0.4f, N);
        auto dry = run(in, in, base);
        mastersuite::MasterParams p = base; p.exciterAmt = 1.0f; p.exciterMode = 1; // Tube
        auto wet = run(in, in, p);
        double h2dry = goertzel(dry, 2000);
        double h2wet = goertzel(wet, 2000);
        CHECK(h2wet > h2dry * 3.0, "exciter Tube adds 2nd harmonic");
        CHECK(finiteVec(wet), "exciter output finite");
    }
    // 6. Imager widens the side signal; width 0 collapses pure side to nothing.
    {
        auto s = sine(1000, 0.5f, N);
        std::vector<float> neg = s;
        for (float& x : neg) x = -x; // pure side: L = -R
        mastersuite::MasterParams wide = base; wide.width = 2.0f; wide.lfMonoFreq = 0.0f;
        mastersuite::MasterParams narrow = base; narrow.width = 0.0f; narrow.lfMonoFreq = 0.0f;
        auto outWide = run(s, neg, wide);
        auto outNarrow = run(s, neg, narrow);
        CHECK(rmsTail(outWide) > rmsTail(outNarrow) * 3.0, "imager width widens side signal");
        CHECK(rmsTail(outNarrow) < 0.01, "imager width 0 collapses pure side");
    }
    // 7. Maximizer never exceeds the ceiling.
    {
        std::vector<float> n(N);
        uint32_t s = 0x13579bdf;
        for (int i = 0; i < N; ++i) {
            s = s * 1664525u + 1013904223u;
            n[i] = 1.8f * ((float)(s >> 9) / 8388608.0f - 1.0f);
        }
        mastersuite::MasterParams p = base; p.maxThr = -6.0f; p.maxCeil = -1.0f;
        auto out = run(n, n, p);
        const float ceilLin = std::pow(10.0f, -1.0f / 20.0f);
        CHECK(peakTail(out) <= ceilLin * 1.01f, "maximizer peak never exceeds ceiling");
    }
    // 8. Dither toggle does not change level.
    {
        auto in = sine(440, 0.5f, N);
        auto dry = run(in, in, base);
        mastersuite::MasterParams p = base; p.dither = true;
        auto dith = run(in, in, p);
        double ratio = rmsTail(dith) / rmsTail(dry);
        CHECK(ratio > 0.95 && ratio < 1.05, "dither toggle does not change level");
        CHECK(finiteVec(dith), "dither output finite");
    }
    // 9. Bypass-equivalent flat chain passes audio near unity (sanity).
    {
        auto in = sine(440, 0.5f, N);
        mastersuite::MasterParams p = base;
        p.dynThr = 0.0f; p.dynRatio = 1.0f; p.maxThr = 0.0f; p.maxCeil = 0.0f;
        auto out = run(in, in, p);
        double ratio = rmsTail(out) / rmsTail(in);
        CHECK(ratio > 0.8 && ratio < 1.25, "flat chain passes audio near unity");
    }

    printf(failures == 0 ? "ALL PASS — MasterSuite chain runs clean\n"
                         : "%d FAILURES\n", failures);
    return failures == 0 ? 0 : 1;
}
