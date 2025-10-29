#include <JuceHeader.h>
#include "CombinedWaveformDisplay.h"
#include "FileLoader.h"

//==============================================================================
// Constructor: Initialize audio thumbnails and other variables
CombinedWaveformDisplay::CombinedWaveformDisplay(AudioFormatManager& formatManagerToUse,
                                                 AudioThumbnailCache& cacheToUse)
    : audioThumb1(1000, formatManagerToUse, cacheToUse),  // Initialize with formatManager and cache
      audioThumb2(1000, formatManagerToUse, cacheToUse),
      fileLoaded1(false),  // Initialize fileLoaded1 to false
      fileLoaded2(false)
{
    audioThumb1.addChangeListener(this);
    audioThumb2.addChangeListener(this);
}

CombinedWaveformDisplay::~CombinedWaveformDisplay()
{
    std::cout << "Destructor called. this = " << this << std::endl;
}

void CombinedWaveformDisplay::resized()
{
    // Resize logic here (if needed)
}

// Load the audio files from URLs
void CombinedWaveformDisplay::loadURLS(juce::URL audioURL1, juce::URL audioURL2)
{
    // Clear existing waveform data for both displays
    audioThumb1.clear();
    audioThumb2.clear();

    // Debug pointer values
    std::cout << "this pointer in loadURLS: " << this << std::endl;
    std::cout << "&fileLoaded1 address: " << &fileLoaded1 << std::endl;

    // Load the first URL for audioThumb1
    fileLoaded1 = audioThumb1.setSource(new juce::URLInputSource(audioURL1));

    // Load the second URL for audioThumb2
    fileLoaded2 = audioThumb2.setSource(new juce::URLInputSource(audioURL2));

    std::cout << "After loading, fileLoaded1: " << fileLoaded1 << std::endl;

    // Check if both files were loaded
    if (fileLoaded1 && fileLoaded2)
    {
        // Save timestamp
        loadTime = juce::Time::getCurrentTime().toMilliseconds();
        repaint();  // Trigger a repaint after both files are loaded
    }
    else
    {
        // Log the error if the files failed to load
        std::cout << "Failed to load one or both files!" << std::endl;
    }
}

// Paint method to render the display
void CombinedWaveformDisplay::paint(juce::Graphics& g)
{
    if (loadedFiles.size() >= 2) {
        // Check if there are new files to load
        if (loadedFiles.size() != lastLoadedFilesCount) {
            // Get the two most recent files
            int lastIndex = static_cast<int>(loadedFiles.size() - 1);
            juce::URL audioURL1 = loadedFiles[lastIndex - 1];
            juce::URL audioURL2 = loadedFiles[lastIndex];
            
            // Load the URLs
            loadURLS(audioURL1, audioURL2);
            
            // Update lastLoadedFilesCount
            lastLoadedFilesCount = static_cast<int>(loadedFiles.size());
            
            std::cout << "Loaded new files, count now: " << lastLoadedFilesCount << std::endl;
        }
        repaint();
    }
    if (fileLoaded1 && fileLoaded2) {
        juce::Rectangle<int> bounds = getLocalBounds();

        // Calculate the new bounds (half of the original bounds)
        int width = bounds.getWidth() * 3 / 4;  // 3/4 of the width
        int height = bounds.getHeight();  // Full height
        int xPos = bounds.getX() + bounds.getWidth() / 8;  // Adjust X position to 1/8

        // Set the new rectangle to be drawn
        juce::Rectangle<int> newBounds(xPos, bounds.getY(), width, height);

        // Fill the background
        g.fillAll(juce::Colours::lightgrey);

        g.setColour(juce::Colours::grey);
        g.drawRect(getLocalBounds(), 1);  // Draw an outline around the component

        g.setFont(juce::Font(getWidth()/10));  // Set a large font size

        // Set the color for the letter A (e.g., red)
        g.setColour(juce::Colours::red);
        
        // Draw the letter "A" at the left side
        g.drawText("A", bounds.getWidth()/20, getLocalBounds().getCentreY() - 50, 100, 100, juce::Justification::centredLeft);

        // Set the color for the letter B (e.g., blue)
        g.setColour(juce::Colours::blue);
        
        // Draw the letter "B" at the right side
        g.drawText("B", bounds.getWidth() - bounds.getWidth()/10, getLocalBounds().getCentreY() - 50, 100, 100, juce::Justification::centredRight);

        g.setColour(juce::Colours::red.withAlpha(0.5f));
        audioThumb1.drawChannel(g, newBounds, 0, audioThumb1.getTotalLength(), 0, 1.0f);
        g.setColour(juce::Colours::blue.withAlpha(0.5f));
        audioThumb2.drawChannel(g, newBounds, 0, audioThumb2.getTotalLength(), 0, 1.0f);


        g.setColour(juce::Colours::black);
        g.setFont(15.0f);

    }
    else {
        g.setFont(20.0f);
        g.setColour(juce::Colours::black);
        g.drawText("Files not loaded", getLocalBounds(), juce::Justification::centred, true);
    }
}

// Callback to handle changes in the audio thumbnail
void CombinedWaveformDisplay::changeListenerCallback(juce::ChangeBroadcaster* source)
{
    repaint();  // Trigger a repaint when the audio thumbnail changes
}



