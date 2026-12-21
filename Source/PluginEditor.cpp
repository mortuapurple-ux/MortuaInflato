#include "PluginEditor.h"

MortuaInflatorAudioProcessorEditor::Knob::Knob()
{
    setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 20);
    setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff5a36));
    setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff343943));
    setColour(juce::Slider::thumbColourId, juce::Colour(0xffffb08a));
    setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe8e8e8));
    setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff171a20));
    setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff343943));
}

MortuaInflatorAudioProcessorEditor::MortuaInflatorAudioProcessorEditor(MortuaInflatorAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(780, 480);
    title.setText("MORTUA INFLATOR", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(29.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xfff4f4f4));
    addAndMakeVisible(title);
    subtitle.setText("ANALOG EDITION   /   DENSITY • TAPE • HARMONICS", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xffff7653));
    addAndMakeVisible(subtitle);
    for (size_t i = 0; i < knobs.size(); ++i)
    {
        addAndMakeVisible(knobs[i]);
        labels[i].setText(names[i], juce::dontSendNotification);
        labels[i].setJustificationType(juce::Justification::centred);
        labels[i].setFont(juce::Font(juce::FontOptions(10.5f, juce::Font::bold)));
        labels[i].setColour(juce::Label::textColourId, juce::Colour(0xffaeb5c0));
        addAndMakeVisible(labels[i]);
        attachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.parameters, ids[i], knobs[i]);
    }
}

void MortuaInflatorAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101217));
    g.setColour(juce::Colour(0xff1b2028));
    g.fillRoundedRectangle(18.0f, 18.0f, 744.0f, 444.0f, 14.0f);
    g.setColour(juce::Colour(0xffff5a36));
    g.fillRoundedRectangle(18.0f, 18.0f, 5.0f, 444.0f, 2.0f);
    g.setColour(juce::Colour(0xff343943));
    g.drawLine(38.0f, 91.0f, 742.0f, 91.0f, 1.0f);
    g.setColour(juce::Colour(0xff272d36));
    g.drawRoundedRectangle(35.0f, 112.0f, 710.0f, 320.0f, 9.0f, 1.0f);
    g.setColour(juce::Colour(0xff7c8490));
    g.setFont(juce::Font(juce::FontOptions(9.0f)));
    g.drawText("MORTUA AUDIO  •  VST3", 570, 48, 150, 18, juce::Justification::right);
    g.drawText("DENSITY ENGINE", 52, 120, 150, 16, juce::Justification::left);
    g.drawText("ANALOG / TAPE COLOR", 420, 120, 250, 16, juce::Justification::left);
}

void MortuaInflatorAudioProcessorEditor::resized()
{
    title.setBounds(42, 34, 390, 38);
    subtitle.setBounds(44, 70, 430, 16);
    const int left = 45, top = 151, knobW = 130, knobH = 112;
    const int gap = 8;
    for (int i = 0; i < 10; ++i)
    {
        const int row = i / 5;
        const int col = i % 5;
        const int x = left + col * (knobW + gap);
        const int y = top + row * 142;
        knobs[static_cast<size_t>(i)].setBounds(x, y, knobW, knobH);
        labels[static_cast<size_t>(i)].setBounds(x, y - 18, knobW, 18);
    }
}
