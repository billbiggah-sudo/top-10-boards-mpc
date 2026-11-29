// B50Preamp.h — EA-SKI B-50-style discrete mic preamp stage
// Header-only, C++17. Reuses the shared core's Biquad + OnePoleLP +
// fastTanh (Top10BoardsDsp.h). No allocation, locks, logging or I/O in
// processBlock. Coefficients are updated once per block in setParams.
//
// What it is — and what it honestly is not:
//   "In the style of" the EA-SKI B-50 "THE DREAM MIC PRE" (E-A-SKI /
//   David Hilbe, T.H.E. Company): a discrete 500-series mic preamp
//   with EQ — British input transformer, American output transformer,
//   built for microphones and drum machines. An official B-50 plugin
//   for MPC is being made by DeAnalog with the designers and has no
//   release date yet; this is NOT that plugin and NOT a 1:1 model —
//   no official circuit specs or EQ frequencies are published. The
//   EQ frequencies here are our musical defaults (LOW shelf ~100 Hz,
//   HIGH shelf ~10 kHz), and the transformer colour is a gentle
//   even-harmonic tanh saturation that grows with GAIN.
//
// Signal flow (stereo, per block):
//   in -> PAD (-10 dB) -> Z impedance (Lo = gentle 12 kHz roll-off,
//          Hi = open) -> discrete GAIN stage: level lift
//          (0..+30 dB) + transformer tanh saturation that grows with
//          gain -> PHAT (low-end weight: +3 dB shelf @ 120 Hz)
//          -> 2-band EQ (LOW shelf @ 100 Hz, HIGH shelf @ 10 kHz,
//          EQ in/out) -> OUTPUT trim -> PHASE invert -> out
// SPDX-License-Identifier: MIT
#pragma once
#include "Top10BoardsDsp.h"
#include <cmath>
#include <algorithm>
#include <vector>

namespace b50 {

using ssl4000::Biquad;
using ssl4000::clampf;
using ssl4000::dbToLin;
using ssl4000::fastTanh;
using top10::OnePoleLP;

struct B50Params {
    bool pad = false;        // -10 dB input pad
    bool zHi = true;         // impedance: true = Hi (open), false = Lo (darker)
    float gainDb = 30.0f;    // 0..60 dB discrete gain
    bool phat = false;       // low-end weight
    float lowGainDb = 0.0f;  // LOW shelf @ 100 Hz, -15..+15 dB
    float highGainDb = 0.0f; // HIGH shelf @ 10 kHz, -15..+15 dB
    bool eqOn = true;        // EQ in/out
    float outputDb = 0.0f;   // -12..+12 dB trim
    bool phase = false;      // invert polarity
};

class B50Preamp {
public:
    void prepare(double sr) { sampleRate = (float)sr; reset(); update(); }
    void reset() {
        for (auto* b : all()) b->reset();
        zLp[0].reset(); zLp[1].reset();
    }
    void setParams(const B50Params& p) { params = p; update(); }
    void processBlock(float* l, float* r, int n) {
        const float pad = params.pad ? 0.31622777f : 1.0f; // -10 dB
        // Transformer stage: the tanh drive IS the gain. Drive k rises
        // 1..10 with GAIN and is blended in with gainNorm, so gain 0 is
        // exactly unity (no tanh at all) and high gain drives the signal
        // toward a +/-1 ceiling — louder AND more saturated, never a
        // digital clip. (Normalising by fastTanh(k) keeps the ceiling
        // at full scale; dividing by k instead would cap the output
        // lower the harder you drive it.)
        const float k = 1.0f + gainNorm_ * 9.0f;
        const float sat = gainNorm_;
        const float norm = fastTanh(k);
        const float out = dbToLin(params.outputDb);
        const float ph = params.phase ? -1.0f : 1.0f;
        for (int i = 0; i < n; ++i) {
            float a = l[i] * pad, b = r[i] * pad;
            if (!params.zHi) { a = zLp[0].process(a); b = zLp[1].process(b); }
            float wa = fastTanh(a * k) / norm;
            float wb = fastTanh(b * k) / norm;
            a = a + (wa - a) * sat;
            b = b + (wb - b) * sat;
            if (params.phat) { a = phat[0].process(a); b = phat[1].process(b); }
            if (params.eqOn) {
                a = hi[0].process(lo[0].process(a));
                b = hi[1].process(lo[1].process(b));
            }
            l[i] = clampf(a * out * ph, -2.0f, 2.0f);
            r[i] = clampf(b * out * ph, -2.0f, 2.0f);
        }
    }

private:
    float sampleRate = 48000.0f;
    B50Params params;
    float gainNorm_ = 0.5f; // gainDb / 60
    Biquad lo[2], hi[2], phat[2];
    OnePoleLP zLp[2];
    std::vector<Biquad*> all() {
        return {&lo[0], &lo[1], &hi[0], &hi[1], &phat[0], &phat[1]};
    }
    void update() {
        gainNorm_ = clampf(params.gainDb / 60.0f, 0.0f, 1.0f);
        for (int c = 0; c < 2; ++c) {
            lo[c].setLowShelf(sampleRate, 100.0f, 0.9f, params.lowGainDb);
            hi[c].setHighShelf(sampleRate, 10000.0f, 0.9f, params.highGainDb);
            phat[c].setLowShelf(sampleRate, 120.0f, 0.9f, 3.0f);
            zLp[c].set(sampleRate, 12000.0f);
        }
    }
};

} // namespace b50
