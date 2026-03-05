#pragma once
#include <JuceHeader.h>

class PianoSound : public juce::SynthesiserSound
{
public:
    PianoSound() {}
    bool appliesToNote(int) override { return true; }
    bool appliesToChannel(int) override { return true; }
};