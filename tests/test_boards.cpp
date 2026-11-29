// test_boards.cpp — standalone checks for Top10BoardsDsp.h (shared stages)
// No JUCE / SDK needed. Compile and run:
//   g++ -std=c++17 -O2 -I ../DSP test_boards.cpp -o test_boards && ./test_boards
// Per-board end-to-end chain behaviour is verified by host_sim on the real
// built plugin (see the plugin's own checks); this file proves the shared
// stages are silent-clean, finite and do what their knobs say.
#include "../DSP/Top10BoardsDsp.h"
#include <cstdio>
#include <cmath>
#include <vector>

static int failures = 0;
static void check(const char* name, bool ok) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok) ++failures;
}
static double rms(const std::vector<float>& v) {
    double s = 0; for (float x : v) s += (double)x * x;
    return std::sqrt(s / v.size());
}
static float peak(const std::vector<float>& v) {
    float p = 0; for (float x : v) p = std::max(p, std::abs(x));
    return p;
}
static bool finite(const std::vector<float>& v) {
    for (float x : v) if (!std::isfinite(x)) return false;
    return true;
}
static std::vector<float> sine(int n, float freq, float amp, double sr = 48000.0) {
    std::vector<float> v(n);
    for (int i = 0; i < n; ++i) v[i] = amp * std::sin(2 * float(M_PI) * freq * (i / (float)sr));
    return v;
}
static std::vector<float> noiseBurst(int n, float amp) {
    std::vector<float> v(n);
    unsigned s = 12345;
    for (int i = 0; i < n; ++i) {
        s = s * 1664525u + 1013904223u;
        v[i] = amp * ((float)(s >> 8) / 8388608.0f - 1.0f);
    }
    return v;
}

