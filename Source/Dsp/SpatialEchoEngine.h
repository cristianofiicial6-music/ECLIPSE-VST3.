#pragma once

#include <JuceHeader.h>

class SpatialEchoEngine
{
public:
    struct Parameters
    {
        float blend = 0.32f;
        float space = 0.58f;
        float echo = 0.36f;
        float orbit = 0.22f;
        float voidAmount = 0.18f;
        float texture = 0.25f;
    };

    void prepare(double sampleRate, int maximumBlockSize, int channels);
    void reset();
    void process(juce::AudioBuffer<float>& buffer, const Parameters& parameters);

private:
    juce::AudioBuffer<float> delayBuffer;
    double currentSampleRate = 44100.0;
    int writePosition = 0;
    float lowStateL = 0.0f, lowStateR = 0.0f;
    juce::SmoothedValue<float> blendSmoother;
    juce::SmoothedValue<float> feedbackSmoother;
    juce::SmoothedValue<float> orbitSmoother;
    juce::Random random;
};
