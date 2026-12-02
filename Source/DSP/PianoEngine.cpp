#include "PianoEngine.h"
#include <algorithm>

namespace physis {
static constexpr double kPi = 3.14159265358979323846;

void Waveguide::init(double sr, double f, int n, const Params& p, float dm) {
    f0 = f; note = n; decayMul = dm;
    const double x = std::clamp((n - 21) / 87.0, 0.0, 1.0);
    nDisp = n < 40 ? 4 : n < 72 ? 3 : 2;                       // bass strings: more dispersion stages
    disp = float(std::clamp(-(0.30 - 0.18 * x) * p.stiffness, -0.9, 0.0));
    a = float(std::max(0.03, 0.30 - 0.27 * x));                // frequency-dependent loss (highs die faster)
    N = sr / f;
    const double lpDelay = a / (1.0 - a);
    const double dDelay = nDisp * (1.0 - disp) / (1.0 + disp);
    const double rest = N - lpDelay - dDelay;
    D = int(std::floor(rest - 0.1)); double frac = rest - D;
    if (D < 2) { D = 2; frac = 0.5; }
    eta = float((1.0 - frac) / (1.0 + frac));
    buf.assign(size_t(D) + 2, 0.0f); ptr = 0;
    lp = tx = ty = 0.0f; dx.fill(0); dy.fill(0);
    setDecay(p, false);
}

void Waveguide::setDecay(const Params& p, bool damped) {
    double t60 = (p.decay * 20.0 * std::exp(-0.038 * (note - 21)) + 0.4) * decayMul;
    if (damped && note < 90) t60 = 0.10 + 0.0025 * (108 - note);   // top keys have no dampers
    g = float(std::pow(10.0, -3.0 / (t60 * f0)));
}

float Waveguide::tick(float in) noexcept {
    const float out = buf[size_t(ptr)];
    lp = (1.0f - a) * out + a * lp;
    float s = lp * g, y;
    for (int k = 0; k < nDisp; ++k) { y = disp * s + dx[size_t(k)] - disp * dy[size_t(k)]; dx[size_t(k)] = s; dy[size_t(k)] = y; s = y; }
    y = eta * s + tx - eta * ty; tx = s; ty = y;
    buf[size_t(ptr)] = y + in;
    if (++ptr >= D) ptr = 0;
    return out;
}

void Voice::start(double srate, int n, float v, const Params& p, std::mt19937& rng) {
    sr = srate; note = n; vel = v; active = true; released = false; dampedOnce = false; age = 0; quiet = 0;
    rnd.s = uint32_t(rng());
    const double f0 = 440.0 * std::pow(2.0, (n - 69) / 12.0);
    const double x = std::clamp((n - 21) / 87.0, 0.0, 1.0);
    // Bass: one string but two polarisations (fast vertical + slow horizontal) -> double decay.
    nStrings = n < 32 ? 2 : n < 48 ? 2 : 3;
    const double det = p.unison * 0.0011;
    static const float decMul[3] = { 1.0f, 0.62f, 0.85f };
    for (int i = 0; i < nStrings; ++i) {
        double off;
        if (n < 32) off = i == 0 ? 0.0 : 0.00025 * (0.5 + p.unison);
        else off = (i - (nStrings - 1) / 2.0) * det * (1.0 + 0.35 * rnd.next());
        const float dm = n < 32 && i == 1 ? 0.3f : decMul[i] * (1.0f + 0.08f * rnd.next());
        strings[size_t(i)].init(sr, f0 * (1.0 + off), n, p, dm);
        sGain[size_t(i)] = n < 32 ? (i == 0 ? 0.75f : 0.6f) : 1.0f / nStrings;
    }
    const double hard = std::min(1.0, p.hardness * (0.3 + 0.8 * std::pow(v, 0.9)));
    const double width = (0.0042 - 0.0036 * x) * (1.3 - 0.9 * hard);       // felt contact time
    const int M = std::max(4, int(std::lround(sr * width)));
    const int P = std::max(1, int(std::lround(p.position * strings[0].period())));
    const double expo = 1.0 + 3.5 * hard;
    const double amp = std::pow(v, 1.5) * 0.55;
    excitation.assign(size_t(M + P), 0.0f);
    for (int i = 0; i < M; ++i) {
        // asymmetric felt pulse: fast compression, slower release (hysteresis)
        const double t = double(i) / M, sh = t < 0.4 ? std::sin(kPi * t / 0.8) : std::sin(kPi * (0.5 + (t - 0.4) / 1.2));
        const float val = float(std::pow(std::max(0.0, sh), expo) * amp);
        excitation[size_t(i)] += val; excitation[size_t(i + P)] -= val;   // strike-position comb
    }
    const int nn = std::min(M + P, 192);
    for (int i = 0; i < nn; ++i)
        excitation[size_t(i)] += rnd.next() * float(amp * 0.03 * hard) * (1.0f - float(i) / 192.0f);
    // brightness: soft hits are much darker (main timbral difference between velocity layers)
    const double fc = std::min(0.45 * sr, (700.0 + 14000.0 * hard * hard) * (0.6 + 0.8 * x) + 3.0 * f0);
    exA = float(std::exp(-2.0 * kPi * fc / sr)); exLp = 0;
    nlAmt = float(0.9 * v * v * (1.0 - 0.6 * x)); nlX = nlY = 0;
    // key/hammer knock into soundboard
    knockLen = int(sr * 0.035); knockN = 0; knockAmp = float(0.05 * std::pow(v, 1.3) * (0.6 + 0.6 * x)); knockLp = 0;
    knockA = float(std::exp(-2.0 * kPi * (500.0 + 2500.0 * v) / sr));
    relN = relLen = 0; relAmp = 0;
    ei = 0; pan = float(0.2 + 0.6 * x);
}

void Voice::release(const Params& p, bool sus) { released = true; if (!sus) damp(p); }
void Voice::damp(const Params& p) {
    for (int i = 0; i < nStrings; ++i) strings[size_t(i)].setDecay(p, true);
    if (!dampedOnce && note < 90) {                    // felt damper landing on the strings
        dampedOnce = true; relLen = int(sr * 0.08); relN = 0;
        relAmp = 0.006f * (0.4f + vel) * float(std::max(0.2, 1.0 - age / (sr * 4.0)));
    }
}

void Voice::tick(float& l, float& r, float& mono, float& boardIn) noexcept {
    float in = ei < excitation.size() ? excitation[ei++] : 0.0f;
    exLp = (1.0f - exA) * in + exA * exLp; in = exLp;
    float sum = 0.0f;
    for (int i = 0; i < nStrings; ++i) sum += sGain[size_t(i)] * strings[size_t(i)].tick(in);
    // phantom partials: weak quadratic nonlinearity, DC-blocked
    const float q = sum * sum * nlAmt;
    nlY = q - nlX + 0.995f * nlY; nlX = q; sum += nlY;
    float b = 0.0f;
    if (knockN < knockLen) {
        const float env = 1.0f - float(knockN) / knockLen;
        knockLp = (1.0f - knockA) * rnd.next() + knockA * knockLp;
        b += knockLp * knockAmp * env * env; ++knockN;
    }
    if (relN < relLen) {
        const float env = 1.0f - float(relN) / relLen;
        relLp = 0.08f * rnd.next() + 0.92f * relLp;
        b += relLp * relAmp * env; ++relN;
    }
    ++age;
    quiet = std::abs(sum) < 2e-5f ? quiet + 1 : 0;
    if (age > 4000 && quiet > 3000 && relN >= relLen) active = false;
    mono += sum; boardIn += b; l += sum * (1.0f - pan); r += sum * pan;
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
void Comb::init(int n, float f, float dmp) { b.assign(size_t(n), 0.0f); i = 0; fb = f; d = dmp; lp = 0; }
float Comb::tick(float x) noexcept {
    const float o = b[size_t(i)]; lp = o * (1.0f - d) + lp * d;
    b[size_t(i)] = x + lp * fb; if (++i >= int(b.size())) i = 0; return o;
}
void Allpass::init(int n) { b.assign(size_t(n), 0.0f); i = 0; }
float Allpass::tick(float x) noexcept {
    const float o = b[size_t(i)]; const float y = -x + o;
    b[size_t(i)] = x + o * 0.5f; if (++i >= int(b.size())) i = 0; return y;
}

void PianoEngine::prepare(double sampleRate) {
    sr = sampleRate;
    // soundboard modes (grand-piano board: dense low modes, weaker high modes)
    const double modes[14][3] = {{62,4,0.35},{92,5,0.45},{138,5,0.45},{196,6,0.4},{275,6,0.38},{365,6,0.34},
        {480,6,0.3},{625,6,0.27},{820,5,0.24},{1080,5,0.2},{1460,4,0.17},{2050,4,0.13},{2900,3,0.1},{4200,3,0.07}};
    for (size_t i = 0; i < board.size(); ++i) board[i].bandpass(sr, modes[i][0], modes[i][1], modes[i][2]);
    Params rp; rp.decay = 1.2f;
    for (int i = 0; i < nRes; ++i) {
        const int n = 28 + i * 2;
        res[size_t(i)].init(sr, 440.0 * std::pow(2.0, (n - 69) / 12.0), n, rp, 1.0f);
        res[size_t(i)].setDecay(rp, !sustain);
    }
    const double k = sr / 44100.0;
    const int cl[8] = {1116,1188,1277,1356,1422,1491,1557,1617};
    for (size_t i = 0; i < 8; ++i) { combL[i].init(int(cl[i]*k), 0.84f, 0.3f); combR[i].init(int((cl[i]+23)*k), 0.84f, 0.3f); }
    const int ap[4] = {556,441,341,225};
    for (size_t i = 0; i < 4; ++i) { apL[i].init(int(ap[i]*k)); apR[i].init(int((ap[i]+23)*k)); }
    pre.assign(size_t(sr * 0.08) + 1, 0.0f); preI = 0;
    const double tl[6] = {0.012,0.019,0.027,0.036,0.047,0.061}, tr[6] = {0.014,0.021,0.031,0.039,0.052,0.066};
    for (size_t i = 0; i < 6; ++i) { erTapL[i] = int(tl[i]*sr); erTapR[i] = int(tr[i]*sr); }
    dcXL = dcYL = dcXR = dcYR = 0;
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
    Params rp; rp.decay = 1.2f;
    for (auto& s : res) s.setDecay(rp, !on);
    if (!on) for (auto& v : voices) if (v.active && v.released) v.damp(params);
}
void PianoEngine::allNotesOff() { for (auto& v : voices) v.active = false; }

static inline float softClip(float x) noexcept {
    const float a = std::abs(x);
    if (a < 0.8f) return x;
    return std::copysign(0.8f + 0.2f * std::tanh((a - 0.8f) / 0.2f), x);
}

void PianoEngine::render(float* L, float* R, int n) noexcept {
    const float resIn = sustain ? 0.004f : 0.0008f;
    const int psz = int(pre.size());
    for (int i = 0; i < n; ++i) {
        float l = 0, r = 0, mono = 0, bIn = 0;
        for (auto& v : voices) if (v.active) v.tick(l, r, mono, bIn);
        // sympathetic strings
        float rs = 0; const float exc = mono * resIn;
        for (auto& s : res) rs += s.tick(exc);
        rs *= 0.35f;
        float b = 0; const float boardDrive = mono * 0.6f + bIn + rs * 0.3f;
        for (auto& f : board) b += f.tick(boardDrive);
        b *= params.body;
        l += b + rs * 0.6f; r += b + rs * 0.4f;
        l += bIn * 0.4f; r += bIn * 0.4f;
        // room: pre-delay, early reflections, late hall
        pre[size_t(preI)] = (l + r) * 0.5f;
        auto tap = [&](int d) { int j = preI - d; if (j < 0) j += psz; return pre[size_t(j)]; };
        float erL = 0, erR = 0;
        for (size_t t = 0; t < 6; ++t) { const float gg = 0.32f / float(t + 1); erL += tap(erTapL[t]) * gg; erR += tap(erTapR[t]) * gg; }
        const float rin = tap(int(sr * 0.018)) * 0.06f;
        if (++preI >= psz) preI = 0;
        float rl = 0, rr = 0;
        for (auto& c : combL) rl += c.tick(rin);
        for (auto& c : combR) rr += c.tick(rin);
        for (auto& a : apL) rl = a.tick(rl);
        for (auto& a : apR) rr = a.tick(rr);
        const float wet = params.room;
        float ol = (l + (erL * 0.6f + rl) * wet) * params.volume;
        float orr = (r + (erR * 0.6f + rr) * wet) * params.volume;
        dcYL = ol - dcXL + 0.9995f * dcYL; dcXL = ol;
        dcYR = orr - dcXR + 0.9995f * dcYR; dcXR = orr;
        L[i] = softClip(dcYL); R[i] = softClip(dcYR);
    }
}
} // namespace physis
