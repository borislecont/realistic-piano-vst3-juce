#pragma once
#include <JuceHeader.h>
#include "PianoSound.h"

class PianoVoice : public juce::SynthesiserVoice
{
public:
    PianoVoice() {}

    bool canPlaySound(juce::SynthesiserSound* sound) override
    {
        return dynamic_cast<PianoSound*>(sound) != nullptr;
    }

    void startNote(int midiNoteNumber, float velocity, juce::SynthesiserSound*, int) override
    {
        noteVelocity = velocity;
        auto freq = static_cast<float>(juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber));
        
        if (currentSampleRate > 0)
            phaseDelta = freq / static_cast<float>(currentSampleRate);
            
        // Initialisation du marteau (Hammer Strike)
        hammerEnv = 1.0f;
        hammerDecay = 1.0f / (0.01f * static_cast<float>(currentSampleRate)); // 10ms de burst
        
        adsr.noteOn();
    }

    void stopNote(float, bool allowTailOff) override
    {
        adsr.noteOff();
        if (!allowTailOff || !adsr.isActive())
            clearCurrentNote();
    }

    void pitchWheelMoved(int) override {}
    void controllerMoved(int, int) override {}

    void prepareToPlay(double sampleRate, int /*samplesPerBlock*/, int /*numChannels*/)
    {
        currentSampleRate = sampleRate;
        adsr.setSampleRate(sampleRate);
        random.setSeedRandomly();
    }

    void updateParams(float attack, float decay, float sustain, float release, float hammerVal)
    {
        adsrParams.attack = attack;
        adsrParams.decay = decay;
        adsrParams.sustain = sustain;
        adsrParams.release = release;
        adsr.setParameters(adsrParams);
        hammerLevel = hammerVal;
    }

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples) override
    {
        if (!adsr.isActive())
        {
            clearCurrentNote();
            return;
        }

        for (int sample = 0; sample < numSamples; ++sample)
        {
            auto adsrValue = adsr.getNextSample();
            
            // 1. Fondamentale (Sinus)
            float fundamental = std::sin(currentPhase * juce::MathConstants<float>::twoPi);
            
            // 2. Harmoniques (Simulation de cordes)
            float harmonic2 = std::sin(currentPhase * 2.0f * juce::MathConstants<float>::twoPi) * 0.3f;
            float harmonic3 = std::sin(currentPhase * 3.0f * juce::MathConstants<float>::twoPi) * 0.15f;
            
            // 3. Hammer Strike (Bruit blanc filtré par l'enveloppe courte)
            float hammerNoise = 0.0f;
            if (hammerEnv > 0.0f)
            {
                hammerNoise = (random.nextFloat() * 2.0f - 1.0f) * hammerEnv * hammerLevel;
                hammerEnv -= hammerDecay;
                if (hammerEnv < 0.0f) hammerEnv = 0.0f;
            }

            // Mixage final avec sensibilité à la vélocité
            float tone = (fundamental + harmonic2 + harmonic3) * 0.6f;
            float outSample = (tone + hammerNoise) * adsrValue * noteVelocity * 0.4f;

            for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
            {
                outputBuffer.addSample(channel, startSample + sample, outSample);
            }

            currentPhase += phaseDelta;
            if (currentPhase >= 1.0f) currentPhase -= 1.0f;
        }
    }

private:
    juce::ADSR adsr;
    juce::ADSR::Parameters adsrParams;
    juce::Random random;
    
    float noteVelocity = 0.0f;
    double currentSampleRate = 44100.0;
    float currentPhase = 0.0f;
    float phaseDelta = 0.0f;
    
    float hammerLevel = 0.5f;
    float hammerEnv = 0.0f;
    float hammerDecay = 0.0f;
};