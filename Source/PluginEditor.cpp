#include "PluginEditor.h"

#include <cmath>
#include <vector>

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


    struct VocalPreset
    {
        const char* category;
        const char* name;
        float threshold, ratio, attack, release;
        float gain, mix, trim;
        bool arc, opto, warm;
    };

    // Factory preset library. Original 13 entries remain first.
    const std::vector<VocalPreset> factoryPresets
    {
        // FACTORY DEFAULT
        { "FACTORY DEFAULT", "DEFAULT - FACTORY RESET", -28.3f, 2.0f, 97.3f, 230.0f, 3.6f, 100.0f,  0.0f, true,  false, false },

        // VOCALS - Original presets preserved
        { "VOCALS", "Vocal Natural",    -24.0f, 2.0f, 25.0f, 180.0f, 2.5f, 100.0f,  0.0f, true,  false, false },
        { "VOCALS", "Vocal Smooth",     -26.0f, 2.5f, 18.0f, 260.0f, 3.0f,  85.0f,  0.0f, true,  true,  false },
        { "VOCALS", "Vocal Warm",       -27.0f, 3.0f, 22.0f, 220.0f, 3.5f,  85.0f, -0.5f, true,  true,  true  },
        { "VOCALS", "Vocal Lead",       -25.0f, 3.5f, 12.0f, 150.0f, 4.0f, 100.0f, -0.5f, true,  false, false },
        { "VOCALS", "Vocal Soft",       -30.0f, 1.8f, 45.0f, 300.0f, 2.0f,  80.0f,  0.0f, true,  true,  false },
        { "VOCALS", "Vocal Powerful",   -28.0f, 4.0f,  8.0f, 120.0f, 4.5f,  85.0f, -1.0f, false, false, false },
        { "VOCALS", "Vocal Rap",        -25.0f, 4.5f,  3.0f,  85.0f, 4.0f, 100.0f, -1.0f, false, false, false },
        { "VOCALS", "Vocal Aggressive", -30.0f, 6.0f,  1.0f,  70.0f, 5.0f, 100.0f, -1.0f, false, false, true  },
        { "VOCALS", "Vocal Broadcast",  -29.0f, 3.0f, 15.0f, 240.0f, 4.0f,  85.0f, -1.0f, true,  true,  false },
        { "VOCALS", "Vocal Air",        -23.0f, 1.7f, 35.0f, 190.0f, 2.0f,  75.0f,  0.0f, true,  false, false },
        { "VOCALS", "Vocal Parallel",   -30.0f, 5.0f,  5.0f, 110.0f, 3.0f,  65.0f,  0.0f, false, false, false },
        { "VOCALS", "Vocal Vintage",    -28.0f, 2.8f, 30.0f, 350.0f, 3.5f,  85.0f, -0.5f, true,  true,  true  },

        // KICK
        { "KICK", "Kick - Deep Weight",       -25, 4.0f, 35, 120, 2.0f, 100, 0, true, false, false },
        { "KICK", "Kick - Tight Punch",       -22, 5.0f, 18,  90, 2.5f, 100, 0, false, false, false },
        { "KICK", "Kick - Slow Attack",       -24, 3.0f, 55, 140, 2.0f, 100, 0, true, false, false },
        { "KICK", "Kick - Fast Control",      -28, 6.0f,  2,  75, 3.0f,  90, 0, false, false, false },
        { "KICK", "Kick - Warm Vintage",      -27, 3.0f, 25, 220, 3.0f,  85, 0, true, true, true },

        // SNARE
        { "SNARE", "Snare - Crack",           -25, 5.0f,  8, 110, 3.0f, 100, 0, false, false, false },
        { "SNARE", "Snare - Fat Body",         -28, 4.0f, 25, 180, 3.0f,  90, 0, true, false, true },
        { "SNARE", "Snare - Soft Control",     -24, 2.5f, 35, 240, 2.0f,  85, 0, true, true, false },
        { "SNARE", "Snare - Aggressive",       -30, 7.0f,  2,  80, 4.0f, 100, 0, false, false, true },

        // HI-HATS & CYMBALS
        { "HI-HATS & CYMBALS", "Hi-Hat - Smooth",       -22, 2.0f,  5, 150, 1.0f,  85, 0, true, true, false },
        { "HI-HATS & CYMBALS", "Hi-Hat - Bright Control",-25, 3.0f,  2, 100, 1.5f,  90, 0, false, false, false },
        { "HI-HATS & CYMBALS", "Cymbals - Gentle",      -20, 1.8f, 30, 220, 1.0f,  80, 0, true, true, false },
        { "HI-HATS & CYMBALS", "Overheads - Balanced",  -24, 2.0f, 25, 180, 1.5f,  85, 0, true, false, false },

        // TOMS & PERCUSSION
        { "TOMS & PERCUSSION", "Toms - Punch",          -25, 4.0f, 20, 150, 2.5f, 100, 0, true, false, false },
        { "TOMS & PERCUSSION", "Toms - Smooth",         -22, 2.5f, 35, 250, 2.0f,  85, 0, true, true, false },
        { "TOMS & PERCUSSION", "Percussion - Natural",  -24, 2.0f, 18, 160, 1.5f,  90, 0, true, false, false },
        { "TOMS & PERCUSSION", "Percussion - Tight",    -28, 4.0f,  4,  90, 2.5f, 100, 0, false, false, false },
        { "TOMS & PERCUSSION", "Room Drums - Sustain",  -30, 5.0f, 35, 300, 3.5f,  75, 0, true, true, true },

        // BASS
        { "BASS", "Bass - Deep Foundation",    -25, 3.0f, 30, 180, 2.5f, 100, 0, true, false, false },
        { "BASS", "Bass - Tight & Controlled", -28, 5.0f,  5, 120, 3.0f, 100, 0, false, false, false },
        { "BASS", "Bass - Smooth Sustain",     -26, 3.0f, 45, 300, 3.0f,  90, 0, true, true, false },
        { "BASS", "Bass - Slap",               -24, 4.0f, 12, 100, 2.0f, 100, 0, false, false, false },
        { "BASS", "Bass - Reggae Round",        -27, 3.5f, 25, 220, 3.0f,  90, 0, true, true, true },
        { "BASS", "Bass - Vintage Warmth",     -29, 2.8f, 35, 350, 3.5f,  85, 0, true, true, true },

        // ELECTRIC GUITAR
        { "ELECTRIC GUITAR", "Guitar - Clean",       -23, 2.0f, 25, 180, 2.0f,  90, 0, true, false, false },
        { "ELECTRIC GUITAR", "Guitar - Rhythm",      -25, 3.0f, 15, 150, 2.5f, 100, 0, true, false, false },
        { "ELECTRIC GUITAR", "Guitar - Lead Sustain",-28, 4.0f, 12, 260, 3.5f,  90, 0, true, true, false },
        { "ELECTRIC GUITAR", "Guitar - Aggressive",  -30, 6.0f,  3,  90, 4.0f, 100, 0, false, false, true },

        // ACOUSTIC GUITAR
        { "ACOUSTIC GUITAR", "Acoustic - Natural",    -23, 2.0f, 35, 200, 2.0f,  85, 0, true, false, false },
        { "ACOUSTIC GUITAR", "Acoustic - Fingerstyle",-25, 2.5f, 25, 240, 2.5f,  85, 0, true, true, false },
        { "ACOUSTIC GUITAR", "Acoustic - Strumming", -27, 3.0f, 12, 150, 2.5f,  90, 0, true, false, false },

        // PIANO & KEYS
        { "PIANO & KEYS", "Piano - Natural",         -22, 2.0f, 35, 220, 1.5f,  90, 0, true, false, false },
        { "PIANO & KEYS", "Piano - Warm",            -25, 2.5f, 25, 280, 2.5f,  85, 0, true, true, true },
        { "PIANO & KEYS", "Piano - Pop Attack",      -27, 3.0f,  8, 160, 2.5f, 100, 0, false, false, false },
        { "PIANO & KEYS", "Electric Piano - Smooth", -24, 2.5f, 30, 240, 2.0f,  85, 0, true, true, false },
        { "PIANO & KEYS", "Organ - Steady",          -28, 3.0f, 15, 180, 2.0f,  90, 0, true, false, false },

        // SYNTHS
        { "SYNTHS", "Synth Pad - Gentle",            -22, 1.8f, 50, 350, 1.5f,  80, 0, true, true, false },
        { "SYNTHS", "Synth Lead - Forward",          -26, 3.5f,  8, 140, 3.0f, 100, 0, false, false, false },
        { "SYNTHS", "Synth Bass - Firm",             -28, 4.0f, 10, 130, 2.5f, 100, 0, false, false, false },
        { "SYNTHS", "Arpeggio - Consistent",          -24, 2.5f,  5, 110, 2.0f,  90, 0, true, false, false },

        // ORCHESTRAL
        { "ORCHESTRAL", "Strings - Smooth",           -22, 2.0f, 45, 300, 1.5f,  85, 0, true, true, false },
        { "ORCHESTRAL", "Brass - Controlled",         -26, 3.0f, 18, 180, 2.0f,  90, 0, true, false, false },
        { "ORCHESTRAL", "Woodwinds - Natural",        -23, 2.0f, 30, 220, 1.5f,  85, 0, true, false, false },

        // MIXING & BUS PROCESSING
        { "MIXING & BUS", "Drum Bus - Glue",           -25, 2.5f, 30, 180, 2.0f,  85, 0, true, false, false },
        { "MIXING & BUS", "Mix Bus - Gentle Glue",    -22, 1.8f, 45, 250, 1.5f,  80, 0, true, false, false },
        { "MIXING & BUS", "Instrument Bus - Cohesion",-24, 2.0f, 35, 220, 2.0f,  85, 0, true, false, false },
        { "MIXING & BUS", "Parallel - Punch",         -30, 6.0f,  3, 100, 3.0f,  65, 0, false, false, false },
        { "MIXING & BUS", "Vocal Bus - Cohesive",     -26, 2.5f, 25, 200, 2.0f,  85, 0, true, true, false },
        { "MIXING & BUS", "Bass Bus - Stable",        -27, 3.0f, 25, 180, 2.5f,  90, 0, true, false, false },

        // MASTERING
        { "MASTERING", "Master - Transparent",        -18, 1.5f, 50, 300, 0.5f,  80, 0, true, false, false },
        { "MASTERING", "Master - Gentle Glue",        -20, 1.7f, 40, 250, 1.0f,  85, 0, true, false, false },
        { "MASTERING", "Master - Warm",               -22, 2.0f, 35, 280, 1.5f,  85, 0, true, true, true },
        { "MASTERING", "Master - Punch",              -24, 2.0f, 25, 180, 1.5f,  90, 0, false, false, false },
        { "MASTERING", "Master - Dynamic Control",    -25, 2.5f, 30, 220, 1.0f,  85, 0, true, false, false },

        // GENRES
        { "GENRES", "Reggae - Bass & Groove",          -27, 3.0f, 28, 230, 2.5f,  90, 0, true, true, true },
        { "GENRES", "Dancehall - Firm Impact",         -29, 4.5f,  5, 110, 3.5f, 100, 0, false, false, true },
        { "GENRES", "Afrobeat - Percussive Glue",      -26, 2.8f, 18, 170, 2.5f,  90, 0, true, false, false },
        { "GENRES", "Gospel - Worship Smooth",         -25, 2.5f, 30, 240, 2.5f,  85, 0, true, true, false },
        { "GENRES", "Hip-Hop - Hard Punch",            -30, 5.0f,  3,  90, 3.5f, 100, 0, false, false, true },
        { "GENRES", "R&B - Smooth Pocket",             -25, 2.5f, 25, 230, 2.5f,  85, 0, true, true, false },
        { "GENRES", "Pop - Controlled Energy",         -26, 3.0f, 12, 160, 2.5f,  90, 0, true, false, false },
        { "GENRES", "Rock - Aggressive Bus",            -30, 5.0f,  4, 100, 3.5f, 100, 0, false, false, true },

        // CREATIVE
        { "CREATIVE", "Vintage Character",             -28, 2.8f, 30, 350, 3.0f,  85, 0, true, true, true },
        { "CREATIVE", "Heavy Pumping",                  -32, 8.0f,  1,  65, 4.0f, 100, 0, false, false, true },
        { "CREATIVE", "Soft Opto Movement",             -25, 2.0f, 45, 320, 2.0f,  85, 0, true, true, false },
        { "CREATIVE", "Transient Punch",                -27, 4.0f,  2, 100, 3.0f, 100, 0, false, false, false },
        { "CREATIVE", "Subtle Warmth",                  -24, 2.0f, 35, 260, 2.0f,  85, 0, true, true, true }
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

    const juce::Colour black  (0xff080d12);
    const juce::Colour deep   (0xff111a22);
    const juce::Colour steel  (0xff64717a);
    const juce::Colour silver (0xfff4f6f7);
    const juce::Colour gold   (0xffd6ae70);
    const juce::Colour ivory  (0xfff1eadb);

    // Layered champagne illumination around the moving control.
    auto drawGlow = [&g, gold](juce::Rectangle<float> bounds)
    {
        for (int i = 5; i >= 1; --i)
        {
            const float expansion = static_cast<float>(i) * 2.0f;
            g.setColour(gold.withAlpha(0.025f * (6 - i)));
            g.drawRoundedRectangle(
                bounds.expanded(expansion),
                5.0f + expansion * 0.35f,
                2.0f);
        }
    };

    if (vertical)
    {
        const float channelW = 17.0f;
        const float channelX = cx - channelW * 0.5f;
        const float top = y + 8.0f;
        const float bottom = y + height - 8.0f;
        const float trackHeight = bottom - top;

        // Deep recessed mounting cavity.
        g.setColour(black);
        g.fillRoundedRectangle(channelX - 8.0f, top - 3.0f,
                               channelW + 16.0f, trackHeight + 6.0f, 5.0f);

        // Machined metal outer surround.
        juce::ColourGradient surround(
            juce::Colour(0xffe0ded4), channelX - 6.0f, top,
            juce::Colour(0xff343f47), channelX + channelW + 6.0f, top,
            false);
        g.setGradientFill(surround);
        g.fillRoundedRectangle(channelX - 5.0f, top,
                               channelW + 10.0f, trackHeight, 4.0f);

        // Recessed black channel.
        g.setColour(juce::Colour(0xff17212a));
        g.fillRoundedRectangle(channelX - 2.0f, top + 3.0f,
                               channelW + 4.0f, trackHeight - 6.0f, 3.0f);

        g.setColour(juce::Colour(0xff05090d));
        g.fillRoundedRectangle(channelX + 4.0f, top + 5.0f,
                               channelW - 8.0f, trackHeight - 10.0f, 2.0f);

        // Warm illuminated travel path.
        g.setColour(gold.withAlpha(0.10f));
        g.drawLine(cx, top + 5.0f, cx, bottom - 5.0f, 7.0f);

        g.setColour(gold.withAlpha(0.24f));
        g.drawLine(cx, sliderPos, bottom - 5.0f, 2.5f);

        g.setColour(ivory.withAlpha(0.48f));
        g.drawLine(cx, sliderPos, bottom - 5.0f, 0.8f);

        // Engraved graduations.
        for (int i = 0; i <= 20; ++i)
        {
            const float yy = top + 5.0f +
                (trackHeight - 10.0f) * static_cast<float>(i) / 20.0f;
            const bool major = (i % 5 == 0);
            const float length = major ? 9.0f : 5.0f;

            g.setColour(major ? silver.withAlpha(0.82f)
                              : steel.withAlpha(0.70f));
            g.drawLine(channelX - length - 2.0f, yy,
                       channelX - 3.0f, yy, major ? 1.0f : 0.6f);
            g.drawLine(channelX + channelW + 3.0f, yy,
                       channelX + channelW + length + 2.0f, yy,
                       major ? 1.0f : 0.6f);
        }

        // Fader cap dimensions.
        const float capW = width - 12.0f;
        const float capH = 31.0f;
        const float capX = x + 6.0f;
        const float capY = sliderPos - capH * 0.5f;
        const juce::Rectangle<float> capBounds(capX, capY, capW, capH);

        // Soft illuminated halo follows the fader cap.
        drawGlow(capBounds);

        // Deep contact shadow.
        g.setColour(black.withAlpha(0.95f));
        g.fillRoundedRectangle(capX + 2.0f, capY + 3.0f,
                               capW, capH, 5.0f);

        // Raised metal body with directional brushed finish.
        juce::ColourGradient cap(
            juce::Colour(0xffffffff), capX, capY,
            juce::Colour(0xff687780), capX, capY + capH,
            false);
        cap.addColour(0.16, juce::Colour(0xfff4f7f9));
        cap.addColour(0.34, juce::Colour(0xffcbd3d9));
        cap.addColour(0.52, juce::Colour(0xfff8fafb));
        cap.addColour(0.76, juce::Colour(0xffaab5bc));
        g.setGradientFill(cap);
        g.fillRoundedRectangle(capBounds, 5.0f);

        // Dark machined edge and bright bevel.
        g.setColour(juce::Colour(0xff35414a));
        g.drawRoundedRectangle(capBounds, 5.0f, 1.2f);

        g.setColour(ivory.withAlpha(0.95f));
        g.drawLine(capX + 5.0f, capY + 2.0f,
                   capX + capW - 5.0f, capY + 2.0f, 1.0f);

        g.setColour(juce::Colour(0xff7d898d));
        g.drawLine(capX + 5.0f, capY + capH - 2.0f,
                   capX + capW - 5.0f, capY + capH - 2.0f, 1.0f);

        // Fine horizontal machining and grip grooves.
        for (int i = 0; i < 7; ++i)
        {
            const float yy = capY + 9.0f + i * 2.0f;
            g.setColour(i == 3 ? gold.withAlpha(0.95f)
                               : juce::Colour(0xff68757b).withAlpha(0.85f));
            g.drawLine(capX + 9.0f, yy,
                       capX + capW - 9.0f, yy, 0.8f);
        }

        // Illuminated central position marker.
        g.setColour(gold.withAlpha(0.22f));
        g.drawLine(cx, capY + 4.0f, cx, capY + capH - 4.0f, 5.0f);

        g.setColour(ivory);
        g.drawLine(cx, capY + 5.0f, cx, capY + capH - 5.0f, 1.2f);

        g.setColour(gold);
        g.fillEllipse(cx - 2.0f, sliderPos - 2.0f, 4.0f, 4.0f);
    }
    else
    {
        const float channelH = 11.0f;
        const float channelY = cy - channelH * 0.5f;
        const float left = x + 5.0f;
        const float right = x + width - 5.0f;

        // Recessed horizontal track.
        g.setColour(black);
        g.fillRoundedRectangle(left, channelY - 6.0f,
                               right - left, channelH + 12.0f, 5.0f);

        juce::ColourGradient rail(
            juce::Colour(0xffd8d8d0), left, channelY,
            juce::Colour(0xff35414a), left, channelY + channelH,
            false);
        g.setGradientFill(rail);
        g.fillRoundedRectangle(left + 2.0f, channelY,
                               right - left - 4.0f, channelH, 3.0f);

        g.setColour(black);
        g.fillRoundedRectangle(left + 5.0f, channelY + 3.0f,
                               right - left - 10.0f, channelH - 6.0f, 2.0f);

        // Illuminated travel line.
        g.setColour(gold.withAlpha(0.12f));
        g.drawLine(left + 5.0f, cy, right - 5.0f, cy, 7.0f);

        g.setColour(gold.withAlpha(0.32f));
        g.drawLine(left + 5.0f, cy, sliderPos, cy, 2.5f);

        g.setColour(ivory.withAlpha(0.55f));
        g.drawLine(left + 5.0f, cy, sliderPos, cy, 0.8f);

        // Machined horizontal fader cap.
        const float capW = 29.0f;
        const float capH = height - 12.0f;
        const float capX = sliderPos - capW * 0.5f;
        const float capY = y + 6.0f;
        const juce::Rectangle<float> capBounds(capX, capY, capW, capH);

        drawGlow(capBounds);

        g.setColour(black.withAlpha(0.95f));
        g.fillRoundedRectangle(capX + 2.0f, capY + 2.5f,
                               capW, capH, 5.0f);

        juce::ColourGradient cap(
            juce::Colour(0xffffffff), capX, capY,
            juce::Colour(0xff687780), capX + capW, capY,
            false);
        cap.addColour(0.16, juce::Colour(0xfff4f7f9));
        cap.addColour(0.34, juce::Colour(0xffcbd3d9));
        cap.addColour(0.52, juce::Colour(0xfff8fafb));
        cap.addColour(0.76, juce::Colour(0xffaab5bc));
        g.setGradientFill(cap);
        g.fillRoundedRectangle(capBounds, 5.0f);

        g.setColour(juce::Colour(0xff35414a));
        g.drawRoundedRectangle(capBounds, 5.0f, 1.2f);

        g.setColour(ivory.withAlpha(0.9f));
        g.drawLine(capX + 2.0f, cy,
                   capX + capW - 2.0f, cy, 1.0f);

        // Vertical grip grooves.
        for (int i = 0; i < 7; ++i)
        {
            const float xx = capX + 5.0f + i * 3.0f;
            g.setColour(i == 3 ? gold.withAlpha(0.95f)
                               : juce::Colour(0xff68757b));
            g.drawLine(xx, capY + 6.0f, xx, capY + capH - 6.0f, 0.8f);
        }

        // Bright illuminated position indicator.
        g.setColour(gold.withAlpha(0.28f));
        g.drawLine(sliderPos, capY + 4.0f,
                   sliderPos, capY + capH - 4.0f, 5.0f);

        g.setColour(ivory);
        g.drawLine(sliderPos, capY + 5.0f,
                   sliderPos, capY + capH - 5.0f, 1.2f);
    }
}

