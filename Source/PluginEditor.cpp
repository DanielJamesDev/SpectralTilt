/*
  ==============================================================================

    PluginEditor.cpp
    Created: 1/26/2026
    Author: Daniel James
    Description: Audio processor for spectral tilt VST plugin

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SpectralTiltAudioProcessorEditor::SpectralTiltAudioProcessorEditor(SpectralTiltAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // === Window size ===
    setSize(400, 300);

    // === Tilt Slider ===
    tiltSlider.setSliderStyle(juce::Slider::Rotary);
    tiltSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    tiltSlider.setRange(-24.0, 24.0, 0.1); // Match processor tilt range
    tiltSlider.setTextValueSuffix(" dB");

    // Colors
    tiltSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff00ffff)); // cyan
    tiltSlider.setColour(juce::Slider::thumbColourId, juce::Colours::white);
    tiltSlider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colours::darkgrey);

    addAndMakeVisible(tiltSlider);

    // === Attach slider to processor parameter FIRST ===
    tiltAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        audioProcessor.parameters, "tilt", tiltSlider);

    // === Tilt Label ===
    // IMPORTANT: Get initial value from slider AFTER attachment is created
    float initialValue = tiltSlider.getValue();
    tiltLabel.setText("Tilt: " + juce::String(initialValue, 1) + " dB", juce::dontSendNotification);

    tiltLabel.setJustificationType(juce::Justification::centred);
    tiltLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    tiltLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(tiltLabel);

    // Update label dynamically when slider moves
    tiltSlider.onValueChange = [this]() {
        float value = tiltSlider.getValue();
        tiltLabel.setText("Tilt: " + juce::String(value, 1) + " dB", juce::dontSendNotification);
    };
}

//==============================================================================
SpectralTiltAudioProcessorEditor::~SpectralTiltAudioProcessorEditor() {}

//==============================================================================
void SpectralTiltAudioProcessorEditor::paint(juce::Graphics& g)
{
    // Matte black background
    g.fillAll(juce::Colours::black);

    // Title
    g.setColour(juce::Colours::white);
    g.setFont(24.0f);
    g.drawFittedText("Spectral Tilt", getLocalBounds().removeFromTop(40),
        juce::Justification::centred, 1);

    // Optional subtle glow around knob
    auto knobBounds = tiltSlider.getBounds().toFloat();
    g.setColour(juce::Colour(0x2200ffff)); // transparent cyan glow
    g.fillEllipse(knobBounds.expanded(10, 10));
}

//==============================================================================
void SpectralTiltAudioProcessorEditor::resized()
{
    auto bounds = getLocalBounds();

    // Slider takes top 70%
    auto sliderArea = bounds.removeFromTop(getHeight() * 0.7);
    tiltSlider.setBounds(sliderArea.withSizeKeepingCentre(120, 120));

    // Label below slider
    tiltLabel.setBounds(bounds.withSizeKeepingCentre(100, 30));
}