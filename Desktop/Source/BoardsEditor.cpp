#include "BoardsEditor.h"

using namespace juce;

// ---------------------------------------------------------------- LookAndFeel
void BoardsLookAndFeel::drawRotarySlider(Graphics& g, int x, int y, int w, int h,
                                         float sliderPos, float startAngle,
                                         float endAngle, Slider&) {
    const float radius = jmin(w, h) * 0.5f - 3.0f;
    const float cx = x + w * 0.5f, cy = y + h * 0.5f;
    ColourGradient grad(Colour(0xff3d3d3d), cx, cy - radius,
                        Colour(0xff161616), cx, cy + radius, false);
    g.setGradientFill(grad);
    g.fillEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f);
    g.setColour(Colour(0xff5a5a5a));
    g.drawEllipse(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f, 1.0f);
    const float angle = startAngle + sliderPos * (endAngle - startAngle);
    Path arc;
    arc.addArc(cx - radius - 3.0f, cy - radius - 3.0f, (radius + 3.0f) * 2.0f,
               (radius + 3.0f) * 2.0f, startAngle, angle);
    g.setColour(accent);
    g.strokePath(arc, PathStrokeType(2.5f));
    const float px = cx + std::sin(angle) * (radius - 6.0f);
    const float py = cy - std::cos(angle) * (radius - 6.0f);
    g.setColour(Colours::white);
    g.drawLine(cx, cy, px, py, 2.0f);
    g.setColour(Colour(0xff777777));
    g.fillEllipse(cx - 3.0f, cy - 3.0f, 6.0f, 6.0f);
}

void BoardsLookAndFeel::drawToggleButton(Graphics& g, ToggleButton& button,
                                         bool /*highlighted*/, bool /*down*/) {
    auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);
    const bool on = button.getToggleState();
    g.setColour(on ? accent : Colour(0xff2a2a2a));
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(on ? Colours::white : Colour(0xff8a8a8a));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
    g.setFont(Font(12.0f, Font::bold));
    g.setColour(on ? Colours::white : Colour(0xffb0b0b0));
    g.drawText(button.getButtonText(), bounds, Justification::centred);
}

void BoardsLookAndFeel::drawLinearSlider(Graphics& g, int x, int y, int w, int h,
                                         float sliderPos, float /*minPos*/,
                                         float /*maxPos*/,
                                         const Slider::SliderStyle style,
                                         Slider&) {
    if (style != Slider::LinearHorizontal) return;
    auto track = Rectangle<float>((float)x, y + h * 0.5f - 2.0f, (float)w, 4.0f);
    g.setColour(Colour(0xff333333));
    g.fillRoundedRectangle(track, 2.0f);
    auto thumb = Rectangle<float>(sliderPos - 7.0f, y + h * 0.5f - 10.0f, 14.0f, 20.0f);
    g.setColour(Colour(0xffc8c8c8));
    g.fillRoundedRectangle(thumb, 3.0f);
    g.setColour(accent);
    g.drawRoundedRectangle(thumb, 3.0f, 1.5f);
}

void BoardsLookAndFeel::drawComboBox(Graphics& g, int width, int height,
                                     bool /*isButtonDown*/, int buttonX, int buttonY,
                                     int buttonW, int buttonH, ComboBox& box) {
    auto bounds = Rectangle<float>(0, 0, (float)width, (float)height);
    g.setColour(Colour(0xff242424));
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(Colour(0xff555555));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
    g.setColour(Colour(0xffe8e8e8));
    g.setFont(Font(13.0f, Font::bold));
    g.drawText(box.getText(), 8, 0, width - buttonW - 10, height,
               Justification::centredLeft, true);
    Path arrow;
    const float ax = buttonX + buttonW * 0.5f, ay = buttonY + buttonH * 0.5f;
    arrow.addTriangle(ax - 5, ay - 3, ax + 5, ay - 3, ax, ay + 4);
    g.setColour(Colour(0xffaaaaaa));
    g.fillPath(arrow);
}

