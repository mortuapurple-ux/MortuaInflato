#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

namespace
{
    constexpr float pi = 3.14159265358979323846f;
    float value(const MortuaInflatorAudioProcessor::APVTS& state, const char* id)
    {
        return state.getRawParameterValue(id)->load(std::memory_order_relaxed);
    }
    float softClip(float x, float drive)
    {
        const float d = juce::jmax(0.001f, drive);
        return std::tanh(x * d) / std::tanh(d);
    }
}

MortuaInflatorAudioProcessor::MortuaInflatorAudioProcessor()
    : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                      .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{}

MortuaInflatorAudioProcessor::APVTS::ParameterLayout MortuaInflatorAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout p;
    auto add = [&p](const char* id, const char* name, float min, float max, float def, float step = 0.01f)
    {
        p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id, 1}, name,
            juce::NormalisableRange<float>(min, max, step), def));
    };
    add("input", "Input", -18.0f, 18.0f, 0.0f, 0.1f);
    add("effect", "Effect", 0.0f, 100.0f, 35.0f, 0.1f);
    add("curve", "Curve", 0.0f, 100.0f, 50.0f, 0.1f);
    add("tapeDrive", "Tape Drive", 0.0f, 100.0f, 22.0f, 0.1f);
    add("tapeMix", "Tape Mix", 0.0f, 100.0f, 35.0f, 0.1f);
    add("warmth", "Analog Warmth", 0.0f, 100.0f, 25.0f, 0.1f);
    add("bias", "Tape Bias", -50.0f, 50.0f, 0.0f, 0.1f);
    add("lowWarmth", "Low Warmth", 0.0f, 100.0f, 15.0f, 0.1f);
    add("clip", "Peak Softening", 0.0f, 100.0f, 15.0f, 0.1f);
    add("output", "Output", -18.0f, 18.0f, 0.0f, 0.1f);
    return p;
}

bool MortuaInflatorAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto out = layouts.getMainOutputChannelSet();
    return (out == juce::AudioChannelSet::mono() || out == juce::AudioChannelSet::stereo())
        && out == layouts.getMainInputChannelSet();
}

void MortuaInflatorAudioProcessor::prepareToPlay(double sampleRate, int)
{
    lowState[0] = lowState[1] = tapeState[0] = tapeState[1] = 0.0f;
    // Gentle tape-head-style high-frequency roll-off around 15 kHz.
    const float cutoff = 15000.0f;
    tapeCoeff = 1.0f - std::exp(-2.0f * pi * cutoff / static_cast<float>(sampleRate));
}

void MortuaInflatorAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int channels = juce::jmin(2, buffer.getNumChannels());
    const int samples = buffer.getNumSamples();
    const float inGain = juce::Decibels::decibelsToGain(value(parameters, "input"));
    const float outGain = juce::Decibels::decibelsToGain(value(parameters, "output"));
    const float effect = value(parameters, "effect") * 0.01f;
    const float curve = value(parameters, "curve") * 0.01f;
    const float tapeDrive = value(parameters, "tapeDrive") * 0.01f;
    const float tapeMix = value(parameters, "tapeMix") * 0.01f;
    const float warmth = value(parameters, "warmth") * 0.01f;
    const float bias = value(parameters, "bias") * 0.01f;
    const float lowWarmth = value(parameters, "lowWarmth") * 0.01f;
    const float clip = value(parameters, "clip") * 0.01f;
    const float inflatorDrive = 1.0f + curve * 5.0f;
    const float tapeAmount = 1.0f + tapeDrive * 7.0f;
    const float warmAmount = 1.0f + warmth * 3.0f;
    const float biasOffset = bias * 0.22f;
    const float biasComp = std::tanh(biasOffset * tapeAmount);

    for (int ch = 0; ch < channels; ++ch)
    {
        auto* data = buffer.getWritePointer(ch);
        float low = lowState[ch];
        float tape = tapeState[ch];
        for (int i = 0; i < samples; ++i)
        {
            float x = data[i] * inGain;

            // Low-frequency warmth: a restrained low shelf-like parallel blend.
            low += 0.035f * (x - low);
            x += low * lowWarmth * 0.28f;

            // Tape path: soft asymmetric saturation, gentle HF rounding and parallel blend.
            tape += tapeCoeff * (x - tape);
            const float rounded = x + (tape - x) * 0.18f;
            const float drivenTape = (std::tanh((rounded + biasOffset) * tapeAmount) - biasComp)
                                   / juce::jmax(1.0f, std::tanh(tapeAmount));
            const float tapeSignal = x + (drivenTape - x) * tapeMix;

            // Inflator-inspired density curve. Parallel nonlinear shaping retains transients.
            const float shaped = softClip(tapeSignal, inflatorDrive);
            float y = tapeSignal + (shaped - tapeSignal) * effect * 0.92f;

            // Additional even/odd harmonic warmth, kept subtle and level-compensated.
            const float warm = (std::tanh(y * warmAmount) / std::tanh(warmAmount));
            y += (warm - y) * warmth * 0.30f;

            // Adjustable peak softening; at 0% this stage is fully bypassed.
            if (clip > 0.0001f)
                y += (softClip(y, 1.0f + clip * 5.0f) - y) * clip;

            data[i] = y * outGain;
        }
        lowState[ch] = low;
        tapeState[ch] = tape;
    }
    for (int ch = channels; ch < buffer.getNumChannels(); ++ch)
        buffer.clear(ch, 0, samples);
}

juce::AudioProcessorEditor* MortuaInflatorAudioProcessor::createEditor()
{
    return new MortuaInflatorAudioProcessorEditor(*this);
}

void MortuaInflatorAudioProcessor::getStateInformation(juce::MemoryBlock& dest)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, dest);
}

void MortuaInflatorAudioProcessor::setStateInformation(const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, size));
    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MortuaInflatorAudioProcessor();
}
