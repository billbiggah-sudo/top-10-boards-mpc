#pragma once
// BoardsEditor.h — the desktop editor shared by all 12 boards plugins.
// Layout follows the preview mockups: dark panels, one section per DSP
// stage, rotary knobs with value readouts, live GR meters in the comp /
// limiter sections, a live stereo output meter, an EQ-curve display
// (with FFT spectrum for MasterSuite), a VU meter for the B-50 preamp,
// and a bottom bar with the preset picker, master fader and bypass.
// Every meter is driven by real DSP values from the processor.
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "BoardsCommon.h"

class BoardsLookAndFeel : public juce::LookAndFeel_V4 {
public:
    juce::Colour accent = juce::Colour(0xffd02020);
    void drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                          float sliderPos, float startAngle, float endAngle,
                          juce::Slider& slider) override;
    void drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                          bool highlighted, bool down) override;
    void drawLinearSlider(juce::Graphics& g, int x, int y, int w, int h,
                          float sliderPos, float minPos, float maxPos,
                          const juce::Slider::SliderStyle style,
                          juce::Slider& slider) override;
    void drawComboBox(juce::Graphics& g, int width, int height, bool isButtonDown,
                      int buttonX, int buttonY, int buttonW, int buttonH,
                      juce::ComboBox& box) override;
};

// Vertical gain-reduction meter: 0..-24 dB, driven by a real DSP GR value.
class GrMeter : public juce::Component {
public:
    void setGrDb(float db) { grDb_ = db; }
    void paint(juce::Graphics& g) override;
private:
    float grDb_ = 0.0f;
};

// Stereo output level meter with peak-hold lines and a momentary loudness
// readout (RMS-based, K-weighting offset — labelled as approximate).
class LevelMeter : public juce::Component {
public:
    void setLevels(float l, float r, float lufs);
    void paint(juce::Graphics& g) override;
private:
    float l_ = 0.0f, r_ = 0.0f, holdL_ = 0.0f, holdR_ = 0.0f;
    juce::String lufsText_ = "-inf";
};

// Live EQ curve: magnitude response computed from the processor's current
// EQ parameters (same biquad maths as the DSP), with the input spectrum
// drawn behind it when the plugin supplies one.
class EqCurveDisplay : public juce::Component {
public:
    explicit EqCurveDisplay(BoardsProcessor& p) : proc_(p) {}
    void paint(juce::Graphics& g) override;
private:
    BoardsProcessor& proc_;
    float dispSpectrum_[BoardsProcessor::kSpectrumBins] = {};
};

// VU meter with needle ballistics, for the B-50 preamp.
class VuMeter : public juce::Component {
public:
    void setLevelDb(float db) { targetDb_ = db; }
    void setClip(bool clip) { clip_ = clip; }
    void setSignal(bool sig) { signal_ = sig; }
    void paint(juce::Graphics& g) override;
private:
    float targetDb_ = -60.0f, needleDb_ = -60.0f;
    bool clip_ = false, signal_ = false;
};

class BoardsEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit BoardsEditor(BoardsProcessor& p);
    ~BoardsEditor() override; // defined in the .cpp (SectionPanel is complete there)
    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;
    void buildSections();
    void buildPreamp();
    float meterGrDb(int meter) const { return proc_.getMeterGrDb(meter); }

    struct SectionPanel;

    BoardsProcessor& proc_;
    const PluginSpec& spec_;
    BoardsLookAndFeel laf_;

    juce::Label titleLabel_, subtitleLabel_, brandLabel_;
    std::unique_ptr<EqCurveDisplay> curve_;
    std::unique_ptr<LevelMeter> levelMeter_;
    std::unique_ptr<VuMeter> vu_;
    std::vector<std::unique_ptr<SectionPanel>> sections_;

    juce::ComboBox presetBox_;
    juce::Slider masterSlider_;
    juce::ToggleButton bypassButton_;
    juce::Label srLabel_, ioLabel_, lufsLabel_, presetLabel_, masterLabel_;

    // B-50 preamp layout widgets (owned here, placed in resized()).
    std::vector<std::unique_ptr<juce::Slider>> preampKnobs_;
    std::vector<std::unique_ptr<juce::Label>> preampKnobLabels_;
    std::vector<std::unique_ptr<juce::ToggleButton>> preampToggles_;

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtt_;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> buttonAtt_;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtt_;

    // Smoothed meter state (message thread only).
    float dispOutL_ = 0.0f, dispOutR_ = 0.0f, dispRms_ = 0.0f;
    float dispInDb_ = -70.0f, dispOutDb_ = -70.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BoardsEditor)
};
