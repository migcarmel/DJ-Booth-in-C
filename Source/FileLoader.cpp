#include "FileLoader.h"

// Global vectors to keep track of loaded files
std::vector<juce::URL> loadedFiles;
std::vector<juce::URL> lastLoadedFiles;

// Constructor: Initializes the FileLoader with a player, waveform display, and audio format manager.
FileLoader::FileLoader(DJAudioPlayer* _player, WaveformDisplay* _waveformDisplay,
                       AudioFormatManager& formatManager, AudioThumbnailCache& cacheToUse)
    : player(_player), waveformDisplay(_waveformDisplay)
{
    // Make the load button and file name label visible
    addAndMakeVisible(loadButton);
    addAndMakeVisible(fileNameLabel);
    addAndMakeVisible(waveformDisplay);

    // Assign the button to listen for clicks
    loadButton.addListener(this);

    // Default text for file name label
    fileNameLabel.setText("File: None", juce::dontSendNotification);
    fileNameLabel.setJustificationType(juce::Justification::centred);

    // Styling for file name label
    fileNameLabel.setColour(juce::Label::backgroundColourId, juce::Colours::navy);
    fileNameLabel.setColour(juce::Label::textColourId, juce::Colours::white);
}

// Destructor: Handles cleanup (if needed)
FileLoader::~FileLoader() {}

// Handles button clicks (specifically for loading files)
void FileLoader::buttonClicked(juce::Button* button)
{
    // Check if the clicked button is the load button
    if (button == &loadButton)
    {
        // Open a file chooser dialog to select audio files
        auto fileChooserFlags = juce::FileBrowserComponent::canSelectFiles;

        // Launch file chooser asynchronously
        fileChooser.launchAsync(fileChooserFlags, [this](const juce::FileChooser& chooser)
        {
            // Get the selected file
            auto chosenFile = chooser.getResult();

            // Ensure the file exists before proceeding
            if (chosenFile.existsAsFile())
            {
                juce::URL fileURL = juce::URL{chosenFile}; // Convert file to URL
                
                // Load the file into the audio player and waveform display
                player->loadURL(fileURL);
                waveformDisplay->loadURL(fileURL);
                
                // Store the file URL in the global vectors
                loadedFiles.push_back(fileURL);

                // Keep track of the last loaded file
                if (loadedFiles.size() >= 1)
                {
                    lastLoadedFiles.push_back(fileURL);
                }

                // Update the label to display the currently playing file
                fileNameLabel.setText("Now Playing: " + chosenFile.getFileName(), juce::dontSendNotification);
            }
        });
    }
}

// Handles component resizing and layout adjustments
void FileLoader::resized()
{
    int labelHeight = getHeight() / 4;  // Divide height into four equal parts
    int buttonWidth = getWidth() / 4;   // Button takes up 1/4 of the width

    // Position elements within the component
    loadButton.setBounds(0, 0, buttonWidth, getHeight());
    fileNameLabel.setBounds(buttonWidth, 0, getWidth() - buttonWidth, labelHeight * 2);
    waveformDisplay->setBounds(buttonWidth, labelHeight * 2, getWidth() - buttonWidth, labelHeight * 2);

    // Apply styling to the label
    fileNameLabel.setColour(juce::Label::outlineColourId, juce::Colours::white);
}

// Updates the displayed file name
void FileLoader::setFileName(const juce::String& name)
{
    fileNameLabel.setText("File: " + name, juce::dontSendNotification);
}
