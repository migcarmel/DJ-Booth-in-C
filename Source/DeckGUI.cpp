#include "../JuceLibraryCode/JuceHeader.h"
#include "DeckGUI.h"
#include "DJBooth.h"

//==============================================================================

DeckGUI::DeckGUI(DJAudioPlayer* _player,
                 AudioFormatManager & formatManagerToUse,
                 AudioThumbnailCache & cacheToUse)
    : djBooth(_player),
      player(_player),
      waveformDisplay(formatManagerToUse, cacheToUse),
      sampleBooth(_player),
      fileLoader(_player, &waveformDisplay, formatManagerToUse, cacheToUse)
{

    addAndMakeVisible(sampleBooth);
    
    addAndMakeVisible(speedSlider);
    addAndMakeVisible(posSlider);
    addAndMakeVisible(fileNameLabel);

    // Set label properties
    fileNameLabel.setText("File: None", dontSendNotification);

    fileNameLabel.setJustificationType(Justification::centred);
    fileNameLabel.setColour(Label::textColourId, Colours::white);
    speedSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    posSlider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    speedSlider.setLookAndFeel(&customLookAndFeel);
    posSlider.setLookAndFeel(&customLookAndFeel);


    addAndMakeVisible(djBooth); // Ensure djBooth is added
    addAndMakeVisible(fileLoader);



    speedSlider.addListener(this);
    posSlider.addListener(this);

    speedSlider.setRange(0.0, 100.0);
    posSlider.setRange(0.0, 1.0);

    startTimer(500);
}

DeckGUI::~DeckGUI()
{
    stopTimer();
}

void DeckGUI::paint (Graphics& g)
{
    g.fillAll (juce::Colours::grey);
}

void DeckGUI::resized()
{
    double rowH = getHeight() / 8;

    speedSlider.setBounds(0- rowH * 2.5, rowH/2, getWidth(), rowH);
    posSlider.setBounds(0- rowH * 2.5, rowH * 1.5, getWidth(), rowH);
    sampleBooth.setBounds(0, getHeight() * 2.6 / 4, getWidth(), getHeight() / 4);
    
    double fileLoaderWidth = getWidth() / 1.5;  // Width of the file loader
    fileLoader.setBounds(getWidth() / 2 - fileLoaderWidth / 2, rowH * 4, fileLoaderWidth, rowH);
    speedSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);
    posSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 50, 20);

    // Make the DJ booth proportionally larger, without changing its position
    double djBoothWidth = getWidth() * 0.50;  // Increase the width to 75% of the total width
    double djBoothX = getWidth() / 2 - djBoothWidth / 2;  // Center the DJ booth

    // Set bounds for djBooth
    djBooth.setBounds(djBoothX, rowH/2, djBoothWidth, djBoothWidth);
}

void DeckGUI::buttonClicked(Button* button)
{
}

void DeckGUI::sliderValueChanged (Slider *slider)
{


    if (slider == &speedSlider)
    {
        player->setSpeed(slider->getValue());
    }
    
    if (slider == &posSlider)
    {
        player->setPositionRelative(slider->getValue());
    }
}

bool DeckGUI::isInterestedInFileDrag (const StringArray &files)
{
    std::cout << "DeckGUI::isInterestedInFileDrag" << std::endl;
    return true;
}

void DeckGUI::filesDropped (const StringArray &files, int x, int y)
{
    std::cout << "DeckGUI::filesDropped" << std::endl;
    if (files.size() == 1)
    {
        player->loadURL(URL{File{files[0]}});
    }
}

void DeckGUI::timerCallback() {
    std::cout << "DeckGUI::timerCallback" << std::endl;

    double position = player->getPositionRelative();
    waveformDisplay.setPositionRelative(position);
}

