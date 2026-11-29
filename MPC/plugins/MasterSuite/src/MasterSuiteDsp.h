// MasterSuiteDsp.h — mastering-chain stages "in the style of" iZotope Ozone
// Header-only, C++17. Reuses the shared core (Top10BoardsDsp.h: Eq4,
// BusCompressor, Tape, Width, Maximizer; Ssl4000Dsp.h: Biquad, fastTanh).
// No allocation, locks, logging or I/O in processBlock. Coefficients are
// updated once per block in setParams.
//
// What it is — and what it honestly is not:
//   A single stereo mastering chain in the style of iZotope Ozone: input
//   trim + HPF, 4-band mastering EQ, single-band dynamics, harmonic
//   exciter, mid/side imager, brickwall maximizer, dither. It is NOT
//   iZotope Ozone and NOT affiliated with iZotope. Ozone's algorithms —
//   its IRC limiter modes, Master Assistant, spectral shaping, codec
//   preview — are proprietary and not published, so none of them are in
//   here. The three limiter characters (Modern / Vintage / Transparent)
//   are our own, built from knee and release behaviour, NOT iZotope's
//   IRC modes. The EQ frequencies are our musical defaults for
//   mastering (LF shelf 80 Hz, mids 300 Hz / 3 kHz, HF shelf 12 kHz).
//   Original DSP. "iZotope" and "Ozone" are trademarks of iZotope, Inc.
//   Do not sell this as an official iZotope product.
//
// Signal flow (stereo, per block):
//   in -> INPUT trim -> LF shelf (80 Hz) -> Eq4: HPF (20..120 Hz, off
//   at 0) + LM peak (300 Hz) + HM peak (3 kHz) + HF shelf (12 kHz)
//   -> DYNAMICS (single-band mastering comp: soft knee, slow by
//   default) -> EXCITER (Tape / Tube / Warm harmonic saturation)
//   -> IMAGER (mid/side width + LF mono below ~120 Hz) -> MAXIMIZER
//   (lookahead brickwall limiter, 5 ms lookahead, ceiling -3..0 dB)
//   -> DITHER (16-bit TPDF, toggle) -> out
//
// SPDX-License-Identifier: MIT
#pragma once
#include "Top10BoardsDsp.h"
#include <cmath>
#include <algorithm>
#include <cstdint>

