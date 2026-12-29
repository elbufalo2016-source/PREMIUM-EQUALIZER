#pragma once
#include "PluginProcessor.h"

class ChogemardLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                          float sliderPos, float startAngle, float endAngle,
                          juce::Slider& slider) override;
    juce::Colour accent = juce::Colour(0xff22d3ff);
};

class ChogemardAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit ChogemardAudioProcessorEditor(ChogemardAudioProcessor&);
    ~ChogemardAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ChogemardAudioProcessor& processor;
    ChogemardLookAndFeel lookAndFeel;

    juce::Slider outGainSlider;
    struct BandControls
    {
        juce::Slider freq, gain, q;
        std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> freqAtt, gainAtt, qAtt;
    };
    std::array<BandControls, ChogemardAudioProcessor::numBands> bands;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> outGainAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChogemardAudioProcessorEditor)
};
