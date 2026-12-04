#include "BassPresets.h"
#include "StringModel.h"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <vector>

static void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(1); }
}
static std::vector<float> renderAcoustic(int index) {
    const auto& v = BassPresets::get(index).values;
    StringModel::Parameters p;
    p.decay=v[0]; p.brightness=v[1]; p.position=v[2];
    p.pickup=v[3]; p.body=v[4]; p.technique=static_cast<int>(v[5]);
    StringModel model;
    model.prepare(48000);
    model.pluck(41.203, .8f, p);
    std::vector<float> result;
    double energy=0;
    for (int i=0; i<48000; ++i) {
        const float sample=model.tick();
        require(std::isfinite(sample) && std::abs(sample)<2, "Preset acustico instavel");
        energy+=double(sample)*sample;
        result.push_back(sample);
    }
    require(energy>.01, "Preset acustico silencioso");
    model.noteOff();
    for (int i=0; i<96000; ++i) model.tick();
    require(!model.isActive(), "Preset acustico nao encerra apos note-off");
    return result;
}
int main() {
    require(BassPresets::count==6, "Devem existir quatro presets originais mais dois acusticos");
    const std::array<std::array<float,6>,4> original{{
        {{.65f,.6f,.22f,.65f,.4f,0}}, {{.8f,.3f,.3f,.3f,.7f,0}},
        {{.55f,.9f,.12f,.8f,.3f,2}}, {{.2f,.35f,.25f,.5f,.6f,3}}
    }};
    for (std::size_t i=0; i<original.size(); ++i)
        require(BassPresets::presets[i].values==original[i], "Preset original foi alterado ou reordenado");
    require(BassPresets::clampIndex(4)==4 && BassPresets::clampIndex(5)==5,
            "Novos presets devem ser selecionaveis e restauraveis");
    require(BassPresets::clampIndex(-1)==0 && BassPresets::clampIndex(100)==5,
            "Indice invalido deve permanecer dentro dos seis presets");
    const auto warm=renderAcoustic(4);
    const auto pizzicato=renderAcoustic(5);
    double difference=0;
    for (std::size_t i=0; i<warm.size(); ++i) difference+=std::abs(warm[i]-pizzicato[i]);
    require(difference>1, "Os dois presets acusticos devem gerar timbres distintos");
    std::cout << "Presets OK: seis programas, originais preservados, dois acusticos distintos e estaveis\n";
}