// ---------------------------------------------------------------- GrMeter
void GrMeter::paint(Graphics& g) {
    auto bounds = getLocalBounds().toFloat();
    g.setColour(Colour(0xff222222));
    g.fillRoundedRectangle(bounds, 3.0f);
    const float frac = jlimit(0.0f, 1.0f, -grDb_ / 24.0f);
    if (frac > 0.001f) {
        auto fill = bounds.withHeight(bounds.getHeight() * frac);
        ColourGradient grad(Colour(0xffe8b020), bounds.getCentreX(), bounds.getBottom(),
                            Colour(0xffe02020), bounds.getCentreX(), bounds.getY(), false);
        g.setGradientFill(grad);
        g.fillRoundedRectangle(fill, 3.0f);
    }
    g.setColour(Colour(0xffe8e8e8));
    g.setFont(Font(10.0f, Font::bold));
    g.drawText(String(grDb_, 1) + " dB", bounds.removeFromBottom(16),
               Justification::centred);
}

// ---------------------------------------------------------------- LevelMeter
void LevelMeter::setLevels(float l, float r, float lufs) {
    l_ = l;
    r_ = r;
    holdL_ = jmax(l, holdL_ * 0.985f);
    holdR_ = jmax(r, holdR_ * 0.985f);
    lufsText_ = lufs <= -69.0f ? "-inf" : String(lufs, 1);
    repaint();
}

static float dbToFrac(float db) { return jlimit(0.0f, 1.0f, (db + 60.0f) / 60.0f); }

void LevelMeter::paint(Graphics& g) {
    auto bounds = getLocalBounds();
    auto textArea = bounds.removeFromBottom(34);
    auto meterArea = bounds.reduced(4, 4);
    const int barW = (meterArea.getWidth() - 8) / 2;
    const float dbL = 20.0f * std::log10(l_ + 1e-6f);
    const float dbR = 20.0f * std::log10(r_ + 1e-6f);
    const float holdDbL = 20.0f * std::log10(holdL_ + 1e-6f);
    const float holdDbR = 20.0f * std::log10(holdR_ + 1e-6f);
    auto drawBar = [&](int x, float db, float holdDb) {
        auto bar = Rectangle<float>((float)x, (float)meterArea.getY(),
                                    (float)barW, (float)meterArea.getHeight());
        g.setColour(Colour(0xff222222));
        g.fillRoundedRectangle(bar, 2.0f);
        const float frac = dbToFrac(db);
        if (frac > 0.001f) {
            auto fill = bar.withHeight(bar.getHeight() * frac);
            fill.setY(bar.getBottom() - fill.getHeight());
            ColourGradient grad(Colour(0xff30c050), bar.getCentreX(), bar.getBottom(),
                                Colour(0xffe02020), bar.getCentreX(), bar.getY(), false);
            g.setGradientFill(grad);
            g.fillRoundedRectangle(fill, 2.0f);
        }
        const float hy = bar.getBottom() - bar.getHeight() * dbToFrac(holdDb);
        g.setColour(Colours::white);
        g.fillRect(Rectangle<float>(bar.getX(), hy - 1.0f, bar.getWidth(), 2.0f));
    };
    drawBar(meterArea.getX(), dbL, holdDbL);
    drawBar(meterArea.getX() + barW + 8, dbR, holdDbR);
    g.setColour(Colour(0xffb0b0b0));
    g.setFont(Font(10.0f, Font::bold));
    g.drawText("OUT", textArea.removeFromTop(12), Justification::centred);
    g.setColour(Colour(0xffe8e8e8));
    g.setFont(Font(11.0f, Font::bold));
    g.drawText(lufsText_, textArea, Justification::centred);
}

