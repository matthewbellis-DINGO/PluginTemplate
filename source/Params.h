#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

// The plugin's settings: the DAW saves, automates and undoes these.
// IDs and choice lists are saved in projects, so never rename or reorder them: only add.
namespace Params
{
    // inline const juce::String gain = "gain";

    inline juce::AudioProcessorValueTreeState::ParameterLayout createLayout()
    {
        juce::AudioProcessorValueTreeState::ParameterLayout layout;
        // layout.add (std::make_unique<juce::AudioParameterFloat> (juce::ParameterID { gain, 1 }, "Gain", -24.0f, 24.0f, 0.0f));
        return layout;
    }
}
