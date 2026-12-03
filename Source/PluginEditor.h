#pragma once
#include "PluginProcessor.h"
class BassEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit BassEditor(BassProcessor&);
    ~BassEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    BassProcessor& processor;
    juce::LookAndFeel_V4 theme;
    juce::Image bass;
    juce::MidiKeyboardComponent piano;
    juce::ComboBox preset, technique;
    std::array<juce::Slider,6> knobs;
    std::array<juce::Label,6> labels;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> techniqueAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BassEditor)
};
