/*
  ==============================================================================

    PluginProcessor.cpp
    Created: 1/26/2026
    Author: Daniel James
    Description: Audio processor for spectral tilt VST plugin

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
// Constructor: initialize AudioProcessor and parameter tree
SpectralTiltAudioProcessor::SpectralTiltAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
    parameters(*this, nullptr, "PARAMETERS",
        {
            std::make_unique<juce::AudioParameterFloat>("tilt", "Tilt", -24.0f, 24.0f, 0.0f)
        })
{
}

SpectralTiltAudioProcessor::~SpectralTiltAudioProcessor() {}

//==============================================================================
// Prepare and release DSP
void SpectralTiltAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    dspSpec.sampleRate = sampleRate;
    dspSpec.maximumBlockSize = static_cast<uint32_t>(samplesPerBlock);
    dspSpec.numChannels = static_cast<uint32_t>(getTotalNumOutputChannels());

    tiltChain.prepare(dspSpec);
}

void SpectralTiltAudioProcessor::releaseResources()
{
    tiltChain.reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool SpectralTiltAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}
#endif

//==============================================================================
// Main audio processing
void SpectralTiltAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (int i = getTotalNumInputChannels(); i < getTotalNumOutputChannels(); ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    float tiltValue = *parameters.getRawParameterValue("tilt");

    const float lowFreq = 100.0f;
    const float highFreq = 8000.0f;
    const float q = 0.707f;

    float lowGain = juce::Decibels::decibelsToGain(-tiltValue);
    float highGain = juce::Decibels::decibelsToGain(tiltValue);

    auto& lowShelf = tiltChain.get<0>();
    auto& highShelf = tiltChain.get<1>();

    lowShelf.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        dspSpec.sampleRate, lowFreq, q, lowGain);
    highShelf.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        dspSpec.sampleRate, highFreq, q, highGain);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    tiltChain.process(context);
}

//==============================================================================
// Save / load plugin state
void SpectralTiltAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void SpectralTiltAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

//==============================================================================
// Create editor
juce::AudioProcessorEditor* SpectralTiltAudioProcessor::createEditor()
{
    return new SpectralTiltAudioProcessorEditor(*this);
}

//==============================================================================
// JUCE plugin entry point
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SpectralTiltAudioProcessor();
}