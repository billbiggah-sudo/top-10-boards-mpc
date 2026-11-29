# TridentASilky — Trident A Range-style mastering chain

The "Trident A Silky R&B" board from the Top 10 Boards presets, as one stereo
insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or Main
Output. Silky, airy highs, sweet mids — best for silky R&B, smooth vocals,
lush pads.

## Chain

1. **EQP** — HPF 30 Hz, low +1 dB @ 60 Hz, low-mid −1 dB @ 300 Hz,
   high-mid +1 dB @ 3 kHz, high +2 dB @ 12 kHz, warmth 0.15
2. **Strip** — HPF 30 Hz, LF +1 dB @ 100 Hz, Mid −1 dB @ 400 Hz,
   HF +1 dB @ 12 kHz, VCA comp −20 dB / 2:1 / 15 ms / 300 ms
3. **Enhancer** — sub 0.20, glue 0.20, harmonics 0.10, air 0.40,
   side mix 0.45, comp −1 dB
4. **Maximizer** — threshold −5 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 400 ms release, LF mono 80 Hz, aim 1–2 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Safe High** — EQP high +1 dB instead of +2, if the top gets harsh
- **Airier** — enhancer air 0.55 for more vocal shine
- **Gentler** — limiter threshold −4 dB

Tweak first: EQP High for air (+1 is safe, +2 is the preset, more gets
harsh fast), Enh Air for vocal shine.

## Knob FX (MPC Sample)

Knobs: Enh Air / Lim Thr / Master. SHIFT: EQP High / Comp Thr / Enh Sub.

## Honest note

Original DSP "in the style of" the Trident A Range. Not affiliated with
Trident, not an official Trident product, not a 1:1 emulation. An MPC
insert is stereo, so this is a mix-bus mastering chain, not a whole
console. Targets: peaks −6 dBFS before the limiter, final −9 to −7 LUFS,
true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - TridentASilky` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