// ---------------------------------------------------------------- EqCurveDisplay
void EqCurveDisplay::paint(Graphics& g) {
    auto bounds = getLocalBounds().reduced(6);
    g.setColour(Colour(0xff0d0d0d));
    g.fillRoundedRectangle(bounds.toFloat(), 4.0f);
    const float fMin = 20.0f, fMax = 20000.0f;
    auto xFor = [&](float f) {
        return bounds.getX() + (std::log10(f / fMin) / std::log10(fMax / fMin)) * bounds.getWidth();
    };
    auto yFor = [&](float db) {
        return bounds.getY() + (18.0f - jlimit(-18.0f, 18.0f, db)) / 36.0f * bounds.getHeight();
    };
    // Grid
    g.setColour(Colour(0xff232323));
    for (float f : {20.0f, 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f})
        g.drawLine(xFor(f), (float)bounds.getY(), xFor(f), (float)bounds.getBottom(), 1.0f);
    for (float db : {12.0f, 6.0f, 0.0f, -6.0f, -12.0f})
        g.drawLine((float)bounds.getX(), yFor(db), (float)bounds.getRight(), yFor(db), 1.0f);
    // Spectrum behind the curve (MasterSuite only).
    if (proc_.spec.hasSpectrum) {
        const auto accent = Colour(proc_.spec.accent);
        for (int b = 0; b < BoardsProcessor::kSpectrumBins; ++b) {
            float v = proc_.spectrum[(size_t)b].load();
            dispSpectrum_[b] = jmax(v, dispSpectrum_[b] * 0.92f);
            const double f0 = 20.0 * std::pow(1000.0, (double)b / BoardsProcessor::kSpectrumBins);
            const double f1 = 20.0 * std::pow(1000.0, (double)(b + 1) / BoardsProcessor::kSpectrumBins);
            const float x0 = xFor((float)f0), x1 = xFor((float)f1);
            const float h = dispSpectrum_[b] * bounds.getHeight() * 0.85f;
            g.setColour(accent.withAlpha(0.28f));
            g.fillRect(Rectangle<float>(x0 + 1.0f, bounds.getBottom() - h, x1 - x0 - 1.0f, h));
        }
    }
    // Curve from the live EQ parameters.
    constexpr int kPoints = 128;
    float freqs[kPoints], mags[kPoints];
    for (int i = 0; i < kPoints; ++i)
        freqs[i] = fMin * std::pow(fMax / fMin, (float)i / (kPoints - 1));
    proc_.fillEqCurve(freqs, mags, kPoints);
    Path curve;
    curve.startNewSubPath(xFor(freqs[0]), yFor(mags[0]));
    for (int i = 1; i < kPoints; ++i)
        curve.lineTo(xFor(freqs[i]), yFor(mags[i]));
    const auto accent = Colour(proc_.spec.accent);
    Path fill = curve;
    fill.lineTo(xFor(freqs[kPoints - 1]), (float)bounds.getBottom());
    fill.lineTo(xFor(freqs[0]), (float)bounds.getBottom());
    fill.closeSubPath();
    g.setColour(accent.withAlpha(0.12f));
    g.fillPath(fill);
    g.setColour(accent);
    g.strokePath(curve, PathStrokeType(2.0f));
    // Labels
    g.setColour(Colour(0xff909090));
    g.setFont(Font(10.0f));
    for (float f : {20.0f, 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f}) {
        String t = f >= 1000.0f ? String(f / 1000.0f, 0) + "k" : String((int)f);
        g.drawText(t, (int)xFor(f) - 14, bounds.getBottom() - 12, 28, 12, Justification::centred);
    }
    for (float db : {12.0f, 0.0f, -12.0f})
        g.drawText((db > 0 ? "+" : "") + String((int)db), bounds.getX() + 2, (int)yFor(db) - 6, 30, 12,
                   Justification::centredLeft);
}

