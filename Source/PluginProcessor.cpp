#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
// Frecuencias y Q por defecto de las 5 bandas: Low Shelf, Low Mid, Mid, High Mid, High Shelf
const float defaultFreq[ChogemardAudioProcessor::numBands] = { 80.0f, 250.0f, 1000.0f, 4500.0f, 12000.0f };
const float defaultGain[ChogemardAudioProcessor::numBands] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
}

ChogemardAudioProcessor::ChogemardAudioProcessor()
    : AudioProcessor(BusesProperties()
                        .withInput("Input", juce::AudioChannelSet::stereo(), true)
                        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout ChogemardAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    const auto freqRange = juce::NormalisableRange<float>(20.0f, 20000.0f, 0.0f, 0.3f);

    for (int i = 0; i < numBands; ++i)
    {
        const auto idx = juce::String(i);
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{ "freq" + idx, 1 }, "Band " + juce::String(i + 1) + " Freq",
            freqRange, defaultFreq[i]));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{ "gain" + idx, 1 }, "Band " + juce::String(i + 1) + " Gain",
            juce::NormalisableRange<float>(-18.0f, 18.0f, 0.01f), defaultGain[i]));
        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID{ "q" + idx, 1 }, "Band " + juce::String(i + 1) + " Q",
            juce::NormalisableRange<float>(0.1f, 10.0f, 0.001f, 0.5f), 0.71f));
    }

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "outGain", 1 }, "Output Gain",
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.01f), 0.0f));

    return { params.begin(), params.end() };
}

void ChogemardAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;
    for (auto& channel : filters)
        for (auto& f : channel)
            f.reset();
    updateFilters();
}

bool ChogemardAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet();
}

void ChogemardAudioProcessor::updateFilters()
{
    using Coeffs = juce::dsp::IIR::Coefficients<float>;

    for (int b = 0; b < numBands; ++b)
    {
        const auto idx = juce::String(b);
        const float freq = apvts.getRawParameterValue("freq" + idx)->load();
        const float gainDb = apvts.getRawParameterValue("gain" + idx)->load();
        const float q = apvts.getRawParameterValue("q" + idx)->load();
        const float gainLin = juce::Decibels::decibelsToGain(gainDb);

        Coeffs::Ptr coeffs;
        if (b == 0)
            coeffs = Coeffs::makeLowShelf(currentSampleRate, freq, q, gainLin);
        else if (b == numBands - 1)
            coeffs = Coeffs::makeHighShelf(currentSampleRate, freq, q, gainLin);
        else
            coeffs = Coeffs::makePeakFilter(currentSampleRate, freq, q, gainLin);

        for (auto& channel : filters)
            channel[b].coefficients = coeffs;
    }
}

void ChogemardAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int numChannels = juce::jmin(buffer.getNumChannels(), 2);
    const int numSamples = buffer.getNumSamples();

    updateFilters();

    for (int ch = 0; ch < numChannels; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        for (int n = 0; n < numSamples; ++n)
        {
            float x = data[n];
            for (int b = 0; b < numBands; ++b)
                x = filters[ch][b].processSample(x);
            data[n] = x;
        }
    }

    const float outGain = juce::Decibels::decibelsToGain(
        apvts.getRawParameterValue("outGain")->load());
    buffer.applyGain(outGain);
}

juce::AudioProcessorEditor* ChogemardAudioProcessor::createEditor()
{
    return new ChogemardAudioProcessorEditor(*this);
}

void ChogemardAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void ChogemardAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ChogemardAudioProcessor();
}
