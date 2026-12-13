#include "helpers/test_helpers.h"
#include <PluginProcessor.h>
#include <catch2/catch_test_macros.hpp>

// Everything the plugin keeps must survive the DAW saving and reopening the project.
// Add a check here for every new thing that's saved.

namespace
{
    void reopen (PluginProcessor& original, PluginProcessor& reopened)
    {
        juce::MemoryBlock saved;
        original.getStateInformation (saved);
        reopened.setStateInformation (saved.getData(), (int) saved.getSize());
    }
}

TEST_CASE ("The window's size survives saving and reopening", "[state]")
{
    PluginProcessor original;
    original.setEditorSize (1000, 700);

    PluginProcessor reopened;
    reopen (original, reopened);
    CHECK (reopened.getEditorSize() == juce::Point<int> (1000, 700));
}

TEST_CASE ("Bad saved data is ignored", "[state]")
{
    PluginProcessor plugin;
    const char junk[] = "not a saved state";
    plugin.setStateInformation (junk, (int) sizeof (junk));
    CHECK (plugin.getEditorSize() == juce::Point<int> (800, 500));
}
