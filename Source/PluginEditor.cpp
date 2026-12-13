#include "PluginEditor.h"

#include <cmath>

namespace
{
    const juce::Colour backgroundColour  (0xff101a25);
    const juce::Colour panelColour       (0xff202b36);
    const juce::Colour darkColour        (0xff252b30);
    const juce::Colour blueColour        (0xffd0ad70);
    const juce::Colour orangeColour      (0xffd0ad70);
    const juce::Colour mutedColour       (0xffaeb8bd);
    const juce::Colour ivoryColour       (0xfff1eadb);
    const juce::Colour champagneColour   (0xffc9a66d);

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
    const bool vertical = style == juce::Slider::LinearVertical;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;

    const juce::Colour black  (0xff090f14);
    const juce::Colour shadow (0xff111a21);
    const juce::Colour steel  (0xff68747b);
    const juce::Colour silver (0xffc4c9c8);
    const juce::Colour ivory  (0xfff1eadb);
    const juce::Colour gold   (0xffc9a66d);

    if (vertical)
    {
        const float top = y + 14.0f;
        const float bottom = y + height - 14.0f;
        const float trackX = cx - 4.0f;
        const float trackH = bottom - top;

        // Deep recessed channel with a machined steel surround.
        g.setColour(black);
        g.fillRoundedRectangle(trackX - 5.0f, top - 3.0f,
                               18.0f, trackH + 6.0f, 5.0f);
        g.setColour(steel);
        g.drawRoundedRectangle(trackX - 4.0f, top - 2.0f,
                               16.0f, trackH + 4.0f, 4.0f, 1.0f);
        g.setColour(juce::Colour(0xff05090d));
        g.fillRoundedRectangle(trackX, top, 8.0f, trackH, 3.0f);

        // Fine engraved scale.
        for (int i = 0; i <= 20; ++i)
        {
            const float ty = top + trackH * static_cast<float>(i) / 20.0f;
            const bool major = (i % 2 == 0);
            const float len = major ? 9.0f : 5.0f;
            g.setColour(major ? ivory.withAlpha(0.88f)
                              : silver.withAlpha(0.48f));
            g.drawLine(cx - 20.0f, ty, cx - 20.0f + len, ty,
                       major ? 1.2f : 0.8f);
            g.drawLine(cx + 20.0f - len, ty, cx + 20.0f, ty,
                       major ? 1.2f : 0.8f);
        }

        const float capY = juce::jlimit(top, bottom, sliderPos);
        g.setColour(gold.withAlpha(0.9f));
        g.fillRoundedRectangle(cx - 1.0f, top, 2.0f,
                               juce::jmax(0.0f, capY - top), 1.0f);

        // Heavy, ribbed aluminium fader cap.
        juce::Rectangle<float> cap(cx - 17.0f, capY - 11.0f,
                                   34.0f, 22.0f);
        g.setColour(black);
        g.fillRoundedRectangle(cap.translated(0.0f, 2.5f), 4.5f);

        g.setColour(juce::Colour(0xff747f85));
        g.fillRoundedRectangle(cap, 4.5f);
        g.setColour(silver);
        g.drawRoundedRectangle(cap, 4.5f, 1.1f);

        g.setColour(juce::Colour(0xffe2e4df));
        g.drawLine(cap.getX() + 4.0f, cap.getY() + 3.0f,
                   cap.getRight() - 4.0f, cap.getY() + 3.0f, 1.0f);

        for (int i = 0; i < 4; ++i)
        {
            const float gy = cap.getY() + 7.0f + i * 3.0f;
            g.setColour(juce::Colour(0xff414b51));
            g.drawLine(cap.getX() + 5.0f, gy,
                       cap.getRight() - 5.0f, gy, 1.0f);
            g.setColour(juce::Colour(0xffaeb7b8).withAlpha(0.75f));
            g.drawLine(cap.getX() + 5.0f, gy - 1.0f,
                       cap.getRight() - 5.0f, gy - 1.0f, 0.7f);
        }

        g.setColour(gold);
        g.fillRoundedRectangle(cx - 2.0f, cap.getY() + 5.0f,
                               4.0f, 12.0f, 1.0f);
    }
    else
    {
        const float left = x + 13.0f;
        const float right = x + width - 13.0f;
        const float trackY = cy;

        // Horizontal recessed slot.
        g.setColour(black);
        g.fillRoundedRectangle(left - 3.0f, trackY - 6.0f,
                               right - left + 6.0f, 12.0f, 5.0f);
        g.setColour(steel);
        g.drawRoundedRectangle(left - 2.0f, trackY - 5.0f,
                               right - left + 4.0f, 10.0f, 4.0f, 1.0f);
        g.setColour(juce::Colour(0xff05090d));
        g.fillRoundedRectangle(left, trackY - 3.0f,
                               right - left, 6.0f, 3.0f);

        for (int i = 0; i <= 20; ++i)
        {
            const float tx = left + (right - left) * i / 20.0f;
            const bool major = (i % 2 == 0);
            const float len = major ? 8.0f : 4.0f;
            g.setColour(major ? ivory.withAlpha(0.85f)
                              : silver.withAlpha(0.48f));
            g.drawLine(tx, trackY - 16.0f,
                       tx, trackY - 16.0f + len,
                       major ? 1.1f : 0.8f);
        }

        const float capX = juce::jlimit(left, right, sliderPos);
        g.setColour(gold);
        g.fillRoundedRectangle(left, trackY - 1.0f,
                               juce::jmax(0.0f, capX - left), 2.0f, 1.0f);

        // Ribbed horizontal aluminium cap.
        juce::Rectangle<float> cap(capX - 12.0f, trackY - 14.0f,
                                   24.0f, 28.0f);
        g.setColour(black);
        g.fillRoundedRectangle(cap.translated(0.0f, 2.0f), 4.5f);
        g.setColour(juce::Colour(0xff747f85));
        g.fillRoundedRectangle(cap, 4.5f);
        g.setColour(silver);
        g.drawRoundedRectangle(cap, 4.5f, 1.0f);

        g.setColour(juce::Colour(0xffe2e4df));
        g.drawLine(cap.getX() + 3.0f, cap.getY() + 4.0f,
                   cap.getX() + 3.0f, cap.getBottom() - 4.0f, 1.0f);

        for (int i = 0; i < 4; ++i)
        {
            const float gx = cap.getX() + 8.0f + i * 3.0f;
            g.setColour(juce::Colour(0xff414b51));
            g.drawLine(gx, cap.getY() + 5.0f,
                       gx, cap.getBottom() - 5.0f, 1.0f);
            g.setColour(juce::Colour(0xffb9c0bf).withAlpha(0.8f));
            g.drawLine(gx - 1.0f, cap.getY() + 5.0f,
                       gx - 1.0f, cap.getBottom() - 5.0f, 0.7f);
        }

        g.setColour(gold);
        g.fillRoundedRectangle(cap.getCentreX() - 2.0f,
                               cap.getCentreY() - 6.0f,
                               4.0f, 12.0f, 1.0f);
    }
}

void VCompLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float position, float startAngle, float endAngle,
    juce::Slider&)
{
    const juce::Colour black  (0xff080d12);
    const juce::Colour steel  (0xff69757b);
    const juce::Colour silver (0xffc6ccca);
    const juce::Colour ivory  (0xfff2ecdf);
    const juce::Colour gold   (0xffc9a66d);
    const juce::Colour face   (0xff1a242d);

    // Use nearly all of the drawable area above the value textbox.
    const float diameter = juce::jmax(
        24.0f, juce::jmin(static_cast<float>(width) - 8.0f,
                          static_cast<float>(height) - 4.0f));
    const float radius = diameter * 0.5f;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;

    juce::Rectangle<float> outer(cx - radius, cy - radius,
                                 diameter, diameter);

    // Shadow, outer machined bezel and champagne accent ring.
    g.setColour(black);
    g.fillEllipse(outer.translated(0.0f, 2.5f));
    g.setColour(steel);
    g.fillEllipse(outer);
    g.setColour(silver);
    g.drawEllipse(outer.reduced(0.7f), 1.1f);
    g.setColour(gold);
    g.drawEllipse(outer.reduced(2.8f), 1.2f);

    // Dark inset ring and silver knob face.
    auto ring = outer.reduced(5.0f);
    g.setColour(black);
    g.fillEllipse(ring);
    auto faceRect = ring.reduced(2.0f);
    g.setColour(juce::Colour(0xff899397));
    g.fillEllipse(faceRect);
    g.setColour(silver);
    g.drawEllipse(faceRect.reduced(0.8f), 0.9f);

    auto innerFace = faceRect.reduced(3.0f);
    g.setColour(face);
    g.fillEllipse(innerFace);

    // Fine radial machining marks around the metal face.
    const float markRadius = innerFace.getWidth() * 0.5f - 2.0f;
    const float markCentreX = innerFace.getCentreX();
    const float markCentreY = innerFace.getCentreY();
    for (int i = 0; i < 36; ++i)
    {
        const float a = juce::MathConstants<float>::twoPi
                      * static_cast<float>(i) / 36.0f;
        const float r1 = markRadius - (i % 3 == 0 ? 3.0f : 1.5f);
        const float r2 = markRadius;
        g.setColour((i % 3 == 0 ? silver : steel).withAlpha(0.55f));
        g.drawLine(markCentreX + std::cos(a) * r1,
                   markCentreY + std::sin(a) * r1,
                   markCentreX + std::cos(a) * r2,
                   markCentreY + std::sin(a) * r2,
                   i % 3 == 0 ? 0.9f : 0.55f);
    }

    // Engraved scale around the knob.
    const float tickOuter = radius - 5.5f;
    for (int i = 0; i <= 20; ++i)
    {
        const float proportion = static_cast<float>(i) / 20.0f;
        const float a = startAngle + proportion * (endAngle - startAngle);
        const bool major = (i % 2 == 0);
        const float tickInner = tickOuter - (major ? 5.0f : 2.8f);
        g.setColour(major ? ivory : silver.withAlpha(0.58f));
        g.drawLine(cx + std::cos(a) * tickInner,
                   cy + std::sin(a) * tickInner,
                   cx + std::cos(a) * tickOuter,
                   cy + std::sin(a) * tickOuter,
                   major ? 1.25f : 0.75f);
    }

    // Active champagne arc.
    juce::Path arc;
    arc.addCentredArc(cx, cy, radius - 2.0f, radius - 2.0f,
                      0.0f, startAngle,
                      startAngle + position * (endAngle - startAngle),
                      true);
    g.setColour(gold);
    g.strokePath(arc, juce::PathStrokeType(2.0f));

    // Long ivory pointer with a dark offset shadow.
    const float angle = startAngle + position * (endAngle - startAngle);
    const float pointerLength = radius - 14.0f;
    const float px = cx + std::cos(angle) * pointerLength;
    const float py = cy + std::sin(angle) * pointerLength;

    g.setColour(black);
    g.drawLine(cx + 1.0f, cy + 1.0f, px + 1.0f, py + 1.0f, 4.0f);
    g.setColour(ivory);
    g.drawLine(cx, cy, px, py, 3.0f);
    g.setColour(gold);
    g.drawLine(cx, cy, px, py, 1.0f);

    // Raised central pivot.
    g.setColour(black);
    g.fillEllipse(cx - 6.0f, cy - 5.0f, 12.0f, 12.0f);
    g.setColour(steel);
    g.fillEllipse(cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);
    g.setColour(silver);
    g.drawEllipse(cx - 4.5f, cy - 4.5f, 9.0f, 9.0f, 0.9f);
    g.setColour(gold);
    g.fillEllipse(cx - 1.5f, cy - 1.5f, 3.0f, 3.0f);
}

