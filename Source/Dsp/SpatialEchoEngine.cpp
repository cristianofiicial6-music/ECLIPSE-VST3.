#include "SpatialEchoEngine.h"
#include <cmath>

void SpatialEchoEngine::prepare(double sampleRate, int maximumBlockSize, int channels)
{
    currentSampleRate = sampleRate;
    const auto delaySamples = juce::jmax(1, (int) std::ceil(sampleRate * 2.5));
    delayBuffer.setSize(juce::jmax(2, channels), delaySamples + maximumBlockSize);
    delayBuffer.clear();
    blendSmoother.reset(sampleRate, 0.03);
    feedbackSmoother.reset(sampleRate, 0.05);
    orbitSmoother.reset(sampleRate, 0.08);
    blendSmoother.setCurrentAndTargetValue(0.32f);
    feedbackSmoother.setCurrentAndTargetValue(0.25f);
    orbitSmoother.setCurrentAndTargetValue(0.0f);
    reset();
}

void SpatialEchoEngine::reset()
{
    delayBuffer.clear();
    writePosition = 0;
    lowStateL = lowStateR = 0.0f;
}

void SpatialEchoEngine::process(juce::AudioBuffer<float>& buffer, const Parameters& p)
{
    const int channels = buffer.getNumChannels();
    const int samples = buffer.getNumSamples();
    if (channels == 0 || delayBuffer.getNumSamples() == 0)
        return;

    const float feedbackTarget = juce::jlimit(0.0f, 0.88f,
        0.18f + p.echo * 0.42f + p.voidAmount * 0.27f);
    feedbackSmoother.setTargetValue(feedbackTarget);
    blendSmoother.setTargetValue(juce::jlimit(0.0f, 1.0f, p.blend));
    orbitSmoother.setTargetValue(juce::jlimit(0.0f, 1.0f, p.orbit));

    const int delayLength = juce::jlimit(1, delayBuffer.getNumSamples() - 1,
        (int) (currentSampleRate * (0.19 + 0.31 * p.space)));
    const float damping = juce::jlimit(0.015f, 0.35f, 0.04f + p.texture * 0.22f);
    const float orbitDepth = p.orbit * 0.22f;
    const float twoPi = juce::MathConstants<float>::twoPi;

    for (int i = 0; i < samples; ++i)
    {
        const float blend = blendSmoother.getNextValue();
        const float feedback = feedbackSmoother.getNextValue();
        const float orbit = orbitSmoother.getNextValue();
        const float phase = twoPi * (float) (writePosition / currentSampleRate) * (0.07f + orbit * 0.31f);
        const int offsetL = juce::jlimit(1, delayBuffer.getNumSamples() - 1,
            delayLength + (int) (std::sin(phase) * delayLength * orbitDepth));
        const int offsetR = juce::jlimit(1, delayBuffer.getNumSamples() - 1,
            delayLength + (int) (std::sin(phase + 1.2f) * delayLength * orbitDepth));

        for (int ch = 0; ch < channels; ++ch)
        {
            const float dry = buffer.getSample(ch, i);
            const int offset = ch == 0 ? offsetL : offsetR;
            const int readPosition = (writePosition - offset + delayBuffer.getNumSamples())
                                     % delayBuffer.getNumSamples();
            const float echo = delayBuffer.getSample(ch, readPosition);
            float& lowState = ch == 0 ? lowStateL : lowStateR;
            lowState += damping * (echo - lowState);

            const float input = dry + lowState * feedback;
            delayBuffer.setSample(ch, writePosition, std::tanh(input * (1.0f + p.texture * 1.5f)));
            const float wet = echo * (0.65f + p.space * 0.25f);
            buffer.setSample(ch, i, dry * (1.0f - blend) + wet * blend);
        }

        if (++writePosition >= delayBuffer.getNumSamples())
            writePosition = 0;
    }
}
