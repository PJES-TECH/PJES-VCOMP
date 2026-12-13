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
    const bool vertical = style == juce::Slider::LinearVertical;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;

    const juce::Colour silver  (0xffc8c9c5);
    const juce::Colour bright  (0xfff0eee5);
    const juce::Colour charcoal(0xff252b30);
    const juce::Colour groove  (0xff11171c);
    const juce::Colour gold    (0xffc49a55);

    if (vertical)
    {
        const float top = y + 13.0f;
        const float bottom = y + height - 13.0f;
        const float trackX = cx - 5.0f;

        // Recessed metal track.
        g.setColour(juce::Colour(0xff777d80));
        g.fillRoundedRectangle(trackX - 3.0f, top - 2.0f,
                               16.0f, bottom - top + 4.0f, 5.0f);
        g.setColour(groove);
        g.fillRoundedRectangle(trackX, top, 10.0f,
                               bottom - top, 4.0f);

        // Graduated scale.
        for (int i = 0; i <= 10; ++i)
        {
            const float ty = top + (bottom - top) * i / 10.0f;
            const float length = (i % 2 == 0) ? 9.0f : 5.0f;
            g.setColour(i % 2 == 0 ? bright.withAlpha(0.85f)
                                   : silver.withAlpha(0.55f));
            g.drawLine(cx - 17.0f, ty, cx - 17.0f + length, ty, 1.0f);
            g.drawLine(cx + 17.0f - length, ty, cx + 17.0f, ty, 1.0f);
        }

        // Champagne-gold position indicator.
        g.setColour(gold);
        g.fillRoundedRectangle(cx - 1.0f, top, 2.0f,
                               juce::jlimit(0.0f, bottom - top,
                                            sliderPos - top), 1.0f);

        // Solid machined fader cap.
        const float capY = juce::jlimit(top, bottom, sliderPos);
        juce::Rectangle<float> cap(cx - 15.0f, capY - 10.0f,
                                   30.0f, 20.0f);

        g.setColour(juce::Colour(0xff111518));
        g.fillRoundedRectangle(cap.translated(0.0f, 2.0f), 4.0f);

        g.setColour(juce::Colour(0xff737b7e));
        g.fillRoundedRectangle(cap, 4.0f);

        g.setColour(silver);
        g.drawRoundedRectangle(cap.reduced(1.0f), 3.0f, 1.0f);

        g.setColour(juce::Colour(0xffe8e7df));
        g.drawLine(cap.getX() + 4.0f, cap.getY() + 3.0f,
                   cap.getRight() - 4.0f, cap.getY() + 3.0f, 1.0f);

        g.setColour(gold);
        g.fillRoundedRectangle(cap.getCentreX() - 1.5f,
                               cap.getY() + 5.0f, 3.0f, 10.0f, 1.0f);
    }
    else
    {
        const float left = x + 12.0f;
        const float right = x + width - 12.0f;
        const float trackY = cy;

        g.setColour(juce::Colour(0xff777d80));
        g.fillRoundedRectangle(left - 2.0f, trackY - 6.0f,
                               right - left + 4.0f, 12.0f, 5.0f);

        g.setColour(groove);
        g.fillRoundedRectangle(left, trackY - 3.0f,
                               right - left, 6.0f, 3.0f);

        for (int i = 0; i <= 10; ++i)
        {
            const float tx = left + (right - left) * i / 10.0f;
            const float length = (i % 2 == 0) ? 8.0f : 4.0f;
            g.setColour(i % 2 == 0 ? bright.withAlpha(0.85f)
                                   : silver.withAlpha(0.55f));
            g.drawLine(tx, trackY - 15.0f, tx, trackY - 15.0f + length, 1.0f);
        }

        const float capX = juce::jlimit(left, right, sliderPos);
        g.setColour(gold);
        g.fillRoundedRectangle(left, trackY - 1.0f,
                               juce::jmax(0.0f, capX - left), 2.0f, 1.0f);

        juce::Rectangle<float> cap(capX - 10.0f, trackY - 13.0f,
                                   20.0f, 26.0f);

        g.setColour(juce::Colour(0xff111518));
        g.fillRoundedRectangle(cap.translated(0.0f, 2.0f), 4.0f);

        g.setColour(juce::Colour(0xff737b7e));
        g.fillRoundedRectangle(cap, 4.0f);

        g.setColour(silver);
        g.drawRoundedRectangle(cap.reduced(1.0f), 3.0f, 1.0f);

        g.setColour(juce::Colour(0xffe8e7df));
        g.drawLine(cap.getX() + 3.0f, cap.getY() + 4.0f,
                   cap.getX() + 3.0f, cap.getBottom() - 4.0f, 1.0f);

        g.setColour(gold);
        g.fillRoundedRectangle(cap.getCentreX() - 1.5f,
                               cap.getCentreY() - 5.0f, 3.0f, 10.0f, 1.0f);
    }
}

void VCompLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float position, float startAngle, float endAngle,
    juce::Slider&)
{
    const juce::Colour silver  (0xffc6c8c5);
    const juce::Colour bright  (0xfff1efe6);
    const juce::Colour charcoal(0xff252b30);
    const juce::Colour darkFace(0xff171d22);
    const juce::Colour gold    (0xffc49a55);

    const float diameter = juce::jmax(
        24.0f, juce::jmin(static_cast<float>(width) - 20.0f,
                          static_cast<float>(height) - 22.0f));
    const float radius = diameter * 0.5f;
    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.5f;

    // Machined outer bezel and dark shadow.
    juce::Rectangle<float> outer(cx - radius, cy - radius,
                                 diameter, diameter);
    g.setColour(juce::Colour(0xff111518));
    g.fillEllipse(outer.translated(0.0f, 2.0f));

    g.setColour(juce::Colour(0xff747b7e));
    g.fillEllipse(outer);

    g.setColour(bright);
    g.drawEllipse(outer.reduced(1.0f), 1.2f);

    g.setColour(juce::Colour(0xff9da2a1));
    g.drawEllipse(outer.reduced(3.0f), 1.0f);

    // Recessed charcoal knob face.
    juce::Rectangle<float> face(cx - radius + 5.0f, cy - radius + 5.0f,
                                diameter - 10.0f, diameter - 10.0f);
    g.setColour(charcoal);
    g.fillEllipse(face);

    g.setColour(darkFace);
    g.fillEllipse(face.reduced(2.0f));

    g.setColour(juce::Colour(0xff596166));
    g.drawEllipse(face.reduced(2.0f), 1.0f);

    // Engraved calibration marks.
    const int tickCount = 21;
    const float tickOuter = radius - 5.0f;
    const float tickInner = radius - 10.0f;

    for (int i = 0; i < tickCount; ++i)
    {
        const float proportion = static_cast<float>(i) / (tickCount - 1);
        const float angle = startAngle + proportion * (endAngle - startAngle);
        const bool major = (i % 2 == 0);
        const float inner = major ? tickInner - 1.5f : tickInner;

        const float x1 = cx + std::cos(angle) * inner;
        const float y1 = cy + std::sin(angle) * inner;
        const float x2 = cx + std::cos(angle) * tickOuter;
        const float y2 = cy + std::sin(angle) * tickOuter;

        g.setColour(major ? bright : silver.withAlpha(0.65f));
        g.drawLine(x1, y1, x2, y2, major ? 1.5f : 1.0f);
    }

    // Active arc.
    juce::Path activeArc;
    activeArc.addCentredArc(cx, cy, radius - 2.5f, radius - 2.5f,
                            0.0f, startAngle,
                            startAngle + position * (endAngle - startAngle),
                            true);
    g.setColour(gold);
    g.strokePath(activeArc, juce::PathStrokeType(2.2f));

    // Precision metallic pointer.
    const float angle = startAngle + position * (endAngle - startAngle);
    const float pointerLength = radius - 15.0f;
    const float px = cx + std::cos(angle) * pointerLength;
    const float py = cy + std::sin(angle) * pointerLength;

    g.setColour(juce::Colour(0xff080c0f));
    g.drawLine(cx + 1.0f, cy + 1.0f, px + 1.0f, py + 1.0f, 3.8f);

    g.setColour(bright);
    g.drawLine(cx, cy, px, py, 2.8f);

    g.setColour(gold);
    g.drawLine(cx, cy, px, py, 1.0f);

    // Central metal pivot.
    g.setColour(juce::Colour(0xff858d8f));
    g.fillEllipse(cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);

    g.setColour(bright);
    g.drawEllipse(cx - 4.0f, cy - 4.0f, 8.0f, 8.0f, 1.0f);

    g.setColour(gold);
    g.fillEllipse(cx - 1.5f, cy - 1.5f, 3.0f, 3.0f);
}

void VCompLookAndFeel::drawToggleButton(
    juce::Graphics& g, juce::ToggleButton& button,
    bool highlighted, bool pressed)
{
    const bool active = button.getToggleState();
    const auto bounds = button.getLocalBounds().toFloat().reduced(2.0f);

    const juce::Colour silver(0xffaeb4b4);
    const juce::Colour charcoal(0xff252b30);
    const juce::Colour gold(0xffc49a55);
    const juce::Colour ivory(0xfff1efe6);

    // Recessed hardware switch housing.
    g.setColour(juce::Colour(0xff101519));
    g.fillRoundedRectangle(bounds.translated(0.0f, 2.0f), 5.0f);

    g.setColour(juce::Colour(0xff697174));
    g.fillRoundedRectangle(bounds, 5.0f);

    auto inner = bounds.reduced(2.0f);
    g.setColour(charcoal);
    g.fillRoundedRectangle(inner, 4.0f);

    g.setColour(silver.withAlpha(0.8f));
    g.drawRoundedRectangle(inner, 4.0f, 1.0f);

    // Illuminated status window.
    juce::Rectangle<float> indicator(
        inner.getX() + 6.0f, inner.getCentreY() - 5.0f, 10.0f, 10.0f);

    g.setColour(juce::Colour(0xff080d10));
    g.fillEllipse(indicator.expanded(2.0f));

    if (active)
    {
        g.setColour(gold.withAlpha(0.22f));
        g.fillEllipse(indicator.expanded(5.0f));

        g.setColour(gold);
        g.fillEllipse(indicator);

        g.setColour(ivory.withAlpha(0.85f));
        g.fillEllipse(indicator.reduced(3.0f));
    }
    else
    {
        g.setColour(juce::Colour(0xff697174));
        g.fillEllipse(indicator);
        g.setColour(juce::Colour(0xff30383c));
        g.fillEllipse(indicator.reduced(2.0f));
    }

    if (pressed)
        g.setColour(gold.withAlpha(0.18f));
    else if (highlighted)
        g.setColour(ivory.withAlpha(0.06f));
    else
        g.setColour(juce::Colours::transparentBlack);

    g.fillRoundedRectangle(inner, 4.0f);

    g.setColour(active ? ivory : silver);
    g.setFont(juce::Font(11.0f, juce::Font::bold));
    g.drawFittedText(button.getButtonText(),
                     inner.toNearestInt().reduced(18, 0),
                     juce::Justification::centred, 1);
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
