/*
  ==============================================================================

    SampleBooth.h
    Created: 7 Mar 2025 9:45:29pm
    Author:  Miguel Coronel

  ==============================================================================
*/

#include "SampleBooth.h"

SampleBooth::SampleBooth(DJAudioPlayer* _player)
    : player(_player)
{
    // Initialize sample start positions (divide song into 9 equal sections)
    for (int i = 0; i < 9; ++i)
    {
        double start = i * (1.0 / 9.0); // Relative position (0.0 - 1.0)
        sampleStartTimes.push_back(start);
        sampleEndTimes.push_back(start + 0.1);  // Play small snippet
    }

    // Create sample buttons
    for (int i = 0; i < 9; ++i)
    {
        addAndMakeVisible(sampleButtons[i]);
        sampleButtons[i].setButtonText(String(i + 1));
        sampleButtons[i].addListener(this);
    }
    
    // Set up bass label
    bassLabel.setText("Bass", juce::dontSendNotification);
    bassLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    bassLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(bassLabel);
    
    // Set up mid label
    midLabel.setText("Mid", juce::dontSendNotification);
    midLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    midLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(midLabel);
    
    // Set up treble label
    trebleLabel.setText("High", juce::dontSendNotification);
    trebleLabel.setFont(juce::Font(16.0f, juce::Font::bold));
    trebleLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(trebleLabel);
    
    //Creating EQ sliders
    createSlider(bassSlider, 1.0f,20.0f, 200.0f, 80.0f, this);  // Bass slider
    createSlider(midSlider, 10.0f,-500.0f, 5000.0f, 1000.0f, this);   // Mid slider
    createSlider(trebleSlider, 50.0f,2000.0f, 12000.0f, 6000.0f, this);
    // Reverb slider uses different customlookandfeel method
    addAndMakeVisible(reverbSlider);
    reverbSlider.setSliderStyle(juce::Slider::LinearVertical);
    reverbSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, getWidth()/10, getHeight()/5);
    reverbSlider.setLookAndFeel(nullptr); // Before deleting your LookAndFeel instance
    reverbSlider.addListener(this);
    reverbSlider.setLookAndFeel(&customLookAndFeel);
    reverbSlider.setRange(0.0, 1.0);
    reverbSlider.setValue(0.5);
    
    startTimer(500);
}

SampleBooth::~SampleBooth() {
    stopTimer();
}

void SampleBooth::paint(Graphics& g)
{
    g.fillAll(Colours::lightgrey);  // Background
}

void SampleBooth::resized()
{
    double buttonWidth = getWidth() / 8;
    double buttonHeight = getHeight() / 5;

    double xOffset = getWidth() / 3.5;
    double yOffset = getHeight() / 10;
    //Sample Buttons
    for (int i = 0; i < 9; ++i)
    {
        int row = i / 3;
        int col = i % 3;

        double x = xOffset + col * buttonWidth * 1.2;
        double y = yOffset + row * buttonHeight * 1.2;

        sampleButtons[i].setBounds(x, y, buttonWidth, buttonHeight);
    }
    
    // Setting Sliders bounds
    reverbSlider.setBounds(getWidth() * 3/4, getHeight() / 10, getWidth() / 5, getHeight() * 0.8);
    int midSliderY = (bassSlider.getY() + trebleSlider.getY()) / 1.25;
    // Position labels to the right of each slider
    int labelWidth = 50;
    int labelHeight = 20;
    
    // Align labels vertically with the center of each slider
    bassLabel.setBounds(
        getWidth() / 6,
        getHeight()/12 + (getHeight() * 0.3 - labelHeight) / 2,
        labelWidth,
        labelHeight
    );
    
    midLabel.setBounds(
        getWidth() / 6,
        midSliderY + (getHeight() * 0.3 - labelHeight) / 2,
        labelWidth,
        labelHeight
    );
    
    trebleLabel.setBounds(
        getWidth() / 6,
        getHeight()/1.75 + (getHeight() * 0.3 - labelHeight) / 2,
        labelWidth,
        labelHeight
    );

    bassSlider.setBounds(0, getHeight()/12, getWidth() / 5, getHeight() * 0.3);  // Example positioning
    midSlider.setBounds(0, midSliderY, getWidth() / 5, getHeight() * 0.3);
    trebleSlider.setBounds(0, getHeight()/1.75, getWidth() / 5, getHeight() * 0.3);
}

void SampleBooth::buttonClicked(Button* button)
{
    for (int i = 0; i < 9; ++i)
    {
        if (button == &sampleButtons[i])
        {
            playSample(i);
        }
    }
}

void SampleBooth::playSample(int index)
{
    if (player)
    {
        player->setPositionRelative(sampleStartTimes[index]);
    }
}

void SampleBooth::timerCallback()
{
    for (int i = 0; i < 9; ++i)
    {
        sampleButtons[i].setColour(juce::TextButton::buttonColourId,
                                   juce::Colour::fromRGB(rand() % 256, rand() % 256, rand() % 256));
    }
    repaint(); // Repaint to update button colors
}

void SampleBooth::sliderValueChanged(Slider* slider)
{
    if (slider == &reverbSlider)
    {
        player->setReverbParameters(slider->getValue(),0.7f,0.4f);
    }
    if (slider == &bassSlider || slider == &midSlider || slider == &trebleSlider)
        {
            player->setEQParameters(bassSlider.getValue(), midSlider.getValue(), trebleSlider.getValue());
        }
}

void SampleBooth::createSlider(juce::Slider& slider, float gain,float minValue, float maxValue, float defaultValue, juce::Slider::Listener* listener)
{
    slider.setSliderStyle(juce::Slider::Rotary);
    slider.setRange(minValue, maxValue, gain);  // Range for gain in dB
    slider.setValue(defaultValue);  // Default value
    slider.addListener(listener);  // Add listener
    slider.setLookAndFeel(&customLookAndFeel);  // Custom look
    slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 50, getHeight()/10);
    slider.addListener(this);
    addAndMakeVisible(slider);  // Make it visible
}



