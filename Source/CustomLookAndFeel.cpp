
/*
  =============================================================================

    CustomLookAndFeel.cpp
    Created: 4 Mar 2025 6:47:47 PM
    Author:  Miguel Coronel

  =============================================================================
*/

#include "CustomLookAndFeel.h"

CustomLookAndFeel::CustomLookAndFeel() {}

CustomLookAndFeel::~CustomLookAndFeel() {}

void CustomLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float minSliderPos, float maxSliderPos,
                                         const juce::Slider::SliderStyle style, juce::Slider& slider)
{
    // Draw the track
    g.setColour(juce::Colours::grey);
    g.fillRect(x + width / 3, y, width * 0.5, height);  // Thicker track

    // Draw the knob (thumb)
    int knobWidth = width * 0.65;  // Adjust the knob width
    int knobHeight = 20;  // Adjust the knob height
    int roundedCorner = 5;  // The radius for the rounded corners

    g.setColour(juce::Colours::darkgrey);
    
    // Draw a rounded rectangle for the knob
    g.fillRoundedRectangle(x + width / 4, sliderPos - (knobHeight / 2), knobWidth, knobHeight, roundedCorner);
}

void CustomLookAndFeel::drawCircularSlider(juce::Graphics& g, int x, int y, int width, int height,
                                           float sliderPos, float minSliderPos, float maxSliderPos,
                                           const juce::Slider::SliderStyle style, juce::Slider& slider)
{
    // Draw the background circle
    g.setColour(juce::Colours::lightgrey);
    g.fillEllipse(x, y, width, height);

    // Draw the filled arc (representing the current value)
    float radius = width / 2.0f;
    float angle = juce::MathConstants<float>::pi * 2.0f * ((sliderPos - minSliderPos) / (maxSliderPos - minSliderPos));

    juce::Path filledPath;
    filledPath.addArc(x, y, width, height, -juce::MathConstants<float>::halfPi, angle - juce::MathConstants<float>::halfPi);
    
    g.setColour(juce::Colours::orange);
    g.strokePath(filledPath, juce::PathStrokeType(3.0f));  // Use strokePath to draw an arc instead of filling it.

    // Draw the knob (circle) on the track
    g.setColour(juce::Colours::darkgrey);
    g.fillEllipse(x + width / 2.0f + std::cos(angle) * (radius - 10),
                  y + height / 2.0f + std::sin(angle) * (radius - 10),
                  radius / 5.0f, radius / 5.0f);  // Knob as a small circle
}
