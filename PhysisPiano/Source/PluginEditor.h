#pragma once
#include "PluginProcessor.h"
#include <juce_audio_utils/juce_audio_utils.h>

class PhysisPianoEditor : public juce::AudioProcessorEditor {
public:
    explicit PhysisPianoEditor(PhysisPianoProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    struct Knob { juce::Slider slider; juce::Label label;
                  std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> att; };
    PhysisPianoProcessor& proc;
    std::array<Knob, 8> knobs;
    juce::MidiKeyboardComponent keyboard;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PhysisPianoEditor)
};
