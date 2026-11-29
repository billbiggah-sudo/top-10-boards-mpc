# MasterSuite — Ozone-style mastering suite

The all-in-one mastering chain as one stereo insert for MPC
standalone (OS 3.10.1+). Load it on the mix bus or Main Output,
last in the chain, and drive the Maximizer threshold for loudness.

## Chain

1. **Input** — trim −12..+12 dB
2. **EQ** — 4-band mastering EQ, gentle and wide by default:
   HPF 20–120 Hz (0 = off), LF shelf @ 80 Hz, LM peak @ 300 Hz,
   HM peak @ 3 kHz, HF shelf @ 12 kHz — all ±12 dB
3. **Dynamics** — single-band mastering compressor: threshold,
   ratio 1–10, attack 0.1–100 ms, release 50–1000 ms (direct,
   no auto-release), makeup 0–12 dB. Soft knee, slow by default
4. **Exciter** — harmonic saturation, amount 0–100 %:
   **Tape** (light tape drive + top roll-off), **Tube** (asymmetric
   tanh, even harmonics), **Warm** (low-end lift + soft saturation)
5. **Imager** — mid/side width 0–200 % (100 % = unchanged) with
   **LF Mono** below 60–200 Hz, so the bass stays centred
6. **Maximizer** — lookahead brickwall limiter (5 ms lookahead):
   threshold −20..0 dB, ceiling −3..0 dB, release 50–1000 ms,
   three characters of our own — **Modern** (hard knee, tight),
   **Vintage** (soft knee, slower release, gluey), **Transparent**
   (soft knee, release as set, least colour). Never exceeds the
   ceiling
7. **Dither** — 16-bit TPDF dither toggle, for bouncing to 16-bit.
   Turn it on only as the very last step

Tweak first: Maximizer threshold for loudness, EQ for tone,
Dynamics threshold for glue. Watch the ceiling — the limiter
never lets a peak past it.

## Programs

- **Streaming Loud** — gentle EQ lift, light glue, Maximizer −8 dB,
  Modern — loud but not crushed, for streaming
- **Clean Master** — almost flat, soft dynamics, Maximizer −3 dB,
  Transparent, dither on — the honest one
- **Warm Vinyl** — LF +1.5 dB, Warm exciter 25 %, Vintage limiter —
  weight and roundness
- **Punchy Trap** — HPF 40 Hz, HM/HF lift, fast dynamics, Tube
  exciter 30 %, Maximizer −7 dB, Modern — loud and forward

## Knob FX (MPC Sample)

Knobs: Max Thr / Ceiling / Master. SHIFT: HF Gain / Dyn Thr / Width.

## Honest note

Original DSP "in the style of" iZotope Ozone. Not affiliated with
iZotope, not an official Ozone product, not a 1:1 emulation.
What Ozone can do that this cannot: Master Assistant (AI that sets
the chain for you), IRC limiter modes, spectral shaping, codec
preview, multiband dynamics, and per-band exciter/imager. This is
one fixed single-band chain with our own limiter characters — the
core mastering moves, not the whole suite. An MPC insert is stereo,
so this is a stereo mastering insert, not a desktop mastering app.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - MasterSuite` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
