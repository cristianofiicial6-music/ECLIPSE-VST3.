#include "PluginProcessor.h"
#include "PluginEditor.h"

EclipseAudioProcessor::EclipseAudioProcessor()
    : AudioProcessor(BusesProperties()
          .withInput("Input", juce::AudioChannelSet::stereo(), true)
          .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "ECLIPSE_STATE", createParameterLayout())
{
}

EclipseAudioProcessor::APVTS::ParameterLayout EclipseAudioProcessor::createParameterLayout()
{
    APVTS::ParameterLayout layout;
    const auto percent = juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f);
    layout.add(std::make_unique<juce::AudioParameterFloat>("blend", "Blend", percent, 0.32f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("space", "Spectral Space", percent, 0.58f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("echo", "Ghost Echo", percent, 0.36f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("orbit", "Orbit", percent, 0.22f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("void", "Infinite Void", percent, 0.18f));
    layout.add(std::make_unique<juce::AudioParameterFloat>("texture", "Texture", percent, 0.25f));
    return layout;
}

void EclipseAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    engine.prepare(sampleRate, samplesPerBlock, getTotalNumOutputChannels());
}

void EclipseAudioProcessor::releaseResources()
{
    engine.reset();
}

bool EclipseAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& input = layouts.getMainInputChannelSet();
    const auto& output = layouts.getMainOutputChannelSet();
    return input == output && (output == juce::AudioChannelSet::mono()
                               || output == juce::AudioChannelSet::stereo());
}

void EclipseAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const auto get = [this](const char* id) {
        return parameters.getRawParameterValue(id)->load(std::memory_order_relaxed);
    };

    SpatialEchoEngine::Parameters p;
    p.blend = get("blend");
    p.space = get("space");
    p.echo = get("echo");
    p.orbit = get("orbit");
    p.voidAmount = get("void");
    p.texture = get("texture");
    engine.process(buffer, p);
}

juce::AudioProcessorEditor* EclipseAudioProcessor::createEditor()
{
    return new EclipseAudioProcessorEditor(*this);
}

void EclipseAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    if (auto state = parameters.copyState(); auto xml = state.createXml())
        copyXmlToBinary(*xml, destData);
}

void EclipseAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary(data, sizeInBytes))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new EclipseAudioProcessor();
}
