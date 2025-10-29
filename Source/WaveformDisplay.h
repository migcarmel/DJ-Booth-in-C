/*
  ==============================================================================

    WaveformDisplay.h
    Created: 10 Aug 2023 9:27:26pm
    Author:  Liu Junhua

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

class WaveformDisplay  : public juce::Component,
                         public ChangeListener
{
public:
    WaveformDisplay(AudioFormatManager & formatManagerToUse,
                    AudioThumbnailCache & cacheToUse);
    ~WaveformDisplay() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    
    void changeListenerCallback(ChangeBroadcaster *source) override;
    
    void loadURL(URL audioURL);
    
    void setPositionRelative(double pos) {
            if (pos != position) {
                position = pos; // Update the position specific to this WaveformDisplay
                repaint(); // Trigger repaint to move the line
            }
    }
    
    void clear();
   
private:
    AudioThumbnail audioThumb;
    double position;
    bool fileLoaded;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WaveformDisplay)
};



