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

## Timbre v3 (referência: pianos de cauda amostrados, ex. Salamander/Steinway D)
- Duplo decaimento e batimentos (cordas/polarizações com perdas e afinações levemente diferentes).
- Inarmonicidade com 2–4 estágios de dispersão (mais nos graves).
- Brilho dependente da velocidade (toques leves bem mais escuros), pulso do feltro assimétrico.
- Parciais fantasmas (não-linearidade leve da corda, cresce com a força do toque).
- Batida do martelo/tecla no tampo e ruído do abafador ao soltar a tecla.
- Tampo com 14 modos e ressonância simpática das cordas (mais forte com o pedal).
- Reflexões iniciais + reverb estéreo mais denso, limitador suave na saída.

## Compilar
Requisitos: CMake ≥ 3.22, compilador C++20 (Visual Studio 2022), Git.

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
O JUCE é baixado automaticamente. Resultado:
- VST3: `build/PhysisPiano_artefacts/Release/VST3/Physis Piano.vst3`
- App standalone: `build/PhysisPiano_artefacts/Release/Standalone/`

Copie o `.vst3` para `C:\Program Files\Common Files\VST3`.

Licença: o JUCE exige licença própria (GPLv3 ou comercial) para distribuição.

## Compilação no GitHub (só Windows)

1. Crie um repositório no GitHub e envie o conteúdo desta pasta (incluindo `.github/`).
2. A cada push, a aba **Actions** compila o plugin para Windows.
3. Baixe o `.vst3` em **Actions → execução → Artifacts**.
4. Para gerar uma Release com o arquivo, crie uma tag: `git tag v0.1.0 && git push --tags`.

### Compilar localmente
```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
