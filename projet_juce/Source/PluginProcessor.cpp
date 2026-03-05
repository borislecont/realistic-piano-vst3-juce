#include "PluginProcessor.h"
#include "PluginEditor.h"

RealisticPianoAudioProcessor::RealisticPianoAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    for (int i = 0; i < numVoices; ++i)
    {
        synth.addVoice(new PianoVoice());
    }
    synth.addSound(new PianoSound());
}

RealisticPianoAudioProcessor::~RealisticPianoAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout RealisticPianoAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID { "attack", 1 }, "Attack", 0.001f, 0.5f, 0.01f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID { "decay", 1 }, "Decay", 0.1f, 4.0f, 1.2f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID { "sustain", 1 }, "Sustain", 0.0f, 1.0f, 0.4f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID { "release", 1 }, "Release", 0.1f, 5.0f, 1.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID { "hammer", 1 }, "Hammer", 0.0f, 1.0f, 0.6f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID { "gain", 1 }, "Gain", 0.0f, 1.0f, 0.7f));

    return { params.begin(), params.end() };
}

void RealisticPianoAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    synth.setCurrentPlaybackSampleRate(sampleRate);

    for (int i = 0; i < synth.getNumVoices(); ++i)
    {
        if (auto* voice = dynamic_cast<PianoVoice*>(synth.getVoice(i)))
        {
            voice->prepareToPlay(sampleRate, samplesPerBlock, getTotalNumOutputChannels());
        }
    }
}

void RealisticPianoAudioProcessor::releaseResources() {}

void RealisticPianoAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    auto attack = apvts.getRawParameterValue("attack")->load();
    auto decay = apvts.getRawParameterValue("decay")->load();
    auto sustain = apvts.getRawParameterValue("sustain")->load();
    auto release = apvts.getRawParameterValue("release")->load();
    auto hammer = apvts.getRawParameterValue("hammer")->load();

    for (int i = 0; i < synth.getNumVoices(); ++i)
    {
        if (auto* voice = dynamic_cast<PianoVoice*>(synth.getVoice(i)))
        {
            voice->updateParams(attack, decay, sustain, release, hammer);
        }
    }

    keyboardState.processNextMidiBuffer(midiMessages, 0, buffer.getNumSamples(), true);
    synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());

    float gain = apvts.getRawParameterValue("gain")->load();
    buffer.applyGain(gain);
}

juce::AudioProcessorEditor* RealisticPianoAudioProcessor::createEditor()
{
    return new RealisticPianoAudioProcessorEditor(*this);
}

void RealisticPianoAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void RealisticPianoAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RealisticPianoAudioProcessor();
}