# Ssl9000JOpen — SSL 9000 J-style mastering chain

The "Open Modern Hip-Hop" board from the Top 10 Boards presets, as one
stereo insert for MPC standalone (OS 3.10.1+). Load it on the mix bus
or Main Output. Modern SSL — wider, more open top than the 4000, still
glued — best for modern hip-hop, playlist-ready, clean and wide.

## Chain

1. **Strip** — HPF 30 Hz, LF +1 dB @ 100 Hz, Mid −0.5 dB @ 300 Hz,
   HF +1.5 dB @ 12 kHz, VCA comp −18 dB / 2:1 / 10 ms / 300 ms
2. **Bus Comp** — 2:1, 10 ms attack, Auto release, aim 1 dB GR
3. **Width** — 1.15, LF mono off. Check mono — if the kick thins,
   drop to 1.05; 1.00 is safe, over 1.25 usually thins the centre.
4. **Maximizer** — threshold −6 dB, ceiling −1 dBFS, 5 ms lookahead,
   soft knee, 316 ms release, LF mono 80 Hz, aim 2–3 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Safe Width** — width 1.00
- **Wider** — width 1.25
- **Gentler** — limiter threshold −4 dB

Tweak first: Width — 1.00 is safe, 1.15 is the preset.

## Knob FX (MPC Sample)

Knobs: Bus Thr / Width / Master. SHIFT: LF Gain / Comp Thr / Lim Thr.

## Honest note

Original DSP "in the style of" the SSL 9000 J. Not affiliated with
Solid State Logic, not an official SSL product, not a 1:1 emulation.
An MPC insert is stereo, so this is a mix-bus mastering chain, not a
whole console. Targets: peaks −6 dBFS before the limiter, final −9 to
−7 LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Ssl9000JOpen` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
