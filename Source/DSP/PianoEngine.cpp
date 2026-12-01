#include "PianoEngine.h"
#include <algorithm>

namespace physis {
static constexpr double kPi = 3.14159265358979323846;

void Waveguide::init(double sr, double f, int n, const Params& p) {
    f0 = f; note = n;
    const double x = (n - 21) / 87.0;
    disp = float(-(0.42 - 0.3 * x) * p.stiffness);          // stiffness -> inharmonicity
    a = float(std::max(0.04, 0.32 - 0.26 * x));              // frequency-dependent loss
    N = sr / f;
    const double lpDelay = a / (1.0 - a);
    const double dDelay = 2.0 * (1.0 - disp) / (1.0 + disp);
    const double rest = N - lpDelay - dDelay;
    D = int(std::floor(rest - 0.1)); double frac = rest - D;
    if (D < 2) { D = 2; frac = 0.5; }
    eta = float((1.0 - frac) / (1.0 + frac));                // fractional tuning allpass
    buf.assign(size_t(D) + 2, 0.0f); ptr = 0;
    lp = d1x = d1y = d2x = d2y = tx = ty = 0.0f;
    setDecay(p, false);
}

void Waveguide::setDecay(const Params& p, bool damped) {
    double t60 = p.decay * 18.0 * std::exp(-0.036 * (note - 21)) + 0.35;
    if (damped && note < 90) t60 = 0.12 + 0.002 * (108 - note); // top keys have no dampers
    g = float(std::pow(10.0, -3.0 / (t60 * f0)));
}

float Waveguide::tick(float in) noexcept {
    const float out = buf[size_t(ptr)];
    lp = (1.0f - a) * out + a * lp;
    float s = lp * g, y;
    y = disp * s + d1x - disp * d1y; d1x = s; d1y = y; s = y;
    y = disp * s + d2x - disp * d2y; d2x = s; d2y = y; s = y;
    y = eta * s + tx - eta * ty; tx = s; ty = y;
    buf[size_t(ptr)] = y + in;
    if (++ptr >= D) ptr = 0;
    return out;
}

void Voice::start(double sr, int n, float vel, const Params& p, std::mt19937& rng) {
    note = n; active = true; released = false; age = 0; quiet = 0;
    const double f0 = 440.0 * std::pow(2.0, (n - 69) / 12.0);
    nStrings = n < 32 ? 1 : n < 48 ? 2 : 3;
    const double det = p.unison * 0.0012;
    for (int i = 0; i < nStrings; ++i) {
        const double off = nStrings == 1 ? 0.0 : (i - (nStrings - 1) / 2.0) * det;
        strings[size_t(i)].init(sr, f0 * (1.0 + off), n, p);
    }
    const double x = (n - 21) / 87.0;
    const double hard = std::min(1.0, p.hardness * (0.35 + 0.75 * std::pow(vel, 0.8)));
    const double width = (0.0045 - 0.0038 * x) * (1.25 - 0.85 * hard);   // felt contact time
    const int M = std::max(4, int(std::lround(sr * width)));
    const int P = std::max(1, int(std::lround(p.position * strings[0].period())));
    const double expo = 1.0 + 3.0 * hard;                                 // felt nonlinearity
    const double amp = std::pow(vel, 1.6) * 0.5 / nStrings;
    excitation.assign(size_t(M + P), 0.0f);
    for (int i = 0; i < M; ++i) {
        const float v = float(std::pow(std::sin(kPi * i / M), expo) * amp);
        excitation[size_t(i)] += v; excitation[size_t(i + P)] -= v;     // strike-position comb
    }
    std::uniform_real_distribution<float> noise(-1.0f, 1.0f);
    const int nn = std::min(M + P, 256);
    for (int i = 0; i < nn; ++i)
        excitation[size_t(i)] += noise(rng) * float(amp * 0.04 * hard) * (1.0f - float(i) / 256.0f);
    ei = 0; pan = float(0.25 + 0.5 * x);
}

void Voice::release(const Params& p, bool sus) { released = true; if (!sus) damp(p); }
void Voice::damp(const Params& p) { for (int i = 0; i < nStrings; ++i) strings[size_t(i)].setDecay(p, true); }

void Voice::tick(float& l, float& r, float& mono) noexcept {
    const float in = ei < excitation.size() ? excitation[ei++] : 0.0f;
    float sum = 0.0f;
    for (int i = 0; i < nStrings; ++i) sum += strings[size_t(i)].tick(in);
    ++age;
    quiet = std::abs(sum) < 2e-5f ? quiet + 1 : 0;
    if (age > 4000 && quiet > 3000) active = false;
    mono += sum; l += sum * (1.0f - pan); r += sum * pan;
}

void Biquad::bandpass(double sr, double f, double q, double gain) {
    const double w = 2 * kPi * f / sr, al = std::sin(w) / (2 * q), a0 = 1 + al;
    b0 = float(al / a0 * gain); b2 = -b0; a1 = float(-2 * std::cos(w) / a0); a2 = float((1 - al) / a0);
    x1 = x2 = y1 = y2 = 0;
}
float Biquad::tick(float x) noexcept {
    const float y = b0 * x + b2 * x2 - a1 * y1 - a2 * y2;
    x2 = x1; x1 = x; y2 = y1; y1 = y; return y;
}
void Comb::init(int n, float f) { b.assign(size_t(n), 0.0f); i = 0; fb = f; lp = 0; }
float Comb::tick(float x) noexcept {
    const float o = b[size_t(i)]; lp = o * 0.7f + lp * 0.3f;
    b[size_t(i)] = x + lp * fb; i = (i + 1) % int(b.size()); return o;
}
void Allpass::init(int n) { b.assign(size_t(n), 0.0f); i = 0; }
float Allpass::tick(float x) noexcept {
    const float o = b[size_t(i)]; const float y = -x + o;
    b[size_t(i)] = x + o * 0.5f; i = (i + 1) % int(b.size()); return y;
}

void PianoEngine::prepare(double sampleRate) {
    sr = sampleRate;
    const double modes[5][3] = {{95,2.5,0.5},{210,3,0.45},{480,3,0.35},{1150,2.5,0.25},{2600,2,0.15}};
    for (size_t i = 0; i < board.size(); ++i) board[i].bandpass(sr, modes[i][0], modes[i][1], modes[i][2]);
    const double k = sr / 44100.0;
    const int cl[4] = {1116,1188,1277,1356}, cr[4] = {1139,1211,1300,1379};
    for (size_t i = 0; i < 4; ++i) { combL[i].init(int(cl[i]*k), 0.82f); combR[i].init(int(cr[i]*k), 0.82f); }
    apL[0].init(int(556*k)); apL[1].init(int(441*k)); apR[0].init(int(579*k)); apR[1].init(int(464*k));
    allNotesOff();
}

void PianoEngine::noteOn(int note, float vel) {
    for (auto& v : voices) if (v.active && v.note == note && !v.released) v.release(params, false);
    Voice* target = nullptr;
    for (auto& v : voices) if (!v.active) { target = &v; break; }
    if (!target) target = &*std::max_element(voices.begin(), voices.end(),
                                             [](const Voice& a, const Voice& b) { return a.age < b.age; });
    target->start(sr, note, vel, params, rng);
}
void PianoEngine::noteOff(int note) {
    for (auto& v : voices) if (v.active && v.note == note && !v.released) v.release(params, sustain);
}
void PianoEngine::setSustain(bool on) {
    sustain = on;
    if (!on) for (auto& v : voices) if (v.active && v.released) v.damp(params);
}
void PianoEngine::allNotesOff() { for (auto& v : voices) v.active = false; }

void PianoEngine::render(float* L, float* R, int n) noexcept {
    for (int i = 0; i < n; ++i) {
        float l = 0, r = 0, mono = 0;
        for (auto& v : voices) if (v.active) v.tick(l, r, mono);
        float b = 0; for (auto& f : board) b += f.tick(mono);
        l += b * params.body; r += b * params.body;
        const float rin = (l + r) * 0.08f;
        float rl = 0, rr = 0;
        for (auto& c : combL) rl += c.tick(rin);
        for (auto& c : combR) rr += c.tick(rin);
        for (auto& a : apL) rl = a.tick(rl);
        for (auto& a : apR) rr = a.tick(rr);
        L[i] = std::tanh((l + rl * params.room) * params.volume);
        R[i] = std::tanh((r + rr * params.room) * params.volume);
    }
}
} // namespace physis
