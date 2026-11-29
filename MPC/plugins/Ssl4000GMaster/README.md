# Ssl4000GMaster — SSL 4000 G-style mastering chain

The "Dre Big & Clean" board from the Top 10 Boards presets, as one stereo
insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or Main
Output. Big, clean, punchy, glued — best for hard hip-hop, Dre-style,
trap with big 808s.

## Chain

1. **Strip** — HPF 30 Hz, LF +1.5 dB @ 100 Hz, Mid −1 dB @ 300 Hz,
   HF +1 dB @ 12 kHz, VCA comp −18 dB / 2:1 / 10 ms / 300 ms
2. **Bus Comp** — 2:1, 30 ms attack, Auto release, aim 1–2 dB GR
3. **EQ** — low cut 30 Hz, +0.5 dB @ 3 kHz, +1 dB @ 12 kHz
4. **Maximizer** — threshold −6 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 316 ms release, LF mono 80 Hz, aim 2–3 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Louder** — limiter threshold −8 dB
- **808 Weight** — LF +3 dB for more 808 weight
- **Gentler** — less bus glue, limiter −4 dB

Tweak first: Lim Thr for loudness, LF Gain for 808 weight.

## Knob FX (MPC Sample)

Knobs: Bus Thr / Lim Thr / Master. SHIFT: LF Gain / Comp Thr / 12k Gain.

## Honest note

Original DSP "in the style of" the SSL 4000 G. Not an official SSL
product, not a 1:1 emulation. An MPC insert is stereo, so this is a
mix-bus mastering chain, not a whole console. Targets: peaks −6 dBFS
before the limiter, final −9 to −7 LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Ssl4000GMaster` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
