#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "Params.h"

class PluginProcessor : public juce::AudioProcessor
{
public:
    PluginProcessor();
    ~PluginProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    // The DAW saves the plugin with the project through these
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // The plugin's settings (see Params.h). Saved with the DAW project.
    juce::AudioProcessorValueTreeState apvts { *this, nullptr, "PluginState", Params::createLayout() };

    // Call after any change that isn't a setting (loading a file, an edit...): tells the DAW
    // there's something new to save. Without it the DAW can close the project without saving.
    void markChanged();

    // The window's size, saved with the project
    juce::Point<int> getEditorSize() const { return { editorWidth.load(), editorHeight.load() }; }
    void setEditorSize (int width, int height) { editorWidth.store (width); editorHeight.store (height); }

private:
    std::atomic<int> editorWidth { 800 }, editorHeight { 500 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginProcessor)
};
