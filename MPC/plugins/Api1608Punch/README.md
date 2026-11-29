# Api1608Punch — API 1608-style mastering chain

The "Punch Trap" board from the Top 10 Boards presets, as one stereo
insert for MPC standalone (OS 3.10.1+). Load it on the mix bus or Main
Output. Forward mids, fast punch, drums in your face — best for trap,
drill, hard drums, 808 + snare forward.

## Chain

1. **Strip** — HPF 40 Hz, LF +1 dB @ 80 Hz, Mid +1 dB @ 2 kHz,
   HF +1 dB @ 12 kHz, VCA comp −16 dB / 3:1 / 5 ms / 150 ms
2. **VCA Comp** — threshold −18 dB, ratio 4:1, attack 5 ms,
   release 150 ms, aim 2–3 dB GR. Fast, punchy.
3. **Clipper** — drive 0.15, shape 0 smooth, mix 1.0. Catch peaks
   only — back off if the snare dulls.
4. **Maximizer** — threshold −6 dB, ceiling −1 dBFS, 3 ms lookahead,
   HARD knee, 200 ms release, LF mono 80 Hz, aim 2–3 dB limiting

## Programs

- **Default** — the preset, exactly as saved
- **Snappier** — VCA attack 3 ms
- **Harder Clip** — clipper drive 0.25
- **Cleaner** — clipper drive 0.10, limiter threshold −5 dB

Tweak first: VCA Attack — faster = more snap, slower = more body.
Clip Drive — 0.10 cleaner, 0.25 harder.

## Knob FX (MPC Sample)

Knobs: VCA Thr / Clip Drive / Master. SHIFT: LF Gain / Comp Thr / Lim Thr.

## Honest note

Original DSP "in the style of" the API 1608. Not affiliated with API
(Automated Processes Inc.), not an official API product, not a 1:1
emulation. An MPC insert is stereo, so this is a mix-bus mastering
chain, not a whole console. Targets: peaks −6 dBFS before the limiter,
final −9 to −7 LUFS, true peak under −1 dBFS.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - Api1608Punch` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