int main() {
    const int N = 48000;
    const double SR = 48000.0;

    // 1. Eq4: silence in = silence out; +6 dB shelf actually boosts
    {
        top10::Eq4 eq; eq.prepare(SR);
        top10::Eq4Params p; p.hsGainDb = 6.0f; p.hsFreq = 8000.0f; eq.setParams(p);
        std::vector<float> z(N, 0.0f), L = z, R = z;
        eq.processBlock(L.data(), R.data(), N);
        check("Eq4 silence in = silence out", rms(L) < 1e-6);
        auto s = sine(N, 12000, 0.5f);
        L = s; R = s; eq.reset(); eq.processBlock(L.data(), R.data(), N);
        check("Eq4 +6 dB HF shelf boosts 12 kHz", rms(L) > rms(s) * 1.5 && finite(L));
    }
    // 2. Eqp: silence clean; warmth adds harmonics without blowing up
    {
        top10::Eqp eq; eq.prepare(SR);
        top10::EqpParams p; p.lowGainDb = 1.0f; p.highGainDb = 1.0f; p.warmth = 0.3f;
        eq.setParams(p);
        std::vector<float> z(N, 0.0f), L = z, R = z;
        eq.processBlock(L.data(), R.data(), N);
        check("Eqp silence in = silence out", rms(L) < 1e-6);
        auto s = sine(N, 440, 0.5f);
        L = s; R = s; eq.reset(); eq.processBlock(L.data(), R.data(), N);
        check("Eqp warmth stays finite and bounded", finite(L) && peak(L) < 1.5f);
    }
    // 3. Clipper: loud signal gets peak-limited, quiet passes
    {
        top10::Clipper cl; cl.prepare(SR);
        top10::ClipperParams p; p.drive = 0.5f; p.mix = 1.0f; cl.setParams(p);
        auto loud = sine(N, 440, 1.5f);
        std::vector<float> L = loud, R = loud;
        cl.processBlock(L.data(), R.data(), N);
        check("Clipper tames 1.5 peaks", peak(L) < 1.2f && finite(L));
        auto quiet = sine(N, 440, 0.1f);
        L = quiet; R = quiet; cl.reset(); cl.processBlock(L.data(), R.data(), N);
        check("Clipper leaves quiet signal near-untouched", rms(L) > rms(quiet) * 0.8);
    }
    // 4. Tape: silence clean, mix 0 = dry passthrough
    {
        top10::Tape tp; tp.prepare(SR);
        top10::TapeParams p; p.drive = 0.5f; p.mix = 0.0f; tp.setParams(p);
        auto s = sine(N, 440, 0.5f);
        std::vector<float> L = s, R = s;
        tp.processBlock(L.data(), R.data(), N);
        check("Tape mix 0 = dry passthrough", std::abs(rms(L) - rms(s)) < 1e-4);
        p.mix = 0.5f; tp.setParams(p); tp.reset();
        L = s; R = s; tp.processBlock(L.data(), R.data(), N);
        check("Tape mix 0.5 stays finite", finite(L) && peak(L) < 1.2f);
    }
    // 5. Width: width 1 = passthrough; width 2 widens; LF mono centres bass
    {
        top10::Width w; w.prepare(SR);
        top10::WidthParams p; p.width = 1.0f; w.setParams(p);
        auto s = sine(N, 440, 0.5f);
        std::vector<float> L = s, R = s;
        w.processBlock(L.data(), R.data(), N);
        check("Width 1.0 = passthrough", std::abs(rms(L) - rms(s)) < 1e-4);
        // Out-of-phase sides: width 2 should double the difference.
        std::vector<float> L2(N), R2(N);
        for (int i = 0; i < N; ++i) { L2[i] = 0.5f; R2[i] = -0.5f; }
        p.width = 2.0f; w.setParams(p); w.reset();
        w.processBlock(L2.data(), R2.data(), N);
        check("Width 2.0 doubles side", std::abs(L2[100] - 1.0f) < 0.01f && finite(L2));
        // LF mono: hard-panned 60 Hz sine becomes centred.
        // A gentle 1-pole fold does not brickwall — the LP's phase lag
        // leaves a residual, so the honest property is a big shrink of
        // the L/R gap (measured ~3x), not total mono.
        top10::Width w2; w2.prepare(SR);
        top10::WidthParams p2; p2.width = 1.0f; p2.lfMonoFreq = 80.0f; w2.setParams(p2);
        auto low = sine(N, 60, 0.5f);
        std::vector<float> Lp = low, Rp(N, 0.0f);
        double diffBefore = std::abs(rms(Lp) - rms(Rp));
        w2.processBlock(Lp.data(), Rp.data(), N);
        double diffAfter = std::abs(rms(Lp) - rms(Rp));
        std::printf("  LF mono L/R gap: %.4f -> %.4f\n", diffBefore, diffAfter);
        check("LF mono folds 60 Hz toward centre", diffAfter < diffBefore * 0.4 && finite(Lp));
    }
    // 6. Enhancer: silence clean; air boosts highs
    {
        top10::Enhancer en; en.prepare(SR);
        top10::EnhancerParams p; p.sub = 0.25f; p.air = 0.5f; p.glue = 0.0f; p.sideMix = 0.0f;
        en.setParams(p);
        std::vector<float> z(N, 0.0f), L = z, R = z;
        en.processBlock(L.data(), R.data(), N);
        check("Enhancer silence in = silence out", rms(L) < 1e-6);
        auto s = sine(N, 8000, 0.5f);
        L = s; R = s; en.reset(); en.processBlock(L.data(), R.data(), N);
        check("Enhancer air lifts 8 kHz", rms(L) > rms(s) && finite(L));
    }
    // 7. Maximizer: loud signal limited to ceiling, quiet passes, silence clean
    {
        top10::Maximizer mx; mx.prepare(SR);
        top10::MaximizerParams p; p.thresholdDb = -6.0f; p.ceilingDb = -1.0f;
        p.lookaheadMs = 5.0f; p.softKnee = true; p.releaseMs = 316.0f; p.lfMonoFreq = 80.0f;
        mx.setParams(p);
        std::vector<float> z(N, 0.0f), L = z, R = z;
        mx.processBlock(L.data(), R.data(), N);
        check("Maximizer silence in = silence out", rms(L) < 1e-6);
        auto loud = sine(N, 440, 1.2f);
        L = loud; R = loud; mx.reset(); mx.processBlock(L.data(), R.data(), N);
        // Last 0.5 s (after the lookahead has flushed) must sit at/below ceiling.
        std::vector<float> tail(L.begin() + N / 2, L.end());
        check("Maximizer holds loud signal at/below -1 dBFS ceiling",
              peak(tail) <= 0.9f && peak(tail) > 0.5f && finite(L));
        check("Maximizer reports gain reduction on loud signal", mx.getGainReductionDb() < -0.5f);
        auto quiet = sine(N, 440, 0.1f);
        L = quiet; R = quiet; mx.reset(); mx.processBlock(L.data(), R.data(), N);
        std::vector<float> qtail(L.begin() + N / 2, L.end());
        check("Maximizer leaves quiet signal alone", std::abs(rms(qtail) - rms(quiet)) < 0.01);
    }
    // 8. FilterBank: silence clean; bands sum back to ~unity
    {
        top10::FilterBank fb; fb.prepare(SR);
        top10::FilterBankParams p; fb.setParams(p);
        std::vector<float> z(N, 0.0f), L = z, R = z;
        fb.processBlock(L.data(), R.data(), N);
        check("FilterBank silence in = silence out", rms(L) < 1e-6);
        auto s = sine(N, 440, 0.5f);
        L = s; R = s; fb.reset(); fb.processBlock(L.data(), R.data(), N);
        std::vector<float> tail(L.begin() + N / 2, L.end());
        check("FilterBank sums back near unity", rms(tail) > rms(s) * 0.8 && rms(tail) < rms(s) * 1.2 && finite(L));
    }
    // 9. Full #1-style chain (strip + bus comp + para EQ + maximizer):
    //    silence clean, loud 808-ish signal limited, no NaN/Inf anywhere.
    {
        ssl4000::ChannelStrip strip; strip.prepare(SR);
        ssl4000::Params sp;
        sp.drive = 0.0f; sp.inputTrimDb = 0.0f;
        sp.hpfOn = true; sp.hpfFreq = 30.0f; sp.lpfOn = false;
        sp.eqOn = true; sp.lfGainDb = 1.5f; sp.lfFreq = 100.0f;
        sp.lmfGainDb = -1.0f; sp.lmfFreq = 300.0f;
        sp.hmfGainDb = 0.0f; sp.hfGainDb = 1.0f; sp.hfFreq = 12000.0f;
        sp.gateOn = false; sp.compOn = true; sp.compThresholdDb = -18.0f;
        sp.compRatio = 2.0f; sp.compAttackMs = 10.0f; sp.compReleaseMs = 300.0f;
        strip.setParams(sp);
        ssl4000::BusCompressor bus; bus.prepare(SR);
        ssl4000::BusCompParams bp; bp.on = true; bp.thresholdDb = -10.0f; bp.ratio = 2.0f;
        bp.attackMs = 30.0f; bp.autoRelease = true; bp.makeupDb = 0.0f; bus.setParams(bp);
        top10::Eq4 para; para.prepare(SR);
        top10::Eq4Params pp; pp.hpFreq = 30.0f; pp.b3GainDb = 0.5f; pp.b3Freq = 3000.0f;
        pp.hsGainDb = 1.0f; pp.hsFreq = 12000.0f; para.setParams(pp);
        top10::Maximizer mx; mx.prepare(SR);
        top10::MaximizerParams mp; mp.thresholdDb = -6.0f; mp.ceilingDb = -1.0f;
        mp.lookaheadMs = 5.0f; mp.softKnee = true; mp.releaseMs = 316.0f; mp.lfMonoFreq = 80.0f;
        mx.setParams(mp);
        std::vector<float> z(N, 0.0f), L = z, R = z;
        strip.processBlock(L.data(), R.data(), N);
        bus.processBlock(L.data(), R.data(), N);
        para.processBlock(L.data(), R.data(), N);
        mx.processBlock(L.data(), R.data(), N);
        check("#1 chain silence in = silence out", rms(L) < 1e-6);
        auto loud = noiseBurst(N, 0.9f);
        L = loud; R = loud;
        strip.reset(); bus.reset(); para.reset(); mx.reset();
        strip.processBlock(L.data(), R.data(), N);
        bus.processBlock(L.data(), R.data(), N);
        para.processBlock(L.data(), R.data(), N);
        mx.processBlock(L.data(), R.data(), N);
        std::vector<float> tail(L.begin() + N / 2, L.end());
        check("#1 chain limits loud noise to ceiling, finite",
              peak(tail) <= 0.9f && finite(L) && finite(R));
    }

    std::printf(failures == 0 ? "ALL PASS — Top 10 shared stages run clean\n" : "FAILURES: %d\n", failures);
    return failures == 0 ? 0 : 1;
}
