# EaSkiB50Pre — EA-SKI B-50-style discrete mic preamp

The "SKI B-50 THE DREAM MIC PRE" as one stereo insert for MPC
standalone (OS 3.10.1+). A discrete 500-series mic preamp with EQ —
British input transformer, American output transformer — built for
microphones and drum machines. Load it on a vocal or drum-machine
track, or on the mix bus for whole-beat transformer weight.

## Chain

1. **Pad** — −10 dB input pad
2. **Z** — impedance: Hi = open, Lo = darker (gentle 12 kHz roll-off)
3. **Gain** — discrete gain stage, 0–60 dB: level lift + transformer
   tanh saturation that grows as gain rises. Clean at low gain,
   coloured as you drive it — never a digital clip.
4. **PHAT** — low-end weight, +3 dB shelf @ 120 Hz
5. **EQ** — 2-band: LOW shelf @ 100 Hz, HIGH shelf @ 10 kHz, ±15 dB,
   in/out switch
6. **Output** — trim −12..+12 dB, then **Phase** invert

For line-level tracks start with GAIN around 10–20 dB; for mic-level
sources go higher. Use OUTPUT to compensate after driving the gain hard.

## Programs

- **Clean** — Gain 20, flat EQ, PHAT off
- **PHAT Vocals** — Gain 30, Low +2, High +1, PHAT on
- **Drum Machine** — Gain 35, Low +1.5, High +0.5, PHAT on, Z Lo
- **Driven** — Gain 50, Output −3, Z Lo — transformer pushed hard

Tweak first: Gain for how much colour, PHAT for weight, Output to
match level.

## Knob FX (MPC Sample)

Knobs: Gain / Low / Output. SHIFT: High / PHAT / EQ.

## Honest note

Original DSP "in the style of" the EA-SKI B-50. Not affiliated with
E-A-SKI, T.H.E. Company or DeAnalog, not an official B-50 product,
not a 1:1 emulation. An official B-50 plugin for MPC is being made by
DeAnalog with the designers and has no release date yet — this is not
that plugin. No official circuit specs or EQ frequencies are published;
the EQ frequencies here are our musical defaults (LOW ~100 Hz,
HIGH ~10 kHz). An MPC insert is stereo, so this is a stereo preamp
insert, not a 500-series hardware module.

## Install

MPC OS 3.10.1+, Enhancements → Enable Enhancements + External Plugin
Support on. Copy the `Fleet Warzone - VST - EaSkiB50Pre` folder into
`VST2 Plugins` on your MPC drive, then restart the MPC app so it rescans.
