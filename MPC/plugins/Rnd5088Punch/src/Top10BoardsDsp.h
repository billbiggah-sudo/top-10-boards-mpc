// Top10BoardsDsp.h — shared DSP core for the Top 10 Boards MPC plugins
// Header-only, C++17, no JUCE / no MPC SDK dependency.
// Builds on the proven Ssl4000Dsp.h (ChannelStrip, Biquad, fastTanh) and
// Ssl4000ConsoleDsp.h (BusCompressor) from the Ssl4000Console repo:
// the per-board chains below are wired from those blocks plus the extra
// mastering stages in this file.
//
// Stages (all: prepare(sr), reset(), processBlock(L, R, n); no allocation,
// locks, logging or I/O in processBlock — see SDK AGENTS.md CPU rule):
//   Eq4        — 4-band visual EQ: HP + peak + peak + high shelf
//   Eqp        — Stereophonic-EQP-style tube EQ: HPF + low shelf +
//                low-mid atten + high-mid boost + high shelf + warmth
//   Clipper    — tanh soft clipper with drive / shape / mix / out level
//   Tape       — light tape saturation: tanh drive + gentle top roll-off + mix
//   Width      — mid/side width + LF mono (folds bass to centre)
//   Enhancer   — sub + air shelves, harmonics drive, glue comp, side mix
//   Maximizer  — lookahead peak limiter with soft/hard knee + LF mono
//   FilterBank — 3-band parallel tone shaper (LP / mid / HP) with pre-drive
//
// "In the style of" the named boards — original DSP, not 1:1 emulations,
// not official products of the console makers. SPDX-License-Identifier: MIT
#pragma once
#include "Ssl4000Dsp.h"
#include "Ssl4000ConsoleDsp.h"
#include <cmath>
#include <algorithm>
#include <vector>

