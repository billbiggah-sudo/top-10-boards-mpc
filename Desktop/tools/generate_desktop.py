#!/usr/bin/env python3
"""Generate JUCE desktop processors for the Top 10 Boards + B-50 + MasterSuite.

Reads each MPC plugin.cpp (the source of truth for parameters, programs,
DSP wiring and process order) and emits Desktop/Source/Plugin_<Name>.h/.cpp
using the shared BoardsProcessor/BoardsEditor framework.

ZERO DSP/parameter/uid/name changes: parameter ids, labels, ranges,
defaults, program names/values and the process() stage order are copied
verbatim from the MPC sources. Only the host glue changes (mpc::Plugin ->
juce::AudioProcessor, get(kX) -> getF("id")).

Usage: python3 generate_desktop.py   (run from Desktop/tools/)
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
DESKTOP = os.path.abspath(os.path.join(HERE, ".."))
SRC = os.path.join(DESKTOP, "Source")
PLUGINS_DIR = os.path.join(REPO, "MPC", "plugins")

PLUGINS = [
    "Api1608Punch", "EaSkiB50Pre", "Harrison32CGlue", "Helios69Aggressive",
    "MasterSuite", "Neve8078Warm", "Neve88RClean", "Rnd5088Punch",
    "Ssl4000GMaster", "Ssl9000JOpen", "Tg12345Vintage", "TridentASilky",
]

with open(os.path.join(HERE, "specs.json")) as f:
    SPECS = json.load(f)


def brace_match(text, start):
    """start = index of '{'; return index just past the matching '}'."""
    depth = 0
    i = start
    while i < len(text):
        c = text[i]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1
    raise ValueError("unbalanced braces")


def extract_fn(text, sig_re):
    m = sig_re.search(text)
    if not m:
        return ""
    b = text.index("{", m.end())
    e = brace_match(text, b)
    return text[b + 1:e - 1]


def split_args(s):
    """Split a comma list, respecting quotes and {} [] ()."""
    out, cur, depth, q = [], "", 0, None
    for ch in s:
        if q:
            cur += ch
            if ch == q:
                q = None
        elif ch in "\"'":
            q = ch
            cur += ch
        elif ch in "{[(":
            depth += 1
            cur += ch
        elif ch in "}]":
            depth -= 1
            cur += ch
        elif ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def num(s):
    return float(s.replace("f", "").strip())


def parse_params(src):
    params = []
    for line in src.splitlines():
        line = line.strip()
        m = re.match(r"addParam\((\w+)\((.*)\)\);$", line)
        if not m:
            continue
        kind, args = m.group(1), split_args(m.group(2))
        pid, label = args[0].strip('"'), args[1].strip('"')
        if kind in ("floatParam", "logParam"):
            lo, hi, dflt = num(args[2]), num(args[3]), num(args[4])
            unit = args[5].strip('"') if len(args) > 5 else ""
            params.append({"id": pid, "name": label, "lo": lo, "hi": hi,
                           "def": dflt, "unit": unit,
                           "kind": 1 if kind == "logParam" else 0,
                           "choices": ""})
        elif kind == "boolParam":
            dflt = args[2].strip() == "true"
            params.append({"id": pid, "name": label, "lo": 0.0, "hi": 1.0,
                           "def": 1.0 if dflt else 0.0, "unit": "",
                           "kind": 2, "choices": ""})
        elif kind == "choiceParam":
            choices = re.findall(r'"([^"]+)"', args[2])
            dflt = int(num(args[3]))
            params.append({"id": pid, "name": label, "lo": 0.0,
                           "hi": float(len(choices) - 1), "def": float(dflt),
                           "unit": "", "kind": 3, "choices": "|".join(choices)})
    return params


def parse_programs(src):
    progs = []
    for m in re.finditer(r'addProgram\("([^"]+)",\s*\{([^}]*)\}\)', src):
        vals = [num(v) for v in split_args(m.group(2))]
        progs.append({"name": m.group(1), "values": vals})
    return progs


def parse_enum(src):
    m = re.search(r"enum Params \{(.*?)\};", src, re.S)
    body = re.sub(r"//[^\n]*", "", m.group(1))  # strip // comments first
    names = []
    for part in body.split(","):
        tok = part.strip().split()[0] if part.strip().split() else ""
        if tok and tok != "kNumParams":
            names.append(tok)
    return names


def translate_process(body, enum_names, params):
    """Translate an MPC process() body to a JUCE processChain() body."""
    id_by_enum = {e: params[i]["id"] for i, e in enumerate(enum_names)}
    # Strip the MPC input-copy preamble.
    body = re.sub(
        r"const float\* inL = ctx\.inputs\[0\];.*?if \(outL != inL \|\| outR != inR\) \{\s*"
        r"for \(int i = 0; i < ctx\.numFrames; \+\+i\) \{ outL\[i\] = inL\[i\]; outR\[i\] = inR\[i\]; \}\s*\}\s*",
        "", body, flags=re.S)
    # Bypass is handled by the base class (buffer passes through untouched).
    body = re.sub(r"\s*if \(getBool\(kBypass\)\) return; // dry passthrough\n", "\n", body)
    body = body.replace("ctx.numFrames", "n")
    body = re.sub(r"getBool\((k\w+)\)",
                  lambda m: 'getB("' + id_by_enum[m.group(1)] + '")', body)
    body = re.sub(r"getInt\((k\w+)\)",
                  lambda m: '(int) getF("' + id_by_enum[m.group(1)] + '")', body)
    body = re.sub(r"get\((k\w+)\)",
                  lambda m: 'getF("' + id_by_enum[m.group(1)] + '")', body)
    # Dedent by 4 spaces (MPC body is indented one extra level).
    lines = []
    for line in body.splitlines():
        lines.append(line[4:] if line.startswith("    ") else line)
    body = "\n".join(lines).strip("\n")
    return body


def cpp_str(s):
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def fnum(v):
    if v == int(v):
        return f"{int(v)}.0f"
    return repr(float(v)) + "f"


def emit_spec(name, params, programs, spec):
    out = []
    out.append(f"static const PluginSpec kSpec_{name} = {{")
    out.append(f"    {cpp_str(name)},")
    pj = json.load(open(os.path.join(PLUGINS_DIR, name, "plugin.json")))
    out.append(f"    {cpp_str(pj['uid'])},")
    out.append(f"    {cpp_str(spec['title'])},")
    out.append(f"    {cpp_str(spec['subtitle'])},")
    out.append(f"    (juce::uint32){spec['accent']},")
    out.append(f"    {'true' if spec.get('isPreamp') else 'false'},")
    out.append(f"    {'true' if spec.get('hasSpectrum') else 'false'},")
    out.append(f"    {spec.get('latencyMs', 0.0)}f,")
    # params
    out.append("    {")
    for p in params:
        out.append("        { %s, %s, %s, %s, %s, %s, %d, %s }," % (
            cpp_str(p["id"]), cpp_str(p["name"]), fnum(p["lo"]), fnum(p["hi"]),
            fnum(p["def"]), cpp_str(p["unit"]), p["kind"], cpp_str(p["choices"])))
    out.append("    },")
    # programs
    out.append("    {")
    for pr in programs:
        vals = ", ".join(fnum(v) for v in pr["values"])
        out.append(f"        {{ {cpp_str(pr['name'])}, {{ {vals} }} }},")
    out.append("    },")
    # sections
    out.append("    {")
    meter_map = {"": 0, "strip": 1, "bus": 2, "max": 3, "dyn": 4}
    for s in spec["sections"]:
        out.append(f"        {{ {cpp_str(s['title'])}, {{")
        for pid, label in s["params"]:
            out.append(f"            {{ {cpp_str(pid)}, {cpp_str(label)} }},")
        out.append(f"        }}, {meter_map[s.get('meter', '')]} }},")
    out.append("    },")
    # curve bands
    out.append("    {")
    type_map = {"hp": 0, "peak": 1, "lowshelf": 2, "highshelf": 3}
    for b in spec.get("curve", []):
        gid = cpp_str(b["gainId"]) if b.get("gainId") else "nullptr"
        fid = cpp_str(b["freqId"]) if b.get("freqId") else "nullptr"
        out.append("        { %d, %s, %s, %s, %s, %s }," % (
            type_map[b["type"]], fnum(b.get("freq", 0.0)), gid,
            fnum(b.get("fixedGain", 0.0)), fid, fnum(b.get("q", 1.0))))
    out.append("    },")
    out.append("};")
    return "\n".join(out)


def gen_plugin(name):
    src_path = os.path.join(PLUGINS_DIR, name, "src", "plugin.cpp")
    src = open(src_path).read()
    params = parse_params(src)
    programs = parse_programs(src)
    enum_names = parse_enum(src)
    assert len(params) == len(enum_names), \
        f"{name}: {len(params)} params vs {len(enum_names)} enum entries"
    for pr in programs:
        assert len(pr["values"]) == len(params), \
            f"{name} program {pr['name']}: {len(pr['values'])} values vs {len(params)} params"
    spec = SPECS[name]

    m = re.search(r"class (\w+) : public mpc::Plugin", src)
    cls = m.group(1)
    assert cls == name, f"{name}: MPC class is {cls}"

    process_body = extract_fn(src, re.compile(
        r"void process\(mpc::ProcessContext& ctx\) override"))
    process_juce = translate_process(process_body, enum_names, params)
    assert "ctx." not in process_juce and "mpc::" not in process_juce, \
        f"{name}: untranslated MPC glue left in process body"
    assert "get(k" not in process_juce, f"{name}: untranslated get() left"

    prepare_body = extract_fn(src, re.compile(
        r"void prepare\(double sampleRate, int /\*maxBlockSize\*/\) override"))
    reset_body = extract_fn(src, re.compile(r"void reset\(\) override"))

    # Member declarations: last private: block of the class.
    priv = src.rsplit("private:", 1)[1]
    members = priv[:priv.rfind("};")].strip()
    member_lines = [ln.strip() for ln in members.splitlines() if ln.strip()]

    # Local ColorComp struct (Harrison32CGlue / Tg12345Vintage): copy it,
    # adding a GR getter (desktop-only addition to a local helper struct).
    color_struct = ""
    m = re.search(r"struct ColorComp \{", src)
    if m:
        e = brace_match(src, src.index("{", m.start()))
        # Include the trailing ';' that terminates the struct declaration.
        if e < len(src) and src[e] == ";":
            e += 1
        color_struct = src[m.start():e]
        color_struct = color_struct.replace(
            "void reset() { bus_.reset(); }",
            "void reset() { bus_.reset(); }\n"
            "    float getGainReductionDb() const { return bus_.getGainReductionDb(); }")

    includes = []
    if name == "MasterSuite":
        includes.append('#include "MasterSuiteDsp.h"')
    elif name == "EaSkiB50Pre":
        includes.append('#include "B50Preamp.h"')
    elif name == "Neve8078Warm":
        includes.append('#include "ColorComp.h"')

    # GR overrides from member names.
    gr = []
    if any("strip_" in ln for ln in member_lines):
        gr.append(("getStripGrDb", "strip_.getGainReductionDb()"))
    if any("vca_" in ln for ln in member_lines):
        gr.append(("getBusGrDb", "vca_.getGainReductionDb()"))
    elif any("bus_" in ln for ln in member_lines):
        gr.append(("getBusGrDb", "bus_.getGainReductionDb()"))
    if any("chain_" in ln for ln in member_lines):
        gr.append(("getDynGrDb", "chain_.getDynReductionDb()"))
        gr.append(("getMaxGrDb", "chain_.getMaxReductionDb()"))
    elif any("max_" in ln for ln in member_lines):
        gr.append(("getMaxGrDb", "max_.getGainReductionDb()"))
    if "color_" in str(member_lines) and color_struct:
        gr.append(("getBusGrDb", "color_.getGainReductionDb()"))

    proc = name + "Processor"
    header = f"""#pragma once