void VCompLookAndFeel::drawToggleButton(
    juce::Graphics& g, juce::ToggleButton& button,
    bool highlighted, bool pressed)
{
    const bool active = button.getToggleState();
    const auto bounds = button.getLocalBounds().toFloat().reduced(1.0f);

    const juce::Colour black  (0xff080e13);
    const juce::Colour steel  (0xff778287);
    const juce::Colour silver (0xffc4ccca);
    const juce::Colour ivory  (0xfff1eadb);
    const juce::Colour gold   (0xffc9a66d);

    // Compact dark metal switch plate.
    g.setColour(black);
    g.fillRoundedRectangle(bounds.translated(0.0f, 1.5f), 5.0f);
    g.setColour(juce::Colour(0xff35434c));
    g.fillRoundedRectangle(bounds, 5.0f);
    g.setColour(steel);
    g.drawRoundedRectangle(bounds.reduced(0.5f), 5.0f, 0.9f);

    // Circular metal toggle bezel.
    const float d = juce::jmin(19.0f, bounds.getHeight() - 5.0f);
    const float cx = bounds.getX() + 13.0f;
    const float cy = bounds.getCentreY();
    juce::Rectangle<float> bezel(cx - d * 0.5f, cy - d * 0.5f, d, d);

    g.setColour(black);
    g.fillEllipse(bezel.translated(0.0f, 1.0f));
    g.setColour(steel);
    g.fillEllipse(bezel);
    g.setColour(silver);
    g.drawEllipse(bezel.reduced(0.8f), 0.9f);

    auto socket = bezel.reduced(3.0f);
    g.setColour(juce::Colour(0xff111920));
    g.fillEllipse(socket);

    // Physical lever pivots between OFF and ON positions.
    const float leverAngle = active ? -0.72f : 0.72f;
    const float leverLength = d * 0.31f;
    const float tipX = cx + std::sin(leverAngle) * leverLength;
    const float tipY = cy - std::cos(leverAngle) * leverLength;

    g.setColour(black);
    g.drawLine(cx + 1.0f, cy + 1.0f, tipX + 1.0f, tipY + 1.0f, 4.0f);
    g.setColour(active ? gold : silver);
    g.drawLine(cx, cy, tipX, tipY, 3.0f);
    g.setColour(ivory);
    g.drawLine(cx, cy, tipX, tipY, 1.0f);

    g.setColour(steel);
    g.fillEllipse(cx - 2.8f, cy - 2.8f, 5.6f, 5.6f);
    g.setColour(gold);
    g.drawEllipse(cx - 2.0f, cy - 2.0f, 4.0f, 4.0f, 0.8f);

    // Amber pilot lamp, illuminated only when enabled.
    const float ledX = bounds.getX() + 29.0f;
    const float ledY = cy - 3.0f;
    if (active)
    {
        g.setColour(gold.withAlpha(0.18f));
        g.fillEllipse(ledX - 4.0f, ledY - 4.0f, 14.0f, 14.0f);
        g.setColour(juce::Colour(0xffffb94f));
        g.fillEllipse(ledX, ledY, 6.0f, 6.0f);
        g.setColour(ivory);
        g.fillEllipse(ledX + 1.8f, ledY + 1.0f, 2.0f, 2.0f);
    }
    else
    {
        g.setColour(juce::Colour(0xff11171b));
        g.fillEllipse(ledX, ledY, 6.0f, 6.0f);
        g.setColour(steel);
        g.drawEllipse(ledX, ledY, 6.0f, 6.0f, 0.7f);
    }

    g.setColour(active ? ivory : silver);
    g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawFittedText(button.getButtonText(),
                     juce::Rectangle<int>(
                         static_cast<int>(bounds.getX() + 39.0f),
                         static_cast<int>(bounds.getY()),
                         static_cast<int>(bounds.getWidth() - 42.0f),
                         static_cast<int>(bounds.getHeight())),
                     juce::Justification::centred, 1);

    if (pressed || highlighted)
    {
        g.setColour(gold.withAlpha(pressed ? 0.12f : 0.06f));
        g.drawRoundedRectangle(bounds.reduced(1.0f), 4.0f, 1.0f);
    }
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
            juce::ToggleButton::textColourId, ivoryColour);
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

    slider.setColour(juce::Slider::textBoxTextColourId, ivoryColour);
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
    label.setColour(juce::Label::textColourId, ivoryColour);
    label.setJustificationType(juce::Justification::centred);
}

void PJESVCompAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(backgroundColour);

    // Main faceplate.
    auto bounds = getLocalBounds().toFloat();

    g.setColour(juce::Colour(0xff65737b));
    g.fillRoundedRectangle(bounds.reduced(4.0f), 8.0f);

    g.setColour(panelColour);
    g.fillRoundedRectangle(bounds.reduced(6.0f), 7.0f);

    g.setColour(juce::Colour(0xff52616b));
    g.drawRoundedRectangle(bounds.reduced(6.0f), 7.0f, 1.0f);

    g.setColour(juce::Colour(0xff34434e));
    g.drawRoundedRectangle(bounds.reduced(9.0f), 5.0f, 0.8f);

    // Header.
    g.setColour(ivoryColour);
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

    // Premium traditional analogue gain-reduction meter.
   const float meterCentreX = 247.5f;
   const float meterCentreY = 202.0f;

   const float gr = juce::jlimit(
       0.0f, 20.0f, audioProcessor.getGainReduction());

   const float peak = juce::jlimit(
       0.0f, 20.0f, audioProcessor.getPeakGainReduction());

   const float pi = juce::MathConstants<float>::pi;
   const float startAngle = pi;
   const float endAngle = 2.0f * pi;

   auto angleForReduction = [&](float reduction)
   {
       return startAngle + (reduction / 20.0f)
           * (endAngle - startAngle);
   };

   // Deep metallic outer housing.
   const juce::Rectangle<float> meterHousing(
       119.0f, 109.0f, 257.0f, 135.0f);

   g.setColour(juce::Colour(0xff343a3d));
   g.fillRoundedRectangle(
       meterHousing.translated(0.0f, 3.0f), 12.0f);

   g.setColour(juce::Colour(0xff858b8c));
   g.fillRoundedRectangle(meterHousing, 12.0f);

   g.setColour(juce::Colour(0xffe2e1d9));
   g.drawRoundedRectangle(
       meterHousing.reduced(1.5f), 11.0f, 1.5f);

   g.setColour(juce::Colour(0xff4c5356));
   g.drawRoundedRectangle(
       meterHousing.reduced(4.0f), 9.0f, 1.0f);

   // Four subtle metallic bezel fasteners.
   for (const auto& point : {
       juce::Point<float>(128.0f, 118.0f),
       juce::Point<float>(367.0f, 118.0f),
       juce::Point<float>(128.0f, 235.0f),
       juce::Point<float>(367.0f, 235.0f) })
   {
       g.setColour(juce::Colour(0xff51585a));
       g.fillEllipse(point.x - 2.5f, point.y - 2.5f, 5.0f, 5.0f);

       g.setColour(juce::Colour(0xffe1dfd4));
       g.fillEllipse(point.x - 1.0f, point.y - 1.0f, 2.0f, 2.0f);
   }

   // Warm ivory instrument dial.
   const juce::Rectangle<float> dialFace(
       124.0f, 114.0f, 247.0f, 126.0f);

   g.setColour(juce::Colour(0xfffff9e9));
   g.fillRoundedRectangle(dialFace, 8.0f);

   g.setColour(juce::Colour(0xffb7ad98));
   g.drawRoundedRectangle(dialFace, 8.0f, 1.2f);

   // Upper semicircular scale: 0 to -20 dB.
   for (int db = 0; db <= 20; db += 1)
   {
       const float angle = angleForReduction(
           static_cast<float>(db));

       const float innerRadius =
           (db % 4 == 0) ? 57.0f :
           (db % 2 == 0) ? 62.0f : 66.0f;

       const float outerRadius = 72.0f;

       const float x1 = meterCentreX
           + std::cos(angle) * innerRadius;
       const float y1 = meterCentreY
           + std::sin(angle) * innerRadius;

       const float x2 = meterCentreX
           + std::cos(angle) * outerRadius;
       const float y2 = meterCentreY
           + std::sin(angle) * outerRadius;

       g.setColour(juce::Colour(0xff25292a));
       g.drawLine(
           x1, y1, x2, y2,
           (db % 4 == 0) ? 1.7f :
           (db % 2 == 0) ? 1.1f : 0.7f);

       if (db % 4 == 0)
       {
           const float labelRadius = 48.0f;

           const float labelX = meterCentreX
               + std::cos(angle) * labelRadius;
           const float labelY = meterCentreY
               + std::sin(angle) * labelRadius;

           const juce::String label =
               db == 0 ? "0" : "-" + juce::String(db);

           g.setColour(juce::Colour(0xff202526));
           g.setFont(juce::Font(10.0f, juce::Font::bold));
           g.drawText(
               label,
               juce::Rectangle<int>(
                   static_cast<int>(labelX - 13.0f),
                   static_cast<int>(labelY - 7.0f),
                   26, 15),
               juce::Justification::centred);
       }
   }

   // Amber peak-hold marker.
   const float peakAngle = angleForReduction(peak);

   const float peakX = meterCentreX
       + std::cos(peakAngle) * 76.0f;
   const float peakY = meterCentreY
       + std::sin(peakAngle) * 76.0f;

   g.setColour(juce::Colour(0xff6e431d));
   g.fillEllipse(peakX - 5.0f, peakY - 5.0f, 10.0f, 10.0f);

   g.setColour(juce::Colour(0xffffb34e));
   g.fillEllipse(peakX - 3.2f, peakY - 3.2f, 6.4f, 6.4f);

   // Precision moving needle and shadow.
   const float needleAngle = angleForReduction(gr);
   const float needleLength = 59.0f;

   const float needleX = meterCentreX
       + std::cos(needleAngle) * needleLength;
   const float needleY = meterCentreY
       + std::sin(needleAngle) * needleLength;

   g.setColour(juce::Colour(0xffa7a397));
   g.drawLine(
       meterCentreX + 1.5f, meterCentreY + 1.5f,
       needleX + 1.5f, needleY + 1.5f, 4.0f);

   g.setColour(juce::Colour(0xff202426));
   g.drawLine(
       meterCentreX, meterCentreY,
       needleX, needleY, 2.2f);

   // Needle pivot.
   g.setColour(juce::Colour(0xff555c60));
   g.fillEllipse(
       meterCentreX - 7.0f, meterCentreY - 7.0f, 14.0f, 14.0f);

   g.setColour(juce::Colour(0xffe8e6dc));
   g.fillEllipse(
       meterCentreX - 4.0f, meterCentreY - 4.0f, 8.0f, 8.0f);

   g.setColour(juce::Colour(0xff777e80));
   g.fillEllipse(
       meterCentreX - 1.5f, meterCentreY - 1.5f, 3.0f, 3.0f);

   // Curved glass reflection.
   juce::Path glassReflection;
   glassReflection.startNewSubPath(137.0f, 122.0f);
   glassReflection.quadraticTo(
       190.0f, 112.0f, 247.0f, 121.0f);
   glassReflection.quadraticTo(
       302.0f, 113.0f, 357.0f, 124.0f);

   g.setColour(juce::Colours::white.withAlpha(0.24f));
   g.strokePath(
       glassReflection,
       juce::PathStrokeType(2.5f));

   // Dedicated digital GR window.
   const juce::Rectangle<float> readout(
       183.0f, 215.0f, 129.0f, 22.0f);

   g.setColour(juce::Colour(0xff282d2e));
   g.fillRoundedRectangle(readout, 4.0f);

   g.setColour(juce::Colour(0xff777c78));
   g.drawRoundedRectangle(readout, 4.0f, 0.8f);

   g.setColour(juce::Colour(0xffffb15a));
   g.setFont(juce::Font(18.0f, juce::Font::bold));
   g.drawText(
       gr > 0.05f
          ? "-" + juce::String(gr, 1) + " dB"
          : "0.0 dB",
       187, 215, 121, 22,
       juce::Justification::centred);

   // Clear status labels beneath the instrument.
   g.setColour(juce::Colour(0xffe2e0d6));
   g.setFont(juce::Font(9.0f, juce::Font::bold));

   g.drawText(
       "LIVE GR", 122, 245, 90, 12,
       juce::Justification::centredLeft);

   g.drawText(
       "PEAK HOLD", 280, 245, 90, 12,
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
    g.setColour(juce::Colour(0xff687780));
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
