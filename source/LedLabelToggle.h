#pragma once
#include <JuceHeader.h>
#include <cmath>
#include "CompactRadioStyle.h"

namespace dca
{
// The layout cell may include empty space for alignment, but only the visible
// LED-to-text span is interactive. Keep that span independent of the glow.
class LedLabelToggle final : public juce::ToggleButton
{
public:
    explicit LedLabelToggle(const juce::String& text = {}) : juce::ToggleButton(text)
    {
        setMouseCursor(juce::MouseCursor::PointingHandCursor);
    }

    bool hitTest(int x, int y) override
    {
        if (!juce::ToggleButton::hitTest(x, y)) return false;
        const bool compact = static_cast<bool>(getProperties().getWithDefault("radioLed", false));
        const bool sequencer = static_cast<bool>(getProperties().getWithDefault("sequencerLabelStyle", false));
        const juce::Font font(compact ? juce::FontOptions(9.0f, juce::Font::bold)
            : sequencer ? juce::FontOptions(10.5f, juce::Font::bold) : juce::FontOptions(11.0f));
        const float textWidth = juce::GlyphArrangement::getStringWidth(font, getButtonText());
        const float fixedCentre = compact ? 9.0f : static_cast<float>(getProperties().getWithDefault("fixedLedCentreX", -1.0f));
        const float diameter = compact ? 10.0f : compactRadio::labelLedDiameter(*this);
        const float left = fixedCentre >= 0.0f ? fixedCentre - diameter * 0.5f
            : (static_cast<float>(getWidth()) - diameter - 5.0f - textWidth) * 0.5f;
        const int textX = compact ? 18 : juce::roundToInt(left + diameter + 5.0f);
        return x >= static_cast<int>(std::floor(left))
            && x < static_cast<int>(std::ceil(static_cast<float>(textX) + textWidth));
    }
};

}
