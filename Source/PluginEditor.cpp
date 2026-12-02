#include "PluginEditor.h"

EclipseAudioProcessorEditor::EclipseAudioProcessorEditor(EclipseAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(760, 470);
    title.setText("ECLIPSE", juce::dontSendNotification);
    title.setFont(juce::Font(juce::FontOptions(34.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colour(0xfff0efff));
    addAndMakeVisible(title);

    subtitle.setText("SPATIAL ECHO ENGINE     /     EXPERIMENTAL SPACE", juce::dontSendNotification);
    subtitle.setFont(juce::Font(juce::FontOptions(10.0f)));
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xff8583a8));
    addAndMakeVisible(subtitle);

    const std::array<std::pair<const char*, const char*>, 6> controls {{
        { "SPACE", "space" }, { "GHOST ECHO", "echo" }, { "ORBIT", "orbit" },
        { "INFINITE VOID", "void" }, { "TEXTURE", "texture" }, { "BLEND", "blend" }
    }};

    for (const auto& item : controls)
    {
        auto* slider = knobs.add(new juce::Slider());
        slider->setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
        slider->setRange(0.0, 1.0, 0.001);
        slider->setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xff8b69ff));
        slider->setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff29243d));
        slider->setColour(juce::Slider::thumbColourId, juce::Colour(0xff55c8ff));
        slider->setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffd9d5f2));
        slider->setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff171522));
        addAndMakeVisible(slider);
        attachments.push_back(std::make_unique<EclipseAudioProcessor::APVTS::SliderAttachment>(
            audioProcessor.parameters, item.second, *slider));

        auto* label = labels.add(new juce::Label());
        label->setText(item.first, juce::dontSendNotification);
        label->setJustificationType(juce::Justification::centred);
        label->setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
        label->setColour(juce::Label::textColourId, juce::Colour(0xffaaa5c9));
        addAndMakeVisible(label);
    }
}

void EclipseAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0b0a12));
    juce::ColourGradient glow(juce::Colour(0xff29204b), 570.0f, 0.0f,
                              juce::Colour(0xff0b0a12), 160.0f, 470.0f, true);
    g.setGradientFill(glow);
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(1.0f), 18.0f);

    g.setColour(juce::Colour(0xff29243d));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 18.0f, 1.0f);
    g.setColour(juce::Colour(0xff6d55b8).withAlpha(0.45f));
    g.fillRoundedRectangle(juce::Rectangle<float>(28.0f, 104.0f, 704.0f, 1.0f), 0.5f);

    g.setColour(juce::Colour(0xff8b69ff).withAlpha(0.08f));
    g.fillEllipse(530.0f, -105.0f, 310.0f, 310.0f);
}

void EclipseAudioProcessorEditor::resized()
{
    title.setBounds(30, 20, 320, 48);
    subtitle.setBounds(33, 68, 420, 22);

    const int left = 28;
    const int top = 132;
    const int cellWidth = 704 / 3;
    const int cellHeight = 150;
    for (int i = 0; i < knobs.size(); ++i)
    {
        const int row = i / 3;
        const int col = i % 3;
        const int x = left + col * cellWidth;
        const int y = top + row * cellHeight;
        knobs[i]->setBounds(x + 55, y, 120, 112);
        labels[i]->setBounds(x + 15, y + 112, cellWidth - 30, 22);
    }
}
