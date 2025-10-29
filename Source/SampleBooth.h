/*
  ==============================================================================

    SampleBooth.h
    Created: 7 Mar 2025 9:45:29pm
    Author:  Miguel Coronel

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "CustomLookAndFeel.h"

class SampleBooth : public Component, public Button::Listener, public Slider::Listener, public juce::Timer
{
public:
    SampleBooth(DJAudioPlayer* _player);
    ~SampleBooth();

    void paint(Graphics& g) override;
    void resized() override;
    void buttonClicked(Button* button) override;
    void timerCallback() override;
    
    void sliderValueChanged(Slider* slider) override;
    
    void getNextAudioBlock(const AudioSourceChannelInfo& bufferToFill);
    
    void createSlider(juce::Slider& slider, float gain,float minValue, float maxValue, float defaultValue, juce::Slider::Listener* listener);


private:
    DJAudioPlayer* player;  // We use the existing player to play samples
    TextButton sampleButtons[9];  // 9 buttons for sampling
    Slider reverbSlider,bassSlider, midSlider, trebleSlider;
    Label bassLabel,midLabel,trebleLabel;
  
    
    
    CustomLookAndFeel customLookAndFeel;
    juce::Reverb::Parameters reverbParameters;

    std::vector<double> sampleStartTimes;  // Start positions for samples
    std::vector<double> sampleEndTimes;    // End positions for looping

    void playSample(int index);  // Function to handle sample playback

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampleBooth)
};
