// test_b50.cpp — standalone g++ checks for the EA-SKI B-50-style preamp stage
//   g++ -O2 -std=c++17 -IDSP -IMPC/plugins/EaSkiB50Pre/src tests/test_b50.cpp -o /tmp/test_b50
//   /tmp/test_b50
// Checks: silence, finite output, gain drives saturation, EQ moves the
// spectrum the right way, PHAT boosts lows, Z Lo darkens highs,
// phase invert flips polarity, pad drops 10 dB.
// SPDX-License-Identifier: MIT
#include "B50Preamp.h"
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

static std::vector<float> sine(float freq, float amp, int n, float phase0 = 0.0f) {
    std::vector<float> b(n);
    for (int i = 0; i < n; ++i)
        b[i] = amp * std::sin(2.0f * 3.14159265f * freq * (float)i / SR + phase0);
    return b;
}
static std::vector<float> noiseBurst(int n) {
    std::vector<float> b(n);
    uint32_t s = 0x12345678;
    for (int i = 0; i < n; ++i) {
        s = s * 1664525u + 1013904223u;
        b[i] = (float)((s >> 9) & 0xFFFFFF) / 8388608.0f - 1.0f;
    }
    return b;
}
// Run the preamp on a mono buffer (L=R) and return the L output.
static std::vector<float> run(const std::vector<float>& in, const b50::B50Params& p) {
    b50::B50Preamp pre;
    pre.prepare(SR);
    std::vector<float> l = in, r = in;
    pre.setParams(p);
    pre.processBlock(l.data(), r.data(), (int)l.size());
    return l;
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

int main() {
    const int N = SR; // 1 second
    b50::B50Params base; // defaults: gain 30, EQ on flat, Z Hi, PHAT off

    // 1. silence in = silence out
    {
        std::vector<float> z(N, 0.0f);
        auto o = run(z, base);
        double s = 0;
        for (float v : o) s += std::abs((double)v);
        CHECK(s == 0.0, "silence in = silence out");
    }
    // 2. finite output on noise, all params exercised
    {
        auto in = noiseBurst(N);
        b50::B50Params p;
        p.gainDb = 60.0f; p.lowGainDb = 15.0f; p.highGainDb = 15.0f;
        p.phat = true; p.outputDb = 12.0f; p.pad = true; p.zHi = false; p.phase = true;
        auto o = run(in, p);
        bool fin = true;
        for (float v : o) if (!std::isfinite(v)) fin = false;
        CHECK(fin, "noise through every stage stays finite");
    }
    // 3. gain 0 = clean unity (sine 0.5 @ 1 kHz)
    {
        auto in = sine(1000.0f, 0.5f, N);
        b50::B50Params p;
        p.gainDb = 0.0f; p.eqOn = false;
        auto o = run(in, p);
        double r = rmsTail(o) / rmsTail(in);
        CHECK(r > 0.95 && r < 1.05, "gain 0 is clean unity (ratio ~1)");
    }
    // 4. gain drives saturation: louder, flatter crest, never blows up
    {
        auto in = sine(1000.0f, 0.5f, N);
        b50::B50Params clean;
        clean.gainDb = 0.0f; clean.eqOn = false;
        b50::B50Params hot;
        hot.gainDb = 60.0f; hot.eqOn = false;
        auto oClean = run(in, clean);
        auto oHot = run(in, hot);
        double crestClean = peakTail(oClean) / rmsTail(oClean);
        double crestHot = peakTail(oHot) / rmsTail(oHot);
        CHECK(rmsTail(oHot) > rmsTail(oClean), "gain 60 is louder than gain 0");
        CHECK(crestHot < crestClean * 0.9, "gain 60 flattens the crest (saturation)");
        CHECK(peakTail(oHot) < 1.05f, "gain 60 stays at/below full scale (no blow-up)");
    }
    // 5. LOW shelf +15 dB lifts 50 Hz
    {
        auto in = sine(50.0f, 0.3f, N);
        b50::B50Params flat;
        flat.gainDb = 0.0f;
        b50::B50Params boost = flat;
        boost.lowGainDb = 15.0f;
        double r = rmsTail(run(in, boost)) / rmsTail(run(in, flat));
        CHECK(r > 2.0, "LOW +15 dB lifts 50 Hz (ratio > 2)");
    }
    // 6. HIGH shelf +15 dB lifts 12 kHz
    {
        auto in = sine(12000.0f, 0.3f, N);
        b50::B50Params flat;
        flat.gainDb = 0.0f;
        b50::B50Params boost = flat;
        boost.highGainDb = 15.0f;
        double r = rmsTail(run(in, boost)) / rmsTail(run(in, flat));
        CHECK(r > 2.0, "HIGH +15 dB lifts 12 kHz (ratio > 2)");
    }
    // 7. EQ off = no EQ lift
    {
        auto in = sine(50.0f, 0.3f, N);
        b50::B50Params p;
        p.gainDb = 0.0f; p.lowGainDb = 15.0f; p.eqOn = false;
        auto o = run(in, p);
        double r = rmsTail(o) / rmsTail(in);
        CHECK(r > 0.95 && r < 1.05, "EQ off ignores the LOW knob");
    }
    // 8. PHAT boosts lows
    {
        auto in = sine(80.0f, 0.3f, N);
        b50::B50Params off;
        off.gainDb = 0.0f;
        b50::B50Params on = off;
        on.phat = true;
        double r = rmsTail(run(in, on)) / rmsTail(run(in, off));
        CHECK(r > 1.2, "PHAT lifts 80 Hz (ratio > 1.2)");
    }
    // 9. Z Lo darkens highs vs Z Hi
    {
        auto in = sine(14000.0f, 0.3f, N);
        b50::B50Params hi;
        hi.gainDb = 0.0f; hi.zHi = true;
        b50::B50Params lo = hi;
        lo.zHi = false;
        double r = rmsTail(run(in, lo)) / rmsTail(run(in, hi));
        CHECK(r < 0.85, "Z Lo rolls off 14 kHz vs Z Hi (ratio < 0.85)");
    }
    // 10. phase invert flips polarity
    {
        auto in = sine(1000.0f, 0.5f, N);
        b50::B50Params p;
        p.gainDb = 0.0f; p.eqOn = false; p.phase = true;
        auto o = run(in, p);
        double err = 0, ref = 0;
        for (size_t i = N / 2; i < in.size(); ++i) {
            err += (o[i] + in[i]) * (o[i] + in[i]);
            ref += in[i] * in[i];
        }
        CHECK(std::sqrt(err / ref) < 0.01, "phase invert flips polarity");
    }
    // 11. pad drops 10 dB
    {
        auto in = sine(1000.0f, 0.5f, N);
        b50::B50Params off;
        off.gainDb = 0.0f; off.eqOn = false;
        b50::B50Params on = off;
        on.pad = true;
        double r = rmsTail(run(in, on)) / rmsTail(run(in, off));
        CHECK(r > 0.28 && r < 0.35, "pad drops ~10 dB (ratio ~0.316)");
    }

    if (failures == 0) printf("ALL PASS — B-50 preamp stage runs clean\n");
    else printf("%d FAILURES\n", failures);
    return failures == 0 ? 0 : 1;
}
