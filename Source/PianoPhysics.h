#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace resonanz {

inline constexpr int kMaxPartials = 20;
inline constexpr int kMaxElectricPartials = 14;
inline constexpr int kMaxVoices = 24;
inline constexpr double kPi = 3.14159265358979323846;

struct PianoParams {
  // Hammer (Martelo)
  double hammerHardness = 0.62;      // 0.1 - 1.0
  double strikePoint = 0.125;        // 0.08 - 0.25 (x_h / L)
  double actionNoise = 0.28;         // 0.0 - 1.0
  // Strings (Cordas)
  double stiffness = 1.0;            // 0.0 - 2.0 (inharmonicity B scale)
  double unisonWidth = 0.9;          // 0.0 - 2.5 (cents)
  double sympathetic = 0.55;         // 0.0 - 1.0
  // Soundboard (Tampo Harmonico)
  double soundboardResonance = 0.65; // 0.0 - 1.0
  double lidPosition = 0.92;         // 0.1 - 1.0
  double decayScale = 1.05;          // 0.4 - 1.6
  // Space & Tuning (Sala & Afinacao)
  double reverbMix = 0.32;           // 0.0 - 0.85
  double a4Hz = 440.0;               // 432 - 448 Hz
  double stretchTuning = 1.0;        // 0.0 - 1.5
  double masterVolume = 0.82;        // 0.0 - 1.0
  // Instrument model: 0 = Piano, 1 = Rhodes, 2 = Synth, 3 = Pad
  int instrument = 0;
};

enum InstrumentModel : int { kPiano = 0, kRhodes = 1, kSynth = 2, kPad = 3 };
inline constexpr int kNumInstrumentModels = 4;

struct PianoPreset {
  const char* id;
  const char* name;
  const char* subtitle;
  PianoParams params;
};

struct PartialSpec {
  int n = 1;
  double freq = 440.0;
  double amp = 0.0;
  double decaySec = 1.0;
  double dampedDecaySec = 0.08;
  double beatHz = 0.0;
  // Real piano strings have a fast initial decay followed by a long aftersound.
  double earlyDecaySec = 0.35;
  double earlyAmount = 0.0;
};

struct PartialBank {
  std::array<PartialSpec, kMaxPartials> items{};
  int count = 0;
};

