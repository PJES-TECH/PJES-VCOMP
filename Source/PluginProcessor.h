#pragma once

#include <JuceHeader.h>
#include <array>
#include <atomic>

class PJESVCompAudioProcessor : public juce::AudioProcessor
{
public:
    PJESVCompAudioProcessor();
    ~PJESVCompAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "PJES VCOMP"; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }

    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;

    float getGainReduction() const
    {
        return gainReductionDb.load();
    }

    float getPeakGainReduction() const
    {
        return peakGainReductionDb.load();
    }

    float getInputLevelDb(int channel) const
    {
        return inputLevelDb[juce::jlimit(0, 1, channel)].load();
    }

    float getOutputLevelDb(int channel) const
    {
        return outputLevelDb[juce::jlimit(0, 1, channel)].load();
    }

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();

    static double calculateGainReduction(double inputDb,
                                          double threshold,
                                          double ratio,
                                          double knee);

    double sampleRateHz = 44100.0;

    double detectorRms = 0.0;
    double gainEnvelopeDb = 0.0;

    juce::dsp::Limiter<float> outputLimiter;

    std::atomic<float> gainReductionDb { 0.0f };
    std::atomic<float> peakGainReductionDb { 0.0f };
    std::array<std::atomic<float>, 2> inputLevelDb
    {{
        std::atomic<float> { -100.0f },
        std::atomic<float> { -100.0f }
    }};

    std::array<std::atomic<float>, 2> outputLevelDb
    {{
        std::atomic<float> { -100.0f },
        std::atomic<float> { -100.0f }
    }};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PJESVCompAudioProcessor)
};
