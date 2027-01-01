#pragma once

#include "PluginProcessor.h"

class HEFNERTUNEAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit HEFNERTUNEAudioProcessorEditor (HEFNERTUNEAudioProcessor&);
    ~HEFNERTUNEAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    HEFNERTUNEAudioProcessor& processor;

    juce::Slider retuneSlider, humanizeSlider, formantSlider, mixSlider;
    juce::ComboBox scaleBox;
    juce::Label titleLabel, subtitleLabel, retuneLabel, humanizeLabel,
                formantLabel, mixLabel, scaleLabel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    std::unique_ptr<SliderAttachment> retuneAttachment, humanizeAttachment,
                                      formantAttachment, mixAttachment;
    std::unique_ptr<ComboAttachment> scaleAttachment;

    void styleSlider (juce::Slider&);
    void styleLabel (juce::Label&, const juce::String&);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HEFNERTUNEAudioProcessorEditor)
};
