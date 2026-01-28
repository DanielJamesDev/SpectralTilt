/*
  ==============================================================================

    PluginEditor.h
    Created: 1/26/2026
    Author: Daniel James
    Description: Audio processor for spectral tilt VST plugin

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/*
    This class represents the GUI for the Spectral Tilt plugin.
    It handles the tilt knob, label, and parameter attachment.
*/
class SpectralTiltAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    // Constructor / Destructor
    SpectralTiltAudioProcessorEditor(SpectralTiltAudioProcessor&);
    ~SpectralTiltAudioProcessorEditor() override;

    // JUCE paint and layout overrides
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    SpectralTiltAudioProcessor& audioProcessor;  // Reference to the processor

    // GUI components
    juce::Slider tiltSlider;                     // Main tilt knob
    juce::Label tiltLabel;                       // Shows current tilt value
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> tiltAttachment; // Links knob to parameter

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SpectralTiltAudioProcessorEditor)
};
