# Rnd5088Punch — Rupert Neve 5088-style mastering chain

The "RND 5088 Modern Punch" board from the Top 10 Boards presets, as one
stereo insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or
Main Output. Modern Neve — big, punchy, clean low end, open top — best for
modern trap + R&B crossover, big 808s with clear vocals.

## Chain

1. **Filter Bank** — 3-band parallel tone shaper: LP drive 0.10,
   mid drive 0.05, HP drive 0.05, all levels 0 dB. Gentle tone shaper,
   not a moving filter.
2. **Strip** — HPF 30 Hz, LF +1.5 dB @ 80 Hz, Mid −1 dB @ 300 Hz,
   HF +1 dB @ 12 kHz, VCA comp −18 dB / 2:1 / 10 ms / 300 ms
3. **Enhancer** — sub 0.35, glue 0.30, harmonics 0.15, air 0.30,
   side mix 0.50, comp −1 dB
4. **Maximizer** — threshold −6 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 316 ms release, LF mono 80 Hz, aim 2–3 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **More 808** — enhancer sub 0.50 for more 808 weight
- **Calmer Bank** — all filter-bank drives 0
- **Gentler** — limiter threshold −4 dB

Tweak first: if the Filter Bank moves too much, turn all Pre Drive to 0
(Calmer Bank). Enh Sub for 808 weight.

## Knob FX (MPC Sample)

Knobs: Enh Sub / Enh Air / Lim Thr. SHIFT: Bank LP / Comp Thr / Enh Side.

## Honest note

Original DSP "in the style of" the Rupert Neve Designs 5088. Not
affiliated with Rupert Neve Designs, not an official Rupert Neve Designs
product, not a 1:1 emulation. An MPC insert is stereo, so this is a
mix-bus mastering chain, not a whole console. Targets: peaks −6 dBFS
before the limiter, final −9 to −7 LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Rnd5088Punch` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
