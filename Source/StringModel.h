#pragma once
#include <array>
#include <algorithm>
#include <cmath>
#include <cstdint>

// Fractional-delay digital waveguide, noise pluck and position-dependent comb.
// Fixed storage: no allocation, locking or file access on the audio thread.
class StringModel {
public:
    struct Parameters { float decay=0.65f, brightness=0.6f, position=0.22f, pickup=0.65f, body=0.4f; int technique=0; };
    void prepare(double rate) { sampleRate=rate; reset(); }
    void reset() { line.fill(0); write=0; age=0; lowpass=allpass=bodyState=energy=0; active=false; released=false; }
    void setFrequency(double hz) { delay=std::clamp(sampleRate / std::max(20.0,hz)-0.5, 2.0, double(capacity-4)); }
    void pluck(double hz, float velocity, Parameters p) {
        reset(); params=p; setFrequency(hz); active=true; gain=std::clamp(velocity,0.0f,1.0f)*0.42f;
        const int length=int(std::ceil(delay));
        std::array<float,capacity> noise{};
        float smooth=0; float mean=0;
        for(int i=0;i<length;++i) { seed ^= seed<<13; seed ^= seed>>17; seed ^= seed<<5; float n=float(seed & 0xffff)/32767.5f-1.0f;
            smooth += (0.12f+0.85f*p.brightness)*(n-smooth); noise[size_t(i)]=smooth; mean+=smooth; }
        mean/=float(length);
        int offset=std::clamp(int(length*p.position),1,length-1);
        for(int i=0;i<length;++i) { float excitation=noise[size_t(i)]-noise[size_t((i+offset)%length)];
            if(p.technique==1) excitation*=1.2f;
            if(p.technique==2) excitation+=0.3f*noise[size_t(i)];
            line[size_t(i)]=(excitation-mean)*gain; }
        write=length%capacity;
    }
    void noteOff() { released=true; }
    bool isActive() const { return active; }
    float tick() {
        if(!active) return 0;
        const float sample=read(delay);
        const float pickupSample=sample-read(std::max(1.0,delay*(0.08+0.32*params.pickup)));
        const float brightness=std::clamp(params.brightness,0.0f,1.0f);
        const float filtered=(0.5f+0.49f*brightness)*sample+(0.5f-0.49f*brightness)*lowpass;
        lowpass=sample;
        // First-order allpass dispersion approximates string stiffness.
        const float a=0.015f; const float dispersed=-a*filtered+allpass; allpass=filtered+a*dispersed;
        const double seconds=0.35+params.decay*8.0;
        float feedback=float(std::pow(0.001,delay/(sampleRate*seconds)));
        if(params.technique==3) feedback*=0.97f;
        if(released) feedback*=float(std::pow(0.001,delay/(sampleRate*0.12)));
        line[size_t(write)]=std::clamp(dispersed*feedback,-2.0f,2.0f); write=(write+1)%capacity;
        bodyState += float(1.0-std::exp(-6.283185307*180.0/sampleRate))*(pickupSample-bodyState);
        float out=pickupSample*(1-0.3f*params.body)+bodyState*params.body;
        energy=energy*0.9995f+out*out*0.0005f;
        if(++age>int(sampleRate*0.2) && energy<1e-10f) active=false;
        return out;
    }
private:
    float read(double distance) const { double pos=double(write)-distance; while(pos<0) pos+=capacity;
        int i=int(pos)%capacity; float frac=float(pos-std::floor(pos)); return line[size_t(i)]*(1-frac)+line[size_t((i+1)%capacity)]*frac; }
    static constexpr int capacity=8192;
    std::array<float,capacity> line{};
    double sampleRate=44100,delay=100;
    float lowpass=0,allpass=0,bodyState=0,energy=0,gain=0;
    int write=0,age=0; bool active=false,released=false; uint32_t seed=0x12345678;
    Parameters params;
};
