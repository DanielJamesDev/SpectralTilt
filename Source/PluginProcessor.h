/*
  ==============================================================================

    PluginProcessor.h
    Created: 1/26/2026
    Author: Daniel James
    Description: Audio processor for spectral tilt VST plugin

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>

//==============================================================================
// SpectralTiltAudioProcessor: A simple stereo tilt EQ plugin.
// Provides low/high shelf tilt controlled via a single parameter.
class SpectralTiltAudioProcessor final : public juce::AudioProcessor
{
public:
    //==============================================================================
    SpectralTiltAudioProcessor();
    ~SpectralTiltAudioProcessor() override;

    //==============================================================================
    // JUCE lifecycle overrides
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
#endif

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    //==============================================================================
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    //==============================================================================
    // Program overrides (single preset)
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    //==============================================================================
    // State management for DAW recall
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    //==============================================================================
    // Plugin parameters
    juce::AudioProcessorValueTreeState parameters;

private:
    //==============================================================================
    // DSP: low/high shelf filters in a simple processor chain
    juce::dsp::ProcessorChain<
        juce::dsp::IIR::Filter<float>,   // Low shelf
        juce::dsp::IIR::Filter<float>    // High shelf
    > tiltChain;

    juce::dsp::ProcessSpec dspSpec{};  // Sample rate, channels, block size

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectralTiltAudioProcessor)
};
