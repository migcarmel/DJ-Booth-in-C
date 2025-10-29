#pragma once
#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "CustomLookAndFeel.h"

class DJBooth : public juce::Component,
                public juce::Button::Listener,
                public juce::Slider::Listener,
                public juce::Timer
{
public:
    DJBooth(DJAudioPlayer* _player);  // Constructor with player parameter
    ~DJBooth() override;  // Destructor

    void resized() override;  // Override resized function
    void paint(juce::Graphics& g) override;  // Override paint function

    void buttonClicked(juce::Button* button) override;  // Override button clicked function
    void sliderValueChanged(juce::Slider* slider) override;  // Override slider value change function
    void setArtistName(const juce::String& artist);
    void timerCallback() override;  // Override timer callback

private:
    DJAudioPlayer* player;  // Pointer to audio player

    TextButton playButton{"PLAY"};  // Play button
    TextButton stopButton{"STOP"};  // Stop button
    Slider volumeSlider;  // Volume slider

    CustomLookAndFeel customLookAndFeel;  // Custom Look and Feel

    Label artistNameLabel;  // Label for the artist's name

    bool isPlaying = false;  // To track if the disc is spinning
    float rotationAngle = 0.0f;  // Rotation angle for disc effect

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DJBooth)
};
