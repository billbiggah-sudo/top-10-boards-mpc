# Neve88RClean — Neve 88R-style mastering chain

The "Modern R&B Clean" board from the Top 10 Boards presets, as one
stereo insert for MPC standalone (OS 3.10.1+). Load it on the mix bus
or Main Output. Modern Neve — clean, open, detailed, still warm —
best for modern R&B, melodic trap, vocal-forward beats.

## Chain

1. **EQ4** — high-pass 30 Hz, +1 dB @ 120 Hz, −1 dB @ 350 Hz,
   high shelf +1 dB @ 12 kHz
2. **Strip** — HPF 30 Hz, LF +1 dB @ 100 Hz, Mid −0.5 dB @ 300 Hz,
   HF +1 dB @ 12 kHz, VCA comp −18 dB / 2:1 / 10 ms / 250 ms
3. **Enhancer** — sub 0.25, glue 0.25, harmonics 0.10, air 0.30,
   side mix 0.40, compensation −1 dB
4. **Maximizer** — threshold −6 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 316 ms release, LF mono 80 Hz, aim 2 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **More Air** — enhancer air 0.45
- **Less Boxy** — EQ4 350 Hz cut −2 dB
- **Gentler** — limiter threshold −4 dB

Tweak first: Enh Air for vocal shine, EQ 350 Gain if the beat gets boxy.

## Knob FX (MPC Sample)

Knobs: Enh Air / Lim Thr / Master. SHIFT: EQ 350 / Comp Thr / Enh Sub.

## Honest note

Original DSP "in the style of" the Neve 88R. Not affiliated with Neve
(AMS Neve), not an official Neve product, not a 1:1 emulation. An MPC
insert is stereo, so this is a mix-bus mastering chain, not a whole
console. Targets: peaks −6 dBFS before the limiter, final −9 to −7
LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Neve88RClean` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
