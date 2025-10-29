#pragma once
#include "../JuceLibraryCode/JuceHeader.h"
#include "DJAudioPlayer.h"
#include "WaveformDisplay.h"
#include "CombinedWaveformDisplay.h"
#include <vector>

extern std::vector<juce::URL> loadedFiles;
extern std::vector<juce::URL> lastLoadedFiles;

class FileLoader : public Component, public Button::Listener
{
public:
    FileLoader(DJAudioPlayer* _player, WaveformDisplay* _waveformDisplay,
               AudioFormatManager& formatManager, AudioThumbnailCache& cacheToUse);
    ~FileLoader();

    void buttonClicked(Button* button) override;
    void resized() override;

    void setFileName(const String& name);
    void setArtistName(const String& artist);

    void loadFile(const File& file)
    {
        if (file.existsAsFile())
        {
            // Load the audio file into the player
            player->loadURL(URL{file});

            // Update waveform display with the loaded file
            waveformDisplay->loadURL(URL{file});
        }
    }

private:
    TextButton loadButton{"Load File"};
    Label fileNameLabel;
    FileChooser fileChooser{"Select an audio file..."};

    DJAudioPlayer* player;             // Pointer to the audio player
    WaveformDisplay* waveformDisplay;  // Pointer to the waveform display

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FileLoader) // Fixed macro
};