// ---------------------------------------------------------------- VuMeter
void VuMeter::paint(Graphics& g) {
    auto bounds = getLocalBounds().toFloat();
    g.setColour(Colour(0xff1a1408));
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(Colour(0xff6a5a30));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
    // Needle ballistics: fast up, slower down (VU-style).
    const float k = targetDb_ > needleDb_ ? 0.35f : 0.12f;
    needleDb_ += (targetDb_ - needleDb_) * k;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getBottom() - 26.0f;
    const float r = bounds.getHeight() * 0.72f;
    auto angleFor = [&](float db) {
        return jmap(jlimit(-20.0f, 3.0f, db), -20.0f, 3.0f, -0.9f, 0.9f);
    };
    // Arc + ticks
    g.setColour(Colour(0xffe8c060));
    Path arc;
    arc.addArc(cx - r, cy - r, r * 2.0f, r * 2.0f, -MathConstants<float>::pi * 0.5f - 0.9f,
               -MathConstants<float>::pi * 0.5f + 0.9f);
    g.strokePath(arc, PathStrokeType(1.5f));
    g.setFont(Font(11.0f, Font::bold));
    for (float db : {-20.0f, -10.0f, -7.0f, -5.0f, -3.0f, 0.0f, 3.0f}) {
        const float a = angleFor(db);
        const float x1 = cx + std::sin(a) * (r - 8.0f), y1 = cy - std::cos(a) * (r - 8.0f);
        const float x2 = cx + std::sin(a) * r, y2 = cy - std::cos(a) * r;
        g.drawLine(x1, y1, x2, y2, 1.5f);
        String t = db > 0 ? "+" + String((int)db) : String((int)db);
        g.drawText(t, (int)(cx + std::sin(a) * (r - 26.0f)) - 12, (int)(cy - std::cos(a) * (r - 26.0f)) - 7,
                   24, 14, Justification::centred);
    }
    // Needle
    const float na = angleFor(needleDb_);
    g.setColour(Colour(0xffffd080));
    g.drawLine(cx, cy, cx + std::sin(na) * (r - 4.0f), cy - std::cos(na) * (r - 4.0f), 2.0f);
    g.setColour(Colour(0xff8a7a40));
    g.fillEllipse(cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);
    // SIG / CLIP LEDs: dot left, label right of it, both vertically centred
    // in the row (labels below the dots only got 7 px and were clipped).
    auto ledRow = bounds.removeFromBottom(22.0f);
    auto sig = ledRow.removeFromLeft(ledRow.getWidth() * 0.5f);
    auto clip = ledRow;
    g.setColour(signal_ ? Colour(0xff30e050) : Colour(0xff223322));
    g.fillEllipse(sig.getX() + 10.0f, sig.getCentreY() - 6.0f, 12.0f, 12.0f);
    g.setColour(Colour(0xffb0b0b0));
    g.setFont(Font(10.0f, Font::bold));
    g.drawText("SIG", (int)(sig.getX() + 26.0f), (int)sig.getY(),
               (int)(sig.getWidth() - 26.0f), (int)sig.getHeight(), Justification::centredLeft);
    g.setColour(clip_ ? Colour(0xffe02020) : Colour(0xff332222));
    g.fillEllipse(clip.getX() + 10.0f, clip.getCentreY() - 6.0f, 12.0f, 12.0f);
    g.setColour(Colour(0xffb0b0b0));
    g.drawText("CLIP", (int)(clip.getX() + 26.0f), (int)clip.getY(),
               (int)(clip.getWidth() - 26.0f), (int)clip.getHeight(), Justification::centredLeft);
    g.setColour(Colour(0xffe8c060));
    g.setFont(Font(13.0f, Font::bold));
    g.drawText("VU", bounds.removeFromTop(18), Justification::centred);
}

