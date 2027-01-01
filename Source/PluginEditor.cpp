#include "PluginEditor.h"

namespace
{
    const juce::Colour background  { 0xff10111a };
    const juce::Colour panel       { 0xff1a1c2b };
    const juce::Colour purple      { 0xffa56bff };
    const juce::Colour blue        { 0xff54c8ff };
    const juce::Colour textColour  { 0xfff2f0ff };
    const juce::Colour muted       { 0xff9294aa };
}

HEFNERTUNEAudioProcessorEditor::HEFNERTUNEAudioProcessorEditor (HEFNERTUNEAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (760, 470);

    titleLabel.setText ("HEFNERTUNE", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (30.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, textColour);
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText ("HEFNER AUDIO  /  VOCAL PITCH WORKSTATION", juce::dontSendNotification);
    subtitleLabel.setFont (juce::Font (juce::FontOptions (11.0f)));
    subtitleLabel.setColour (juce::Label::textColourId, blue);
    addAndMakeVisible (subtitleLabel);

    styleSlider (retuneSlider);
    styleSlider (humanizeSlider);
    styleSlider (formantSlider);
    styleSlider (mixSlider);

    styleLabel (retuneLabel, "RETUNE SPEED");
    styleLabel (humanizeLabel, "HUMANIZE");
    styleLabel (formantLabel, "FORMANT");
    styleLabel (mixLabel, "MIX");
    styleLabel (scaleLabel, "KEY / SCALE");

    scaleBox.addItemList ({ "Chromatic", "Major", "Minor" }, 1);
    scaleBox.setColour (juce::ComboBox::backgroundColourId, panel);
    scaleBox.setColour (juce::ComboBox::textColourId, textColour);
    scaleBox.setColour (juce::ComboBox::outlineColourId, purple);
    addAndMakeVisible (scaleBox);

    auto& state = processor.parameters;
    retuneAttachment = std::make_unique<SliderAttachment> (state, "retune", retuneSlider);
    humanizeAttachment = std::make_unique<SliderAttachment> (state, "humanize", humanizeSlider);
    formantAttachment = std::make_unique<SliderAttachment> (state, "formant", formantSlider);
    mixAttachment = std::make_unique<SliderAttachment> (state, "mix", mixSlider);
    scaleAttachment = std::make_unique<ComboAttachment> (state, "scale", scaleBox);
}

void HEFNERTUNEAudioProcessorEditor::styleSlider (juce::Slider& slider)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 24);
    slider.setColour (juce::Slider::rotarySliderFillColourId, purple);
    slider.setColour (juce::Slider::rotarySliderOutlineColourId, 0xff393b50);
    slider.setColour (juce::Slider::thumbColourId, blue);
    slider.setColour (juce::Slider::textBoxTextColourId, textColour);
    slider.setColour (juce::Slider::textBoxBackgroundColourId, panel);
    slider.setColour (juce::Slider::textBoxOutlineColourId, panel);
    addAndMakeVisible (slider);
}

void HEFNERTUNEAudioProcessorEditor::styleLabel (juce::Label& label, const juce::String& name)
{
    label.setText (name, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    label.setColour (juce::Label::textColourId, muted);
    addAndMakeVisible (label);
}

void HEFNERTUNEAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);

    g.setColour (purple.withAlpha (0.12f));
    g.fillEllipse (getWidth() - 210.0f, -125.0f, 330.0f, 270.0f);

    g.setColour (panel);
    g.fillRoundedRectangle (24.0f, 112.0f, 712.0f, 270.0f, 18.0f);

    g.setColour (purple.withAlpha (0.7f));
    g.drawRoundedRectangle (24.0f, 112.0f, 712.0f, 270.0f, 18.0f, 1.2f);

    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (10.0f)));
    g.drawText ("ALPHA 0.1  •  PITCH ENGINE IN DEVELOPMENT",
                28, 420, getWidth() - 56, 18, juce::Justification::centred);
}

void HEFNERTUNEAudioProcessorEditor::resized()
{
    titleLabel.setBounds (28, 20, 360, 42);
    subtitleLabel.setBounds (31, 64, 420, 20);

    const int top = 145;
    const int width = 145;
    const int gap = 24;
    const int start = 43;

    juce::Slider* sliders[] = { &retuneSlider, &humanizeSlider, &formantSlider, &mixSlider };
    juce::Label* labels[] = { &retuneLabel, &humanizeLabel, &formantLabel, &mixLabel };

    for (int i = 0; i < 4; ++i)
    {
        const int x = start + i * (width + gap);
        labels[i]->setBounds (x, top, width, 24);
        sliders[i]->setBounds (x + 5, top + 25, width - 10, 175);
    }

    scaleLabel.setBounds (540, 395, 180, 20);
    scaleBox.setBounds (540, 415, 180, 28);
}
