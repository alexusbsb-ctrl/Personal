#include "PluginEditor.h"

static const juce::Colour ebony { 0xff14110f }, brass { 0xffc9a227 }, ivory { 0xfff3ead8 };

PhysisPianoEditor::PhysisPianoEditor(PhysisPianoProcessor& p)
    : AudioProcessorEditor(p), proc(p),
      keyboard(p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard) {
    const char* ids[8] = { "hardness","decay","unison","position","stiffness","body","room","volume" };
    const char* names[8] = { "Martelo","Decaimento","Unissono","Ponto","Rigidez","Tampo","Sala","Volume" };
    for (size_t i = 0; i < knobs.size(); ++i) {
        auto& k = knobs[i];
        k.slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        k.slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 18);
        k.slider.setColour(juce::Slider::rotarySliderFillColourId, brass);
        k.slider.setColour(juce::Slider::thumbColourId, ivory);
        k.label.setText(names[i], juce::dontSendNotification);
        k.label.setJustificationType(juce::Justification::centred);
        k.label.setColour(juce::Label::textColourId, ivory);
        addAndMakeVisible(k.slider); addAndMakeVisible(k.label);
        k.att = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts, ids[i], k.slider);
    }
    keyboard.setAvailableRange(21, 108);
    addAndMakeVisible(keyboard);
    setSize(980, 360);
}

void PhysisPianoEditor::paint(juce::Graphics& g) {
    g.fillAll(ebony);
    g.setColour(brass);
    g.setFont(juce::FontOptions(26.0f, juce::Font::bold));
    g.drawText("PHYSIS PIANO", 24, 12, 400, 32, juce::Justification::left);
    g.setColour(ivory.withAlpha(0.6f));
    g.setFont(juce::FontOptions(13.0f));
    g.drawText("Modelagem fisica - sem samples", 24, 42, 400, 18, juce::Justification::left);
}

void PhysisPianoEditor::resized() {
    auto area = getLocalBounds().reduced(16);
    area.removeFromTop(56);
    keyboard.setBounds(area.removeFromBottom(130));
    area.removeFromBottom(10);
    const int w = area.getWidth() / int(knobs.size());
    for (auto& k : knobs) {
        auto c = area.removeFromLeft(w);
        k.label.setBounds(c.removeFromTop(18));
        k.slider.setBounds(c);
    }
}
