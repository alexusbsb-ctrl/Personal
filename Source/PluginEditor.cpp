#include "PluginEditor.h"
#include "BinaryData.h"
namespace {const juce::Colour bg(0xff141716), panel(0xff1c201f), ink(0xffeef1eb), muted(0xff8b9690), mint(0xff93d9b5);}
BassEditor::BassEditor(BassProcessor& p):AudioProcessorEditor(p),processor(p),piano(p.keyboard,juce::MidiKeyboardComponent::horizontalKeyboard) {
    theme.setColour(juce::Slider::rotarySliderFillColourId,mint);theme.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colour(0xff343b37));
    theme.setColour(juce::Slider::thumbColourId,ink);theme.setColour(juce::Slider::textBoxTextColourId,ink);
    theme.setColour(juce::Slider::textBoxOutlineColourId,juce::Colours::transparentBlack);
    theme.setColour(juce::ComboBox::backgroundColourId,panel);theme.setColour(juce::ComboBox::textColourId,ink);theme.setColour(juce::ComboBox::outlineColourId,juce::Colour(0xff343b37));
    setLookAndFeel(&theme);
    bass=juce::ImageCache::getFromMemory(BinaryData::bassstudio_png,BinaryData::bassstudio_pngSize);
    for(int i=0;i<p.getNumPrograms();++i)preset.addItem(p.getProgramName(i),i+1);
    preset.setSelectedId(p.getCurrentProgram()+1,juce::dontSendNotification);
    preset.onChange=[this]{processor.setCurrentProgram(preset.getSelectedId()-1);};addAndMakeVisible(preset);
    technique.addItemList({"Fingerstyle","Palheta","Slap","Abafado"},1);addAndMakeVisible(technique);
    techniqueAttachment=std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.state,"technique",technique);
    const char* ids[]={"position","brightness","decay","pickup","body","output"};
    const char* names[]={"POSICAO","BRILHO","SUSTAIN","CAPTADOR","CORPO","SAIDA"};
    for(size_t i=0;i<knobs.size();++i) {auto& k=knobs[i];k.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);k.setTextBoxStyle(juce::Slider::TextBoxBelow,false,80,20);k.setDoubleClickReturnValue(true,i==5?-6.0:double(p.state.getRawParameterValue(ids[i])->load()));addAndMakeVisible(k);
        labels[i].setText(names[i],juce::dontSendNotification);labels[i].setJustificationType(juce::Justification::centred);labels[i].setColour(juce::Label::textColourId,muted);addAndMakeVisible(labels[i]);
        attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(p.state,ids[i],k)); }
    piano.setAvailableRange(28,67);piano.setLowestVisibleKey(28);piano.setKeyWidth(28);piano.setColour(juce::MidiKeyboardComponent::keyDownOverlayColourId,mint.withAlpha(.6f));addAndMakeVisible(piano);
    // Leave space for the standalone title/menu bars and the Windows taskbar
    // on a 1366 x 768 notebook, including at 125% display scaling.
    setResizable(true,true);setResizeLimits(760,460,1440,1000);
    setSize(960,540);startTimerHz(25);
}
BassEditor::~BassEditor(){stopTimer();setLookAndFeel(nullptr);}
void BassEditor::paint(juce::Graphics& g){
    const float w=float(getWidth()),h=float(getHeight());g.fillAll(bg);
    g.setColour(ink);g.setFont(juce::FontOptions(29.0f,juce::Font::bold));g.drawText("resonanz bass",30,20,260,40,juce::Justification::left);
    g.setColour(muted);g.setFont(juce::FontOptions(11.0f));g.drawText("PHYSICAL MODELING / ELECTRIC BASS",31,60,380,20,juce::Justification::left);
    const int controlsTop=getHeight()-220;
    g.setColour(panel);g.fillRect(0,controlsTop,getWidth(),220);
    g.setColour(muted);g.drawText("MODELO DE CORDA / 12 VOZES",30,94,350,20,juce::Justification::left);
    g.drawText("EXCITACAO",30,controlsTop+12,190,20,juce::Justification::left);
    g.drawText("RESSONANCIA",int(w/2+20),controlsTop+12,190,20,juce::Justification::left);
    // The technique selector occupies a left rail; the image never overlaps it.
    g.drawImageWithin(bass,205,100,getWidth()-235,controlsTop-108,juce::RectanglePlacement::centred);
    const auto format=juce::JUCEApplicationBase::isStandaloneApp()?"STANDALONE  /  1.0.0":"VST3  /  1.0.0";
    g.setColour(mint);g.drawText(format,int(w-230),70,200,20,juce::Justification::right);
    g.setColour(muted);g.drawText("MIDI",30,int(h-28),90,20,juce::Justification::left);
    g.setColour(mint);g.fillRoundedRectangle(w-140,h-25,processor.meter.load()*100,4,2);
}
void BassEditor::resized(){
    int w=getWidth(),h=getHeight();preset.setBounds(w-300,25,270,34);technique.setBounds(30,125,155,30);
    for(size_t i=0;i<knobs.size();++i){int x=int(i)*w/6;labels[i].setBounds(x,h-183,w/6,22);knobs[i].setBounds(x+12,h-161,w/6-24,90);}
    piano.setBounds(30,h-68,w-60,38);
    // Fit the complete E1-G4 range without horizontal scrolling at minimum size.
    piano.setKeyWidth(float(w-60)/24.0f);
}
void BassEditor::timerCallback(){if(preset.getSelectedId()!=processor.getCurrentProgram()+1)preset.setSelectedId(processor.getCurrentProgram()+1,juce::dontSendNotification);repaint();}
