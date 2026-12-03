#include "PluginProcessor.h"
#include "PluginEditor.h"
namespace {
class BassSound : public juce::SynthesiserSound {
public: bool appliesToNote(int) override{return true;} bool appliesToChannel(int) override{return true;}
};
class BassVoice : public juce::SynthesiserVoice {
public:
    explicit BassVoice(juce::AudioProcessorValueTreeState& s): state(s) {}
    bool canPlaySound(juce::SynthesiserSound* s) override{return dynamic_cast<BassSound*>(s)!=nullptr;}
    void startNote(int note,float velocity,juce::SynthesiserSound*,int bend) override {
        midiNote=note; model.prepare(getSampleRate());
        StringModel::Parameters p;
        p.decay=value("decay"); p.brightness=value("brightness"); p.position=value("position");
        p.pickup=value("pickup"); p.body=value("body"); p.technique=int(value("technique"));
        frequency=juce::MidiMessage::getMidiNoteInHertz(note);
        model.pluck(frequency*std::pow(2.0,(bend-8192)/8192.0*2.0/12.0),velocity,p);
    }
    void stopNote(float,bool tail) override { if(tail) model.noteOff(); else {model.reset();clearCurrentNote();} }
    void pitchWheelMoved(int bend) override {model.setFrequency(frequency*std::pow(2.0,(bend-8192)/8192.0*2.0/12.0));}
    void controllerMoved(int,int) override {}
    void renderNextBlock(juce::AudioBuffer<float>& out,int start,int count) override {
        if(!isVoiceActive()) return;
        for(int i=0;i<count;++i) {float s=model.tick(); for(int c=0;c<out.getNumChannels();++c) out.addSample(c,start+i,s);}
        if(!model.isActive()) clearCurrentNote();
    }
private:
    float value(const char* id) const {return state.getRawParameterValue(id)->load();}
    juce::AudioProcessorValueTreeState& state; StringModel model; double frequency=110; int midiNote=0;
};
}
juce::AudioProcessorValueTreeState::ParameterLayout BassProcessor::layout() {
    juce::AudioProcessorValueTreeState::ParameterLayout p;
    auto add=[&](const char* id,const char* name,float def){p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{id,1},name,juce::NormalisableRange<float>(0,1,0.001f),def));};
    add("decay","Sustain",0.65f);add("brightness","Brilho",0.6f);add("position","Posicao",0.22f);
    add("pickup","Captador",0.65f);add("body","Corpo",0.4f);
    p.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"output",1},"Saida",juce::NormalisableRange<float>(-36,6,0.1f),-6));
    p.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"technique",1},"Tecnica",juce::StringArray{"Fingerstyle","Palheta","Slap","Abafado"},0));
    return p;
}
BassProcessor::BassProcessor(): AudioProcessor(BusesProperties().withOutput("Output",juce::AudioChannelSet::stereo(),true)),state(*this,nullptr,"Parameters",layout()) {
    for(int i=0;i<12;++i) synth.addVoice(new BassVoice(state)); synth.addSound(new BassSound());
}
void BassProcessor::prepareToPlay(double rate,int) {synth.setCurrentPlaybackSampleRate(rate);keyboard.reset();}
bool BassProcessor::isBusesLayoutSupported(const BusesLayout& l) const {return l.getMainOutputChannelSet()==juce::AudioChannelSet::mono()||l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo();}
void BassProcessor::processBlock(juce::AudioBuffer<float>& out,juce::MidiBuffer& midi) {
    juce::ScopedNoDenormals guard; out.clear(); keyboard.processNextMidiBuffer(midi,0,out.getNumSamples(),true);
    synth.renderNextBlock(out,midi,0,out.getNumSamples());
    float gain=juce::Decibels::decibelsToGain(state.getRawParameterValue("output")->load());
    for(int c=0;c<out.getNumChannels();++c) for(int i=0;i<out.getNumSamples();++i) out.setSample(c,i,std::tanh(out.getSample(c,i)*gain));
    meter.store(out.getNumSamples()>0?out.getMagnitude(0,out.getNumSamples()):0);
}
const juce::String BassProcessor::getProgramName(int i) {return juce::StringArray{"Studio Finger","Vintage Warm","Modern Slap","Muted Pocket"}[juce::jlimit(0,3,i)];}
void BassProcessor::setCurrentProgram(int i) {
    program=juce::jlimit(0,3,i);
    const float settings[4][6]={{.65f,.6f,.22f,.65f,.4f,0},{.8f,.3f,.3f,.3f,.7f,0},{.55f,.9f,.12f,.8f,.3f,2},{.2f,.35f,.25f,.5f,.6f,3}};
    const char* ids[]={"decay","brightness","position","pickup","body","technique"};
    for(int k=0;k<6;++k) if(auto* p=state.getParameter(ids[k])) {p->beginChangeGesture();p->setValueNotifyingHost(p->convertTo0to1(settings[program][k]));p->endChangeGesture();}
}
void BassProcessor::getStateInformation(juce::MemoryBlock& data) {auto tree=state.copyState();tree.setProperty("program",program,nullptr);if(auto xml=tree.createXml())copyXmlToBinary(*xml,data);}
void BassProcessor::setStateInformation(const void* data,int size) {if(auto xml=getXmlFromBinary(data,size))if(xml->hasTagName(state.state.getType())) {auto tree=juce::ValueTree::fromXml(*xml);program=juce::jlimit(0,3,int(tree.getProperty("program",0)));state.replaceState(tree);}}
juce::AudioProcessorEditor* BassProcessor::createEditor(){return new BassEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new BassProcessor();}
