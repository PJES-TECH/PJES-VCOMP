#include "PluginProcessor.h"
#include "PluginEditor.h"

#include <cmath>
#include <algorithm>

juce::AudioProcessorValueTreeState::ParameterLayout
PJESVCompAudioProcessor::createParameterLayout()
{
    using FloatParameter = juce::AudioParameterFloat;
    using BoolParameter = juce::AudioParameterBool;

    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "threshold", 1 },
        "Threshold",
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f),
        -28.3f));

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "ratio", 1 },
        "Ratio",
        juce::NormalisableRange<float>(0.5f, 50.0f, 0.01f, 0.35f),
        2.0f));

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "attack", 1 },
        "Attack",
        juce::NormalisableRange<float>(0.1f, 200.0f, 0.1f),
        97.3f));

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "release", 1 },
        "Release",
        juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f),
        230.0f));

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "gain", 1 },
        "Gain",
        juce::NormalisableRange<float>(-18.0f, 18.0f, 0.1f),
        3.6f));

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "mix", 1 },
        "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f),
        100.0f));

    layout.add(std::make_unique<FloatParameter>(
        juce::ParameterID { "trim", 1 },
        "Trim",
        juce::NormalisableRange<float>(-18.0f, 18.0f, 0.1f),
        0.0f));

    layout.add(std::make_unique<BoolParameter>(
        juce::ParameterID { "arc", 1 }, "ARC", true));

    layout.add(std::make_unique<BoolParameter>(
        juce::ParameterID { "opto", 1 }, "Opto", false));

    layout.add(std::make_unique<BoolParameter>(
        juce::ParameterID { "warm", 1 }, "Warm", false));

    return layout;
}

PJESVCompAudioProcessor::PJESVCompAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "VCOMP_PARAMETERS", createParameterLayout())
{
}

void PJESVCompAudioProcessor::prepareToPlay(
    double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);

    sampleRateHz = sampleRate > 0.0 ? sampleRate : 44100.0;

    detectorRms = 0.0;
    gainEnvelopeDb = 0.0;

    gainReductionDb.store(0.0f);
    peakGainReductionDb.store(0.0f);
    for (int channel = 0; channel < 2; ++channel)
    {
        inputLevelDb[channel].store(-100.0f);
        outputLevelDb[channel].store(-100.0f);
    }

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRateHz;
    spec.maximumBlockSize = static_cast<juce::uint32>(
        juce::jmax(1, samplesPerBlock));
    spec.numChannels = 2;

    outputLimiter.setThreshold(0.0f);
    outputLimiter.setRelease(50.0f);
    outputLimiter.prepare(spec);
    outputLimiter.reset();
}

void PJESVCompAudioProcessor::releaseResources()
{
    outputLimiter.reset();
}

bool PJESVCompAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    const auto input = layouts.getMainInputChannelSet();
    const auto output = layouts.getMainOutputChannelSet();

    // Support matching mono and stereo configurations.
    return input == output
        && (input == juce::AudioChannelSet::mono()
            || input == juce::AudioChannelSet::stereo());
}

double PJESVCompAudioProcessor::calculateGainReduction(
    double inputDb,
    double threshold,
    double ratio,
    double knee)
{
    const double halfKnee = knee * 0.5;
    const double over = inputDb - threshold;

    double outputDb = inputDb;

    if (over <= -halfKnee)
    {
        outputDb = inputDb;
    }
    else if (over >= halfKnee)
    {
        outputDb = threshold + over / ratio;
    }
    else
    {
        const double x = over + halfKnee;

        outputDb = inputDb
            + (1.0 / ratio - 1.0)
            * x * x / (2.0 * knee);
    }

    return inputDb - outputDb;
}

void PJESVCompAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;

    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();

    if (channels < 1 || samples == 0)
        return;

    // Capture independent stereo input peaks before processing.
    double inputPeakLeft = 0.0;
    double inputPeakRight = 0.0;

    for (int sample = 0; sample < samples; ++sample)
    {
        inputPeakLeft = std::max(
            inputPeakLeft,
            std::abs(static_cast<double>(buffer.getSample(0, sample))));

        if (channels > 1)
        {
            inputPeakRight = std::max(
                inputPeakRight,
                std::abs(static_cast<double>(buffer.getSample(1, sample))));
        }
    }

    const float threshold = parameters.getRawParameterValue("threshold")->load();
    const float ratio = parameters.getRawParameterValue("ratio")->load();
    const float attackMs = parameters.getRawParameterValue("attack")->load();
    const float releaseMs = parameters.getRawParameterValue("release")->load();
    const float makeupDb = parameters.getRawParameterValue("gain")->load();
    const float mixPercent = parameters.getRawParameterValue("mix")->load();
    const float trimDb = parameters.getRawParameterValue("trim")->load();

    const bool arcEnabled =
        parameters.getRawParameterValue("arc")->load() > 0.5f;

    const bool optoEnabled =
        parameters.getRawParameterValue("opto")->load() > 0.5f;

    const bool warmEnabled =
        parameters.getRawParameterValue("warm")->load() > 0.5f;

    const double attackCoefficient = std::exp(
        -1.0 / (sampleRateHz * attackMs * 0.001));

    const double rmsCoefficient = std::exp(
        -1.0 / (sampleRateHz * 0.010));

    const double makeupGain = juce::Decibels::decibelsToGain(
        static_cast<double>(makeupDb));

    const double trimGain = juce::Decibels::decibelsToGain(
        static_cast<double>(trimDb));

    const double wetAmount = mixPercent * 0.01;
    const double dryAmount = 1.0 - wetAmount;

    const double kneeDb = 6.0;

    double blockPeakReduction = 0.0;
    double blockCurrentReduction = gainEnvelopeDb;


    for (int sample = 0; sample < samples; ++sample)
    {
        const double left = buffer.getSample(0, sample);
        const double right = channels > 1
            ? buffer.getSample(1, sample)
            : left;

        const double peak = std::max(std::abs(left), std::abs(right));
        const double squared = channels > 1
            ? 0.5 * (left * left + right * right)
            : left * left;

        detectorRms = rmsCoefficient * detectorRms
            + (1.0 - rmsCoefficient) * squared;

        const double rmsLevel = std::sqrt(
            std::max(0.0, detectorRms));

        const double detectorLevel = 0.7 * peak + 0.3 * rmsLevel;

        const double inputDb = juce::Decibels::gainToDecibels(
            detectorLevel, -100.0);

        const double targetReduction = calculateGainReduction(
            inputDb, threshold, ratio, kneeDb);

        double effectiveReleaseMs = releaseMs;

        if (arcEnabled)
        {
            const double programFactor = juce::jlimit(
                0.65, 1.8, 1.0 + targetReduction * 0.035);

            effectiveReleaseMs *= programFactor;
        }

        if (optoEnabled)
        {
            effectiveReleaseMs *= targetReduction > 3.0 ? 0.65 : 1.5;
        }

        effectiveReleaseMs = juce::jmax(5.0, effectiveReleaseMs);

        const double releaseCoefficient = std::exp(
            -1.0 / (sampleRateHz * effectiveReleaseMs * 0.001));

        if (targetReduction > gainEnvelopeDb)
        {
            gainEnvelopeDb = attackCoefficient * gainEnvelopeDb
                + (1.0 - attackCoefficient) * targetReduction;
        }
        else
        {
            gainEnvelopeDb = releaseCoefficient * gainEnvelopeDb
                + (1.0 - releaseCoefficient) * targetReduction;
        }

        const double reduction = std::max(0.0, gainEnvelopeDb);

        blockCurrentReduction = reduction;
        blockPeakReduction = std::max(blockPeakReduction, reduction);

        const double compressionGain =
            juce::Decibels::decibelsToGain(-gainEnvelopeDb);

        for (int channel = 0; channel < channels; ++channel)
        {
            double input = buffer.getSample(channel, sample);

            double compressed = input * compressionGain;

            if (warmEnabled)
            {
                const double drive = 1.0 + reduction * 0.012;
                compressed = std::tanh(compressed * drive)
                    / std::tanh(drive);
            }

            compressed *= makeupGain;

            const double mixed =
                input * dryAmount + compressed * wetAmount;

            buffer.setSample(channel, sample, static_cast<float>(mixed));
        }
    }

    gainReductionDb.store(static_cast<float>(blockCurrentReduction));

    // Peak hold decays at 18 dB per second, but never below current GR.
    const double blockDurationSeconds =
        static_cast<double>(samples) / sampleRateHz;

    const float previousPeak = peakGainReductionDb.load();
    const float decayedPeak = juce::jmax(
        0.0f,
        previousPeak - static_cast<float>(18.0 * blockDurationSeconds));

    peakGainReductionDb.store(
        juce::jmax(decayedPeak, static_cast<float>(blockPeakReduction)));

    // 0 dBFS output limiting occurs after the dry/wet mix.
    juce::dsp::AudioBlock<float> audioBlock(buffer);
    juce::dsp::ProcessContextReplacing<float> context(audioBlock);
    outputLimiter.process(context);

    // Trim is deliberately post-limiter.
    for (int channel = 0; channel < channels; ++channel)
    {
        for (int sample = 0; sample < samples; ++sample)
        {
            buffer.setSample(
                channel,
                sample,
                static_cast<float>(buffer.getSample(channel, sample)
                    * trimGain));
        }
    }

    // Measure output peaks after the post-limiter Trim stage.
    double outputPeakLeft = 0.0;
    double outputPeakRight = 0.0;

    for (int sample = 0; sample < samples; ++sample)
    {
        outputPeakLeft = std::max(
            outputPeakLeft,
            std::abs(static_cast<double>(buffer.getSample(0, sample))));

        if (channels > 1)
        {
            outputPeakRight = std::max(
                outputPeakRight,
                std::abs(static_cast<double>(buffer.getSample(1, sample))));
        }
    }

    inputLevelDb[0].store(static_cast<float>(
        juce::Decibels::gainToDecibels(inputPeakLeft, -100.0)));

    inputLevelDb[1].store(static_cast<float>(
        juce::Decibels::gainToDecibels(inputPeakRight, -100.0)));

    outputLevelDb[0].store(static_cast<float>(
        juce::Decibels::gainToDecibels(outputPeakLeft, -100.0)));

    outputLevelDb[1].store(static_cast<float>(
        juce::Decibels::gainToDecibels(outputPeakRight, -100.0)));
}

void PJESVCompAudioProcessor::getStateInformation(
    juce::MemoryBlock& destination)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());

    copyXmlToBinary(*xml, destination);
}

void PJESVCompAudioProcessor::setStateInformation(
    const void* data, int size)
{
    std::unique_ptr<juce::XmlElement> xml(
        getXmlFromBinary(data, size));

    if (xml != nullptr
        && xml->hasTagName(parameters.state.getType()))
    {
        parameters.replaceState(
            juce::ValueTree::fromXml(*xml));
    }
}

#if !defined(PJES_VCOMP_UNIT_TESTS)
juce::AudioProcessorEditor* PJESVCompAudioProcessor::createEditor()
{
    return new PJESVCompAudioProcessorEditor(*this);
}
#endif

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PJESVCompAudioProcessor();
}
