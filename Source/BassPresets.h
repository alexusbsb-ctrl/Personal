#pragma once
#include <algorithm>
#include <array>

namespace BassPresets {
struct Preset {
    const char* name;
    // Parameter order: decay, brightness, position, pickup, body, technique.
    std::array<float, 6> values;
};
inline constexpr std::array<Preset, 6> presets{{
    {"Studio Finger",     {{.65f, .60f, .22f, .65f, .40f, 0}}},
    {"Vintage Warm",      {{.80f, .30f, .30f, .30f, .70f, 0}}},
    {"Modern Slap",       {{.55f, .90f, .12f, .80f, .30f, 2}}},
    {"Muted Pocket",      {{.20f, .35f, .25f, .50f, .60f, 3}}},
    {"Acoustic Warm",     {{.58f, .24f, .34f, .18f, .95f, 0}}},
    {"Acoustic Pizzicato",{{.36f, .48f, .30f, .22f, .85f, 0}}}
}};
inline constexpr int count = static_cast<int>(presets.size());
inline int clampIndex(int index) { return std::clamp(index, 0, count - 1); }
inline const Preset& get(int index) {
    return presets[static_cast<std::size_t>(clampIndex(index))];
}
}