namespace mastersuite {

using ssl4000::Biquad;
using ssl4000::clampf;
using ssl4000::dbToLin;
using ssl4000::fastTanh;
using top10::BusCompressor;
using top10::BusCompParams;
using top10::Eq4;
using top10::Eq4Params;
using top10::Maximizer;
using top10::MaximizerParams;
using top10::Tape;
using top10::TapeParams;
using top10::Width;
using top10::WidthParams;

// ---------------------------------------------------------------- Exciter
// Harmonic saturation, three flavours. Amount 0..1 (0 = dry passthrough).
//   Tape  — light tape saturation: tanh drive + gentle top roll-off
//           (shared Tape stage).
//   Tube  — asymmetric tanh: adds even harmonics (the 2nd-harmonic
//           warmth a tube stage gives), dry/wet by amount.
//   Warm  — low-shelf lift @ 150 Hz + gentle soft saturation + slight
//           top roll-off: weight without edge.
enum class ExciterMode { Tape = 0, Tube = 1, Warm = 2 };

struct ExciterParams {
    float amount = 0.0f; // 0..1
    int mode = 0;        // 0 Tape, 1 Tube, 2 Warm
};

class Exciter {
public:
    void prepare(double sr) {
        sampleRate = (float)sr;
        tape_.prepare(sr);
        reset(); update();
    }
    void reset() {
        tape_.reset();
        for (auto* b : all()) b->reset();
    }
    void setParams(const ExciterParams& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        const float amt = clampf(params.amount, 0.0f, 1.0f);
        if (amt < 0.001f) return; // dry passthrough
        if (params.mode == (int)ExciterMode::Tape) {
            tape_.processBlock(l, r, n);
            return;
        }
        const float d = 1.0f + amt * 2.0f;      // saturation drive
        const float norm = fastTanh(d);
        const float harm = 0.30f * amt;         // even-harmonic strength
        const bool warm = params.mode == (int)ExciterMode::Warm;
        for (int i = 0; i < n; ++i) {
            float a = l[i], b = r[i];
            if (warm) { a = lo[0].process(a); b = lo[1].process(b); }
            // Asymmetric tanh: even harmonic rides on the drive.
            float wa = fastTanh(a * d) / norm + harm * a * std::abs(a);
            float wb = fastTanh(b * d) / norm + harm * b * std::abs(b);
            if (warm) { wa = lp[0].process(wa); wb = lp[1].process(wb); }
            l[i] = clampf(a * (1.0f - amt) + wa * amt, -2.0f, 2.0f);
            r[i] = clampf(b * (1.0f - amt) + wb * amt, -2.0f, 2.0f);
        }
    }
private:
    float sampleRate = 48000.0f;
    ExciterParams params;
    Tape tape_;
    Biquad lo[2], lp[2]; // Warm: low shelf + top roll-off
    std::vector<Biquad*> all() { return {&lo[0], &lo[1], &lp[0], &lp[1]}; }
    void update() {
        TapeParams tp;
        tp.drive = clampf(params.amount, 0.0f, 1.0f);
        tp.mix = clampf(params.amount, 0.0f, 1.0f);
        tp.outDb = 0.0f;
        tape_.setParams(tp);
        for (int c = 0; c < 2; ++c) {
            lo[c].setLowShelf(sampleRate, 150.0f, 0.9f, params.amount * 4.0f);
            lp[c].setLowPass(sampleRate, 14000.0f, 0.7071f);
        }
    }
};

// ---------------------------------------------------------------- Master chain
struct MasterParams {
    float inputDb = 0.0f;      // -12..+12
    float hpfFreq = 0.0f;      // 0 = off, else 20..120 Hz
    float lfGainDb = 0.0f;     // LF shelf @ 80 Hz, -12..+12
    float lmGainDb = 0.0f;     // peak @ 300 Hz, -12..+12
    float hmGainDb = 0.0f;     // peak @ 3 kHz, -12..+12
    float hfGainDb = 0.0f;     // HF shelf @ 12 kHz, -12..+12
    float dynThr = -18.0f;     // -40..0 dB
    float dynRatio = 2.0f;     // 1..10
    float dynAttackMs = 30.0f; // 0.1..100
    float dynReleaseMs = 300.0f; // 50..1000
    float dynMakeupDb = 0.0f;  // 0..+12
    float exciterAmt = 0.0f;   // 0..1
    int exciterMode = 0;       // 0 Tape, 1 Tube, 2 Warm
    float width = 1.0f;        // 0..2
    float lfMonoFreq = 120.0f; // 0 = off, else 60..200 Hz
    float maxThr = -6.0f;      // -20..0 dB
    float maxCeil = -1.0f;     // -3..0 dB
    float maxReleaseMs = 316.0f; // 50..1000
    int maxChar = 0;           // 0 Modern, 1 Vintage, 2 Transparent
    bool dither = false;       // 16-bit TPDF dither
};

class MasterChain {
public:
    void prepare(double sr) {
        sampleRate = (float)sr;
        eq_.prepare(sr);
        dyn_.prepare(sr);
        exc_.prepare(sr);
        width_.prepare(sr);
        max_.prepare(sr);
        reset(); update();
    }
    void reset() {
        for (auto* b : all()) b->reset();
        eq_.reset(); dyn_.reset(); exc_.reset(); width_.reset(); max_.reset();
        rngL_ = 0x12345678u; rngR_ = 0x87654321u;
    }
    void setParams(const MasterParams& p) { params = p; update(); }
    float getDynReductionDb() const { return dyn_.getGainReductionDb(); }
    float getMaxReductionDb() const { return max_.getGainReductionDb(); }