// ---------------------------------------------------------------- SectionPanel
struct BoardsEditor::SectionPanel : public Component {
    SectionPanel(BoardsProcessor& proc, const SectionDef& def, BoardsLookAndFeel& laf)
        : proc_(proc), def_(def) {
        title_.setText(def.title, dontSendNotification);
        title_.setJustificationType(Justification::centred);
        title_.setFont(Font(15.0f, Font::bold));
        title_.setColour(Label::textColourId, Colour(0xffe8e8e8));
        addAndMakeVisible(title_);
        for (auto& sp : def.params) {
            auto* param = proc_.apvts.getParameter(sp.id);
            const String label = sp.label[0] != '\0' ? String(sp.label)
                                                     : (param != nullptr ? param->getName(64) : String(sp.id));
            if (dynamic_cast<AudioParameterBool*>(param) != nullptr) {
                auto t = std::make_unique<ToggleButton>(label);
                addAndMakeVisible(t.get());
                buttonAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(
                    proc_.apvts, sp.id, *t));
                toggles_.push_back(std::move(t));
            } else if (auto* choice = dynamic_cast<AudioParameterChoice*>(param)) {
                auto c = std::make_unique<ComboBox>();
                for (int i = 0; i < choice->choices.size(); ++i)
                    c->addItem(choice->choices[i], i + 1);
                c->setSelectedId(choice->getIndex() + 1, dontSendNotification);
                addAndMakeVisible(c.get());
                comboAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment>(
                    proc_.apvts, sp.id, *c));
                combos_.push_back(std::move(c));
            } else if (dynamic_cast<AudioParameterFloat*>(param) != nullptr) {
                auto s = std::make_unique<Slider>();
                s->setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
                s->setTextBoxStyle(Slider::TextBoxBelow, false, 64, 14);
                if (auto* pd = proc_.findParam(sp.id))
                    s->setTextValueSuffix(String(" ") + pd->unit);
                addAndMakeVisible(s.get());
                auto l = std::make_unique<Label>();
                l->setText(label, dontSendNotification);
                l->setJustificationType(Justification::centred);
                l->setFont(Font(11.0f, Font::bold));
                l->setColour(Label::textColourId, Colour(0xffc8c8c8));
                addAndMakeVisible(l.get());
                sliderAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(
                    proc_.apvts, sp.id, *s));
                knobs_.push_back(std::move(s));
                knobLabels_.push_back(std::move(l));
            }
        }
        if (def.meter != 0) {
            grMeter_ = std::make_unique<GrMeter>();
            addAndMakeVisible(grMeter_.get());
            grLabel_.setText("GR", dontSendNotification);
            grLabel_.setJustificationType(Justification::centred);
            grLabel_.setFont(Font(11.0f, Font::bold));
            grLabel_.setColour(Label::textColourId, Colour(0xffc8c8c8));
            addAndMakeVisible(grLabel_);
        }
    }

    int knobCols() const { return knobs_.size() > 6 ? 3 : 2; }
    int preferredWidth() const {
        return knobCols() * 80 + (grMeter_ ? 36 : 0) + 14;
    }
    int preferredHeight() const {
        const int cols = knobCols();
        const int rows = (int)((knobs_.size() + cols - 1) / cols);
        return 26 + rows * 96 + (toggles_.empty() ? 0 : 36)
               + (int)combos_.size() * 42 + 12;
    }

    void paint(Graphics& g) override {
        auto bounds = getLocalBounds().toFloat();
        g.setColour(Colour(0xff1c1c1c));
        g.fillRoundedRectangle(bounds, 5.0f);
        g.setColour(Colour(0xff383838));
        g.drawRoundedRectangle(bounds, 5.0f, 1.0f);
        g.setColour(Colour(proc_.spec.accent));
        g.fillRect(Rectangle<float>(bounds.getX() + 24.0f, 24.0f, bounds.getWidth() - 48.0f, 2.0f));
    }

    void resized() override {
        auto area = getLocalBounds().reduced(6);
        title_.setBounds(area.removeFromTop(24));
        if (grMeter_) {
            auto meterArea = area.removeFromRight(36);
            grLabel_.setBounds(meterArea.removeFromTop(16));
            grMeter_->setBounds(meterArea.reduced(3, 2));
        }
        const int cols = knobCols();
        int row = 0, col = 0;
        for (size_t i = 0; i < knobs_.size(); ++i) {
            auto cell = Rectangle<int>(area.getX() + col * 80, area.getY() + row * 96, 80, 96);
            knobLabels_[i]->setBounds(cell.removeFromTop(14));
            knobs_[i]->setBounds(cell);
            if (++col >= cols) { col = 0; ++row; }
        }
        const int rows = (int)((knobs_.size() + cols - 1) / cols);
        auto rest = area;
        rest.removeFromTop(rows * 96);
        if (!toggles_.empty()) {
            auto trow = rest.removeFromTop(36);
            const int tw = trow.getWidth() / (int)toggles_.size();
            for (size_t i = 0; i < toggles_.size(); ++i)
                toggles_[i]->setBounds(trow.removeFromLeft(tw).reduced(3, 5));
        }
        for (auto& c : combos_)
            c->setBounds(rest.removeFromTop(42).reduced(4, 5));
    }

    BoardsProcessor& proc_;
    const SectionDef& def_;
    Label title_, grLabel_;
    std::vector<std::unique_ptr<Slider>> knobs_;
    std::vector<std::unique_ptr<Label>> knobLabels_;
    std::vector<std::unique_ptr<ToggleButton>> toggles_;
    std::vector<std::unique_ptr<ComboBox>> combos_;
    std::unique_ptr<GrMeter> grMeter_;
    std::vector<std::unique_ptr<AudioProcessorValueTreeState::SliderAttachment>> sliderAtt_;
    std::vector<std::unique_ptr<AudioProcessorValueTreeState::ButtonAttachment>> buttonAtt_;
    std::vector<std::unique_ptr<AudioProcessorValueTreeState::ComboBoxAttachment>> comboAtt_;
};

