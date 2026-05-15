#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    juce::ignoreUnused (processorRef);
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(128, 256);
    setResizeLimits(64, 128, 256, 512);
    setResizable(true, true);

    gainSlider.setColour(juce::Slider::trackColourId, juce::Colours::white);
    gainSlider.setColour(juce::Slider::thumbColourId, juce::Colours::white);
    gainSlider.setColour(juce::Slider::backgroundColourId, juce::Colours::white);
    gainSlider.setColour(juce::Slider::textBoxTextColourId, juce::Colours::grey);
    
    gainSlider.setSliderStyle(juce::Slider::SliderStyle::LinearBarVertical);
    gainSlider.setTextBoxStyle(juce::Slider::TextEntryBoxPosition::TextBoxAbove, false, 96, 24);
    gainSlider.setRange(-24.0, 12.0, 0.0);
    gainSlider.setValue(0.0);
    gainSlider.setTextValueSuffix(" dB");
    gainSlider.setNumDecimalPlacesToDisplay(1);
    gainSlider.addListener(this);

    addAndMakeVisible(gainSlider);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);
}

void AudioPluginAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    auto area = getLocalBounds().reduced(24, 12);
    gainSlider.setBounds(area);
}

void AudioPluginAudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &gainSlider)
    {
        processorRef.volume = std::powf(10.0f, static_cast<float>(gainSlider.getValue()) / 20.0f);
    }
}
