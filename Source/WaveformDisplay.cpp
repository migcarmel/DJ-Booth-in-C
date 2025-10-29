/*
  ==============================================================================

    WaveformDisplay.cpp
    Created: 10 Aug 2023 9:27:26pm
    Author:  Liu Junhua

  ==============================================================================
*/

#include <JuceHeader.h>
#include "WaveformDisplay.h"

//==============================================================================
WaveformDisplay::WaveformDisplay(AudioFormatManager & formatManagerToUse,
                                 AudioThumbnailCache & cacheToUse
                                 ) : audioThumb(1000, formatManagerToUse, cacheToUse),
                                 position(0), fileLoaded(false)
{
    audioThumb.addChangeListener(this);
}

WaveformDisplay::~WaveformDisplay()
{
}

void WaveformDisplay::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::lightgrey);   // clear the background

    g.setColour (juce::Colours::grey);
    g.drawRect (getLocalBounds(), 1);   // draw an outline around the component
    g.setColour (juce::Colours::orange);
    
    if (fileLoaded){
        audioThumb.drawChannel(g, getLocalBounds(), 0, audioThumb.getTotalLength(), 0, 1.0f);
        g.setColour(Colours::white);  // Set color for the line and triangle
          // Draw a vertical line at the position
        g.drawLine(position * getWidth(), 0, position * getWidth(), getHeight(), 2.0f);  // Vertical line
    }else {
        g.setFont (20.0f);
        g.drawText ("File not loaded", getLocalBounds(),
                    juce::Justification::centred, true);   // draw some placeholder text
    }
}

void WaveformDisplay::resized()
{
    // This method is where you should set the bounds of any child
    // components that your component contains..
}

void WaveformDisplay::loadURL(URL audioURL) {
    audioThumb.clear();
    fileLoaded = audioThumb.setSource(new URLInputSource(audioURL));
    
    if (fileLoaded) {
        std::cout << "File loaded for " << this << std::endl;
        std::cout << "wfd: loaded!" << std::endl;
        repaint();
    } else{
        std::cout << "File not loaded for " << this << std::endl;
        std::cout << "wfd: not loaded!" << std::endl;
    }
}


void WaveformDisplay::changeListenerCallback(ChangeBroadcaster *source){
    std::cout << "wfd: change received!" << std::endl;
    repaint();
}

void WaveformDisplay::clear()
{
    fileLoaded = false;

    // You may also want to reset other relevant data
    repaint();  // Trigger a repaint to reflect the cleared state
}