// ---------------------------------------------------------------- BoardsEditor
BoardsEditor::BoardsEditor(BoardsProcessor& p)
    : AudioProcessorEditor(p), proc_(p), spec_(p.spec) {
    laf_.accent = Colour(spec_.accent);
    setLookAndFeel(&laf_);
    titleLabel_.setText(spec_.title, dontSendNotification);
    titleLabel_.setFont(Font(22.0f, Font::bold));
    titleLabel_.setColour(Label::textColourId, Colour(0xfff0f0f0));
    addAndMakeVisible(titleLabel_);
    subtitleLabel_.setText(spec_.subtitle, dontSendNotification);
    subtitleLabel_.setFont(Font(12.0f));
    subtitleLabel_.setColour(Label::textColourId, Colour(0xffa0a0a0));
    addAndMakeVisible(subtitleLabel_);
    brandLabel_.setText("FLEET WARZONE", dontSendNotification);
    brandLabel_.setFont(Font(13.0f, Font::bold));
    brandLabel_.setJustificationType(Justification::centredRight);
    brandLabel_.setColour(Label::textColourId, Colour(spec_.accent));
    addAndMakeVisible(brandLabel_);

    if (!spec_.curve.empty()) {
        curve_ = std::make_unique<EqCurveDisplay>(proc_);
        addAndMakeVisible(curve_.get());
    }
    levelMeter_ = std::make_unique<LevelMeter>();
    addAndMakeVisible(levelMeter_.get());

    if (spec_.isPreamp) {
        vu_ = std::make_unique<VuMeter>();
        addAndMakeVisible(vu_.get());
        buildPreamp();
    } else {
        buildSections();
    }

    presetLabel_.setText("PRESET:", dontSendNotification);
    presetLabel_.setFont(Font(12.0f, Font::bold));
    presetLabel_.setColour(Label::textColourId, Colour(0xffb0b0b0));
    addAndMakeVisible(presetLabel_);
    for (int i = 0; i < proc_.getNumPrograms(); ++i)
        presetBox_.addItem(proc_.getProgramName(i), i + 1);
    presetBox_.setSelectedId(proc_.getCurrentProgram() + 1, dontSendNotification);
    presetBox_.onChange = [this] {
        proc_.setCurrentProgram(presetBox_.getSelectedItemIndex());
    };
    addAndMakeVisible(presetBox_);

    masterLabel_.setText("MASTER", dontSendNotification);
    masterLabel_.setFont(Font(12.0f, Font::bold));
    masterLabel_.setColour(Label::textColourId, Colour(spec_.accent));
    addAndMakeVisible(masterLabel_);
    masterSlider_.setSliderStyle(Slider::LinearHorizontal);
    masterSlider_.setTextBoxStyle(Slider::TextBoxRight, false, 58, 16);
    masterSlider_.setTextValueSuffix(" dB");
    addAndMakeVisible(masterSlider_);
    sliderAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(
        proc_.apvts, "master", masterSlider_));

    bypassButton_.setButtonText("BYPASS");
    addAndMakeVisible(bypassButton_);
    buttonAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(
        proc_.apvts, "bypass", bypassButton_));

    srLabel_.setFont(Font(11.0f));
    srLabel_.setColour(Label::textColourId, Colour(0xff909090));
    addAndMakeVisible(srLabel_);
    ioLabel_.setFont(Font(11.0f, Font::bold));
    ioLabel_.setColour(Label::textColourId, Colour(0xffb0b0b0));
    addAndMakeVisible(ioLabel_);
    lufsLabel_.setFont(Font(11.0f, Font::bold));
    lufsLabel_.setColour(Label::textColourId, Colour(spec_.accent));
    addAndMakeVisible(lufsLabel_);

    // Size last: children must exist before the editor is sized, or the
    // standalone leaves them at 0x0 (JUCE lesson learned on the console).
    int width = 0, height = 0;
    if (spec_.isPreamp) {
        width = 880;
        height = 56 + 300 + 58;
    } else {
        int sectionsW = 0, sectionsH = 0;
        for (auto& s : sections_) {
            sectionsW += s->preferredWidth() + 8;
            sectionsH = jmax(sectionsH, s->preferredHeight());
        }
        width = sectionsW + 64 + 24;
        height = 56 + (spec_.curve.empty() ? 0 : 190) + sectionsH + 58 + 8;
    }
    setSize(width, height);
    startTimerHz(30);
}

