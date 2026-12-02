#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class EclipseAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit EclipseAudioProcessorEditor(EclipseAudioProcessor&);
    ~EclipseAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    EclipseAudioProcessor& audioProcessor;
    juce::Label title;
    juce::Label subtitle;
    juce::OwnedArray<juce::Slider> knobs;
    juce::OwnedArray<juce::Label> labels;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EclipseAudioProcessorEditor)
};