void VCompLookAndFeel::drawRotarySlider(
    juce::Graphics& g, int x, int y, int width, int height,
    float sliderPos, float startAngle, float endAngle,
    juce::Slider&)
{
    const float size = juce::jmin(
        (float) width, (float) height) * 0.99f;

    const float cx = x + width * 0.5f;
    const float cy = y + height * 0.43f;

    const float radius = size * 0.46f;
    const float bodyRadius = radius * 0.94f;
    const float faceRadius = radius * 0.78f;

    const float angle =
        startAngle + sliderPos * (endAngle - startAngle);

    const juce::Colour black  (0xff080d12);
    const juce::Colour shadow (0xff111820);
    const juce::Colour dark   (0xff29343b);
    const juce::Colour steel  (0xff78858a);
    const juce::Colour silver (0xfff5f7f8);
    const juce::Colour gold   (0xffe9edf0);
    const juce::Colour ivory  (0xfff4f0e7);

    // -------------------------------------------------
    // 1. Recessed mounting socket.
    // -------------------------------------------------

    g.setColour(black.withAlpha(0.9f));
    g.fillEllipse(
        cx - radius - 1.0f,
        cy - radius + 2.5f,
        radius * 2.0f + 2.0f,
        radius * 2.0f + 2.0f);

    juce::ColourGradient socket(
        juce::Colour(0xff899196),
        cx - radius, cy - radius,
        juce::Colour(0xff202a31),
        cx + radius, cy + radius,
        true);

    g.setGradientFill(socket);
    g.fillEllipse(
        cx - radius, cy - radius,
        radius * 2.0f, radius * 2.0f);

    g.setColour(black.withAlpha(0.85f));
    g.drawEllipse(
        cx - radius + 1.0f,
        cy - radius + 1.0f,
        radius * 2.0f - 2.0f,
        radius * 2.0f - 2.0f,
        1.0f);

    // -------------------------------------------------
    // 2. Thick cylindrical metal barrel.
    // -------------------------------------------------

    const float barrelY = cy + 2.2f;

    juce::ColourGradient barrel(
        juce::Colour(0xff343b40),
        cx - bodyRadius, barrelY - bodyRadius,
        juce::Colour(0xff050709),
        cx + bodyRadius, barrelY + bodyRadius,
        false);

    barrel.addColour(0.30, juce::Colour(0xff171d22));
    barrel.addColour(0.58, juce::Colour(0xff090d11));
    barrel.addColour(0.78, juce::Colour(0xff20272c));

    g.setGradientFill(barrel);
    g.fillEllipse(
        cx - bodyRadius,
        barrelY - bodyRadius,
        bodyRadius * 2.0f,
        bodyRadius * 2.0f);

    // Deep lower edge of the cylindrical body.
    g.setColour(black.withAlpha(0.75f));
    g.drawEllipse(
        cx - bodyRadius + 1.0f,
        barrelY - bodyRadius + 1.0f,
        bodyRadius * 2.0f - 2.0f,
        bodyRadius * 2.0f - 2.0f,
        1.2f);

    // -------------------------------------------------
    // 3. Individually machined knurling ribs.
    // -------------------------------------------------

    constexpr int ribCount = 40;

    for (int i = 0; i < ribCount; ++i)
    {
        const float a =
            juce::MathConstants<float>::twoPi
            * (float)i / (float)ribCount;

        const float ca = std::cos(a);
        const float sa = std::sin(a);

        const float outer = bodyRadius * 0.985f;
        const float inner = bodyRadius * 0.865f;

        const float x1 = cx + ca * inner;
        const float y1 = barrelY + sa * inner;

        const float x2 = cx + ca * outer;
        const float y2 = barrelY + sa * outer;

        const bool highlight = (i % 2 == 0);

        g.setColour(
            highlight
                ? juce::Colour(0xff68747b).withAlpha(0.88f)
                : juce::Colour(0xff080c10).withAlpha(0.98f));

        g.drawLine(
            x1, y1, x2, y2,
            highlight ? 1.15f : 0.85f);
    }

    // Fine lower knurling edge.
    g.setColour(juce::Colour(0xff343d43).withAlpha(0.9f));
    g.drawEllipse(
        cx - bodyRadius * 0.89f,
        barrelY - bodyRadius * 0.89f,
        bodyRadius * 1.78f,
        bodyRadius * 1.78f,
        0.7f);

    // -------------------------------------------------
    // 4. Raised aluminium top face.
    // -------------------------------------------------

    juce::ColourGradient topFace(
        juce::Colour(0xffffffff),
        cx - faceRadius * 0.55f,
        cy - faceRadius * 0.85f,
        juce::Colour(0xff77858e),
        cx + faceRadius * 0.8f,
        cy + faceRadius * 0.8f,
        true);

    topFace.addColour(0.22, juce::Colour(0xfff7f9fa));
    topFace.addColour(0.48, juce::Colour(0xffcbd2d7));
    topFace.addColour(0.70, juce::Colour(0xffeef1f3));

    g.setGradientFill(topFace);
    g.fillEllipse(
        cx - faceRadius,
        cy - faceRadius,
        faceRadius * 2.0f,
        faceRadius * 2.0f);

    // Machined outer lip.
    g.setColour(silver.withAlpha(0.95f));
    g.drawEllipse(
        cx - faceRadius,
        cy - faceRadius,
        faceRadius * 2.0f,
        faceRadius * 2.0f,
        1.1f);

    g.setColour(steel.withAlpha(0.8f));
    g.drawEllipse(
        cx - faceRadius + 2.0f,
        cy - faceRadius + 2.0f,
        faceRadius * 2.0f - 4.0f,
        faceRadius * 2.0f - 4.0f,
        0.65f);

    // Subtle concentric lathe-machined surface rings.
    for (int i = 0; i < 9; ++i)
    {
        const float r =
            faceRadius * (0.90f - (float)i * 0.075f);

        g.setColour(
            (i % 2 == 0 ? ivory : steel).withAlpha(0.22f));

        g.drawEllipse(
            cx - r, cy - r,
            r * 2.0f, r * 2.0f,
            0.45f);
    }

    // Fine radial machining marks.
    for (int i = 0; i < 48; ++i)
    {
        const float a =
            juce::MathConstants<float>::twoPi
            * (float)i / 48.0f;

        const float outer = faceRadius * 0.88f;
        const float inner = faceRadius * 0.81f;

        g.setColour(
            (i % 2 == 0 ? ivory : steel).withAlpha(0.35f));

        g.drawLine(
            cx + std::cos(a) * inner,
            cy + std::sin(a) * inner,
            cx + std::cos(a) * outer,
            cy + std::sin(a) * outer,
            0.45f);
    }

    // -------------------------------------------------
    // 5. Precision engraved position scale.
    // -------------------------------------------------

    for (int i = 0; i <= 20; ++i)
    {
        const float a =
            startAngle +
            (endAngle - startAngle) * (float)i / 20.0f;

        const bool major = (i % 5 == 0);

        const float outer = radius * 1.08f;
        const float inner =
            radius * (major ? 0.96f : 1.01f);

        g.setColour(
            major ? silver.withAlpha(0.95f)
                  : steel.withAlpha(0.8f));

        g.drawLine(
            cx + std::cos(a) * inner,
            cy + std::sin(a) * inner,
            cx + std::cos(a) * outer,
            cy + std::sin(a) * outer,
            major ? 1.0f : 0.6f);
    }

    // Active position arc.
    juce::Path arc;

    arc.addCentredArc(
        cx, cy,
        radius * 1.12f,
        radius * 1.12f,
        0.0f,
        startAngle,
        angle,
        true);

    g.setColour(juce::Colour(0xffe9edf0));
    g.strokePath(
        arc,
        juce::PathStrokeType(1.6f));

    // -------------------------------------------------
    // 6. Raised physical pointer.
    // -------------------------------------------------

    const float pointerLength = faceRadius * 0.78f;
    const float pointerWidth = 2.0f;

    const float px =
        cx + std::cos(angle) * pointerLength;

    const float py =
        cy + std::sin(angle) * pointerLength;

    const float perpX = -std::sin(angle);
    const float perpY =  std::cos(angle);

    juce::Path pointer;

    pointer.startNewSubPath(
        cx + perpX * pointerWidth,
        cy + perpY * pointerWidth);

    pointer.lineTo(
        cx - perpX * pointerWidth,
        cy - perpY * pointerWidth);

    pointer.lineTo(
        px - perpX * 0.7f,
        py - perpY * 0.7f);

    pointer.lineTo(
        px + perpX * 0.7f,
        py + perpY * 0.7f);

    pointer.closeSubPath();

    g.setColour(black.withAlpha(0.7f));
    g.fillPath(pointer, juce::AffineTransform::translation(1.0f, 1.5f));

    g.setColour(juce::Colour(0xfff1f4f6));
    g.fillPath(pointer);

    g.setColour(ivory.withAlpha(0.8f));
    g.strokePath(pointer, juce::PathStrokeType(0.55f));

    // -------------------------------------------------
    // 7. Raised centre hub and retaining ring.
    // -------------------------------------------------

    const float hubRadius = faceRadius * 0.17f;

    juce::ColourGradient hub(
        juce::Colour(0xfffffdf3),
        cx - hubRadius, cy - hubRadius,
        juce::Colour(0xff707b80),
        cx + hubRadius, cy + hubRadius,
        true);

    g.setGradientFill(hub);
    g.fillEllipse(
        cx - hubRadius,
        cy - hubRadius,
        hubRadius * 2.0f,
        hubRadius * 2.0f);

    g.setColour(black.withAlpha(0.75f));
    g.drawEllipse(
        cx - hubRadius,
        cy - hubRadius,
        hubRadius * 2.0f,
        hubRadius * 2.0f,
        0.8f);

    g.setColour(ivory.withAlpha(0.75f));
    g.drawEllipse(
        cx - hubRadius + 1.0f,
        cy - hubRadius + 1.0f,
        hubRadius * 2.0f - 2.0f,
        hubRadius * 2.0f - 2.0f,
        0.45f);
}