inline constexpr std::array<PianoPreset, 14> kPresets{{
    {
        "concert-d274",
        "Concert D-274",
        "Cauda de concerto 274 cm - grave profundo e tampa aberta",
        {0.56, 0.123, 0.30, 0.82, 0.55, 0.72, 0.88, 0.90, 1.18, 0.24, 440.0, 0.90, 0.78},
    },
    {
        "intimate-studio",
        "Studio M-180",
        "Meia-cauda proximo - madeira, ar e microfones intimos",
        {0.43, 0.132, 0.34, 0.90, 0.48, 0.55, 0.82, 0.55, 1.02, 0.12, 440.0, 0.88, 0.80},
    },
    {
        "bright-chamber",
        "Chamber Brillante",
        "Martelos firmes - brilho natural de musica de camara",
        {0.68, 0.118, 0.24, 0.78, 0.70, 0.68, 0.76, 0.88, 1.12, 0.28, 442.0, 1.0, 0.78},
    },
    {
        "felt-cinema",
        "Feltro Cinema",
        "Feltro macio - ataque veludado e ressonancia longa",
        {0.16, 0.155, 0.38, 0.68, 0.80, 0.78, 0.90, 0.30, 1.34, 0.34, 438.0, 0.78, 0.83},
    },
    {
        "vintage-upright",
        "Vintage Upright",
        "Piano de armario antigo - corpo de madeira e leve desafinacao",
        {0.52, 0.142, 0.46, 1.22, 1.35, 0.48, 0.86, 0.42, 0.92, 0.14, 440.0, 0.72, 0.80},
    },
    {
        "jazz-club-grand",
        "Jazz Club Grand",
        "Cauda media quente - grave cheio e sala pequena",
        {0.58, 0.130, 0.30, 0.92, 0.65, 0.60, 0.86, 0.66, 1.10, 0.18, 440.0, 0.90, 0.80},
    },
    {
        "cathedral-hall",
        "Cathedral Hall",
        "Cauda de concerto em sala ampla - cauda longa e espacosa",
        {0.50, 0.126, 0.22, 0.84, 0.60, 0.82, 0.90, 0.92, 1.42, 0.58, 440.0, 0.96, 0.76},
    },
    {
        "pop-bright",
        "Pop Bright",
        "Ataque moderno com corpo acustico - corta bem na mixagem",
        {0.78, 0.108, 0.22, 0.82, 0.48, 0.48, 0.70, 0.95, 0.96, 0.10, 441.0, 1.05, 0.76},
    },
    {
        "synth-analog-lead",
        "Synth Analog Lead",
        "Dente-de-serra brilhante - sustain enquanto a tecla segura",
        {0.85, 0.10, 0.0, 0.0, 1.6, 0.0, 0.25, 0.95, 1.0, 0.18, 440.0, 0.0, 0.72, kSynth},
    },
    {
        "synth-warm-poly",
        "Synth Warm Poly",
        "Polifonico quente - filtro mais fechado e detune largo",
        {0.45, 0.14, 0.0, 0.0, 2.2, 0.0, 0.40, 0.55, 1.2, 0.30, 440.0, 0.0, 0.76, kSynth},
    },
    {
        "pad-aurora",
        "Pad Aurora",
        "Ataque lento e cauda longa - textura etérea",
        {0.40, 0.15, 0.0, 0.0, 2.0, 0.30, 0.45, 0.70, 1.5, 0.62, 440.0, 0.0, 0.80, kPad},
    },
    {
        "pad-deep-strings",
        "Pad Deep Strings",
        "Pad escuro e encorpado - ideal para fundos",
        {0.25, 0.18, 0.0, 0.0, 2.5, 0.40, 0.70, 0.40, 1.6, 0.55, 440.0, 0.0, 0.84, kPad},
    },
    {
        "rhodes-classic",
        "Rhodes Classic",
        "Piano eletrico de tine - corpo redondo e sino suave",
        {0.55, 0.12, 0.0, 0.0, 0.5, 0.20, 0.35, 0.75, 1.0, 0.20, 440.0, 0.0, 0.84, kRhodes},
    },
    {
        "rhodes-bell",
        "Rhodes Bell",
        "Tine em destaque - brilho de sino e chorus",
        {0.90, 0.10, 0.0, 0.0, 1.4, 0.25, 0.30, 0.95, 1.2, 0.35, 440.0, 0.0, 0.80, kRhodes},
    },
}};

inline double clampValue(double v, double lo, double hi) {
  if (!std::isfinite(v)) return lo;
  return std::min(hi, std::max(lo, v));
}

inline int clampMidiNote(int midi) {
  return std::min(108, std::max(21, midi));
}

inline double clampVelocity(double vel) {
  return clampValue(vel, 0.05, 1.0);
}

inline PianoParams clampPianoParams(const PianoParams& p) {
  PianoParams out;
  out.hammerHardness = clampValue(p.hammerHardness, 0.1, 1.0);
  out.strikePoint = clampValue(p.strikePoint, 0.08, 0.25);
  out.actionNoise = clampValue(p.actionNoise, 0.0, 1.0);
  out.stiffness = clampValue(p.stiffness, 0.0, 2.0);
  out.unisonWidth = clampValue(p.unisonWidth, 0.0, 2.5);
  out.sympathetic = clampValue(p.sympathetic, 0.0, 1.0);
  out.soundboardResonance = clampValue(p.soundboardResonance, 0.0, 1.0);
  out.lidPosition = clampValue(p.lidPosition, 0.1, 1.0);
  out.decayScale = clampValue(p.decayScale, 0.4, 1.6);
  out.reverbMix = clampValue(p.reverbMix, 0.0, 0.85);
  out.a4Hz = clampValue(p.a4Hz, 432.0, 448.0);
  out.stretchTuning = clampValue(p.stretchTuning, 0.0, 1.5);
  out.masterVolume = clampValue(p.masterVolume, 0.0, 1.0);
  out.instrument = std::min(kNumInstrumentModels - 1, std::max(0, p.instrument));
  return out;
}

inline double railsbackStretchCents(int midi, double stretchAmount) {
  const int n = clampMidiNote(midi);
  const double s = clampValue(stretchAmount, 0.0, 1.5);
  const double x = static_cast<double>(n - 69) / 39.0;
  const double cents = 26.0 * x * x * x + 4.5 * x;
  return cents * s;
}

inline double midiToFundamentalHz(int midi, double a4Hz, double stretchAmount) {
  const int n = clampMidiNote(midi);
  const double refA4 = clampValue(a4Hz, 432.0, 448.0);
  const double cents = railsbackStretchCents(n, stretchAmount);
  return refA4 * std::pow(2.0, (static_cast<double>(n - 69) + cents / 100.0) / 12.0);
}