// {name} — Desktop VST3 / AU / Standalone, JUCE 8.
// Generated from MPC/plugins/{name}/src/plugin.cpp by Desktop/tools/generate_desktop.py.
// Same DSP, parameters, programs and stage order as the MPC build;
// only the host glue is JUCE. Do not hand-edit: regenerate instead.
#include "BoardsCommon.h"
{chr(10).join(includes)}

{color_struct}
class {proc} : public BoardsProcessor {{
public:
    {proc}();
"""
    for fn, _ in gr:
        header += f"    float {fn}() const override;\n"
    header += """protected:
    void processChain(float* outL, float* outR, int n) override;
    void prepareChain(double sampleRate) override;
    void resetChain() override;
private:
"""
    for ln in member_lines:
        header += f"    {ln}\n"
    header += f"    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR({proc})\n}};\n"

    def dedent4(body):
        lines = []
        for line in body.splitlines():
            lines.append(line[4:] if line.startswith("    ") else line)
        return "\n".join(lines).strip("\n")

    cpp = f"""// {name} — Desktop processor. Generated: see header note.
#include "Plugin_{name}.h"
#include "BoardsEditor.h"

{emit_spec(name, params, programs, spec)}

{proc}::{proc}() : BoardsProcessor(kSpec_{name}) {{}}
"""
    for fn, expr in gr:
        cpp += f"\nfloat {proc}::{fn}() const {{ return {expr}; }}\n"
    cpp += f"""
void {proc}::prepareChain(double sampleRate) {{
{dedent4(prepare_body)}
}}

void {proc}::resetChain() {{
{dedent4(reset_body)}
}}

void {proc}::processChain(float* outL, float* outR, int n) {{
{process_juce}
}}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {{
    return new {proc}();
}}
"""
    with open(os.path.join(SRC, f"Plugin_{name}.h"), "w") as f:
        f.write(header)
    with open(os.path.join(SRC, f"Plugin_{name}.cpp"), "w") as f:
        f.write(cpp)
    print(f"{name}: {len(params)} params, {len(programs)} programs, "
          f"{len(spec['sections'])} sections")


def main():
    os.makedirs(SRC, exist_ok=True)
    # Per-plugin DSP headers live in the MPC plugin sources. Copy them into
    # Desktop/Source/ (verbatim, re-synced on every run) instead of adding
    # the MPC src/ dirs to the include path: those dirs also hold COPIES of
    # the shared DSP headers, and #pragma once is per-path, so including
    # from both places redefines every symbol. With the copies here, their
    # #include "Top10BoardsDsp.h" resolves to the single repo DSP/ copy.
    for plugin, header in (("EaSkiB50Pre", "B50Preamp.h"),
                           ("Neve8078Warm", "ColorComp.h")):
        src_h = os.path.join(PLUGINS_DIR, plugin, "src", header)
        dst_h = os.path.join(SRC, header)
        with open(src_h) as f:
            data = f.read()
        with open(dst_h, "w") as f:
            f.write(data)
        print(f"synced {header} from MPC/plugins/{plugin}/src/ "
              f"({len(data)} bytes)")
    for name in PLUGINS:
        gen_plugin(name)


if __name__ == "__main__":
    main()
