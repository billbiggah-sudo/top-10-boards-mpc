# Harrison32CGlue — Harrison 32C-style mastering chain

The "Harrison 32C Smooth Glue" board from the Top 10 Boards presets, as one
stereo insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or
Main Output. Smooth, musical, effortless glue — best for boom-bap, smooth
hip-hop, jazz-sampled beats.

## Chain

1. **Strip** — HPF 25 Hz, LF +1.5 dB @ 90 Hz, Mid −1 dB @ 300 Hz,
   HF +0.5 dB @ 10 kHz, VCA comp −18 dB / 2:1 / 20 ms / 400 ms
2. **Color Comp** — tanh drive 0.25 + bus compressor −14 dB / 2:1 /
   100 ms / 250 ms. Slow glue — let the drums breathe.
3. **EQ4** — HP 25 Hz, +0.5 dB @ 100 Hz, −0.5 dB @ 500 Hz,
   +0.5 dB HS @ 10 kHz
4. **Maximizer** — threshold −5 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 400 ms release, LF mono 80 Hz, aim 1–2 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Smoother** — colour compressor release 400 ms
- **More Movement** — colour compressor release 150 ms
- **Gentler** — limiter threshold −4 dB

Tweak first: Color Release — longer = smoother, shorter = more movement.

## Knob FX (MPC Sample)

Knobs: Color / ColorThr / Lim Thr. SHIFT: LF Gain / Comp Thr / EQ 10k.

## Honest note

Original DSP "in the style of" the Harrison 32 Series. Not affiliated with
Harrison, not an official Harrison product, not a 1:1 emulation. An MPC
insert is stereo, so this is a mix-bus mastering chain, not a whole
console. Targets: peaks −6 dBFS before the limiter, final −9 to −7 LUFS,
true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Harrison32CGlue` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
