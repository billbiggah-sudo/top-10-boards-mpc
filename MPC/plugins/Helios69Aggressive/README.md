# Helios69Aggressive — Helios Type 69-style mastering chain

The "Helios 69 Aggressive Trap" board from the Top 10 Boards presets, as one
stereo insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or
Main Output. Aggressive, mid-forward, rock energy — best for aggressive
trap, rage, hard-hitting drums.

## Chain

1. **EQ4** — HP 35 Hz, +1.5 dB @ 100 Hz, +1.5 dB @ 2.5 kHz,
   +1 dB HS @ 12 kHz
2. **Clipper** — drive 0.20, shape 0.5 medium, mix 1.0. Catch peaks only —
   back off if the snare dulls.
3. **VCA Comp** — threshold −16 dB, ratio 4:1, attack 3 ms, release 120 ms,
   aim 2–3 dB GR. Fast, punchy.
4. **Maximizer** — threshold −7 dB, ceiling −1 dBFS, 3 ms lookahead,
   HARD knee, 200 ms release, LF mono 80 Hz, aim 3 dB limiting — the
   loudest preset in the set, use it on purpose.

## Programs

- **Default** — the preset, exactly as saved
- **Less Crunch** — clipper drive 0.10
- **More Body** — VCA attack 10 ms
- **Loudest** — limiter threshold −8 dB

Tweak first: Clip Drive — back to 10% if it gets crunchy. VCA Attack —
3 ms is the snap, 10 ms is more body.

## Knob FX (MPC Sample)

Knobs: ClipDrv / VCA Thr / Lim Thr. SHIFT: EQ 2.5k / VCA Atk / Ratio.

## Honest note

Original DSP "in the style of" the Helios Type 69. Not affiliated with
Helios, not an official Helios product, not a 1:1 emulation. An MPC
insert is stereo, so this is a mix-bus mastering chain, not a whole
console. Targets: peaks −6 dBFS before the limiter, final −9 to −7 LUFS,
true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Helios69Aggressive` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
