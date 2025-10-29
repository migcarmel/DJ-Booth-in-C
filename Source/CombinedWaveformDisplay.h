#pragma once

#include <JuceHeader.h>
#include "WaveformDisplay.h"

class CombinedWaveformDisplay : public juce::Component,
                                public juce::ChangeListener
{
public:
    // Constructor that takes in formatManager and cacheToUse
    CombinedWaveformDisplay(AudioFormatManager& formatManagerToUse,
                            AudioThumbnailCache& cacheToUse);

    // Destructor
    ~CombinedWaveformDisplay() override;

    // Paint method to render the component
    void paint(juce::Graphics& g) override;

    // Resized method for handling resizing of the component
    void resized() override;

    // ChangeListener callback for updates
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;

    // Load the audio files into the waveform displays
    void loadURLS(juce::URL audioURL1, juce::URL audioURL2);
   

    // Get the current position for the audio file based on the transport source
    double getCurrentPosition(juce::AudioTransportSource& transportSource);
    

private:
    int64 loadTime = 0;  // Timestamp of when files were loaded
    juce::AudioThumbnail audioThumb1;  // AudioThumbnail for the first file
    juce::AudioThumbnail audioThumb2;  // AudioThumbnail for the second file
    int lastLoadedFilesCount = 0;
    bool fileLoaded1 = false;  // Boolean flag to check if first file is loaded
    bool fileLoaded2 = false;  // Boolean flag to check if second file is loaded
    bool urlsInitialized = false;
    
    double remainingTime1 =0;
    double remainingTime2 =0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CombinedWaveformDisplay)
};