    void processBlock(float* l, float* r, int n) {
        const float in = dbToLin(params.inputDb);
        for (int i = 0; i < n; ++i) { l[i] *= in; r[i] *= in; }
        // EQ: LF shelf, then Eq4 (HPF + LM + HM + HF shelf).
        for (int i = 0; i < n; ++i) {
            l[i] = lf[0].process(l[i]);
            r[i] = lf[1].process(r[i]);
        }
        eq_.processBlock(l, r, n);
        dyn_.processBlock(l, r, n);
        exc_.processBlock(l, r, n);
        width_.processBlock(l, r, n);
        max_.processBlock(l, r, n);
        if (params.dither) {
            // 16-bit TPDF dither: two uniform draws, 1 LSB peak-to-peak.
            const float lsb = 1.0f / 32768.0f;
            for (int i = 0; i < n; ++i) {
                l[i] = clampf(l[i] + (uni(rngL_) + uni(rngL_) - 1.0f) * lsb, -2.0f, 2.0f);
                r[i] = clampf(r[i] + (uni(rngR_) + uni(rngR_) - 1.0f) * lsb, -2.0f, 2.0f);
            }
        }
    }
private:
    float sampleRate = 48000.0f;
    MasterParams params;
    Biquad lf[2];
    Eq4 eq_;
    BusCompressor dyn_;
    Exciter exc_;
    Width width_;
    Maximizer max_;
    uint32_t rngL_ = 0x12345678u, rngR_ = 0x87654321u;
    std::vector<Biquad*> all() { return {&lf[0], &lf[1]}; }

    // xorshift32 uniform in [0, 1).
    static float uni(uint32_t& s) {
        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        return (float)(s >> 8) / 16777216.0f;
    }

    void update() {
        for (int c = 0; c < 2; ++c)
            lf[c].setLowShelf(sampleRate, 80.0f, 0.9f, params.lfGainDb);
        Eq4Params ep;
        ep.hpFreq = params.hpfFreq;
        ep.b2GainDb = params.lmGainDb; ep.b2Freq = 300.0f;
        ep.b3GainDb = params.hmGainDb; ep.b3Freq = 3000.0f;
        ep.hsGainDb = params.hfGainDb; ep.hsFreq = 12000.0f;
        ep.outDb = 0.0f;
        eq_.setParams(ep);
        BusCompParams bp;
        bp.on = true;
        bp.thresholdDb = params.dynThr;
        bp.ratio = std::max(params.dynRatio, 1.0f);
        bp.attackMs = clampf(params.dynAttackMs, 0.1f, 100.0f);
        bp.releaseMs = clampf(params.dynReleaseMs, 50.0f, 1000.0f);
        bp.autoRelease = false; // the Release knob is direct
        bp.makeupDb = params.dynMakeupDb;
        dyn_.setParams(bp);
        ExciterParams xp;
        xp.amount = clampf(params.exciterAmt, 0.0f, 1.0f);
        xp.mode = clampf(params.exciterMode, 0, 2);
        exc_.setParams(xp);
        WidthParams wp;
        wp.width = clampf(params.width, 0.0f, 2.0f);
        wp.lfMonoFreq = params.lfMonoFreq;
        width_.setParams(wp);
        MaximizerParams mp;
        mp.thresholdDb = params.maxThr;
        mp.ceilingDb = params.maxCeil;
        mp.lookaheadMs = 5.0f;
        // Our own three limiter characters — NOT iZotope IRC modes.
        //   Modern: hard knee, release as set — tight, loud.
        //   Vintage: soft knee, slower release — gluey, rounded.
        //   Transparent: soft knee, release as set — least colour.
        mp.softKnee = params.maxChar != 0;
        mp.releaseMs = clampf(params.maxReleaseMs * (params.maxChar == 1 ? 1.5f : 1.0f),
                              50.0f, 1000.0f);
        mp.lfMonoFreq = 0.0f; // the Imager stage already owns LF mono
        max_.setParams(mp);
    }
};

} // namespace mastersuite