inline double inharmonicityB(int midi, double stiffnessScale) {
  const int n = clampMidiNote(midi);
  const double scale = clampValue(stiffnessScale, 0.0, 2.0);
  const double bassTerm = 0.00028 * std::exp(-static_cast<double>(n - 21) / 8.5);
  const double trebleTerm = 0.000038 * std::exp(static_cast<double>(n - 45) / 11.2);
  return (bassTerm + trebleTerm) * scale;
}

inline double partialFrequencyHz(double f0, int partialNumber, double B) {
  const double n = static_cast<double>(std::max(1, partialNumber));
  const double bSafe = std::max(0.0, B);
  return n * f0 * std::sqrt(1.0 + bSafe * n * n);
}

inline double strikePointWeight(int partialNumber, double strikeAlpha) {
  const double alpha = clampValue(strikeAlpha, 0.08, 0.25);
  return std::abs(std::sin(static_cast<double>(partialNumber) * kPi * alpha));
}

// Non-piano models (Rhodes tine, subtractive-style synth, pad). Harmonic spectra
// with model-specific envelopes; hammerHardness acts as brightness, decayScale
// as release/sustain length, unisonWidth as chorus detune (cents).
inline PartialBank computeElectricPartials(
    int nMidi, double vel, const PianoParams& params, double f0, double nyquist) {
  PartialBank bank{};
  double energy = 0.0;
  const double bright = params.hammerHardness;
  const int model = params.instrument;

  for (int n = 1; n <= kMaxElectricPartials; ++n) {
    double ratio = static_cast<double>(n);
    if (model == kRhodes && n == kMaxElectricPartials) ratio = 7.1;  // tine bell component
    const double freq = f0 * ratio;
    if (freq >= nyquist * 0.92) break;
    const double nd = static_cast<double>(n);

    double amp = 0.0, decaySec = 1.0, dampedDecaySec = 0.2;
    if (model == kRhodes) {
      const double tineRoll = 2.6 - bright * 0.9 - vel * 0.7;
      amp = n == kMaxElectricPartials ? (0.10 + 0.35 * bright) * vel * vel
                                      : std::pow(nd, -std::max(1.2, tineRoll));
      if (n == 2) amp *= 0.6 + 0.5 * vel;  // bark grows with velocity
      const double base = (3.6 * std::pow(0.965, static_cast<double>(nMidi - 21)) + 0.9) * params.decayScale;
      decaySec = n == kMaxElectricPartials ? 0.12 + 0.1 * bright : base / (1.0 + 0.55 * (nd - 1.0));
      dampedDecaySec = std::min(decaySec, 0.09);
    } else if (model == kSynth) {
      amp = 1.0 / nd;  // sawtooth
      const double cutoff = 300.0 + 7000.0 * bright * (0.5 + 0.5 * vel);
      amp /= std::sqrt(1.0 + std::pow(freq / cutoff, 4.0));
      decaySec = 40.0 * params.decayScale;  // sustains while held
      dampedDecaySec = 0.08 + 0.25 * params.decayScale;
    } else {  // Pad
      amp = std::pow(nd, -1.5) * (n % 2 == 0 ? 0.7 : 1.0);
      const double cutoff = 250.0 + 3800.0 * bright;
      amp /= std::sqrt(1.0 + std::pow(freq / cutoff, 4.0));
      decaySec = 60.0 * params.decayScale;
      dampedDecaySec = 0.6 + 1.4 * params.decayScale;
    }

    const double beatHz = (params.unisonWidth > 0.01 && n <= 8)
        ? freq * (std::pow(2.0, params.unisonWidth / 1200.0) - 1.0)
        : 0.0;
    bank.items[static_cast<size_t>(bank.count)] = {n, freq, amp, decaySec, dampedDecaySec, beatHz};
    bank.count++;
    energy += amp;
  }

  if (energy <= 0.0) energy = 1.0;
  const double velCurve = model == kPad ? 0.55 + 0.45 * vel : 0.14 + 0.86 * std::pow(vel, 1.2);
  const double modelGain = model == kSynth ? 1.25 : (model == kPad ? 1.6 : 1.0);
  for (int i = 0; i < bank.count; ++i) {
    bank.items[static_cast<size_t>(i)].amp = (bank.items[static_cast<size_t>(i)].amp / energy) * velCurve * modelGain;
  }
  return bank;
}

