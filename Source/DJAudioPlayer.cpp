/*
==============================================================================

DJAudioPlayer.cpp
Created: 13 Mar 2020 4:22:22pm
Author:  matthew

==============================================================================
*/

#include "DJAudioPlayer.h"
#include "FileLoader.h"

DJAudioPlayer::DJAudioPlayer(AudioFormatManager& _formatManager):formatManager(_formatManager)
{
}
DJAudioPlayer::~DJAudioPlayer()
{

}

void DJAudioPlayer::prepareToPlay (int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    resampleSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
    
    juce::dsp::ProcessSpec spec{
            sampleRate,
            static_cast<juce::uint32>(samplesPerBlockExpected),
            2 // Assuming stereo
        };
        eqChain.prepare(spec);
    
    auto& lowShelf = eqChain.get<0>();
       auto& peak = eqChain.get<1>();
       auto& highShelf = eqChain.get<2>();

       // Initialize filter coefficients
       *lowShelf.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(sampleRate, 100.0f, 0.7f, 6.0f);
       *peak.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 1000.0f, 0.7f, 6.0f);
       *highShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate, 5000.0f, 0.7f, 6.0f);

}

void DJAudioPlayer::getNextAudioBlock (const AudioSourceChannelInfo& bufferToFill)
{
    resampleSource.getNextAudioBlock(bufferToFill);


    if (bufferToFill.buffer->getNumChannels() >= 2)  // Ensure stereo
        {
            reverb.processStereo(bufferToFill.buffer->getWritePointer(0),
                                 bufferToFill.buffer->getWritePointer(1),
                                 bufferToFill.numSamples);
        }
    juce::dsp::AudioBlock<float> block(
           bufferToFill.buffer->getArrayOfWritePointers(),
           bufferToFill.buffer->getNumChannels(),
           bufferToFill.startSample,
           bufferToFill.numSamples
       );
       
       juce::dsp::ProcessContextReplacing<float> context(block);
       eqChain.process(context);
}
void DJAudioPlayer::releaseResources()
{
    transportSource.releaseResources();
    resampleSource.releaseResources();
}

void DJAudioPlayer::loadURL(URL audioURL)
{
    auto* reader = formatManager.createReaderFor(audioURL.createInputStream(false));
    if (reader != nullptr) // good file!
    {       
        std::unique_ptr<AudioFormatReaderSource> newSource (new AudioFormatReaderSource (reader, 
true)); 
        transportSource.setSource (newSource.get(), 0, nullptr, reader->sampleRate);             
        readerSource.reset (newSource.release());          
    }
}
void DJAudioPlayer::setGain(double gain)
{
    if (gain < 0 || gain > 1.0)
    {
        std::cout << "DJAudioPlayer::setGain gain should be between 0 and 1" << std::endl;
    }
    else {
        transportSource.setGain(gain);
    }
   
}
void DJAudioPlayer::setSpeed(double ratio)
{
  if (ratio < 0 || ratio > 100.0)
    {
        std::cout << "DJAudioPlayer::setSpeed ratio should be between 0 and 100" << std::endl;
    }
    else {
        resampleSource.setResamplingRatio(ratio);
    }
}
void DJAudioPlayer::setPosition(double posInSecs)
{
    transportSource.setPosition(posInSecs);
}

void DJAudioPlayer::setPositionRelative(double pos)
{
     if (pos < 0 || pos > 1.0)
    {
        std::cout << "DJAudioPlayer::setPositionRelative pos should be between 0 and 1" << std::endl;
    }
    else {
        double posInSecs = transportSource.getLengthInSeconds() * pos;
        setPosition(posInSecs);
    }
}


void DJAudioPlayer::start()
{
    transportSource.start();
}
void DJAudioPlayer::stop()
{
  transportSource.stop();
}

double DJAudioPlayer::getPositionRelative(){
    return transportSource.getCurrentPosition() / transportSource.getLengthInSeconds();
}


void DJAudioPlayer::setReverbParameters(float wetLevel, float roomSize, float damping)
{
    std::cout << "Wet:" << wetLevel << std::endl;
    reverbParameters.wetLevel = wetLevel;
    reverbParameters.roomSize = roomSize;
    reverbParameters.damping = damping;

    // Update reverb with new parameters
    reverb.setParameters(reverbParameters);
}

void DJAudioPlayer::setEQParameters(float bassFreq, float midFreq, float trebleFreq)
{
    std::cout << "Bass Frequency: " << bassFreq << " Hz, Mid Frequency: "
              << midFreq << " Hz, Treble Frequency: " << trebleFreq << " Hz" << std::endl;

    // Ensure frequencies are within a reasonable range
    bassFreq = juce::jlimit(20.0f, 200.0f, bassFreq);      // Bass: 20Hz - 200Hz
    midFreq = juce::jlimit(500.0f, 5000.0f, midFreq);      // Mids: 500Hz - 5000Hz
    trebleFreq = juce::jlimit(2000.0f, 12000.0f, trebleFreq);  // Treble: 2kHz - 12kHz

    auto& lowShelf = eqChain.get<0>();  // Low shelf filter (bass)
    auto& peak = eqChain.get<1>();      // Peaking filter (mids)
    auto& highShelf = eqChain.get<2>(); // High shelf filter (treble)

    // Update filter coefficients with the new cutoff frequencies
    *lowShelf.state = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        currentSampleRate, bassFreq, 0.7f, juce::Decibels::decibelsToGain(18.0f));

    *peak.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(
        currentSampleRate, midFreq, 0.7f, juce::Decibels::decibelsToGain(18.0f));

    *highShelf.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        currentSampleRate, trebleFreq, 0.7f, juce::Decibels::decibelsToGain(18.0f));
}



