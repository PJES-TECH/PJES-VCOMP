#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>


class VCompLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    void drawLinearSlider(
        juce::Graphics&, int, int, int, int,
        float, float, float,
        juce::Slider::SliderStyle, juce::Slider&) override;

    void drawRotarySlider(
        juce::Graphics&, int, int, int, int,
        float, float, float, juce::Slider&) override;

    void drawToggleButton(
        juce::Graphics&, juce::ToggleButton&,
        bool, bool) override;
};

class PJESVCompAudioProcessorEditor : public juce::AudioProcessorEditor,
                                      private juce::Timer
{
public:
    explicit PJESVCompAudioProcessorEditor(PJESVCompAudioProcessor&);
    ~PJESVCompAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void configureSlider(juce::Slider&, juce::Slider::SliderStyle);
    void configureLabel(juce::Label&, const juce::String&);

    PJESVCompAudioProcessor& audioProcessor;

    VCompLookAndFeel lookAndFeel;

    // Seven real parameter-controlled sliders.
    std::array<juce::Slider, 7> sliders;
    std::array<juce::Label, 7> labels;

    // ARC, Opto and Warm switches.
    std::array<juce::ToggleButton, 3> switches;

    // Factory vocal preset selector.
    juce::ComboBox presetSelector;

    void loadVocalPreset(int presetIndex);
    void configurePresetSelector();

    using SliderAttachment =
        juce::AudioProcessorValueTreeState::SliderAttachment;

    using ButtonAttachment =
        juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::array<std::unique_ptr<SliderAttachment>, 7> sliderAttachments;
    std::array<std::unique_ptr<ButtonAttachment>, 3> buttonAttachments;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PJESVCompAudioProcessorEditor)
};
