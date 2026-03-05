#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class CustomLookAndFeel : public juce::LookAndFeel_V4
{
public:
    CustomLookAndFeel()
    {
        setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        setColour(juce::Slider::textBoxTextColourId, juce::Colour(210, 180, 140));
    }

    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                          float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override
    {
        auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(10.0f);
        auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) / 2.0f;
        auto centreX = bounds.getCentreX();
        auto centreY = bounds.getCentreY();
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Anneau extérieur (Or brossé)
        g.setColour(juce::Colour(60, 50, 40));
        g.drawEllipse(centreX - radius, centreY - radius, radius * 2.0f, radius * 2.0f, 2.0f);

        // Arc de valeur
        juce::Path valueArc;
        valueArc.addCentredArc(centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
        g.setColour(juce::Colour(218, 165, 32)); // Goldenrod
        g.strokePath(valueArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Curseur
        juce::Path p;
        p.addRectangle(-2.0f, -radius, 4.0f, radius * 0.3f);
        p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
        g.setColour(juce::Colours::white.withAlpha(0.9f));
        g.fillPath(p);
    }
};

class RealisticPianoAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    RealisticPianoAudioProcessorEditor(RealisticPianoAudioProcessor&);
    ~RealisticPianoAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    RealisticPianoAudioProcessor& processorRef;
    CustomLookAndFeel customLnf;

    juce::MidiKeyboardComponent keyboardComponent;
    
    juce::Slider attackSlider, decaySlider, sustainSlider, releaseSlider, hammerSlider, gainSlider;
    juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel, hammerLabel, gainLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attackAttach, decayAttach, sustainAttach, releaseAttach, hammerAttach, gainAttach;

    void setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RealisticPianoAudioProcessorEditor)
};