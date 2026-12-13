#include "PluginEditor.h"

PluginEditor::PluginEditor (PluginProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    // Resizable from the start, at the size it had last time
    setResizable (true, true);
    setResizeLimits (600, 400, 3200, 2000);
    const auto size = processorRef.getEditorSize();
    setSize (juce::jlimit (600, 3200, size.x), juce::jlimit (400, 2000, size.y));
}

PluginEditor::~PluginEditor() = default;

void PluginEditor::paint (juce::Graphics& g)
{
    g.fillAll (Theme::background);

    auto area = getLocalBounds().reduced (24);
    g.setColour (Theme::text);
    g.setFont (juce::Font (juce::FontOptions (Theme::titleSize, juce::Font::bold)));
    g.drawText (PRODUCT_NAME_WITHOUT_VERSION, area.removeFromTop (44), juce::Justification::centredLeft, false);

    g.setColour (Theme::text.withAlpha (0.6f));
    g.setFont (juce::Font (juce::FontOptions (Theme::bodySize)));
    g.drawText (juce::String ("v") + VERSION, area.removeFromTop (24), juce::Justification::centredLeft, false);
}

void PluginEditor::resized()
{
    processorRef.setEditorSize (getWidth(), getHeight());
}
