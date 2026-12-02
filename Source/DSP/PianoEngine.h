#pragma once
// Physis Piano — physical-modelling engine (no samples), v3 timbre.
// Reference targets taken from multisampled concert grands (e.g. Salamander / Steinway D
// recordings) and piano-acoustics literature:
//  - double decay + beating (strings & polarisations with different losses, slightly detuned)
//  - inharmonicity via 2-4 stage dispersion allpass cascade (more stages in the bass)
//  - velocity-dependent hammer brightness (felt nonlinearity + contact time + lowpass)
//  - phantom partials (weak quadratic string nonlinearity, grows with velocity)
//  - hammer/key "knock" feeding the soundboard, damper/release noise
//  - 14-mode soundboard, sympathetic string resonance (stronger with pedal down)
//  - early reflections + Freeverb-style stereo hall, soft output limiter
#include <array>
#include <vector>
#include <cmath>
#include <random>
#include <cstdint>

namespace physis {

struct Params {
    float hardness = 0.6f, decay = 1.0f, unison = 0.5f, position = 0.12f;
    float stiffness = 1.0f, body = 0.6f, room = 0.3f, volume = 0.8f;
};

class Waveguide {
public:
    void init(double sr, double f, int note, const Params& p, float decayMul = 1.0f);
    void setDecay(const Params& p, bool damped);
    float tick(float in) noexcept;
    double period() const noexcept { return N; }
private:
    std::vector<float> buf; int ptr = 0, D = 2, nDisp = 2;
    double N = 0, f0 = 0; int note = 60; float decayMul = 1.0f;
    float a = 0, g = 1, disp = 0, eta = 0, lp = 0, tx = 0, ty = 0;
    std::array<float, 4> dx {}, dy {};
};

struct Rand { uint32_t s = 22222; float next() noexcept { s = s * 1664525u + 1013904223u; return float(int32_t(s)) * (1.0f / 2147483648.0f); } };

class Voice {
public:
    void start(double sr, int note, float velocity, const Params& p, std::mt19937& rng);
    void release(const Params& p, bool sustain);
    void damp(const Params& p);
    void tick(float& l, float& r, float& mono, float& board) noexcept;
    bool active = false, released = false;
    int note = -1; long age = 0;
private:
    std::array<Waveguide, 3> strings; std::array<float, 3> sGain {}; int nStrings = 1;
    std::vector<float> excitation; size_t ei = 0;
    float pan = 0.5f, vel = 0.5f; int quiet = 0; double sr = 48000;
    float exLp = 0, exA = 0;                         // hammer brightness lowpass
    float nlX = 0, nlY = 0, nlAmt = 0;                // phantom partials (DC-blocked)
    int knockN = 0, knockLen = 1; float knockAmp = 0, knockLp = 0, knockA = 0;
    int relN = 0, relLen = 1; float relAmp = 0, relLp = 0;
    bool dampedOnce = false; Rand rnd;
};

class Biquad {
public:
    void bandpass(double sr, double f, double q, double gain);
    float tick(float x) noexcept;
private:
    float b0 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
};

class Comb { public: void init(int n, float fb, float damp); float tick(float x) noexcept;
    private: std::vector<float> b; int i = 0; float fb = 0.84f, d = 0.25f, lp = 0; };
class Allpass { public: void init(int n); float tick(float x) noexcept;
    private: std::vector<float> b; int i = 0; };

class PianoEngine {
public:
    static constexpr int maxVoices = 64;
    static constexpr int nRes = 24;
    void prepare(double sampleRate);
    void setParams(const Params& p) { params = p; }
    void noteOn(int note, float velocity);
    void noteOff(int note);
    void setSustain(bool on);
    void allNotesOff();
    void render(float* left, float* right, int numSamples) noexcept;
private:
    double sr = 48000.0; Params params; bool sustain = false;
    std::array<Voice, maxVoices> voices;
    std::array<Biquad, 14> board;
    std::array<Waveguide, nRes> res;                  // sympathetic strings
    std::array<Comb, 8> combL, combR; std::array<Allpass, 4> apL, apR;
    std::vector<float> pre; int preI = 0;             // pre-delay / early reflections
    std::array<int, 6> erTapL {}, erTapR {};
    float dcXL = 0, dcYL = 0, dcXR = 0, dcYR = 0;
    std::mt19937 rng { 1234 };
};

} // namespace physis
