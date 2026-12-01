#pragma once
// Physis Piano — physical-modelling engine (no samples).
// Strings: digital waveguides with loss filter, dispersion allpass chain (inharmonicity)
// and fractional-delay tuning. Hammer: nonlinear felt force pulse (Hunt-Crossley-like
// shape, hardness grows with velocity) filtered by strike-position comb. Unison: 1-3
// detuned strings per key. Soundboard: modal resonator bank. Room: Schroeder reverb.
#include <array>
#include <vector>
#include <memory>
#include <cmath>
#include <random>

namespace physis {

struct Params {
    float hardness = 0.6f, decay = 1.0f, unison = 0.5f, position = 0.12f;
    float stiffness = 1.0f, body = 0.6f, room = 0.3f, volume = 0.8f;
};

class Waveguide {
public:
    void init(double sr, double f, int note, const Params& p);
    void setDecay(const Params& p, bool damped);
    float tick(float in) noexcept;
    double period() const noexcept { return N; }
private:
    std::vector<float> buf; int ptr = 0, D = 2;
    double N = 0, f0 = 0; int note = 60;
    float a = 0, g = 1, disp = 0, eta = 0;
    float lp = 0, d1x = 0, d1y = 0, d2x = 0, d2y = 0, tx = 0, ty = 0;
};

class Voice {
public:
    void start(double sr, int note, float velocity, const Params& p, std::mt19937& rng);
    void release(const Params& p, bool sustain);
    void damp(const Params& p);
    void tick(float& l, float& r, float& mono) noexcept;
    bool active = false, released = false;
    int note = -1; long age = 0;
private:
    std::array<Waveguide, 3> strings; int nStrings = 1;
    std::vector<float> excitation; size_t ei = 0;
    float pan = 0.5f; int quiet = 0;
};

class Biquad {
public:
    void bandpass(double sr, double f, double q, double gain);
    float tick(float x) noexcept;
private:
    float b0 = 0, b2 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;
};

class Comb { public: void init(int n, float fb); float tick(float x) noexcept;
    private: std::vector<float> b; int i = 0; float fb = 0.8f, lp = 0; };
class Allpass { public: void init(int n); float tick(float x) noexcept;
    private: std::vector<float> b; int i = 0; };

class PianoEngine {
public:
    static constexpr int maxVoices = 48;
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
    std::array<Biquad, 5> board;
    std::array<Comb, 4> combL, combR; std::array<Allpass, 2> apL, apR;
    std::mt19937 rng { 1234 };
};

} // namespace physis
