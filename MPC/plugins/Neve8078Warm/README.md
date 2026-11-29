# Neve8078Warm — Neve 8078-style mastering chain

The "Warm Soul" board from the Top 10 Boards presets, as one stereo
insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or Main
Output. Thick, warm, round lows, soft highs — best for soulful R&B,
sampled hip-hop, warm vocals over a beat.

## Chain

1. **Strip** — HPF 30 Hz, LF +2 dB @ 100 Hz, Mid −1 dB @ 250 Hz,
   HF +0.5 dB @ 10 kHz, VCA comp −20 dB / 2:1 / 10 ms / 300 ms
2. **EQP** — HPF 30 Hz, low +1 dB net (boost +2 / atten −1),
   low-mid −1 dB @ 250 Hz, high-mid +0.5 dB @ 2 kHz,
   high +1 dB @ 10 kHz, tube warmth 0.30
3. **Color Comp** — tanh drive 0.30 + bus comp −14 dB / 2:1 /
   80 ms / 180 ms, aim 1–2 dB GR — the glue + colour here
4. **Maximizer** — threshold −5 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 316 ms release, LF mono 80 Hz, aim 2 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Warmer** — tube warmth 0.50
- **More Glue** — colour drive 0.45
- **Gentler** — limiter threshold −4 dB

Tweak first: Warmth for more/less warmth, Color Drive for glue.

## Knob FX (MPC Sample)

Knobs: Warmth / Lim Thr / Master. SHIFT: LF Gain / Comp Thr / EQP High.

## Honest note

Original DSP "in the style of" the Neve 8078. Not affiliated with Neve
(AMS Neve), not an official Neve product, not a 1:1 emulation. An MPC
insert is stereo, so this is a mix-bus mastering chain, not a whole
console. Targets: peaks −6 dBFS before the limiter, final −9 to −7
LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Neve8078Warm` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
