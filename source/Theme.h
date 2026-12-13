#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

// Every colour and font size in one place, so the look can be changed later in one go
namespace Theme
{
    inline const juce::Colour background { 0xff1e1f26 };
    inline const juce::Colour panel { 0xff272934 };
    inline const juce::Colour text { 0xffffffff };
    inline const juce::Colour accent { 0xff4fb3e0 };

    inline constexpr float titleSize = 32.0f;
    inline constexpr float bodySize = 15.0f;
}
