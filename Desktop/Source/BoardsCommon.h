#pragma once
// BoardsCommon.h — shared framework for the Top 10 Boards / B-50 / MasterSuite
// desktop builds (JUCE 8, VST3 / AU / Standalone).
//
// One base processor class drives all 12 plugins from a data spec
// (PluginSpec): the parameter list, programs, editor sections, EQ-curve
// bands and meter wiring come from the spec; each plugin's generated
// Plugin_<Name>.cpp supplies the spec (parsed from the MPC sources) plus
// its own processChain() — the same DSP stage order as the MPC build.
// The base class owns the APVTS, state save/load, programs, latency,
// live peak/RMS metering and the input spectrum FFT.
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include "Top10BoardsDsp.h"
#include <atomic>
#include <array>
#include <complex>
#include <cstring>
#include <vector>

// ParamDef.kind: 0 = float, 1 = log (skewed) float, 2 = bool, 3 = choice.
// choices is '|' separated, used only for kind 3.
struct ParamDef {
    const char* id = "";
    const char* name = "";
    float lo = 0.0f, hi = 1.0f, def = 0.0f;
    const char* unit = "";
    int kind = 0;
    const char* choices = "";
};

struct ProgramDef {
    const char* name = "";
    std::vector<float> values; // one value per param, in spec.params order
};

struct SectionParam {
    const char* id = "";
    const char* label = ""; // shown under the knob; "" = param name
};

// SectionDef.meter: 0 none, 1 strip GR, 2 bus/VCA GR, 3 maximizer GR, 4 dynamics GR.
struct SectionDef {
    const char* title = "";
    std::vector<SectionParam> params;
    int meter = 0;
};

// One EQ band for the live curve display. type: 0 HP, 1 peak, 2 low shelf,
// 3 high shelf. gainId/freqId name a parameter; if null, fixedGainDb/freq
// are used instead (fixedGainDb is ignored for HP bands).
struct CurveBand {
    int type = 1;
    float freq = 1000.0f;
    const char* gainId = nullptr;
    float fixedGainDb = 0.0f;
    const char* freqId = nullptr;
    float q = 1.0f;
};

struct PluginSpec {
    const char* name = "";
    const char* uid = "";
    const char* title = "";
    const char* subtitle = "";
    juce::uint32 accent = 0xffd02020;
    bool isPreamp = false;   // B-50 layout: big knobs + toggle row + VU meter
    bool hasSpectrum = false; // MasterSuite: FFT spectrum behind the EQ curve
    float latencyMs = 0.0f;  // lookahead of the maximizer stage
    std::vector<ParamDef> params;
    std::vector<ProgramDef> programs;
    std::vector<SectionDef> sections;
    std::vector<CurveBand> curve;
};

class BoardsProcessor : public juce::AudioProcessor {
public:
    static constexpr int kSpectrumBins = 48;

    explicit BoardsProcessor(const PluginSpec& spec);
    const PluginSpec& spec;
    juce::AudioProcessorValueTreeState apvts;

    // --- identity / buses -------------------------------------------------
    const juce::String getName() const override { return spec.name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    double getTailLengthSeconds() const override {
        return (double)spec.latencyMs / 1000.0 + 0.05;
    }
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override;

    // --- programs (the MPC presets, same names and values) ----------------
    int getNumPrograms() override { return (int)spec.programs.size(); }
    int getCurrentProgram() override { return currentProgram_; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String&) override {}

    // --- audio ------------------------------------------------------------
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override;
    void getStateInformation(juce::MemoryBlock& dest) override;
    void setStateInformation(const void* data, int size) override;

    // --- parameter access (mirrors the MPC get()/getBool()) ---------------
    float getF(const char* id) const {
        auto* p = apvts.getRawParameterValue(id);
        return p != nullptr ? p->load() : 0.0f;
    }
    bool getB(const char* id) const { return getF(id) > 0.5f; }
    const ParamDef* findParam(const char* id) const {
        for (auto& p : spec.params)
            if (std::strcmp(p.id, id) == 0) return &p;
        return nullptr;
    }

    // --- live meters (driven by real DSP values; override per plugin) -----
    virtual float getStripGrDb() const { return 0.0f; }
    virtual float getBusGrDb() const { return 0.0f; }
    virtual float getMaxGrDb() const { return 0.0f; }
    virtual float getDynGrDb() const { return 0.0f; }
    float getMeterGrDb(int meter) const {
        switch (meter) {
            case 1: return getStripGrDb();
            case 2: return getBusGrDb();
            case 3: return getMaxGrDb();
            case 4: return getDynGrDb();
            default: return 0.0f;
        }
    }
    // EQ curve magnitude (dB) at the given frequencies, from the live params.
    void fillEqCurve(const float* freqs, float* magsDb, int n) const;

    // Block peak (linear) and RMS, written every block; the editor decays them.
    std::atomic<float> inPeakL{0.0f}, inPeakR{0.0f};
    std::atomic<float> outPeakL{0.0f}, outPeakR{0.0f};
    std::atomic<float> outRms{0.0f};
    // Spectrum magnitudes 0..1 (20 Hz..20 kHz, log spaced), audio thread writes.
    std::array<std::atomic<float>, kSpectrumBins> spectrum{};

protected:
    virtual void processChain(float* outL, float* outR, int n) = 0;
    virtual void prepareChain(double sampleRate) = 0;
    virtual void resetChain() = 0;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout(
        const PluginSpec& spec);
    void updateMeters(const float* l, const float* r, int n, bool input);
    void feedSpectrum(const float* l, const float* r, int n);

    int currentProgram_ = 0;
    juce::dsp::FFT fft_{10}; // 1024-point FFT for the spectrum display
    std::vector<float> fftIn_;
    std::vector<float> fftWindow_;
    int fftPos_ = 0;
};
