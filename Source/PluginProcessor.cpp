#include "PluginProcessor.h"
#include "PluginEditor.h"

PhysisPianoProcessor::PhysisPianoProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "PARAMS", createLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout PhysisPianoProcessor::createLayout() {
    using P = juce::AudioParameterFloat;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> v;
    auto add = [&](const char* id, const char* name, float lo, float hi, float def) {
        v.push_back(std::make_unique<P>(juce::ParameterID { id, 1 }, name, lo, hi, def));
    };
    add("hardness", "Hammer Hardness", 0.0f, 1.0f, 0.6f);
    add("decay", "String Decay", 0.2f, 2.0f, 1.0f);
    add("unison", "Unison Detune", 0.0f, 2.0f, 0.5f);
    add("position", "Strike Position", 0.05f, 0.3f, 0.12f);
    add("stiffness", "String Stiffness", 0.0f, 1.5f, 1.0f);
    add("body", "Soundboard", 0.0f, 1.5f, 0.6f);
    add("room", "Room", 0.0f, 1.0f, 0.3f);
    add("volume", "Volume", 0.0f, 1.5f, 0.8f);
    return { v.begin(), v.end() };
}

void PhysisPianoProcessor::prepareToPlay(double sr, int) { engine.prepare(sr); keyboardState.reset(); }

void PhysisPianoProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals noDenormals;
    keyboardState.processNextMidiBuffer(midi, 0, buffer.getNumSamples(), true);
    auto get = [&](const char* id) { return apvts.getRawParameterValue(id)->load(); };
    engine.setParams({ get("hardness"), get("decay"), get("unison"), get("position"),
                       get("stiffness"), get("body"), get("room"), get("volume") });
    float* L = buffer.getWritePointer(0);
    float* R = buffer.getWritePointer(1);
    int pos = 0;
    for (const auto meta : midi) {
        const auto m = meta.getMessage();
        const int t = std::clamp(meta.samplePosition, pos, buffer.getNumSamples());
        if (t > pos) { engine.render(L + pos, R + pos, t - pos); pos = t; }
        if (m.isNoteOn()) engine.noteOn(m.getNoteNumber(), m.getFloatVelocity());
        else if (m.isNoteOff()) engine.noteOff(m.getNoteNumber());
        else if (m.isSustainPedalOn()) engine.setSustain(true);
        else if (m.isSustainPedalOff()) engine.setSustain(false);
        else if (m.isAllNotesOff() || m.isAllSoundOff()) engine.allNotesOff();
    }
    if (pos < buffer.getNumSamples()) engine.render(L + pos, R + pos, buffer.getNumSamples() - pos);
}

juce::AudioProcessorEditor* PhysisPianoProcessor::createEditor() { return new PhysisPianoEditor(*this); }

void PhysisPianoProcessor::getStateInformation(juce::MemoryBlock& dest) {
    if (auto xml = apvts.copyState().createXml()) copyXmlToBinary(*xml, dest);
}
void PhysisPianoProcessor::setStateInformation(const void* data, int size) {
    if (auto xml = getXmlFromBinary(data, size)) apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PhysisPianoProcessor(); }
