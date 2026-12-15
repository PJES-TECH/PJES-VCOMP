#include "PluginProcessor.h"

#include <cmath>

class VCOMPProcessorTests final : public juce::UnitTest
{
public:
    VCOMPProcessorTests()
        : juce::UnitTest("PJES VCOMP Processor Tests", "PJES VCOMP")
    {
    }

    void setParameter(PJESVCompAudioProcessor& processor,
                      const juce::String& parameterID,
                      float value)
    {
        auto* parameter = processor.parameters.getParameter(parameterID);

        if (parameter != nullptr)
            parameter->setValueNotifyingHost(
                parameter->convertTo0to1(value));
    }

    void runTest() override
    {
        beginTest("Required parameters exist with correct defaults");

        {
            PJESVCompAudioProcessor processor;

            const auto checkDefault =
                [this, &processor](const juce::String& id, float expected)
                {
                    auto* value = processor.parameters.getRawParameterValue(id);
                    expect(value != nullptr, "Missing parameter: " + id);

                    if (value != nullptr)
                        expectWithinAbsoluteError(
                            value->load(), expected, 0.001f,
                            "Incorrect default for: " + id);
                };

            checkDefault("threshold", -28.3f);
            checkDefault("ratio", 2.0f);
            checkDefault("attack", 97.3f);
            checkDefault("release", 230.0f);
            checkDefault("gain", 3.6f);
            checkDefault("mix", 100.0f);
            checkDefault("trim", 0.0f);
            checkDefault("arc", 1.0f);
            checkDefault("opto", 0.0f);
            checkDefault("warm", 0.0f);
        }

        beginTest("Mono and stereo bus layouts are supported");

        {
            PJESVCompAudioProcessor processor;

            juce::AudioProcessor::BusesLayout monoLayout;
            monoLayout.inputBuses.add(juce::AudioChannelSet::mono());
            monoLayout.outputBuses.add(juce::AudioChannelSet::mono());

            juce::AudioProcessor::BusesLayout stereoLayout;
            stereoLayout.inputBuses.add(juce::AudioChannelSet::stereo());
            stereoLayout.outputBuses.add(juce::AudioChannelSet::stereo());

            expect(processor.isBusesLayoutSupported(monoLayout),
                   "Mono layout should be supported");

            expect(processor.isBusesLayoutSupported(stereoLayout),
                   "Stereo layout should be supported");

            juce::AudioProcessor::BusesLayout mismatchedLayout;
            mismatchedLayout.inputBuses.add(juce::AudioChannelSet::mono());
            mismatchedLayout.outputBuses.add(juce::AudioChannelSet::stereo());

            expect(!processor.isBusesLayoutSupported(mismatchedLayout),
                   "Mismatched mono/stereo layout should not be supported");
        }

        beginTest("Silence produces finite output and no gain reduction");

        {
            PJESVCompAudioProcessor processor;
            constexpr int blockSize = 512;

            processor.prepareToPlay(48000.0, blockSize);

            juce::AudioBuffer<float> buffer(2, blockSize);
            buffer.clear();

            juce::MidiBuffer midi;
            processor.processBlock(buffer, midi);

            for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            {
                for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
                    expect(std::isfinite(buffer.getSample(channel, sample)),
                           "Silence produced a non-finite sample");
            }

            expectWithinAbsoluteError(
                processor.getGainReduction(), 0.0f, 0.001f,
                "Silence should not produce gain reduction");

            expectWithinAbsoluteError(
                processor.getInputLevelDb(0), -100.0f, 0.001f,
                "Silent input meter should report its -100 dB floor");

            processor.releaseResources();
        }

        beginTest("Strong input signal produces gain reduction");

        {
            PJESVCompAudioProcessor processor;

            constexpr double sampleRate = 48000.0;
            constexpr int blockSize = 8192;

            setParameter(processor, "threshold", -30.0f);
            setParameter(processor, "ratio", 10.0f);
            setParameter(processor, "attack", 0.1f);
            setParameter(processor, "release", 100.0f);
            setParameter(processor, "gain", 0.0f);
            setParameter(processor, "mix", 100.0f);
            setParameter(processor, "trim", 0.0f);
            setParameter(processor, "arc", 0.0f);
            setParameter(processor, "opto", 0.0f);
            setParameter(processor, "warm", 0.0f);

            processor.prepareToPlay(sampleRate, blockSize);

            juce::AudioBuffer<float> buffer(2, blockSize);

            for (int sample = 0; sample < blockSize; ++sample)
            {
                buffer.setSample(0, sample, 0.8f);
                buffer.setSample(1, sample, 0.8f);
            }

            juce::MidiBuffer midi;
            processor.processBlock(buffer, midi);

            expect(processor.getGainReduction() > 1.0f,
                   "Strong signal should produce measurable gain reduction");

            expect(processor.getPeakGainReduction()
                       >= processor.getGainReduction(),
                   "Peak gain reduction should not be below current reduction");

            processor.releaseResources();
        }

        beginTest("Mono audio processing produces finite output");

        {
            PJESVCompAudioProcessor processor;

            juce::AudioProcessor::BusesLayout monoLayout;
            monoLayout.inputBuses.add(juce::AudioChannelSet::mono());
            monoLayout.outputBuses.add(juce::AudioChannelSet::mono());

            expect(processor.setBusesLayout(monoLayout),
                   "Processor should accept mono layout");

            constexpr int blockSize = 1024;
            processor.prepareToPlay(48000.0, blockSize);

            juce::AudioBuffer<float> buffer(1, blockSize);
            buffer.clear();

            for (int sample = 0; sample < blockSize; ++sample)
                buffer.setSample(0, sample, 0.25f);

            juce::MidiBuffer midi;
            processor.processBlock(buffer, midi);

            for (int sample = 0; sample < blockSize; ++sample)
                expect(std::isfinite(buffer.getSample(0, sample)),
                       "Mono processing produced a non-finite sample");

            expect(std::isfinite(processor.getOutputLevelDb(0)),
                   "Mono output meter should be finite");

            processor.releaseResources();
        }

        beginTest("Parameter state can be saved and restored");

        {
            PJESVCompAudioProcessor processor;

            setParameter(processor, "threshold", -18.0f);
            setParameter(processor, "ratio", 6.0f);
            setParameter(processor, "attack", 12.0f);
            setParameter(processor, "warm", 1.0f);

            juce::MemoryBlock savedState;
            processor.getStateInformation(savedState);

            expect(savedState.getSize() > 0,
                   "Saved state should not be empty");

            setParameter(processor, "threshold", -45.0f);
            setParameter(processor, "ratio", 2.0f);
            setParameter(processor, "attack", 97.3f);
            setParameter(processor, "warm", 0.0f);

            processor.setStateInformation(
                savedState.getData(),
                static_cast<int>(savedState.getSize()));

            const auto checkRestored =
                [this, &processor](const juce::String& id, float expected)
                {
                    auto* value = processor.parameters.getRawParameterValue(id);
                    expect(value != nullptr, "Missing restored parameter: " + id);

                    if (value != nullptr)
                        expectWithinAbsoluteError(
                            value->load(), expected, 0.001f,
                            "State restore failed for: " + id);
                };

            checkRestored("threshold", -18.0f);
            checkRestored("ratio", 6.0f);
            checkRestored("attack", 12.0f);
            checkRestored("warm", 1.0f);
        }
    }
};

static VCOMPProcessorTests vcompProcessorTests;
