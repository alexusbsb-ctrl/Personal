# Physis Piano — VST3 de piano por modelagem física (C++ / JUCE)

Nenhum sample: o som é calculado em tempo real.

## Física implementada (Source/DSP/PianoEngine.cpp)
- **Cordas**: guias de onda digitais (equação de onda 1D discretizada), 1–3 cordas por tecla com desafinação de uníssono (batimentos).
- **Inarmonicidade**: cadeia de filtros passa-tudo de dispersão (rigidez da corda, parâmetro B).
- **Afinação exata**: passa-tudo de atraso fracionário compensando o atraso dos filtros.
- **Perdas**: filtro passa-baixa no laço + ganho a partir do T60 por nota.
- **Martelo**: pulso de força não linear do feltro (mais duro e curto com velocidade) com filtro pente da posição de impacto.
- **Abafadores e pedal de sustain** (as 18 teclas agudas não têm abafador, como num piano real).
- **Tampo harmônico**: banco de ressonadores modais. **Sala**: reverb Schroeder estéreo.

## Compilar
Requisitos: CMake ≥ 3.22, compilador C++20 (Visual Studio 2022, Xcode 14+ ou GCC 11+/Clang 14+), Git.
No Linux: `sudo apt install libasound2-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libfreetype6-dev libwebkit2gtk-4.1-dev`.

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
O JUCE é baixado automaticamente. Resultado:
- VST3: `build/PhysisPiano_artefacts/Release/VST3/Physis Piano.vst3`
- App standalone: `build/PhysisPiano_artefacts/Release/Standalone/`

Copie o `.vst3` para `C:\Program Files\Common Files\VST3` (Windows), `~/Library/Audio/Plug-Ins/VST3` (macOS) ou `~/.vst3` (Linux).

Licença: o JUCE exige licença própria (GPLv3 ou comercial) para distribuição.

## Compilação no GitHub

1. Crie um repositório no GitHub e envie o conteúdo desta pasta (incluindo `.github/`).
2. A cada push, a aba **Actions** compila o plugin para Windows, macOS e Linux.
3. Baixe o `.vst3` em **Actions → execução → Artifacts**.
4. Para gerar uma Release com os arquivos, crie uma tag: `git tag v0.1.0 && git push --tags`.

### Compilar localmente
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
