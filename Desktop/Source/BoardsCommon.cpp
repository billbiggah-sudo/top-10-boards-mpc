#include "BoardsCommon.h"
#include "BoardsEditor.h"
#include <cmath>

using namespace juce;

static std::complex<double> biquadH(const ssl4000::Biquad& b, double freq, double sr) {
    const double w = 2.0 * M_PI * freq / sr;
    const std::complex<double> z1 = std::polar(1.0, -w);
    const std::complex<double> z2 = z1 * z1;
    const std::complex<double> num = (double)b.b0 + (double)b.b1 * z1 + (double)b.b2 * z2;
    const std::complex<double> den = 1.0 + (double)b.a1 * z1 + (double)b.a2 * z2;
    return num / den;
}

AudioProcessorValueTreeState::ParameterLayout BoardsProcessor::createLayout(
    const PluginSpec& spec) {
    AudioProcessorValueTreeState::ParameterLayout layout;
    for (const auto& p : spec.params) {
        const String id(p.id);
        if (p.kind == 2) {
            layout.add(std::make_unique<AudioParameterBool>(
                ParameterID{id, 1}, p.name, p.def > 0.5f));
        } else if (p.kind == 3) {
            StringArray choices = StringArray::fromTokens(p.choices, "|", "");
            layout.add(std::make_unique<AudioParameterChoice>(
                ParameterID{id, 1}, p.name, choices, (int)p.def));
        } else {
            NormalisableRange<float> range(p.lo, p.hi);
            if (p.kind == 1) {
                // Logarithmic knob: centre the skew on the geometric mean.
                const float centre = std::sqrt(std::max(p.lo, 0.001f) * p.hi);
                range.setSkewForCentre(centre);
            }
            layout.add(std::make_unique<AudioParameterFloat>(
                ParameterID{id, 1}, p.name, range, p.def,
                AudioParameterFloatAttributes()
                    .withLabel(p.unit)
                    // 2 decimals everywhere: the editor textbox and the host
                    // both show e.g. "300.00 ms" / "2.00:1" (matches the
                    // console desktop fix — JUCE's default text clips).
                    .withStringFromValueFunction(
                        [](float v, int /*len*/) { return String(v, 2); })));
        }
    }
    return layout;
}

BoardsProcessor::BoardsProcessor(const PluginSpec& spec)
    : AudioProcessor(BusesProperties()
                         .withInput("Input", AudioChannelSet::stereo(), true)
                         .withOutput("Output", AudioChannelSet::stereo(), true)),
      spec(spec),
      apvts(*this, nullptr, String(spec.name), createLayout(spec)),
      fftIn_(2048, 0.0f),
      fftWindow_(1024, 0.0f) {
    for (int i = 0; i < 1024; ++i)
        fftWindow_[(size_t)i] = 0.5f * (1.0f - std::cos(2.0f * float(M_PI) * i / 1023.0f));
    for (auto& b : spectrum) b.store(0.0f);
}

bool BoardsProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    if (layouts.getMainOutputChannelSet() != AudioChannelSet::stereo()) return false;
    if (layouts.getMainInputChannelSet() != AudioChannelSet::stereo()) return false;
    return true;
}

AudioProcessorEditor* BoardsProcessor::createEditor() {
    return new BoardsEditor(*this);
}

void BoardsProcessor::setCurrentProgram(int index) {
    if (index < 0 || index >= (int)spec.programs.size()) return;
    currentProgram_ = index;
    const auto& prog = spec.programs[(size_t)index];
    for (size_t i = 0; i < prog.values.size() && i < spec.params.size(); ++i) {
        auto* param = apvts.getParameter(spec.params[i].id);
        if (param != nullptr)
            param->setValueNotifyingHost(param->convertTo0to1(prog.values[i]));
    }
}

const String BoardsProcessor::getProgramName(int index) {
    if (index >= 0 && index < (int)spec.programs.size())
        return spec.programs[(size_t)index].name;
    return {};
}

void BoardsProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/) {
    setLatencySamples((int)std::round(spec.latencyMs * sampleRate / 1000.0));
    prepareChain(sampleRate);
    resetChain();
    fftPos_ = 0;
}

void BoardsProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer&) {
    ScopedNoDenormals noDenormals;
    const int n = buffer.getNumSamples();
    if (buffer.getNumChannels() < 2) {
        buffer.clear();
        return;
    }
    const float* inL = buffer.getReadPointer(0);
    const float* inR = buffer.getReadPointer(1);
    updateMeters(inL, inR, n, true);
    if (spec.hasSpectrum) feedSpectrum(inL, inR, n);
    if (!getB("bypass")) {
        float* outL = buffer.getWritePointer(0);
        float* outR = buffer.getWritePointer(1);
        processChain(outL, outR, n);
    }
    // Bypass leaves the buffer untouched, so the output meters read the input.
    updateMeters(buffer.getReadPointer(0), buffer.getReadPointer(1), n, false);
    for (int ch = 2; ch < buffer.getNumChannels(); ++ch)
        buffer.clear(ch, 0, n);
}

void BoardsProcessor::updateMeters(const float* l, const float* r, int n, bool input) {
    float peakL = 0.0f, peakR = 0.0f, sumSq = 0.0f;
    for (int i = 0; i < n; ++i) {
        peakL = std::max(peakL, std::abs(l[i]));
        peakR = std::max(peakR, std::abs(r[i]));
        const float m = (l[i] + r[i]) * 0.5f;
        sumSq += m * m;
    }
    const float rms = std::sqrt(sumSq / std::max(n, 1));
    if (input) {
        inPeakL.store(peakL);
        inPeakR.store(peakR);
    } else {
        outPeakL.store(peakL);
        outPeakR.store(peakR);
        outRms.store(rms);
    }
}

void BoardsProcessor::feedSpectrum(const float* l, const float* r, int n) {
    for (int i = 0; i < n; ++i) {
        if (fftPos_ >= 1024) continue;
        fftIn_[(size_t)fftPos_ * 2] = (l[i] + r[i]) * 0.5f;
        fftIn_[(size_t)fftPos_ * 2 + 1] = 0.0f;
        if (++fftPos_ < 1024) continue;
        for (int j = 0; j < 1024; ++j)
            fftIn_[(size_t)j * 2] *= fftWindow_[(size_t)j];
        fft_.performFrequencyOnlyForwardTransform(fftIn_.data());
        const double sr = getSampleRate() > 0.0 ? getSampleRate() : 48000.0;
        for (int b = 0; b < kSpectrumBins; ++b) {
            const double f0 = 20.0 * std::pow(1000.0, (double)b / kSpectrumBins);
            const double f1 = 20.0 * std::pow(1000.0, (double)(b + 1) / kSpectrumBins);
            const int bin0 = std::max(1, (int)(f0 * 1024.0 / sr));
            const int bin1 = std::min(512, (int)(f1 * 1024.0 / sr) + 1);
            float mag = 0.0f;
            for (int k = bin0; k < bin1; ++k)
                mag = std::max(mag, fftIn_[(size_t)k]);
            // A full-scale sine reads ~512; map -80..0 dB to 0..1.
            const float db = 20.0f * std::log10(mag / 512.0f + 1e-6f);
            const float v = jlimit(0.0f, 1.0f, (db + 80.0f) / 80.0f);
            const float old = spectrum[(size_t)b].load();
            spectrum[(size_t)b].store(old + (v - old) * 0.5f);
        }
        fftPos_ = 0;
    }
}

void BoardsProcessor::fillEqCurve(const float* freqs, float* magsDb, int n) const {
    const double sr = getSampleRate() > 0.0 ? getSampleRate() : 48000.0;
    for (int i = 0; i < n; ++i) {
        std::complex<double> h(1.0, 0.0);
        for (const auto& band : spec.curve) {
            const float gain = band.gainId != nullptr ? getF(band.gainId)
                                                      : band.fixedGainDb;
            const float freq = band.freqId != nullptr ? getF(band.freqId)
                                                      : band.freq;
            ssl4000::Biquad b;
            switch (band.type) {
                case 0: // HP: 0 Hz = off
                    if (freq <= 0.0f) continue;
                    b.setHighPass((float)sr, std::max(freq, 20.0f), 0.7071f);
                    break;
                case 1:
                    b.setPeaking((float)sr, freq, band.q, gain);
                    break;
                case 2:
                    b.setLowShelf((float)sr, freq, band.q, gain);
                    break;
                default:
                    b.setHighShelf((float)sr, freq, band.q, gain);
                    break;
            }
            h *= biquadH(b, freqs[i], sr);
        }
        magsDb[i] = (float)(20.0 * std::log10(std::max(std::abs(h), 1e-6)));
    }
}

void BoardsProcessor::getStateInformation(MemoryBlock& dest) {
    auto state = apvts.copyState();
    std::unique_ptr<XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void BoardsProcessor::setStateInformation(const void* data, int size) {
    std::unique_ptr<XmlElement> xml(getXmlFromBinary(data, size));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(ValueTree::fromXml(*xml));
}