BoardsEditor::~BoardsEditor() {
    setLookAndFeel(nullptr);
}

void BoardsEditor::buildSections() {
    for (auto& def : spec_.sections) {
        auto panel = std::make_unique<SectionPanel>(proc_, def, laf_);
        addAndMakeVisible(panel.get());
        sections_.push_back(std::move(panel));
    }
}

void BoardsEditor::buildPreamp() {
    // Section 0: the four big knobs (LOW / HIGH / GAIN / OUTPUT).
    // Section 1: the toggle switches (PHAT / PHASE / -10dB / Z / EQ).
    for (auto& sp : spec_.sections[0].params) {
        auto s = std::make_unique<Slider>();
        s->setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle(Slider::TextBoxBelow, false, 64, 16);
        if (auto* pd = proc_.findParam(sp.id))
            s->setTextValueSuffix(String(" ") + pd->unit);
        addAndMakeVisible(s.get());
        auto l = std::make_unique<Label>();
        l->setText(sp.label, dontSendNotification);
        l->setJustificationType(Justification::centred);
        l->setFont(Font(15.0f, Font::bold));
        l->setColour(Label::textColourId, Colour(spec_.accent));
        addAndMakeVisible(l.get());
        sliderAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::SliderAttachment>(
            proc_.apvts, sp.id, *s));
        preampKnobs_.push_back(std::move(s));
        preampKnobLabels_.push_back(std::move(l));
    }
    for (auto& sp : spec_.sections[1].params) {
        auto t = std::make_unique<ToggleButton>(sp.label);
        addAndMakeVisible(t.get());
        buttonAtt_.push_back(std::make_unique<AudioProcessorValueTreeState::ButtonAttachment>(
            proc_.apvts, sp.id, *t));
        preampToggles_.push_back(std::move(t));
    }
}

void BoardsEditor::paint(Graphics& g) {
    g.fillAll(Colour(0xff141414));
    g.setColour(Colour(spec_.accent));
    g.fillRect(0, 54, getWidth(), 2);
}

void BoardsEditor::resized() {
    auto area = getLocalBounds();
    auto header = area.removeFromTop(56);
    brandLabel_.setBounds(header.removeFromRight(190).reduced(8, 14));
    titleLabel_.setBounds(header.removeFromTop(30).reduced(12, 2));
    subtitleLabel_.setBounds(header.reduced(12, 0));

    if (!spec_.curve.empty() && curve_ != nullptr)
        curve_->setBounds(area.removeFromTop(190).reduced(8, 4));

    auto bottom = area.removeFromBottom(58);
    auto bottomRow = bottom.reduced(10, 12);
    presetLabel_.setBounds(bottomRow.removeFromLeft(56));
    presetBox_.setBounds(bottomRow.removeFromLeft(180));
    bottomRow.removeFromLeft(8);
    srLabel_.setBounds(bottomRow.removeFromLeft(64));
    ioLabel_.setBounds(bottomRow.removeFromLeft(168));
    if (spec_.hasSpectrum)
        lufsLabel_.setBounds(bottomRow.removeFromLeft(96));
    else
        lufsLabel_.setBounds(0, 0, 0, 0);
    masterLabel_.setBounds(bottomRow.removeFromLeft(60));
    // Master fader takes what is left (capped), so the bar fits even the
    // narrowest editor; bypass stays visible at the right.
    const int sliderW = jmax(60, jmin(260, bottomRow.getWidth() - 92));
    masterSlider_.setBounds(bottomRow.removeFromLeft(sliderW));
    bottomRow.removeFromLeft(8);
    bypassButton_.setBounds(bottomRow.removeFromLeft(84));

    if (spec_.isPreamp) {
        auto vuArea = area.removeFromRight(180).reduced(8, 6);
        if (vu_ != nullptr) vu_->setBounds(vuArea);
        auto knobArea = area.reduced(8, 6);
        const int kw = knobArea.getWidth() / 4;
        for (size_t i = 0; i < preampKnobs_.size(); ++i) {
            auto cell = Rectangle<int>(knobArea.getX() + (int)i * kw, knobArea.getY(), kw, 190);
            preampKnobLabels_[i]->setBounds(cell.removeFromTop(18));
            preampKnobs_[i]->setBounds(cell.removeFromTop(150));
        }
        auto trow = knobArea.removeFromBottom(56).reduced(10, 8);
        const int tw = trow.getWidth() / (int)preampToggles_.size();
        for (size_t i = 0; i < preampToggles_.size(); ++i)
            preampToggles_[i]->setBounds(trow.removeFromLeft(tw).reduced(5, 4));
        return;
    }

    auto meterArea = area.removeFromRight(64).reduced(4, 2);
    if (levelMeter_ != nullptr) levelMeter_->setBounds(meterArea);
    int x = area.getX() + 8;
    for (auto& s : sections_) {
        s->setBounds(x, area.getY() + 4, s->preferredWidth(), s->preferredHeight());
        x += s->preferredWidth() + 8;
    }
}

