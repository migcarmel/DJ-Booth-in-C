/*
  =============================================================================
    CustomLookAndFeelh
    Created: 4 Mar 2025 6:48:1 PM
    Author:  Miguel Corone
  ============================================================================
*/

#pragma once
#include <JuceHeader.h>

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel();
    ~CustomLookAndFeel() override;

    void drawLinearSlider(juce::Graphics& g
                         , int x, int y, int width, int height,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          const juce::Slider::SliderStyle style
                          , juce::Slider& slider) override

    // Custom function, not an override
;    void drawCircularSlider(juce::Graphics& g
                           , int x, int y, int width, int height,                             float sliderPos, float minSliderPos, float maxSliderPos,
                            const juce::Slider::SliderStyle style
                           , juce::Slider& slider);
};
