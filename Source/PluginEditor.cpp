#include "PluginEditor.h"

#include <cmath>

namespace
{
    const juce::Colour backgroundColour  (0xffd9d8d0);
    const juce::Colour panelColour       (0xffeeeDE5);
    const juce::Colour darkColour        (0xff252b30);
    const juce::Colour blueColour        (0xff315e83);
    const juce::Colour orangeColour      (0xffd77b32);
    const juce::Colour mutedColour       (0xff777a78);

    const std::array<const char*, 7> parameterIDs
    {
        "threshold", "gain", "attack", "release",
        "ratio", "mix", "trim"
    };

    const std::array<const char*, 7> parameterNames
    {
        "THRESHOLD", "GAIN", "ATTACK", "RELEASE",
        "RATIO", "MIX", "TRIM"
    };

    const std::array<const char*, 3> switchIDs
    {
        "arc", "opto", "warm"
    };

    const std::array<const char*, 3> switchNames
    {
        "ARC", "OPTO", "WARM"
    };
}


void VCompLookAndFeel::drawLinearSlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float, float,
    juce::Slider::SliderStyle style, juce::Slider&)
{
    const auto blue = juce::Colour(0xff315e83);
    const auto rail = juce::Colour(0xff777d80);
    const auto metal = juce::Colour(0xffd8d9d5);
    const auto orange = juce::Colour(0xffd77b32);

    if (style == juce::Slider::LinearVertical)
    {
        const float centreX = x + width * 0.5f;
        const float top = static_cast<float>(y) + 5.0f;
        const float bottom = static_cast<float>(y + height) - 5.0f;

        g.setColour(rail);
        g.fillRoundedRectangle(
            centreX - 4.0f, top, 8.0f,
            bottom - top, 4.0f);

        g.setColour(blue);
        g.fillRoundedRectangle(
            centreX - 2.0f, sliderPos, 4.0f,
            juce::jmax(0.0f, bottom - sliderPos), 2.0f);

        const juce::Rectangle<float> handle(
            centreX - width * 0.31f,
            sliderPos - 9.0f,
            width * 0.62f, 18.0f);

        g.setColour(juce::Colour(0xff8d918f));
        g.fillRoundedRectangle(handle.translated(0.0f, 1.5f), 4.0f);

        g.setColour(metal);
        g.fillRoundedRectangle(handle, 4.0f);

        g.setColour(orange);
        g.fillRoundedRectangle(
            handle.reduced(5.0f, 7.0f), 2.0f);

        g.setColour(juce::Colour(0xff777b7a));
        g.drawRoundedRectangle(handle, 4.0f, 1.0f);
    }
    else
    {
        const float centreY = y + height * 0.5f;
        const float left = static_cast<float>(x) + 5.0f;
        const float right = static_cast<float>(x + width) - 5.0f;

        g.setColour(rail);
        g.fillRoundedRectangle(
            left, centreY - 3.0f,
            right - left, 6.0f, 3.0f);

        g.setColour(blue);
        g.fillRoundedRectangle(
            left, centreY - 2.0f,
            juce::jmax(0.0f, sliderPos - left),
            4.0f, 2.0f);

        const juce::Rectangle<float> handle(
            sliderPos - 7.0f,
            centreY - 10.0f,
            14.0f, 20.0f);

        g.setColour(juce::Colour(0xff8d918f));
        g.fillRoundedRectangle(handle.translated(1.0f, 1.0f), 4.0f);

        g.setColour(metal);
        g.fillRoundedRectangle(handle, 4.0f);

        g.setColour(orange);
        g.fillRoundedRectangle(handle.reduced(5.0f, 3.0f), 2.0f);

        g.setColour(juce::Colour(0xff777b7a));
        g.drawRoundedRectangle(handle, 4.0f, 1.0f);
    }
}

void VCompLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float position, float startAngle, float endAngle,
    juce::Slider&)
{
    const float size = juce::jmin(
        static_cast<float>(width),
        static_cast<float>(height)) - 12.0f;

    const float diameter = juce::jmax(18.0f, size);
    const float centreX = x + width * 0.5f;
    const float centreY = y + height * 0.5f;
    const float radius = diameter * 0.5f;

    const auto metal = juce::Colour(0xffd7d9d6);
    const auto dark = juce::Colour(0xff555d62);
    const auto blue = juce::Colour(0xff315e83);
    const auto orange = juce::Colour(0xffd77b32);

    juce::Path backgroundArc;
    backgroundArc.addCentredArc(
        centreX, centreY, radius + 3.0f, radius + 3.0f,
        0.0f, startAngle, endAngle, true);

    g.setColour(juce::Colour(0xffb5b7b3));
    g.strokePath(
        backgroundArc,
        juce::PathStrokeType(3.0f));

    const float angle = startAngle +
        position * (endAngle - startAngle);

    juce::Path valueArc;
    valueArc.addCentredArc(
        centreX, centreY, radius + 3.0f, radius + 3.0f,
        0.0f, startAngle, angle, true);

    g.setColour(orange);
    g.strokePath(
        valueArc,
        juce::PathStrokeType(3.0f));

    juce::Rectangle<float> knob(
        centreX - radius + 4.0f,
        centreY - radius + 4.0f,
        diameter - 8.0f,
        diameter - 8.0f);

    g.setColour(juce::Colour(0xffa6aaa7));
    g.fillEllipse(knob.translated(0.0f, 2.0f));

    g.setColour(metal);
    g.fillEllipse(knob);

    g.setColour(dark);
    g.drawEllipse(knob, 1.2f);

    const float pointerLength = radius * 0.63f;
    const float pointerX = centreX +
        std::sin(angle) * pointerLength;
    const float pointerY = centreY -
        std::cos(angle) * pointerLength;

    g.setColour(blue);
    g.drawLine(
        centreX, centreY, pointerX, pointerY, 2.5f);

    g.setColour(orange);
    g.fillEllipse(
        centreX - 3.0f, centreY - 3.0f, 6.0f, 6.0f);
}

void VCompLookAndFeel::drawToggleButton(
    juce::Graphics& g, juce::ToggleButton& button,
    bool highlighted, bool pressed)
{
    auto bounds = button.getLocalBounds().toFloat().reduced(3.0f);
    const bool active = button.getToggleState();

    const auto dark = juce::Colour(0xff252b30);
    const auto metal = juce::Colour(0xffd5d7d2);
    const auto blue = juce::Colour(0xff315e83);
    const auto orange = juce::Colour(0xffd77b32);

    g.setColour(juce::Colour(0xffa6a8a2));
    g.fillRoundedRectangle(bounds.translated(0.0f, 1.5f), 5.0f);

    g.setColour(active ? blue : metal);
    g.fillRoundedRectangle(bounds, 5.0f);

    g.setColour(active ? orange : juce::Colour(0xff858b8d));
    g.fillRoundedRectangle(
        bounds.withWidth(7.0f).reduced(1.5f), 2.0f);

    g.setColour(active ? juce::Colours::white : dark);
    g.setFont(juce::Font(10.0f, juce::Font::bold));
    g.drawText(
        button.getButtonText(),
        bounds.toNearestInt().withTrimmedLeft(8),
        juce::Justification::centred);

    if (highlighted || pressed)
    {
        g.setColour(juce::Colours::white.withAlpha(0.12f));
        g.fillRoundedRectangle(bounds, 5.0f);
    }

    g.setColour(dark.withAlpha(0.65f));
    g.drawRoundedRectangle(bounds, 5.0f, 1.0f);
}


PJESVCompAudioProcessorEditor::PJESVCompAudioProcessorEditor(
    PJESVCompAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(495, 620);
    setResizable(false, false);

    // Configure all seven real sliders.
    configureSlider(sliders[0], juce::Slider::LinearVertical);
    configureSlider(sliders[1], juce::Slider::LinearVertical);

    configureSlider(sliders[2], juce::Slider::LinearHorizontal);
    configureSlider(sliders[3], juce::Slider::LinearHorizontal);

    configureSlider(sliders[4], juce::Slider::RotaryHorizontalVerticalDrag);
    configureSlider(sliders[5], juce::Slider::RotaryHorizontalVerticalDrag);
    configureSlider(sliders[6], juce::Slider::RotaryHorizontalVerticalDrag);

    for (size_t i = 0; i < sliders.size(); ++i)
    {
        configureLabel(labels[i], parameterNames[i]);

        addAndMakeVisible(sliders[i]);
        addAndMakeVisible(labels[i]);

        sliderAttachments[i] =
            std::make_unique<SliderAttachment>(
                audioProcessor.parameters,
                parameterIDs[i],
                sliders[i]);
    }

    // Configure the three real switches.
    for (size_t i = 0; i < switches.size(); ++i)
    {
        switches[i].setLookAndFeel(&lookAndFeel);
        switches[i].setButtonText(switchNames[i]);
        switches[i].setClickingTogglesState(true);
        switches[i].setColour(
            juce::ToggleButton::textColourId, darkColour);
        switches[i].setColour(
            juce::ToggleButton::tickColourId, blueColour);

        addAndMakeVisible(switches[i]);

        buttonAttachments[i] =
            std::make_unique<ButtonAttachment>(
                audioProcessor.parameters,
                switchIDs[i],
                switches[i]);
    }

    startTimerHz(30);
}

