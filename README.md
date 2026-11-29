# Top 10 Boards + EA-SKI B-50 + MasterSuite — MPC One (Gen 1) VSTs

Ten mastering chains for Akai MPC One Gen 1, MPC OS 3.10.1+, standalone.
Each board from the Top 10 Boards mastering presets is one stereo VST2
effect plugin: load it on the mix bus or Main Output and the whole
4-stage chain runs in one insert.

Plus one more: the **EA-SKI B-50-style discrete mic preamp**
(`EaSkiB50Pre`) — pad, impedance switch, transformer-style gain stage,
PHAT, 2-band EQ, output trim, phase invert. Load it on a vocal or
drum-machine track, or on the mix bus.

Plus a mastering suite: **MasterSuite** — an Ozone-style all-in-one
chain (input trim + HPF, 4-band mastering EQ, dynamics, exciter,
imager, maximizer, dither). Load it on the mix bus or Main Output,
last in the chain.

## The 10 boards

| # | Plugin | Board (style of) | Character | Best for |
|---|--------|------------------|-----------|----------|
| 1 | Ssl4000GMaster | SSL 4000 G — Dre Big & Clean | Big, clean, punchy, glued | Hard hip-hop, Dre-style, trap with big 808s |
| 2 | Neve8078Warm | Neve 8078 — Warm Soul | Thick, warm, round lows, soft highs | Soulful R&B, sampled hip-hop, warm vocals |
| 3 | Api1608Punch | API 1608 — Punch Trap | Forward mids, fast punch, drums in your face | Trap, drill, hard drums, 808 + snare forward |
| 4 | Neve88RClean | Neve 88R — Modern R&B Clean | Clean, open, detailed, still warm | Modern R&B, melodic trap, vocal-forward beats |
| 5 | Ssl9000JOpen | SSL 9000 J — Open Modern Hip-Hop | Wider, more open top, still glued | Modern hip-hop, playlist-ready, clean and wide |
| 6 | TridentASilky | Trident A Range — Silky R&B Air | Silky, airy highs, sweet mids | Silky R&B, smooth vocals, lush pads |
| 7 | Harrison32CGlue | Harrison 32C — Smooth Hip-Hop Glue | Smooth, musical, effortless glue | Boom-bap, smooth hip-hop, jazz-sampled beats |
| 8 | Tg12345Vintage | EMI TG12345 — Abbey Road Vintage Soul | Gluey, vintage, warm, slightly dark | Vintage soul R&B, dusty samples, lo-fi hip-hop |
| 9 | Helios69Aggressive | Helios Type 69 — Aggressive Trap Mid | Aggressive, mid-forward, rock energy | Aggressive trap, rage, hard-hitting drums |
| 10 | Rnd5088Punch | Rupert Neve 5088 — Modern Neve Punch | Big, punchy, clean low end, open top | Modern trap + R&B crossover, big 808s |
| 11 | EaSkiB50Pre | EA-SKI B-50 — discrete mic preamp | Transformer warmth, PHAT weight, 2-band EQ | Vocals, drum machines, mix-bus weight |
| 12 | MasterSuite | Ozone-style mastering suite | 4-band EQ, dynamics, exciter, imager, maximizer, dither | Final master, last in the chain |

Each plugin's README has its exact chain, programs and tweak-first notes.
The preset values come from `top-10-boards-mastering-presets.md` — the
Top 10 Boards presets built from MPC stock + Bill's added plugins.

## Install (MPC One Gen 1, OS 3.10.1+)

1. On the MPC: Preferences → Enhancements (Beta) → turn on
   **Enable Enhancements** and **External Plugin Support**.
2. Unzip the plugin zip, copy the `Fleet Warzone - VST - <Name>` folder
   into `VST2 Plugins` on your MPC drive.
3. Restart the MPC app (save your project first!) so it rescans.
   The plugin appears under **External Plugins**.
4. Load it on the mix bus or Main Output (MENU → Track Mixer →
   Effects → Outputs → Out 1/2).

Gen 1 is 32-bit ARM — it loads the `*-arm32.so`. The arm64 build is
included for newer 64-bit MPCs (Live II, One+, Key 61, X SE).

Effects also run on the MPC Sample as Knob FX (firmware v1.4.0+):
install through the microSD card in SD Card Access mode; the 3 knobs +
3 SHIFT knobs per plugin are in each plugin.json.

## Layout

- `DSP/` — shared DSP core: `Ssl4000Dsp.h` (channel strip, biquads),
  `Ssl4000ConsoleDsp.h` (bus compressor), `Top10BoardsDsp.h`
  (EQ4, EQP tube EQ, soft clipper, tape saturation, M/S width,
  enhancer, lookahead maximizer, 3-band filter bank),
  `MasterSuiteDsp.h` (exciter + full mastering chain for MasterSuite)
- `MPC/plugins/<Name>/` — one folder per plugin: `plugin.json`,
  `ui.json`, `src/plugin.cpp` (+ DSP headers), `README.md`
- `tests/` — standalone g++ DSP checks (`test_boards.cpp`, `test_b50.cpp`, `test_mastersuite.cpp`)
- `docs/images/` — UI mockups of each plugin's editor (mockups of the
  coded editors, not screenshots)

## Build (developers)

Needs the MPC Plugin SDK + Python 3 + Zig (the SDK fetches it):

```
python3 tools/build.py plugins/<Name>        # native + arm32 + arm64 + validate
.sdk-tools/host_sim plugins/<Name>/build/native/<slug>.so test --wav build/test.wav
python3 tools/package.py plugins/<Name>      # shareable zip
```

Every plugin ships only after: standalone DSP test passes, SDK build is
0 errors / 0 warnings with the arm32 file present, and host_sim passes
with 0 failures / 0 warnings.

## Honest limits

- These are "in the style of" the named boards, built from the preset
  chains — original DSP, **not** the actual consoles, **not** official
  products of SSL / Neve / API / Trident / Harrison / EMI / Helios /
  Rupert Neve Designs, and **not** 1:1 emulations.
- The B-50 preamp is "in the style of" the EA-SKI B-50 — **not** the
  official DeAnalog B-50 plugin (being made with the designers, no
  release date yet), **not** affiliated with E-A-SKI, T.H.E. Company
  or DeAnalog, and **not** a 1:1 emulation. No official circuit specs
  or EQ frequencies are published; the EQ frequencies here are musical
  defaults (LOW ~100 Hz, HIGH ~10 kHz).
- MasterSuite is "in the style of" iZotope Ozone — **not** Ozone,
  **not** affiliated with iZotope, and **not** a 1:1 emulation. What
  Ozone can do that this cannot: Master Assistant (AI), IRC limiter
  modes, spectral shaping, codec preview, multiband dynamics, per-band
  exciter/imager. This is one fixed single-band chain with our own
  limiter characters (Modern / Vintage / Transparent).
- An MPC insert is stereo (2 in / 2 out, 44.1 kHz, no MIDI). Each
  plugin is a mix-bus mastering chain, not a whole console.
- All values are starting points from the presets — set by ear on your
  beat, in context. Targets: peaks −6 dBFS before the limiter, final
  −9 to −7 LUFS, true peak under −1 dBFS. Check mono after any width move.

## Licence

MIT — Copyright 2026 Fleet Warzone. See LICENSE.
