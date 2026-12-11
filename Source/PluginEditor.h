#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class PJESVCompAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit PJESVCompAudioProcessorEditor(PJESVCompAudioProcessor&);
    ~PJESVCompAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    PJESVCompAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PJESVCompAudioProcessorEditor)
};