void PJESVCompAudioProcessorEditor::configureSlider(
    juce::Slider& slider,
    juce::Slider::SliderStyle style)
{
    slider.setLookAndFeel(&lookAndFeel);
    slider.setSliderStyle(style);

    slider.setTextBoxStyle(
        juce::Slider::TextBoxBelow,
        false,
        64,
        19);

    slider.setColour(juce::Slider::textBoxTextColourId, darkColour);
    slider.setColour(juce::Slider::textBoxBackgroundColourId,
                     panelColour);
    slider.setColour(juce::Slider::textBoxOutlineColourId,
                     mutedColour);

    slider.setColour(juce::Slider::thumbColourId, orangeColour);
    slider.setColour(juce::Slider::trackColourId, blueColour);
    slider.setColour(juce::Slider::backgroundColourId,
                     juce::Colour(0xffb9b8b0));

    slider.setPopupDisplayEnabled(false, false, this);
}

void PJESVCompAudioProcessorEditor::configureLabel(
    juce::Label& label,
    const juce::String& text)
{
    label.setText(text, juce::dontSendNotification);
    label.setFont(juce::Font(12.0f, juce::Font::bold));
    label.setColour(juce::Label::textColourId, darkColour);
    label.setJustificationType(juce::Justification::centred);
}

void PJESVCompAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(backgroundColour);

    // Main faceplate.
    auto bounds = getLocalBounds().toFloat();

    g.setColour(juce::Colour(0xffaaa99f));
    g.drawRoundedRectangle(bounds.reduced(4.0f), 8.0f, 1.5f);

    g.setColour(panelColour);
    g.fillRoundedRectangle(bounds.reduced(7.0f), 6.0f);

    // Header.
    g.setColour(darkColour);
    g.setFont(juce::Font(23.0f, juce::Font::bold));
    g.drawText("PJES VCOMP", 105, 13, 285, 31,
               juce::Justification::centred);

    g.setFont(juce::Font(9.5f));
    g.setColour(mutedColour);
    g.drawText("PROFESSIONAL VOCAL COMPRESSOR",
               105, 43, 285, 15,
               juce::Justification::centred);

    // Left and right fader panels.
    g.setColour(backgroundColour);
    g.fillRoundedRectangle(13.0f, 82.0f, 83.0f, 333.0f, 5.0f);
    g.fillRoundedRectangle(399.0f, 82.0f, 83.0f, 333.0f, 5.0f);

    // Central gain-reduction display.
    const juce::Rectangle<float> display(105.0f, 83.0f, 285.0f, 176.0f);

    g.setColour(darkColour);
    g.fillRoundedRectangle(display, 6.0f);

    g.setColour(juce::Colour(0xff42494d));
    g.drawRoundedRectangle(display.reduced(3.0f), 5.0f, 1.0f);

    g.setColour(juce::Colour(0xffe5e4dc));
    g.setFont(juce::Font(11.0f, juce::Font::bold));
    g.drawText("GAIN REDUCTION",
               118, 91, 259, 18,
               juce::Justification::centred);

    // Traditional analogue gain-reduction meter.
    const float meterCentreX = 247.5f;
    const float meterCentreY = 194.0f;

    const float gr = juce::jlimit(
        0.0f, 20.0f, audioProcessor.getGainReduction());

    const float peak = juce::jlimit(
        0.0f, 20.0f, audioProcessor.getPeakGainReduction());

    const float startAngle =
        juce::MathConstants<float>::pi * 7.0f / 6.0f;

    const float endAngle =
        juce::MathConstants<float>::pi * 11.0f / 6.0f;

    auto angleForReduction = [&](float reduction)
    {
        return startAngle + (reduction / 20.0f)
            * (endAngle - startAngle);
    };

    // Raised metallic meter housing.
    const juce::Rectangle<float> meterHousing(
        119.0f, 110.0f, 257.0f, 132.0f);

    g.setColour(juce::Colour(0xff777d80));
    g.fillRoundedRectangle(
        meterHousing.translated(0.0f, 2.0f), 12.0f);

    g.setColour(juce::Colour(0xffc7c9c5));
    g.fillRoundedRectangle(meterHousing, 12.0f);

    g.setColour(juce::Colour(0xff62696d));
    g.drawRoundedRectangle(meterHousing, 12.0f, 2.0f);

    // Ivory dial face.
    const juce::Rectangle<float> dialFace(
        124.0f, 114.0f, 247.0f, 123.0f);

    g.setColour(juce::Colour(0xfff4f0df));
    g.fillRoundedRectangle(dialFace, 9.0f);

    g.setColour(juce::Colour(0xffb4aa94));
    g.drawRoundedRectangle(dialFace, 9.0f, 1.0f);

    // Graduated scale: 0 to -20 dB.
    for (int db = 0; db <= 20; db += 2)
    {
        const float angle =
            angleForReduction(static_cast<float>(db));

        const float outerRadius = 67.0f;
        const float innerRadius =
            (db % 4 == 0) ? 55.0f : 60.0f;

        const float x1 = meterCentreX
            + std::cos(angle) * innerRadius;
        const float y1 = meterCentreY
            + std::sin(angle) * innerRadius;

        const float x2 = meterCentreX
            + std::cos(angle) * outerRadius;
        const float y2 = meterCentreY
            + std::sin(angle) * outerRadius;

        g.setColour(juce::Colour(0xff292d2e));
        g.drawLine(
            x1, y1, x2, y2,
            (db % 4 == 0) ? 1.6f : 0.9f);

        if (db % 4 == 0)
        {
            const float labelRadius = 45.0f;

            const float labelX = meterCentreX
                + std::cos(angle) * labelRadius;

            const float labelY = meterCentreY
                + std::sin(angle) * labelRadius;

            const juce::String label =
                db == 0 ? "0" : "-" + juce::String(db);

            g.setFont(juce::Font(9.0f, juce::Font::bold));
            g.drawText(
                label,
                static_cast<int>(labelX - 12.0f),
                static_cast<int>(labelY - 6.0f),
                24, 13,
                juce::Justification::centred);
        }
    }

    // Peak-hold indicator.
    const float peakAngle = angleForReduction(peak);

    const float peakX = meterCentreX
        + std::cos(peakAngle) * 70.0f;
    const float peakY = meterCentreY
        + std::sin(peakAngle) * 70.0f;

    juce::Path peakMarker;
    peakMarker.addTriangle(
        peakX, peakY - 5.0f,
        peakX - 4.0f, peakY + 3.0f,
        peakX + 4.0f, peakY + 3.0f);

    g.setColour(orangeColour);
    g.fillPath(peakMarker);

    // Moving analogue needle.
    const float needleAngle = angleForReduction(gr);
    const float needleLength = 64.0f;

    const float needleX = meterCentreX
        + std::cos(needleAngle) * needleLength;
    const float needleY = meterCentreY
        + std::sin(needleAngle) * needleLength;

    g.setColour(juce::Colour(0xffa5a39a));
    g.drawLine(
        meterCentreX + 1.5f,
        meterCentreY + 1.5f,
        needleX + 1.5f,
        needleY + 1.5f,
        3.5f);

    g.setColour(juce::Colour(0xff252525));
    g.drawLine(
        meterCentreX, meterCentreY,
        needleX, needleY, 2.0f);

    // Metallic centre pivot.
    g.setColour(juce::Colour(0xff656b6c));
    g.fillEllipse(
        meterCentreX - 6.0f,
        meterCentreY - 6.0f, 12.0f, 12.0f);

    g.setColour(juce::Colour(0xffe4e5df));
    g.fillEllipse(
        meterCentreX - 3.0f,
        meterCentreY - 3.0f, 6.0f, 6.0f);

    // Subtle curved-glass highlight.
    juce::Path glassReflection;
    glassReflection.startNewSubPath(137.0f, 121.0f);
    glassReflection.quadraticTo(
        190.0f, 109.0f, 245.0f, 120.0f);

    g.setColour(juce::Colours::white.withAlpha(0.22f));
    g.strokePath(
        glassReflection,
        juce::PathStrokeType(3.0f));

    // Digital live GR readout.
    g.setColour(juce::Colour(0xffffa34b));
    g.setFont(juce::Font(20.0f, juce::Font::bold));
    g.drawText(
        "-" + juce::String(gr, 1) + " dB",
        170, 210, 155, 25,
        juce::Justification::centred);

    // Meter status.
    g.setColour(juce::Colour(0xffd5d5cb));
    g.setFont(juce::Font(9.0f));
    g.drawText(
        "LIVE GR", 122, 235, 90, 13,
        juce::Justification::centredLeft);

    g.drawText(
        "PEAK HOLD", 280, 235, 90, 13,
        juce::Justification::centredRight);

    // Live stereo input and output numerical readouts.
    const float inputL = audioProcessor.getInputLevelDb(0);
    const float inputR = audioProcessor.getInputLevelDb(1);
    const float outputL = audioProcessor.getOutputLevelDb(0);
    const float outputR = audioProcessor.getOutputLevelDb(1);

    g.setColour(darkColour);
    g.setFont(juce::Font(10.0f, juce::Font::bold));
    g.drawText("INPUT", 111, 265, 125, 17,
               juce::Justification::centred);
    g.drawText("OUTPUT", 259, 265, 125, 17,
               juce::Justification::centred);

    g.setColour(blueColour);
    g.setFont(juce::Font(11.5f, juce::Font::bold));

    g.drawText("L  " + juce::String(inputL, 1) + " dBFS",
               111, 282, 125, 13,
               juce::Justification::centred);

    g.drawText("R  " + juce::String(inputR, 1) + " dBFS",
               111, 296, 125, 13,
               juce::Justification::centred);

    g.drawText("L  " + juce::String(outputL, 1) + " dBFS",
               259, 282, 125, 13,
               juce::Justification::centred);

    g.drawText("R  " + juce::String(outputR, 1) + " dBFS",
               259, 296, 125, 13,
               juce::Justification::centred);

    // Divider above the lower control section.
    g.setColour(juce::Colour(0xffc8c7be));
    g.drawLine(15.0f, 474.0f, 480.0f, 474.0f, 1.0f);

    // Brand footer.
    g.setColour(mutedColour);
    g.setFont(juce::Font(8.5f, juce::Font::bold));
    g.drawText("DESIGNED AND DEVELOPED IN SIERRA LEONE",
               20, 598, 455, 13,
               juce::Justification::centred);
}