void VCompLookAndFeel::drawToggleButton(
    juce::Graphics& g, juce::ToggleButton& button,
    bool highlighted, bool down)
{
    const auto b = button.getLocalBounds().toFloat();
    const bool active = button.getToggleState();

    const juce::Colour black (0xff080d12);
    const juce::Colour steel (0xff69757b);
    const juce::Colour gold  (0xffd6ae70);
    const juce::Colour ivory (0xfff1eadb);

    // Deep mounting shadow.
    g.setColour(black.withAlpha(0.95f));
    g.fillRoundedRectangle(b.reduced(0.5f).translated(1.0f, 2.0f), 5.0f);

    // Brushed-metal switch mounting plate.
    juce::ColourGradient plate(
        juce::Colour(0xfff9fbfc), b.getX(), b.getY(),
        juce::Colour(0xff697780), b.getX(), b.getBottom(),
        false);
    plate.addColour(0.20, juce::Colour(0xffdce2e6));
    plate.addColour(0.42, juce::Colour(0xffaeb9c0));
    plate.addColour(0.68, juce::Colour(0xff87949c));
    g.setGradientFill(plate);
    g.fillRoundedRectangle(b.reduced(1.0f), 4.5f);

    // Fine raised perimeter.
    g.setColour(ivory.withAlpha(0.65f));
    g.drawRoundedRectangle(b.reduced(1.5f), 4.0f, 0.9f);

    g.setColour(black.withAlpha(0.75f));
    g.drawRoundedRectangle(b.reduced(3.0f), 3.0f, 0.8f);

    // Toggle socket.
    const float cx = b.getX() + 17.0f;
    const float cy = b.getCentreY();

    g.setColour(black.withAlpha(0.8f));
    g.fillEllipse(cx - 10.0f, cy - 10.0f, 20.0f, 20.0f);

    juce::ColourGradient bezel(
        juce::Colour(0xfff1eee2), cx - 8.0f, cy - 8.0f,
        juce::Colour(0xff424e56), cx + 8.0f, cy + 8.0f,
        true);
    g.setGradientFill(bezel);
    g.fillEllipse(cx - 8.0f, cy - 8.0f, 16.0f, 16.0f);

    g.setColour(juce::Colour(0xff27323a));
    g.drawEllipse(cx - 6.0f, cy - 6.0f, 12.0f, 12.0f, 0.9f);

    g.setColour(black);
    g.fillEllipse(cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);

    // Real toggle lever position follows the actual switch state.
    const float leverX = cx + (active ? 2.0f : -2.0f);
    const float leverY = cy + (active ? -3.0f : 3.0f);

    // Lever shadow and metal shaft.
    g.setColour(black.withAlpha(0.95f));
    g.drawLine(cx + 1.0f, cy + 1.5f,
               leverX + 1.0f, leverY + 1.5f, 5.0f);

    g.setColour(juce::Colour(0xffdce3e8));
    g.drawLine(cx, cy, leverX, leverY, 4.0f);

    g.setColour(juce::Colour(0xffffffff));
    g.drawLine(cx - 0.5f, cy - 0.5f,
               leverX - 0.5f, leverY - 0.5f, 1.2f);

    // Machined toggle tip.
    juce::ColourGradient tip(
        juce::Colour(0xffffffff), leverX - 3.0f, leverY - 3.0f,
        juce::Colour(0xff82909a), leverX + 3.0f, leverY + 3.0f,
        true);
    tip.addColour(0.42, juce::Colour(0xffe2e8ec));
    g.setGradientFill(tip);
    g.fillEllipse(leverX - 3.0f, leverY - 3.0f, 6.0f, 6.0f);

    g.setColour(ivory.withAlpha(0.8f));
    g.drawEllipse(leverX - 3.0f, leverY - 3.0f, 6.0f, 6.0f, 0.55f);

    // Status lamp housing.
    const float lx = b.getRight() - 12.0f;
    const float ly = b.getCentreY();

    g.setColour(black);
    g.fillEllipse(lx - 5.0f, ly - 5.0f, 10.0f, 10.0f);

    g.setColour(steel.withAlpha(0.8f));
    g.drawEllipse(lx - 4.5f, ly - 4.5f, 9.0f, 9.0f, 0.8f);

    if (active)
    {
        // Multi-layer warm glow, strongest at the powered lamp.
        for (int i = 5; i >= 1; --i)
        {
            const float radius = 5.0f + static_cast<float>(i) * 2.0f;
            g.setColour(gold.withAlpha(0.025f * (6 - i)));
            g.fillEllipse(lx - radius, ly - radius,
                          radius * 2.0f, radius * 2.0f);
        }
    }
    else
    {
        g.setColour(steel.withAlpha(0.12f));
        g.fillEllipse(lx - 6.0f, ly - 6.0f, 12.0f, 12.0f);
    }

    // Glass-like illuminated lens.
    juce::ColourGradient lamp(
        active ? juce::Colour(0xffffedb0) : juce::Colour(0xff70797c),
        lx - 2.0f, ly - 3.0f,
        active ? juce::Colour(0xffbd762f) : juce::Colour(0xff252e35),
        lx + 2.0f, ly + 3.0f,
        true);
    g.setGradientFill(lamp);
    g.fillEllipse(lx - 3.2f, ly - 3.2f, 6.4f, 6.4f);

    if (active)
    {
        g.setColour(ivory.withAlpha(0.95f));
        g.fillEllipse(lx - 1.2f, ly - 2.0f, 1.8f, 1.5f);
    }

    // Switch label.
    g.setColour(ivory.withAlpha(highlighted ? 1.0f : 0.92f));
    g.setFont(juce::Font(9.0f, juce::Font::bold));
    g.drawText(button.getButtonText(),
               29, 0, juce::jmax(20, button.getWidth() - 45),
               button.getHeight(),
               juce::Justification::centredLeft);

    // Pressed-state visual feedback without changing switch behaviour.
    if (down)
    {
        g.setColour(black.withAlpha(0.12f));
        g.fillRoundedRectangle(b.reduced(2.0f), 3.0f);
    }
}