inline PartialBank computeVoicePartials(
    int midi,
    double velocity,
    const PianoParams& rawParams,
    bool unaCorda,
    double nyquist = 20000.0) {
  const PianoParams params = clampPianoParams(rawParams);
  const int nMidi = clampMidiNote(midi);
  const double vel = clampVelocity(velocity);
  const double f0 = midiToFundamentalHz(nMidi, params.a4Hz, params.stretchTuning);
  const double B = inharmonicityB(nMidi, params.stiffness);

  if (params.instrument != kPiano) {
    return computeElectricPartials(nMidi, vel, params, f0, nyquist);
  }

  const double effectiveHardness = params.hammerHardness * (unaCorda ? 0.68 : 1.0);
  const double rolloffExp = 2.15 - effectiveHardness * 0.78 - vel * 0.52;
  const double cutoffHz =
      (950.0 + 6800.0 * effectiveHardness * (0.35 + 0.85 * vel * vel)) *
      (0.55 + 0.55 * params.lidPosition);

  // Long bass and tenor aftersound is a defining part of an acoustic grand.
  // The old curve reached only about 1.6 s at C4 and made every preset sound
  // closer to an electric piano. This curve gives roughly 23 s at A0 and 8 s
  // at C4 before the preset's decay scale is applied.
  const double baseDecaySec =
      (22.0 * std::pow(0.970, static_cast<double>(nMidi - 21)) + 1.1) * params.decayScale;
  const bool hasDamper = nMidi < 89;

  PartialBank bank{};
  double energy = 0.0;

  for (int n = 1; n <= kMaxPartials; ++n) {
    const double freq = partialFrequencyHz(f0, n, B);
    if (freq >= nyquist * 0.92) break;

    const double strikeW = 0.18 + 0.82 * strikePointWeight(n, params.strikePoint);
    const double harmonicDecay = std::pow(static_cast<double>(n), -std::max(0.65, rolloffExp));
    const double hammerFilter = 1.0 / std::sqrt(1.0 + std::pow(freq / cutoffHz, 3.0));

    // The bridge and large spruce board transfer low-string energy efficiently.
    // In particular, do not attenuate the bass fundamental: its weight is what
    // makes a grand feel grounded instead of thin and metallic.
    const double bridgeCoupling = 1.0 + 0.52 / (1.0 + std::pow(freq / 210.0, 2.0));
    const double bassFundamental = (n == 1 && nMidi < 48) ? 1.42 : 1.0;
    const double amp = strikeW * harmonicDecay * hammerFilter * bridgeCoupling * bassFundamental;

    const double nm1 = static_cast<double>(n - 1);
    const double decaySec =
        baseDecaySec / (1.0 + 0.19 * nm1 * nm1 * 0.35 + (freq / 4200.0) * 0.9);
    const double dampedDecaySec =
        hasDamper
            ? std::min(decaySec, 0.045 + 0.085 * std::exp(-static_cast<double>(nMidi - 21) / 36.0))
            : decaySec;

    const double unisonFactor = nMidi < 34 ? 0.35 : (nMidi < 45 ? 0.7 : 1.0);
    const double beatHz =
        (params.unisonWidth > 0.01 && n <= 8)
            ? freq * (std::pow(2.0, (params.unisonWidth * unisonFactor * (unaCorda ? 0.45 : 1.0)) / 1200.0) - 1.0)
            : 0.0;

    // Independent prompt and aftersound envelopes prevent the static,
    // organ-like decay produced by a single exponential per partial.
    const double earlyDecaySec = std::min(
        decaySec,
        (0.16 + 0.82 * std::exp(-static_cast<double>(nMidi - 21) / 45.0)) /
            (1.0 + 0.16 * nm1));
    const double earlyAmount = std::min(0.38, 0.20 + 0.012 * nm1);

    bank.items[static_cast<size_t>(bank.count)] = {
        n, freq, amp, decaySec, dampedDecaySec, beatHz, earlyDecaySec, earlyAmount};
    bank.count++;
    energy += amp;
  }

  if (energy <= 0.0) energy = 1.0;
  const double gain = (0.14 + 0.86 * std::pow(vel, 1.35)) * (unaCorda ? 0.72 : 1.0);
  for (int i = 0; i < bank.count; ++i) {
    bank.items[static_cast<size_t>(i)].amp = (bank.items[static_cast<size_t>(i)].amp / energy) * gain;
  }

  return bank;
}

} // namespace resonanz