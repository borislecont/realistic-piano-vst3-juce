#include "PluginProcessor.h"
#include "PluginEditor.h"

RealisticPianoAudioProcessorEditor::RealisticPianoAudioProcessorEditor(RealisticPianoAudioProcessor& p)
    : AudioProcessorEditor(&p), processorRef(p),
      keyboardComponent(p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    setLookAndFeel(&customLnf);

    setupSlider(attackSlider, attackLabel, "ATTACK");
    setupSlider(decaySlider, decayLabel, "DECAY");
    setupSlider(sustainSlider, sustainLabel, "SUSTAIN");
    setupSlider(releaseSlider, releaseLabel, "RELEASE");
    setupSlider(hammerSlider, hammerLabel, "HAMMER");
    setupSlider(gainSlider, gainLabel, "VOLUME");

    attackAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, "attack", attackSlider);
    decayAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, "decay", decaySlider);
    sustainAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, "sustain", sustainSlider);
    releaseAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, "release", releaseSlider);
    hammerAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, "hammer", hammerSlider);
    gainAttach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.apvts, "gain", gainSlider);

    addAndMakeVisible(keyboardComponent);
    
    // MODIFICATIONS : Suppression des flèches et augmentation du nombre de touches
    keyboardComponent.setScrollButtonsVisible(false); 
    keyboardComponent.setKeyWidth(22.0f); 
    
    keyboardComponent.setColour(juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colour(245, 245, 240));
    keyboardComponent.setColour(juce::MidiKeyboardComponent::blackNoteColourId, juce::Colour(20, 20, 25));

    setSize(800, 450);
}

RealisticPianoAudioProcessorEditor::~RealisticPianoAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}

void RealisticPianoAudioProcessorEditor::setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& name)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 20);
    addAndMakeVisible(slider);

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::FontOptions(12.0f).withStyle("Bold"));
    label.setColour(juce::Label::textColourId, juce::Colour(180, 150, 100));
    addAndMakeVisible(label);
}

void RealisticPianoAudioProcessorEditor::paint(juce::Graphics& g)
{
    // Fond Bois Sombre (Luxe)
    auto bgGradient = juce::ColourGradient::vertical(
        juce::Colour(45, 35, 30), 0.0f,
        juce::Colour(25, 20, 15), static_cast<float>(getHeight()));
    g.setGradientFill(bgGradient);
    g.fillAll();

    // Texture bois subtile
    g.setColour(juce::Colours::black.withAlpha(0.2f));
    for (int i = 0; i < getWidth(); i += 4)
        g.drawVerticalLine(i, 0.0f, static_cast<float>(getHeight()));

    // Titre élégant
    g.setColour(juce::Colour(218, 165, 32).withAlpha(0.8f));
    g.setFont(juce::FontOptions(28.0f).withStyle("Italic").withName("Serif"));
    g.drawText("Realistic Grand Piano", 0, 15, getWidth(), 40, juce::Justification::centred, true);

    // Panneau de contrôle
    auto controlArea = juce::Rectangle<int>(20, 70, getWidth() - 40, 220).toFloat();
    g.setColour(juce::Colours::black.withAlpha(0.4f));
    g.fillRoundedRectangle(controlArea, 15.0f);
    g.setColour(juce::Colour(218, 165, 32).withAlpha(0.2f));
    g.drawRoundedRectangle(controlArea, 15.0f, 1.5f);
}

void RealisticPianoAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    
    // Clavier en bas
    auto keyboardHeight = 140;
    keyboardComponent.setBounds(area.removeFromBottom(keyboardHeight).reduced(15, 10));

    // Zone des contrôles
    auto controlsArea = area.withTrimmedTop(75).withTrimmedBottom(10).reduced(30, 10);
    auto sliderWidth = static_cast<float>(controlsArea.getWidth()) / 6.0f;

    auto setupBounds = [&](juce::Slider& s, juce::Label& l, int index) {
        auto r = controlsArea.removeFromLeft(static_cast<int>(sliderWidth));
        l.setBounds(r.removeFromTop(25));
        s.setBounds(r.reduced(5));
    };

    setupBounds(attackSlider, attackLabel, 0);
    setupBounds(decaySlider, decayLabel, 1);
    setupBounds(sustainSlider, sustainLabel, 2);
    setupBounds(releaseSlider, releaseLabel, 3);
    setupBounds(hammerSlider, hammerLabel, 4);
    setupBounds(gainSlider, gainLabel, 5);
}