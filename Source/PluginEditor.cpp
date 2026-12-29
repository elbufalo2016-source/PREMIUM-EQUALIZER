#include "PluginEditor.h"

namespace
{
const char* bandNames[ChogemardAudioProcessor::numBands] = { "Low Shelf", "Low Mid", "Mid", "High Mid", "High Shelf" };
const juce::Colour bandColours[ChogemardAudioProcessor::numBands] = {
    juce::Colour(0xffffc83d), juce::Colour(0xffa855f7), juce::Colour(0xff22d3ff),
    juce::Colour(0xff39ff88), juce::Colour(0xffff3ea5)
};
}

void ChogemardLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int w, int h,
                                            float sliderPos, float startAngle, float endAngle,
                                            juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float>((float) x, (float) y, (float) w, (float) h).reduced(6.0f);
    const float radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
    const auto centre = bounds.getCentre();
    const auto colour = slider.findColour(juce::Slider::rotarySliderFillColourId);

    juce::Path track;
    track.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff1a2035));
    g.strokePath(track, juce::PathStrokeType(4.0f));

    juce::Path value;
    value.addCentredArc(centre.x, centre.y, radius, radius, 0.0f, startAngle, sliderPos, true);
    g.setColour(colour);
    g.strokePath(value, juce::PathStrokeType(4.0f));

    const float angle = sliderPos;
    juce::Path pointer;
    pointer.addRectangle(-1.5f, -radius + 4.0f, 3.0f, radius * 0.5f);
    g.setColour(colour);
    g.fillPath(pointer, juce::AffineTransform::rotation(angle).translated(centre.x, centre.y));

    g.setColour(juce::Colour(0xff2a3050));
    g.fillEllipse(bounds.reduced(radius * 0.35f));
}

ChogemardAudioProcessorEditor::ChogemardAudioProcessorEditor(ChogemardAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setLookAndFeel(&lookAndFeel);
    setSize(980, 560);

    auto setupKnob = [this](juce::Slider& s, juce::Colour c)
    {
        s.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 16);
        s.setColour(juce::Slider::rotarySliderFillColourId, c);
        addAndMakeVisible(s);
    };

    for (int i = 0; i < ChogemardAudioProcessor::numBands; ++i)
    {
        auto& b = bands[i];
        setupKnob(b.freq, bandColours[i]);
        setupKnob(b.gain, bandColours[i]);
        setupKnob(b.q, bandColours[i]);

        const auto idx = juce::String(i);
        b.freqAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "freq" + idx, b.freq);
        b.gainAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "gain" + idx, b.gain);
        b.qAtt    = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "q" + idx, b.q);
    }

    outGainSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    outGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 16);
    outGainSlider.setColour(juce::Slider::rotarySliderFillColourId, lookAndFeel.accent);
    addAndMakeVisible(outGainSlider);
    outGainAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "outGain", outGainSlider);
}

ChogemardAudioProcessorEditor::~ChogemardAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void ChogemardAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff15123a), 0, 0,
                                           juce::Colour(0xff05060b), 0, bounds.getHeight(), false));
    g.fillAll();

    g.setColour(juce::Colour(0xff22d3ff));
    g.setFont(juce::FontOptions(28.0f, juce::Font::bold));
    g.drawText("CHOGEMARD", 20, 14, 400, 36, juce::Justification::left);
    g.setColour(juce::Colour(0xff7d86a8));
    g.setFont(juce::FontOptions(12.0f));
    g.drawText("PREMIUM EQUALIZER  |  PROFESSIONAL AUDIO TOOLS", 22, 48, 500, 18, juce::Justification::left);

    for (int i = 0; i < ChogemardAudioProcessor::numBands; ++i)
    {
        g.setColour(bandColours[i]);
        g.setFont(juce::FontOptions(14.0f, juce::Font::bold));
        g.drawText(bandNames[i], bands[i].freq.getX(), bands[i].freq.getY() - 26,
                   bands[i].freq.getWidth() + bands[i].gain.getWidth() + 10, 20,
                   juce::Justification::centred);
    }

    g.setColour(juce::Colour(0xff7d86a8));
    g.setFont(juce::FontOptions(11.0f));
    g.drawText("CREATE  •  MIX  •  MASTER", 0, getHeight() - 22, getWidth(), 16, juce::Justification::centred);
}

void ChogemardAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(16).withTrimmedTop(70);

    const int bandW = area.getWidth() / ChogemardAudioProcessor::numBands;
    for (int i = 0; i < ChogemardAudioProcessor::numBands; ++i)
    {
        auto col = area.removeFromLeft(bandW).reduced(6);
        auto knobW = col.getWidth() / 3;
        bands[i].freq.setBounds(col.removeFromLeft(knobW).withSizeKeepingCentre(knobW, 120));
        bands[i].gain.setBounds(col.removeFromLeft(knobW).withSizeKeepingCentre(knobW, 120));
        bands[i].q.setBounds(col.withSizeKeepingCentre(knobW, 120));
    }

    outGainSlider.setBounds(getWidth() - 130, 12, 110, 110);
}
