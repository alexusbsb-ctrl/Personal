#include "StringModel.h"
#include <iostream>
#include <cstdlib>
#include <vector>
static void require(bool condition,const char* message){if(!condition){std::cerr<<message<<'\n';std::exit(1);}}
int main(){
    for(double rate:{44100.,48000.,96000.}) {
        StringModel m;m.prepare(rate);m.pluck(110,.8f,{});std::vector<float> samples;double power=0;
        for(int i=0;i<int(rate);++i){float s=m.tick();require(std::isfinite(s)&&std::abs(s)<2,"Instabilidade DSP");power+=s*s;samples.push_back(s);}
        require(power>0.01,"Saida silenciosa");
        int expected=int(rate/110);int best=0;double maximum=-1;
        for(int lag=expected-8;lag<=expected+8;++lag){double sum=0;for(int i=int(rate*.2);i<int(rate*.5);++i)sum+=samples[size_t(i)]*samples[size_t(i+lag)];if(sum>maximum){maximum=sum;best=lag;}}
        require(std::abs(rate/best-110)<2,"Afinacao fora da tolerancia");
        m.noteOff();for(int i=0;i<int(rate*2);++i)m.tick();require(!m.isActive(),"Note off nao encerra voz");
        m.pluck(41.203,.9f,{});double low=0;for(int i=0;i<int(rate*.5);++i)low+=std::abs(m.tick());require(low>1,"Corda Mi grave silenciosa");
    }
    std::cout<<"DSP OK: afinacao, estabilidade, sample rates, Mi grave e note off\n";
}
