# OtoDecks Finals

A modern DJ application built with JUCE C++ framework, featuring dual-deck audio playback with waveform visualization and professional DJ controls.

## Features

- **Dual DJ Decks**: Load and control audio on two separate decks
- **Real-time Waveform Display**: Visual representation of audio waveforms
- **Professional Audio Controls**: Play, pause, speed, and position controls
- **Modern UI**: Custom look and feel with intuitive DJ booth interface
- **Audio Sample Loading**: File loader for importing audio tracks

## Requirements

- **JUCE Framework**: Version 5.x or later
- **C++ Compiler**: 
  - macOS: Xcode with Command Line Tools
  - Windows: Visual Studio 2019 or later
  - Linux: GCC or Clang
- **JUCE Projucer**: For project configuration

## Building

### Using Projucer (Recommended)

1. Open `OtoDecks.jucer` in JUCE Projucer
2. Configure your JUCE modules path
3. Open the project for your platform:
   - **macOS**: `Builds/MacOSX/OtoDecks Finals.xcodeproj`
   - **Windows**: `Builds/VisualStudio2019/OtoDecks Finals.sln`
   - **Linux**: `Builds/LinuxMakefile/Makefile`

### Building for macOS

```bash
cd Builds/MacOSX
xcodebuild -scheme "OtoDecks Finals" -configuration Debug
```

### Building for Linux

```bash
cd Builds/LinuxMakefile
make
```

## Project Structure

```
Source/
├── Main.cpp                    # Application entry point
├── MainComponent.h/.cpp        # Main application component
├── DJAudioPlayer.h/.cpp        # Audio playback engine
├── DJBooth.h/.cpp             # DJ booth interface
├── DeckGUI.h/.cpp             # Individual deck controls
├── WaveformDisplay.h/.cpp     # Waveform visualization
├── CombinedWaveformDisplay.h/.cpp # Combined waveform view
├── FileLoader.h/.cpp          # Audio file loading
├── SampleBooth.h/.cpp         # Sample playback
└── CustomLookAndFeel.h/.cpp   # Custom UI styling
```

## Usage

1. Launch the application
2. Load audio files using the file loader
3. Control playback using deck controls
4. Monitor waveforms in real-time
5. Adjust speed and position as needed

## Authors

- Miguel Coronel

## License

This project was created as part of a course final project.

