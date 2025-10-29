/*
  ==============================================================================

    DJAudioPlayer.h
    Created: 13 Mar 2020 4:22:22pm
    Author:  matthew

  ==============================================================================
*/

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h> 


class DJAudioPlayer : public AudioSource {
  public:
    DJAudioPlayer(AudioFormatManager& _formatManager);
    ~DJAudioPlayer();

    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    void loadURL(URL audioURL);
    void setGain(double gain);
    void setSpeed(double ratio);
    void setPosition(double posInSecs);
    void setPositionRelative(double pos);

    void start();
    void stop();

    double getPositionRelative();
    AudioTransportSource transportSource;
    void setReverbParameters(float wetLevel, float roomSize, float damping);
    
    void setEQParameters(float bassFreq, float midFreq, float trebleFreq);

    // Make reverb publicly accessible (or you can create a getter function)
    juce::Reverb reverb;
    juce::Reverb::Parameters reverbParameters;

    juce::Reverb& getReverb() { return reverb; }
    

    
private:
    AudioFormatManager& formatManager;
    std::unique_ptr<AudioFormatReaderSource> readerSource;
    ResamplingAudioSource resampleSource{&transportSource, false, 2};
    using Filter = juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>>;
        juce::dsp::ProcessorChain<Filter, Filter, Filter> eqChain;

        double currentSampleRate = 44100.0;

};




