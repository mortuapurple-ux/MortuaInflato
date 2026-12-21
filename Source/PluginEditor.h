#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class MortuaInflatorAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit MortuaInflatorAudioProcessorEditor(MortuaInflatorAudioProcessor&);
    ~MortuaInflatorAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    struct Knob : juce::Slider
    {
        Knob();
    };
    MortuaInflatorAudioProcessor& processor;
    juce::Label title, subtitle;
    std::array<Knob, 10> knobs;
    std::array<juce::Label, 10> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, 10> attachments;
    const std::array<const char*, 10> ids { "input", "effect", "curve", "tapeDrive", "tapeMix", "warmth", "bias", "lowWarmth", "clip", "output" };
    const std::array<const char*, 10> names { "INPUT", "EFFECT", "CURVE", "TAPE DRIVE", "TAPE MIX", "WARMTH", "TAPE BIAS", "LOW WARMTH", "PEAK SOFTEN", "OUTPUT" };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MortuaInflatorAudioProcessorEditor)
};
