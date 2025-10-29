/*
  ===========================================================================

    DJBooth.cpp
    Created: 4 Mar 2025 3:14:03 AM
    Author:  Miguel Coronel

  ===========================================================================
*/

#include "DJBooth.h"

DJBooth::DJBooth(DJAudioPlayer* _player)
    : player(_player)
{
    // Add buttons and sliders to the component
    addAndMakeVisible(playButton);
    addAndMakeVisible(stopButton);
    addAndMakeVisible(volumeSlider);
    addAndMakeVisible(artistNameLabel);
    
    // Set up button listeners
    playButton.addListener(this);
    stopButton.addListener(this);

    // Set up volume slider
    volumeSlider.setSliderStyle(juce::Slider::LinearVertical);
    volumeSlider.setLookAndFeel(&customLookAndFeel);
    volumeSlider.setRange(0.0, 1.0, 0.01); // Volume from 0 to 1
    volumeSlider.setValue(0.5); // Default volume at 50%
    volumeSlider.addListener(this);
    
    setArtistName("Unknown Artist");
}

DJBooth::~DJBooth()
{
    playButton.removeListener(this);
    stopButton.removeListener(this);
    volumeSlider.removeListener(this);
}

void DJBooth::resized()
{
    // Set the bounds of the buttons and sliders
    int rowHeight = getHeight() / 5;
    int buttonWidth = getWidth() / 5;
    int buttonHeight = rowHeight * 3 / 4;
    int spacing = getWidth() / 12;  // Adjust this to control spacing

    // Calculate X positions to center the buttons proportionally
    int centerX = getWidth() / 2;
    int playX = centerX + spacing / 2;  // Play button to the right
    int stopX = centerX - buttonWidth - spacing / 2;  // Stop button to the left

    // Set bounds for buttons
    playButton.setBounds(playX, rowHeight * 4, buttonWidth, buttonHeight);
    stopButton.setBounds(stopX, rowHeight * 4, buttonWidth, buttonHeight);

    // Set bounds for the volume slider
    volumeSlider.setBounds(getWidth() / 4 + getWidth() / 2, rowHeight, getWidth() / 5, rowHeight * 3);
    volumeSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, getWidth() / 6, getHeight() / 10);

    // Set bounds for the artist name label
    artistNameLabel.setBounds(0, 0, getWidth(), rowHeight);
    artistNameLabel.setColour(juce::Label::backgroundColourId, juce::Colours::navy);
    artistNameLabel.setColour(juce::Label::outlineColourId, juce::Colours::white);
    artistNameLabel.setColour(juce::Label::textColourId, juce::Colours::white);
}

void DJBooth::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::lightgrey);

    // Draw the disc
    float discSize = getWidth() / 2;
    g.setColour(juce::Colours::black);
    g.fillEllipse(getWidth() / 6, getHeight() / 2 - getWidth() / 4, discSize, discSize);

    g.setColour(juce::Colours::darkgrey);
    juce::Point<float> startPoint(getWidth() / 6, getHeight() / 2);
    juce::Point<float> endPoint(getWidth() / 6 + discSize / 2, getHeight() / 2);

    // Rotate the line around the center of the disc
    g.addTransform(juce::AffineTransform::rotation(
        juce::MathConstants<float>::pi * rotationAngle / 180.0f, getWidth() / 2.4, getHeight() / 2));

    // Draw the rotating line
    g.drawLine(startPoint.getX(), startPoint.getY(), endPoint.getX(), endPoint.getY(), discSize / 30);

    // Draw the orange inner circle
    g.setColour(juce::Colours::orange);
    g.fillEllipse(getWidth() / 3, getHeight() / 2 - getWidth() / 12, discSize / 3, discSize / 3);
}

void DJBooth::buttonClicked(juce::Button* button)
{
    if (button == &playButton)
    {
        player->start(); // Start playing audio
        isPlaying = true;
        startTimer(50);  // Start the timer for rotation (50 ms interval)
    }
    else if (button == &stopButton)
    {
        player->stop();  // Stop audio playback
        isPlaying = false;
        stopTimer();
        repaint();
    }
}

void DJBooth::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &volumeSlider)
    {
        player->setGain(slider->getValue()); // Adjust volume based on slider value
    }
}

void DJBooth::setArtistName(const juce::String& artist)
{
    artistNameLabel.setText("Artist: " + artist, juce::dontSendNotification);
}

void DJBooth::timerCallback()
{
    if (isPlaying)
    {
        rotationAngle += 2.0f;
        if (rotationAngle >= 360.0f)
            rotationAngle = 0.0f;  // Reset the angle to avoid overflow

        repaint();  // Redraw the component to update the rotation
    }
}