PJESVCompAudioProcessorEditor::PJESVCompAudioProcessorEditor(
    PJESVCompAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(495, 620);
    setResizable(false, false);

    configurePresetSelector();

    // Restore the last selected factory preset from the saved DAW state.
    const int savedPreset = static_cast<int>(
        audioProcessor.parameters.state.getProperty("selectedPreset", 0));

    if (savedPreset >= 1
        && savedPreset <= static_cast<int>(factoryPresets.size()))
    {
        presetSelector.setSelectedId(
            savedPreset, juce::dontSendNotification);
    }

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

void PJESVCompAudioProcessorEditor::configurePresetSelector()
{
    presetSelector.setLookAndFeel(&lookAndFeel);
    presetSelector.setTextWhenNothingSelected("SELECT FACTORY PRESET");
    presetSelector.setJustificationType(juce::Justification::centred);
    presetSelector.setTooltip("Browse factory presets by instrument and production category.");

    presetSelector.setColour(
        juce::ComboBox::backgroundColourId, juce::Colour(0xff111a22));
    presetSelector.setColour(
        juce::ComboBox::textColourId, ivoryColour);
    presetSelector.setColour(
        juce::ComboBox::outlineColourId, champagneColour);
    presetSelector.setColour(
        juce::ComboBox::arrowColourId, champagneColour);
    presetSelector.setColour(
        juce::ComboBox::focusedOutlineColourId, orangeColour);

    juce::String previousCategory;

    for (size_t i = 0; i < factoryPresets.size(); ++i)
    {
        const auto category = juce::String(factoryPresets[i].category);

        if (category != previousCategory)
        {
            presetSelector.addSectionHeading(category);
            previousCategory = category;
        }

        // Keep the original first 13 preset IDs unchanged.
        presetSelector.addItem(factoryPresets[i].name,
                               static_cast<int>(i) + 1);
    }

    presetSelector.setSelectedId(0, juce::dontSendNotification);

    presetSelector.onChange = [this]
    {
        const int selected = presetSelector.getSelectedId();
        if (selected > 0)
            loadVocalPreset(selected);
    };

    addAndMakeVisible(presetSelector);
}

void PJESVCompAudioProcessorEditor::loadVocalPreset(int presetIndex)
{
    if (presetIndex < 1
        || presetIndex > static_cast<int>(factoryPresets.size()))
        return;

    const auto& preset = factoryPresets[
        static_cast<size_t>(presetIndex - 1)];

    auto setParameter = [this](const char* parameterID, float value)
    {
        if (auto* parameter =
                audioProcessor.parameters.getParameter(parameterID))
        {
            parameter->setValueNotifyingHost(
                parameter->convertTo0to1(value));
        }
    };

    setParameter("threshold", preset.threshold);
    setParameter("ratio",     preset.ratio);
    setParameter("attack",    preset.attack);
    setParameter("release",   preset.release);
    setParameter("gain",      preset.gain);
    setParameter("mix",       preset.mix);
    setParameter("trim",      preset.trim);

    setParameter("arc",  preset.arc  ? 1.0f : 0.0f);
    setParameter("opto", preset.opto ? 1.0f : 0.0f);
    setParameter("warm", preset.warm ? 1.0f : 0.0f);

    // Store the preset identity alongside APVTS parameters for DAW recall.
    audioProcessor.parameters.state.setProperty(
        "selectedPreset", presetIndex, nullptr);
}

void PJESVCompAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(backgroundColour);


    // Main faceplate: dark machined aluminium chassis.
    g.fillAll(juce::Colour(0xff080e14));

    const auto chassis = getLocalBounds().toFloat().reduced(4.0f);

    juce::ColourGradient chassisGradient(
        juce::Colour(0xff45535d), chassis.getX(), chassis.getY(),
        juce::Colour(0xff111b24), chassis.getRight(), chassis.getBottom(),
        false);
    g.setGradientFill(chassisGradient);
    g.fillRoundedRectangle(chassis, 8.0f);

    juce::ColourGradient innerGradient(
        juce::Colour(0xff293640), 0.0f, 8.0f,
        juce::Colour(0xff151f28), 0.0f, 620.0f,
        false);
    g.setGradientFill(innerGradient);
    g.fillRoundedRectangle(chassis.reduced(3.0f), 6.0f);

    g.setColour(juce::Colour(0xffaeb5b3).withAlpha(0.65f));
    g.drawRoundedRectangle(chassis.reduced(2.0f), 6.0f, 0.9f);

    g.setColour(juce::Colour(0xff080e14).withAlpha(0.8f));
    g.drawRoundedRectangle(chassis.reduced(5.0f), 5.0f, 1.0f);

    // Fine horizontal brushed-metal grain.
    g.setColour(juce::Colour(0xffd4d8d4).withAlpha(0.035f));
    for (int yy = 11; yy < 590; yy += 3)
        g.drawLine(10.0f, (float)yy, 485.0f, (float)yy, 0.45f);

    // Champagne perimeter pinstripe.
    g.setColour(juce::Colour(0xffc9a66d).withAlpha(0.75f));
    g.drawRoundedRectangle(chassis.reduced(7.0f), 5.0f, 0.7f);

    // Raised vintage manufacturer plaque with machined champagne-metal trim.
    const juce::Rectangle<float> brandPlate(103.0f, 9.0f, 289.0f, 57.0f);

    g.setColour(juce::Colour(0xff05090d).withAlpha(0.9f));
    g.fillRoundedRectangle(brandPlate.translated(0.0f, 2.0f), 5.0f);

    juce::ColourGradient brandGradient(
        juce::Colour(0xff68747a), 0.0f, 9.0f,
        juce::Colour(0xff17232c), 0.0f, 66.0f,
        false);
    g.setGradientFill(brandGradient);
    g.fillRoundedRectangle(brandPlate, 5.0f);

    g.setColour(juce::Colour(0xffd5b77f).withAlpha(0.9f));
    g.drawRoundedRectangle(brandPlate, 5.0f, 1.0f);

    g.setColour(juce::Colour(0xffffe6b0).withAlpha(0.24f));
    g.drawRoundedRectangle(brandPlate.reduced(2.0f), 4.0f, 0.65f);

    g.setColour(juce::Colour(0xfff5efdf));
    g.setFont(juce::Font(23.0f, juce::Font::bold));
    g.drawText("PJES VCOMP", 105, 13, 285, 31,
               juce::Justification::centred);

    // The vocal preset selector occupies the former subtitle line.

    // Deep recessed fader wells with machined metallic bevels.
    for (const auto& bay : {
        juce::Rectangle<float>(13.0f, 82.0f, 83.0f, 333.0f),
        juce::Rectangle<float>(399.0f, 82.0f, 83.0f, 333.0f)
    })
    {
        g.setColour(juce::Colour(0xff05090d).withAlpha(0.95f));
        g.fillRoundedRectangle(bay.translated(0.0f, 1.5f), 5.0f);

        juce::ColourGradient wellGradient(
            juce::Colour(0xff111a21), bay.getX(), bay.getY(),
            juce::Colour(0xff050a0f), bay.getRight(), bay.getBottom(),
            false);
        g.setGradientFill(wellGradient);
        g.fillRoundedRectangle(bay, 5.0f);

        juce::ColourGradient bayEdge(
            juce::Colour(0xff879096), bay.getX(), bay.getY(),
            juce::Colour(0xff26323a), bay.getRight(), bay.getBottom(),
            false);
        g.setGradientFill(bayEdge);
        g.drawRoundedRectangle(bay.reduced(0.5f), 5.0f, 1.1f);

        g.setColour(juce::Colour(0xffc9a66d).withAlpha(0.58f));
        g.drawRoundedRectangle(bay.reduced(2.5f), 4.0f, 0.65f);

        g.setColour(juce::Colour(0xfff5e5c3).withAlpha(0.12f));
        g.drawLine(
            bay.getX() + 7.0f, bay.getY() + 5.0f,
            bay.getRight() - 7.0f, bay.getY() + 5.0f,
            0.7f);
    }

    // Central meter recess.

    // Central gain-reduction display.
    const juce::Rectangle<float> display(105.0f, 83.0f, 285.0f, 176.0f);

    // Deep graphite instrument surround with precision champagne trim.
    juce::ColourGradient displayGradient(
        juce::Colour(0xff303a42), display.getX(), display.getY(),
        juce::Colour(0xff0a1118), display.getRight(), display.getBottom(),
        false);
    g.setGradientFill(displayGradient);
    g.fillRoundedRectangle(display, 6.0f);

    g.setColour(juce::Colour(0xff070c11).withAlpha(0.9f));
    g.drawRoundedRectangle(display.reduced(1.0f), 5.5f, 1.2f);

    g.setColour(juce::Colour(0xffc9a66d).withAlpha(0.68f));
    g.drawRoundedRectangle(display.reduced(2.5f), 5.0f, 0.75f);

    g.setColour(juce::Colour(0xffffe7b5).withAlpha(0.12f));
    g.drawLine(
        display.getX() + 9.0f, display.getY() + 4.0f,
        display.getRight() - 9.0f, display.getY() + 4.0f,
        0.7f);

    g.setColour(juce::Colour(0xfff1eadb));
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

   // Warm internally illuminated champagne instrument dial.
  const juce::Rectangle<float> dialFace(
      124.0f, 114.0f, 247.0f, 126.0f);

  juce::ColourGradient dialGlow(
      juce::Colour(0xfffff9e9),
      meterCentreX, 165.0f,
      juce::Colour(0xffd8bd86),
      meterCentreX, 241.0f,
      true);

  g.setGradientFill(dialGlow);
  g.fillRoundedRectangle(dialFace, 8.0f);

  // Soft internal amber illumination near the lower dial edge.
  g.setColour(juce::Colour(0xffffc875).withAlpha(0.13f));
  g.drawRoundedRectangle(
      dialFace.reduced(2.0f), 7.0f, 3.0f);

  g.setColour(juce::Colour(0xfffff2d0).withAlpha(0.55f));
  g.drawRoundedRectangle(
      dialFace.reduced(3.5f), 6.0f, 0.8f);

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

       // Professional three-zone gain-reduction calibration.
      if (db <= 6)
          g.setColour(juce::Colour(0xff47775b)); // Green
      else if (db <= 12)
          g.setColour(juce::Colour(0xffbd913d)); // Amber-yellow
      else
          g.setColour(juce::Colour(0xffa94d43)); // Red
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

   // Precision tapered metallic needle and soft shadow.
  const float needleAngle = angleForReduction(gr);
  const float needleLength = 59.0f;

  const float needleX = meterCentreX
      + std::cos(needleAngle) * needleLength;
  const float needleY = meterCentreY
      + std::sin(needleAngle) * needleLength;

  const float needleBase = 7.0f;
  const float needleHalfWidth = 1.25f;

  const float dirX = std::cos(needleAngle);
  const float dirY = std::sin(needleAngle);
  const float perpX = -dirY;
  const float perpY = dirX;

  // A fine triangular profile creates a sharp instrument needle.
  juce::Path needle;

  needle.startNewSubPath(
      meterCentreX + dirX * needleBase
          + perpX * needleHalfWidth,
      meterCentreY + dirY * needleBase
          + perpY * needleHalfWidth);

  needle.lineTo(
      meterCentreX + dirX * needleBase
          - perpX * needleHalfWidth,
      meterCentreY + dirY * needleBase
          - perpY * needleHalfWidth);

  needle.lineTo(needleX, needleY);
  needle.closeSubPath();

  // Subtle offset shadow beneath the needle.
  g.setColour(juce::Colour(0xff493d2c).withAlpha(0.48f));
  g.fillPath(
      needle,
      juce::AffineTransform::translation(1.2f, 1.5f));

  // Brushed metallic needle body.
  juce::ColourGradient needleMetal(
      juce::Colour(0xff252a2c),
      meterCentreX + perpX * needleHalfWidth,
      meterCentreY + perpY * needleHalfWidth,
      juce::Colour(0xffb8b8ad),
      meterCentreX - perpX * needleHalfWidth,
      meterCentreY - perpY * needleHalfWidth,
      false);

  g.setGradientFill(needleMetal);
  g.fillPath(needle);

  // Fine reflective edge for precision definition.
  juce::Path needleHighlight;
  needleHighlight.startNewSubPath(
      meterCentreX + dirX * (needleBase + 0.5f)
          + perpX * 0.35f,
      meterCentreY + dirY * (needleBase + 0.5f)
          + perpY * 0.35f);

  needleHighlight.lineTo(
      needleX - dirX * 1.0f + perpX * 0.08f,
      needleY - dirY * 1.0f + perpY * 0.08f);

  g.setColour(juce::Colour(0xfffff1cc).withAlpha(0.9f));
  g.strokePath(
      needleHighlight,
      juce::PathStrokeType(0.55f));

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

    // Recessed stereo input and output instrument readout windows.
    const juce::Rectangle<float> inputWindow(111.0f, 281.0f, 125.0f, 29.0f);
    const juce::Rectangle<float> outputWindow(259.0f, 281.0f, 125.0f, 29.0f);

    for (const auto& window : { inputWindow, outputWindow })
    {
        juce::ColourGradient windowGradient(
            juce::Colour(0xff05090d), window.getX(), window.getY(),
            juce::Colour(0xff18232a), window.getRight(), window.getBottom(),
            false);
        g.setGradientFill(windowGradient);
        g.fillRoundedRectangle(window, 3.0f);

        g.setColour(juce::Colour(0xffc9a66d).withAlpha(0.72f));
        g.drawRoundedRectangle(window, 3.0f, 0.7f);

        g.setColour(juce::Colour(0xffffe6b0).withAlpha(0.12f));
        g.drawLine(
            window.getX() + 4.0f, window.getY() + 2.0f,
            window.getRight() - 4.0f, window.getY() + 2.0f,
            0.55f);
    }

    // Champagne-engraved stereo section headings.
    g.setColour(juce::Colour(0xffe0bd7b));
    g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawText("INPUT", 111, 265, 125, 17,
               juce::Justification::centred);
    g.drawText("OUTPUT", 259, 265, 125, 17,
               juce::Justification::centred);

    // Live stereo levels in clear warm-ivory lettering.
    g.setColour(juce::Colour(0xfff5efdf));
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

    // Recessed lower control deck, visually unifying the hardware.
    const juce::Rectangle<float> lowerDeck(13.0f, 481.0f, 469.0f, 111.0f);

    juce::ColourGradient lowerDeckGradient(
        juce::Colour(0xff29343c), lowerDeck.getX(), lowerDeck.getY(),
        juce::Colour(0xff0b1219), lowerDeck.getRight(), lowerDeck.getBottom(),
        false);
    g.setGradientFill(lowerDeckGradient);
    g.fillRoundedRectangle(lowerDeck, 5.0f);

    g.setColour(juce::Colour(0xff05090d).withAlpha(0.9f));
    g.drawRoundedRectangle(lowerDeck, 5.0f, 1.0f);

    g.setColour(juce::Colour(0xffc9a66d).withAlpha(0.48f));
    g.drawRoundedRectangle(lowerDeck.reduced(2.0f), 4.0f, 0.65f);

    g.setColour(juce::Colour(0xffffe6b0).withAlpha(0.12f));
    g.drawLine(
        lowerDeck.getX() + 8.0f, lowerDeck.getY() + 2.0f,
        lowerDeck.getRight() - 8.0f, lowerDeck.getY() + 2.0f,
        0.6f);

    // Refined double champagne divider above the lower control section.
    g.setColour(juce::Colour(0xff080e14).withAlpha(0.85f));
    g.drawLine(15.0f, 475.0f, 480.0f, 475.0f, 1.4f);

    g.setColour(champagneColour.withAlpha(0.82f));
    g.drawLine(15.0f, 473.0f, 480.0f, 473.0f, 0.8f);

    g.setColour(juce::Colour(0xfff1eadb).withAlpha(0.16f));
    g.drawLine(15.0f, 471.5f, 480.0f, 471.5f, 0.45f);

    // Engraved manufacturer inscription.
    g.setColour(juce::Colour(0xffc9a66d).withAlpha(0.72f));
    g.drawLine(105.0f, 595.0f, 390.0f, 595.0f, 0.55f);

    g.setColour(juce::Colour(0xffe0bd7b));
    g.setFont(juce::Font(8.5f, juce::Font::bold));
    g.drawText("DESIGNED AND DEVELOPED IN SIERRA LEONE",
               20, 598, 455, 13,
               juce::Justification::centred);

    // Four prominent machined-metal chassis mounting screws.
    for (const auto& p : { juce::Point<float>(15.0f, 17.0f),
                           juce::Point<float>(480.0f, 17.0f),
                           juce::Point<float>(15.0f, 583.0f),
                           juce::Point<float>(480.0f, 583.0f) })
    {
        // Deep shadow gives the fastener physical height.
        g.setColour(juce::Colour(0xff030609).withAlpha(0.95f));
        g.fillEllipse(p.x - 10.0f, p.y - 9.0f,
                      20.0f, 20.0f);

        // Machined champagne mounting washer.
        juce::ColourGradient washer(
            juce::Colour(0xffffe2a0), p.x - 8.0f, p.y - 8.0f,
            juce::Colour(0xff73532b), p.x + 8.0f, p.y + 8.0f,
            true);
        g.setGradientFill(washer);
        g.fillEllipse(p.x - 9.0f, p.y - 9.0f,
                      18.0f, 18.0f);

        // Bright raised stainless-steel screw head.
        juce::ColourGradient head(
            juce::Colour(0xffffffff), p.x - 5.5f, p.y - 6.0f,
            juce::Colour(0xff626e75), p.x + 6.0f, p.y + 6.0f,
            true);
        g.setGradientFill(head);
        g.fillEllipse(p.x - 6.8f, p.y - 6.8f,
                      13.6f, 13.6f);

        // Fine polished outer bevel.
        g.setColour(juce::Colour(0xfff8f2df).withAlpha(0.9f));
        g.drawEllipse(p.x - 6.8f, p.y - 6.8f,
                      13.6f, 13.6f, 0.8f);

        // Clearly visible recessed Phillips cross.
        g.setColour(juce::Colour(0xff182127));
        g.drawLine(p.x - 3.5f, p.y - 3.5f,
                   p.x + 3.5f, p.y + 3.5f, 2.0f);
        g.drawLine(p.x - 3.5f, p.y + 3.5f,
                   p.x + 3.5f, p.y - 3.5f, 2.0f);

        // Subtle metallic reflection inside the slot.
        g.setColour(juce::Colour(0xffe8e2d2).withAlpha(0.7f));
        g.drawLine(p.x - 3.0f, p.y - 3.0f,
                   p.x - 0.5f, p.y - 0.5f, 0.55f);
    }

}

void PJESVCompAudioProcessorEditor::resized()
{
    // Vocal preset selector in the existing manufacturer plaque.
    presetSelector.setBounds(111, 44, 273, 17);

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