namespace top10 {

using ssl4000::Biquad;
using ssl4000::BusCompressor;
using ssl4000::BusCompParams;
using ssl4000::ChannelStrip;
using ssl4000::Params;
using ssl4000::clampf;
using ssl4000::dbToLin;
using ssl4000::fastTanh;
using ssl4000::linToDb;

// 1-pole low-pass (for LF-mono side filtering)
struct OnePoleLP {
    float z = 0, a = 0;
    void set(float sr, float freq) {
        float rc = 1.0f / (2.0f * float(M_PI) * freq);
        float dt = 1.0f / sr;
        a = dt / (rc + dt);
    }
    float process(float x) { z += a * (x - z); return z; }
    void reset() { z = 0; }
};

// ---------------------------------------------------------------- Eq4: 4-band visual EQ
struct Eq4Params {
    float hpFreq = 30.0f;   // 0 = off, else 20..100 Hz
    float b2GainDb = 0.0f; float b2Freq = 120.0f;
    float b3GainDb = 0.0f; float b3Freq = 350.0f;
    float hsGainDb = 0.0f; float hsFreq = 12000.0f;
    float outDb = 0.0f;
};
class Eq4 {
public:
    void prepare(double sr) { sampleRate = (float)sr; reset(); update(); }
    void reset() { for (auto* b : all()) b->reset(); }
    void setParams(const Eq4Params& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        const float out = dbToLin(params.outDb);
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            if (params.hpFreq > 0.0f) { a = hp[0].process(a); b = hp[1].process(b); }
            a = hs[0].process(b3[0].process(b2[0].process(a)));
            b = hs[1].process(b3[1].process(b2[1].process(b)));
            l[i] = clampf(a * out, -2.0f, 2.0f);
            r[i] = clampf(b * out, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    Eq4Params params;
    Biquad hp[2], b2[2], b3[2], hs[2];
    std::vector<Biquad*> all() {
        return {&hp[0], &hp[1], &b2[0], &b2[1], &b3[0], &b3[1], &hs[0], &hs[1]};
    }
    void update() {
        for (int c = 0; c < 2; ++c) {
            hp[c].setHighPass(sampleRate, std::max(params.hpFreq, 20.0f), 0.7071f);
            b2[c].setPeaking(sampleRate, params.b2Freq, 1.0f, params.b2GainDb);
            b3[c].setPeaking(sampleRate, params.b3Freq, 1.0f, params.b3GainDb);
            hs[c].setHighShelf(sampleRate, params.hsFreq, 0.9f, params.hsGainDb);
        }
    }
};

// ---------------------------------------------------------------- Eqp: tube-style EQP
struct EqpParams {
    float hpFreq = 30.0f;   // 0 = off
    float lowGainDb = 0.0f; // 60 Hz shelf: boost minus atten, -6..+6
    float lowMidGainDb = 0.0f; // 250/300 Hz peak, usually atten
    float lowMidFreq = 250.0f;
    float highMidGainDb = 0.0f; // 2/3 kHz peak
    float highMidFreq = 2000.0f;
    float highGainDb = 0.0f; // 10/12 kHz shelf
    float highFreq = 10000.0f;
    float warmth = 0.0f;    // 0..1 tube warmth (tanh drive)
    float outDb = 0.0f;
};
class Eqp {
public:
    void prepare(double sr) { sampleRate = (float)sr; reset(); update(); }
    void reset() { for (auto* b : all()) b->reset(); }
    void setParams(const EqpParams& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        const float out = dbToLin(params.outDb);
        const float w = params.warmth;
        const float d = 1.0f + w * 2.0f;
        const float norm = fastTanh(d);
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            if (w > 0.001f) {
                a = fastTanh(a * d) / norm;
                b = fastTanh(b * d) / norm;
            }
            if (params.hpFreq > 0.0f) { a = hp[0].process(a); b = hp[1].process(b); }
            a = hi[0].process(hm[0].process(lm[0].process(lo[0].process(a))));
            b = hi[1].process(hm[1].process(lm[1].process(lo[1].process(b))));
            l[i] = clampf(a * out, -2.0f, 2.0f);
            r[i] = clampf(b * out, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    EqpParams params;
    Biquad hp[2], lo[2], lm[2], hm[2], hi[2];
    std::vector<Biquad*> all() {
        return {&hp[0], &hp[1], &lo[0], &lo[1], &lm[0], &lm[1],
                &hm[0], &hm[1], &hi[0], &hi[1]};
    }
    void update() {
        for (int c = 0; c < 2; ++c) {
            hp[c].setHighPass(sampleRate, std::max(params.hpFreq, 20.0f), 0.7071f);
            lo[c].setLowShelf(sampleRate, 60.0f, 0.9f, params.lowGainDb);
            lm[c].setPeaking(sampleRate, params.lowMidFreq, 1.0f, params.lowMidGainDb);
            hm[c].setPeaking(sampleRate, params.highMidFreq, 1.0f, params.highMidGainDb);
            hi[c].setHighShelf(sampleRate, params.highFreq, 0.9f, params.highGainDb);
        }
    }
};

// ---------------------------------------------------------------- Clipper: tanh soft clipper
struct ClipperParams {
    float drive = 0.15f; // 0..1
    float shape = 0.0f;  // 0 smooth .. 1 harder (more drive, less rounding)
    float mix = 1.0f;    // 0..1 dry/wet
    float outDb = 0.0f;
};
class Clipper {
public:
    void prepare(double) {}
    void reset() {}
    void setParams(const ClipperParams& p) { params = p; }
    void processBlock(float* l, float* r, int n) {
        const float d = 1.0f + params.drive * (3.0f + params.shape * 3.0f);
        const float norm = fastTanh(d);
        const float out = dbToLin(params.outDb);
        const float mix = clampf(params.mix, 0.0f, 1.0f);
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            float wa = fastTanh(a * d) / norm;
            float wb = fastTanh(b * d) / norm;
            l[i] = clampf((a * (1.0f - mix) + wa * mix) * out, -2.0f, 2.0f);
            r[i] = clampf((b * (1.0f - mix) + wb * mix) * out, -2.0f, 2.0f);
        }
    }
private:
    ClipperParams params;
};

// ---------------------------------------------------------------- Tape: light tape saturation
struct TapeParams {
    float drive = 0.25f; // 0..1 saturation amount
    float mix = 0.25f;   // 0..1 dry/wet
    float outDb = 0.0f;
};
class Tape {
public:
    void prepare(double sr) { sampleRate = (float)sr; reset(); update(); }
    void reset() { for (auto* b : all()) b->reset(); }
    void setParams(const TapeParams& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        const float d = 1.0f + params.drive * 2.0f;
        const float norm = fastTanh(d);
        const float out = dbToLin(params.outDb);
        const float mix = clampf(params.mix, 0.0f, 1.0f);
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            float wa = fastTanh(lp[0].process(a * d)) / norm;
            float wb = fastTanh(lp[1].process(b * d)) / norm;
            l[i] = clampf((a * (1.0f - mix) + wa * mix) * out, -2.0f, 2.0f);
            r[i] = clampf((b * (1.0f - mix) + wb * mix) * out, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    TapeParams params;
    Biquad lp[2];
    std::vector<Biquad*> all() { return {&lp[0], &lp[1]}; }
    void update() {
        for (int c = 0; c < 2; ++c) lp[c].setLowPass(sampleRate, 16000.0f, 0.7071f);
    }
};

// ---------------------------------------------------------------- Width: M/S width + LF mono
struct WidthParams {
    float width = 1.0f;     // 0..2, 1 = unchanged
    float lfMonoFreq = 0.0f; // 0 = off, else fold side below this freq to centre
};
class Width {
public:
    void prepare(double sr) { sampleRate = (float)sr; reset(); update(); }
    void reset() { sideLp[0].reset(); sideLp[1].reset(); }
    void setParams(const WidthParams& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        for (int i = 0; i < n; ++i) {
            float mid = (l[i] + r[i]) * 0.5f;
            float side = (l[i] - r[i]) * 0.5f;
            side *= params.width;
            if (params.lfMonoFreq > 0.0f) {
                // Remove the low part of the side signal: bass stays centred.
                float sideLow = sideLp[0].process(side);
                side -= sideLow;
            }
            l[i] = clampf(mid + side, -2.0f, 2.0f);
            r[i] = clampf(mid - side, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    WidthParams params;
    OnePoleLP sideLp[2];
    void update() {
        for (int c = 0; c < 2; ++c)
            sideLp[c].set(sampleRate, std::max(params.lfMonoFreq, 20.0f));
    }
};

// ---------------------------------------------------------------- Enhancer: sub + air + harmonics + glue + side
struct EnhancerParams {
    float sub = 0.25f;      // 0..1 sub amount @ 40 Hz
    float air = 0.30f;      // 0..1 air amount @ 5 kHz
    float harmonics = 0.10f;// 0..1 harmonic drive
    float glue = 0.25f;     // 0..1 glue-comp amount
    float sideMix = 0.40f;  // 0..1 side lift
    float compDb = -1.0f;   // compensation trim
};
class Enhancer {
public:
    void prepare(double sr) {
        sampleRate = (float)sr;
        glue_.prepare(sr);
        width_.prepare(sr);
        reset(); update();
    }
    void reset() {
        for (auto* b : all()) b->reset();
        glue_.reset(); width_.reset();
    }
    void setParams(const EnhancerParams& p) {
        params = p; update();
        BusCompParams bp;
        bp.on = params.glue > 0.001f;
        bp.thresholdDb = -20.0f + params.glue * 10.0f; // -20..-10
        bp.ratio = 2.0f; bp.attackMs = 80.0f; bp.releaseMs = 300.0f;
        bp.autoRelease = true; bp.makeupDb = 0.0f;
        glue_.setParams(bp);
        WidthParams wp; wp.width = 1.0f + params.sideMix * 0.5f; wp.lfMonoFreq = 0.0f;
        width_.setParams(wp);
    }
    void processBlock(float* l, float* r, int n) {
        const float out = dbToLin(params.compDb);
        const float d = 1.0f + params.harmonics * 2.0f;
        const float norm = fastTanh(d);
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            if (params.harmonics > 0.001f) {
                a = fastTanh(a * d) / norm;
                b = fastTanh(b * d) / norm;
            }
            a = air[0].process(sub[0].process(a));
            b = air[1].process(sub[1].process(b));
            l[i] = a; r[i] = b;
        }
        glue_.processBlock(l, r, n);
        width_.processBlock(l, r, n);
        for (int i = 0; i < n; ++i) {
            l[i] = clampf(l[i] * out, -2.0f, 2.0f);
            r[i] = clampf(r[i] * out, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    EnhancerParams params;
    Biquad sub[2], air[2];
    BusCompressor glue_;
    Width width_;
    std::vector<Biquad*> all() { return {&sub[0], &sub[1], &air[0], &air[1]}; }
    void update() {
        for (int c = 0; c < 2; ++c) {
            sub[c].setLowShelf(sampleRate, 40.0f, 0.9f, params.sub * 6.0f);
            air[c].setHighShelf(sampleRate, 5000.0f, 0.9f, params.air * 6.0f);
        }
    }
};

// ---------------------------------------------------------------- Maximizer: lookahead peak limiter
struct MaximizerParams {
    float thresholdDb = -6.0f; // -20..0
    float ceilingDb = -1.0f;   // -3..0
    float lookaheadMs = 5.0f;  // 0..10
    bool softKnee = true;
    float releaseMs = 316.0f;  // 50..1000
    float lfMonoFreq = 80.0f;  // 0 = off
};
class Maximizer {
public:
    void prepare(double sr) {
        sampleRate = (float)sr;
        width_.prepare(sr);
        delaySamples_ = (int)std::ceil(0.010f * sampleRate) + 4;
        bufL_.assign(delaySamples_, 0.0f);
        bufR_.assign(delaySamples_, 0.0f);
        reset();
    }
    void reset() {
        std::fill(bufL_.begin(), bufL_.end(), 0.0f);
        std::fill(bufR_.begin(), bufR_.end(), 0.0f);
        write_ = 0; envDb_ = -120.0f; width_.reset();
    }
    void setParams(const MaximizerParams& p) {
        params = p;
        WidthParams wp; wp.width = 1.0f; wp.lfMonoFreq = params.lfMonoFreq;
        width_.setParams(wp);
    }
    float getGainReductionDb() const { return grDb_; }
    void processBlock(float* l, float* r, int n) {
        // LF mono first (keeps the low end centred before limiting).
        width_.processBlock(l, r, n);
        const int delay = (int)(params.lookaheadMs * 0.001f * sampleRate);
        const float ceilLin = dbToLin(params.ceilingDb);
        const float rel = 1.0f - std::exp(-1.0f / (params.releaseMs * 0.001f * sampleRate));
        const float knee = params.softKnee ? 6.0f : 0.0f;
        for (int i = 0; i < n; ++i) {
            // Detector runs on the undelayed signal; audio is delayed.
            float detDb = linToDb(std::max(std::abs(l[i]), std::abs(r[i])));
            if (detDb > envDb_) envDb_ = detDb; // instant attack
            else envDb_ += (detDb - envDb_) * rel;
            float over = envDb_ - params.thresholdDb;
            float gr = 0.0f;
            if (knee > 0.0f) {
                if (over > knee / 2) gr = (1.0f - 1.0f / 20.0f) * over;
                else if (over > -knee / 2)
                    gr = (1.0f - 1.0f / 20.0f) * (over + knee / 2) * (over + knee / 2) / (2 * knee);
            } else if (over > 0.0f) {
                gr = (1.0f - 1.0f / 20.0f) * over;
            }
            grDb_ = -gr;
            const float g = dbToLin(-gr);
            // Write current sample into the delay line, read the delayed one.
            bufL_[write_] = l[i]; bufR_[write_] = r[i];
            int read = write_ - delay;
            if (read < 0) read += delaySamples_;
            float a = bufL_[read] * g, b = bufR_[read] * g;
            // Brickwall at the ceiling.
            float peak = std::max(std::abs(a), std::abs(b));
            if (peak > ceilLin) { float s = ceilLin / peak; a *= s; b *= s; }
            l[i] = clampf(a, -2.0f, 2.0f);
            r[i] = clampf(b, -2.0f, 2.0f);
            if (++write_ >= delaySamples_) write_ = 0;
        }
    }
private:
    float sampleRate = 48000.0f;
    MaximizerParams params;
    Width width_;
    std::vector<float> bufL_, bufR_;
    int delaySamples_ = 512, write_ = 0;
    float envDb_ = -120.0f, grDb_ = 0.0f;
};

// ---------------------------------------------------------------- FilterBank: 3-band parallel tone shaper
struct FilterBankParams {
    float lpDrive = 0.10f; float lpLevelDb = 0.0f; // LP 120 Hz
    float bpDrive = 0.05f; float bpLevelDb = 0.0f; // mid 800 Hz
    float hpDrive = 0.05f; float hpLevelDb = 0.0f; // HP 8 kHz
    float outDb = 0.0f;
};
class FilterBank {
public:
    void prepare(double sr) { sampleRate = (float)sr; reset(); update(); }
    void reset() { for (auto* b : all()) b->reset(); }
    void setParams(const FilterBankParams& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        const float out = dbToLin(params.outDb);
        const float dl = 1.0f + params.lpDrive * 2.0f;
        const float dm = 1.0f + params.bpDrive * 2.0f;
        const float dh = 1.0f + params.hpDrive * 2.0f;
        // Divide by the drive itself (not by tanh(drive)): small signals
        // stay at unity so the three bands still sum back to the input.
        // (tanh(d) normalisation would lift small signals by 1/tanh(d).)
        const float gl = dbToLin(params.lpLevelDb);
        const float gm = dbToLin(params.bpLevelDb);
        const float gh = dbToLin(params.hpLevelDb);
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            // 3-band split: low = LP, high = HP, mid = what's left.
            float loA = lp[0].process(a), loB = lp[1].process(b);
            float hiA = hp[0].process(a), hiB = hp[1].process(b);
            float midA = a - loA - hiA, midB = b - loB - hiB;
            float oA = fastTanh(loA * dl) / dl * gl
                     + fastTanh(midA * dm) / dm * gm
                     + fastTanh(hiA * dh) / dh * gh;
            float oB = fastTanh(loB * dl) / dl * gl
                     + fastTanh(midB * dm) / dm * gm
                     + fastTanh(hiB * dh) / dh * gh;
            l[i] = clampf(oA * out, -2.0f, 2.0f);
            r[i] = clampf(oB * out, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    FilterBankParams params;
    Biquad lp[2], hp[2];
    std::vector<Biquad*> all() { return {&lp[0], &lp[1], &hp[0], &hp[1]}; }
    void update() {
        for (int c = 0; c < 2; ++c) {
            lp[c].setLowPass(sampleRate, 120.0f, 0.7071f);
            hp[c].setHighPass(sampleRate, 8000.0f, 0.7071f);
        }
    }
};

} // namespace top10
