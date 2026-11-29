# Tg12345Vintage — EMI TG12345-style mastering chain

The "TG12345 Vintage Soul" board from the Top 10 Boards presets, as one
stereo insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or
Main Output. Gluey, vintage, warm, slightly dark — best for vintage soul
R&B, dusty samples, lo-fi-leaning hip-hop.

## Chain

1. **Tape** — drive 0.25, mix 0.25. Light tape only — not a full lo-fi wash.
2. **Strip** — HPF 30 Hz, LF +1.5 dB @ 100 Hz, Mid −1 dB @ 300 Hz,
   HF flat @ 12 kHz (leave flat — keep it dark), VCA comp −18 dB / 2:1 /
   15 ms / 300 ms
3. **Color Comp** — tanh drive 0.35 + bus compressor −14 dB / 2:1 /
   60 ms / 200 ms
4. **Maximizer** — threshold −5 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 316 ms release, LF mono 100 Hz, aim 2 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Cleaner Tape** — tape mix 0.15
- **Dustier** — tape mix 0.40, properly dusty
- **Gentler** — limiter threshold −4 dB

Tweak first: Tape Mix — 15% cleaner, 25% preset, 40% properly dusty.
Lim LF Mono 100 Hz keeps the vintage low end centred.

## Knob FX (MPC Sample)

Knobs: Tape Mix / Color / Lim Thr. SHIFT: LF Gain / Comp Thr / Tape Drive.

## Honest note

Original DSP "in the style of" the EMI TG12345 (Abbey Road). Not
affiliated with EMI or Abbey Road, not an official EMI / Abbey Road
product, not a 1:1 emulation. An MPC insert is stereo, so this is a
mix-bus mastering chain, not a whole console. Targets: peaks −6 dBFS
before the limiter, final −9 to −7 LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Tg12345Vintage` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
