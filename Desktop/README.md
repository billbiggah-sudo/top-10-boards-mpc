# Desktop builds — Top 10 Boards + EA-SKI B-50 + MasterSuite

JUCE 8 desktop versions (Linux VST3 + Standalone here; the same source
builds VST3 / AU / Standalone on macOS with Xcode) of the 12 plugins in
this repo. Same DSP, parameters, presets, uids and names as the MPC One
builds — only the host glue is JUCE, with a real editor on top.

## Build (Linux)

```sh
cmake -S Desktop -B ~/workspace/mpc-ssl4000/boards-desktop-build
cmake --build ~/workspace/mpc-ssl4000/boards-desktop-build -j1
```

Build with `-j1`: the VM has 1.5 shared CPUs and another worker may be
building MPC plugins at the same time. JUCE is reused from
`~/workspace/mpc-ssl4000/linux-desktop-build/_deps/juce-src` (set via
`FETCHCONTENT_SOURCE_DIR_JUCE` in `Desktop/CMakeLists.txt`) and its
modules are compiled once into the `BoardsJuce` static library, shared
by all 12 plugin targets.

Artefacts land in `<build>/<Plugin>_artefacts/Release/`:
`<Plugin>.vst3` (with `Contents/x86_64-linux/<Plugin>.so` inside) and the
`<Plugin>` standalone executable, which runs with no DAW.

## Files

- `Source/BoardsCommon.h/.cpp` — shared base processor: APVTS from the
  spec, programs (the MPC presets), state save/load, lookahead latency,
  live peak/RMS metering and the input spectrum FFT.
- `Source/BoardsEditor.h/.cpp` — shared editor: section panels per DSP
  stage, rotary knobs, live GR meters, stereo output meter, EQ-curve
  display (FFT spectrum behind it for MasterSuite), VU meter for the
  B-50, preset picker + master fader + bypass in the bottom bar.
- `Source/Plugin_<Name>.h/.cpp` — generated per plugin (see below).
- `tools/generate_desktop.py` + `tools/specs.json` — the generator and
  the hand-written editor spec (section titles, knob labels, meters,
  EQ-curve bands, accent colours). Re-run the generator after any MPC
  parameter change; do not hand-edit the generated files.

## How the generated files are made

`tools/generate_desktop.py` parses each `MPC/plugins/<Name>/src/plugin.cpp`
— parameter ids, labels, ranges, defaults, program names/values, the
enum order, `prepare()`/`reset()` and the `process()` stage order — and
emits a JUCE processor that calls the same DSP with the same values.
`get(kX)` becomes `getF("id")`, `getBool(kX)` becomes `getB("id")`.
No DSP, parameter, uid or name changes.

## macOS

The same `Desktop/CMakeLists.txt` builds VST3 + AU + Standalone on
macOS (AU is macOS-only; the format list is platform-conditional).
Open the CMake project in Xcode or run the same two commands above.
