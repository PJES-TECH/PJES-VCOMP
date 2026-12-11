#include "PluginEditor.h"

PJESVCompAudioProcessorEditor::PJESVCompAudioProcessorEditor(
    PJESVCompAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(495, 620);
}

void PJESVCompAudioProcessorEditor::paint(juce::Graphics& g)
{
    juce::ignoreUnused(audioProcessor);

    g.fillAll(juce::Colour(0xffe9e8df));

    g.setColour(juce::Colour(0xff252b30));
    g.setFont(22.0f);
    g.drawFittedText(
        "PJES VCOMP",
        getLocalBounds().removeFromTop(55),
        juce::Justification::centred,
        1);
}

void PJESVCompAudioProcessorEditor::resized()
{
}