void PJESVCompAudioProcessorEditor::resized()
{
    // Threshold fader.
    labels[0].setBounds(15, 87, 79, 20);
    sliders[0].setBounds(19, 109, 71, 285);

    // Gain fader.
    labels[1].setBounds(401, 87, 79, 20);
    sliders[1].setBounds(405, 109, 71, 285);

    // Attack and Release.
    labels[2].setBounds(105, 309, 133, 18);
    sliders[2].setBounds(105, 326, 133, 57);

    labels[3].setBounds(257, 309, 133, 18);
    sliders[3].setBounds(257, 326, 133, 57);

    // Ratio rotary control with room for its numerical value.
    labels[4].setBounds(204, 383, 87, 16);
    sliders[4].setBounds(204, 397, 87, 75);

    // ARC, OPTO and WARM switches.
    switches[0].setBounds(116, 476, 88, 28);
    switches[1].setBounds(204, 476, 88, 28);
    switches[2].setBounds(292, 476, 88, 28);

    // Mix and Trim rotary controls.
    labels[5].setBounds(112, 505, 92, 17);
    sliders[5].setBounds(112, 519, 92, 76);

    labels[6].setBounds(291, 505, 92, 17);
    sliders[6].setBounds(291, 519, 92, 76);
}

void PJESVCompAudioProcessorEditor::timerCallback()
{
    repaint();
}