void BoardsEditor::timerCallback() {
    // Keep the preset box in sync with the host / program changes.
    const int cur = proc_.getCurrentProgram();
    if (presetBox_.getSelectedItemIndex() != cur)
        presetBox_.setSelectedId(cur + 1, dontSendNotification);

    for (auto& s : sections_)
        if (s->grMeter_ != nullptr)
            s->grMeter_->setGrDb(proc_.getMeterGrDb(s->def_.meter));

    const float inL = proc_.inPeakL.load(), inR = proc_.inPeakR.load();
    const float outL = proc_.outPeakL.load(), outR = proc_.outPeakR.load();
    const float rms = proc_.outRms.load();
    dispOutL_ = jmax(outL, dispOutL_ * 0.86f);
    dispOutR_ = jmax(outR, dispOutR_ * 0.86f);
    dispRms_ += (rms - dispRms_) * 0.3f;
    const float lufs = 20.0f * std::log10(dispRms_ + 1e-6f) + 0.691f; // K-weighting offset, approx
    if (levelMeter_ != nullptr)
        levelMeter_->setLevels(dispOutL_, dispOutR_, lufs);
    if (vu_ != nullptr) {
        vu_->setLevelDb(20.0f * std::log10(dispOutL_ + 1e-6f));
        vu_->setSignal(outL > 0.01f || outR > 0.01f);
        vu_->setClip(outL > 0.99f || outR > 0.99f);
        vu_->repaint();
    }

    const float inDb = 20.0f * std::log10(jmax(inL, inR) + 1e-6f);
    const float outDb = 20.0f * std::log10(jmax(outL, outR) + 1e-6f);
    dispInDb_ = jmax(inDb, dispInDb_ - 1.5f);
    dispOutDb_ = jmax(outDb, dispOutDb_ - 1.5f);
    auto fmtDb = [](float db) {
        return db <= -69.0f ? String("-inf") : String(db, 1);
    };
    ioLabel_.setText("IN " + fmtDb(dispInDb_) + " dB  |  OUT " + fmtDb(dispOutDb_) + " dB",
                     dontSendNotification);
    if (spec_.hasSpectrum)
        lufsLabel_.setText("LUFS " + (lufs <= -69.0f ? String("-inf") : String(lufs, 1)) + " (mom.)",
                           dontSendNotification);
    else
        lufsLabel_.setText("", dontSendNotification);
    const double sr = proc_.getSampleRate();
    srLabel_.setText(sr > 0.0 ? String(sr / 1000.0, 1) + " kHz" : "", dontSendNotification);
    if (curve_ != nullptr) curve_->repaint();
    for (auto& s : sections_)
        if (s->grMeter_ != nullptr) s->grMeter_->repaint();
}
