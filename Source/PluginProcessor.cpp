#include "PluginProcessor.h"
#include "PluginEditor.h"

PJESVCompAudioProcessor::PJESVCompAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "VCOMP_PARAMETERS", {})
{
}

void PJESVCompAudioProcessor::prepareToPlay(double, int)
{
}

void PJESVCompAudioProcessor::releaseResources()
{
}

bool PJESVCompAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void PJESVCompAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(buffer);
}

juce::AudioProcessorEditor* PJESVCompAudioProcessor::createEditor()
{
    return new PJESVCompAudioProcessorEditor(*this);
}

void PJESVCompAudioProcessor::getStateInformation(juce::MemoryBlock& destination)
{
    juce::ignoreUnused(destination);
}

void PJESVCompAudioProcessor::setStateInformation(const void* data, int size)
{
    juce::ignoreUnused(data, size);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PJESVCompAudioProcessor();
}
