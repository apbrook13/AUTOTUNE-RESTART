#include "PluginProcessor.h"
#include "PluginEditor.h"

static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    using APF = juce::AudioParameterFloat;
    using APR = juce::AudioParameterChoice;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<APF> ("retune", "Retune Speed",
                                      juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 20.0f));
    layout.add (std::make_unique<APF> ("humanize", "Humanize",
                                      juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 25.0f));
    layout.add (std::make_unique<APF> ("formant", "Formant",
                                      juce::NormalisableRange<float> (-12.0f, 12.0f, 0.1f), 0.0f));
    layout.add (std::make_unique<APF> ("mix", "Mix",
                                      juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 100.0f));
    layout.add (std::make_unique<APR> ("scale", "Scale",
                                      juce::StringArray { "Chromatic", "Major", "Minor" }, 0));
    return layout;
}

HEFNERTUNEAudioProcessor::HEFNERTUNEAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "HEFNERTUNE_STATE", createParameterLayout())
{
}

void HEFNERTUNEAudioProcessor::prepareToPlay (double, int) {}
void HEFNERTUNEAudioProcessor::releaseResources() {}

bool HEFNERTUNEAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto& input = layouts.getMainInputChannelSet();
    const auto& output = layouts.getMainOutputChannelSet();
    return input == output && (output == juce::AudioChannelSet::mono()
                            || output == juce::AudioChannelSet::stereo());
}

void HEFNERTUNEAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                             juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused (midi);

    // Clean alpha foundation: audio passes through unchanged.
    // Pitch detection, correction and formant DSP are future implementation stages.
    juce::ignoreUnused (buffer);
}

juce::AudioProcessorEditor* HEFNERTUNEAudioProcessor::createEditor()
{
    return new HEFNERTUNEAudioProcessorEditor (*this);
}

void HEFNERTUNEAudioProcessor::getStateInformation (juce::MemoryBlock& destination)
{
    if (auto state = parameters.copyState(); auto xml = state.createXml())
        copyXmlToBinary (*xml, destination);
}

void HEFNERTUNEAudioProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (parameters.state.getType()))
            parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new HEFNERTUNEAudioProcessor();
}
