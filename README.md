# Resonanz Bass — Standalone e VST3 para Windows x64

**Versão independente e notebook:** veja [WINDOWS-STANDALONE.md](WINDOWS-STANDALONE.md). Editor inicial 960 × 540, mínimo 760 × 460; distribuição portátil standalone separada do VST3. Para compilar somente o aplicativo, use `./build-windows.ps1`.

Instrumento MIDI de baixo elétrico com modelagem física (digital waveguide / Karplus–Strong), 12 vozes, imagem central do contrabaixo e interface redimensionável. Não depende de samples de áudio.

## Compilar pelo GitHub

1. Extraia este ZIP no computador. **ZIP não é compilado automaticamente**: envie os arquivos extraídos para a raiz de um repositório GitHub, preservando `.github/workflows/build-windows.yml`. O upload pelo navegador pode omitir pastas ocultas; confira que o workflow foi enviado, ou use GitHub Desktop.
2. Abra **Actions → Compilar Windows Standalone e VST3 → Run workflow**. O workflow também executa ao enviar alterações.
3. Após o término, abra a execução e baixe **Resonanz-Bass-VST3-Windows-x64** ou **Resonanz-Bass-Standalone-Windows-x64** em **Artifacts** (é necessário estar conectado ao GitHub).
4. Extraia o artefato. Copie a **pasta inteira** `Resonanz Bass.vst3` para `C:\Program Files\Common Files\VST3\` e faça a DAW procurar plugins novamente.
5. Abra em uma pista de instrumento e envie notas MIDI; a tessitura de um baixo de quatro cordas começa em E1 (MIDI 28). O aplicativo `.exe` permite testar sem DAW, selecionando o dispositivo em suas configurações de áudio.

## Compilação local

Instale Visual Studio 2022 com **Desktop development with C++**, Windows SDK e CMake 3.22+; use o terminal de desenvolvedor:

```powershell
cmake -S . -B build -A x64 -DBUILD_TESTING=ON
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure
```

O CMake baixa JUCE 8.0.6 na configuração inicial; internet é necessária. Saídas: `build/ResonanzBass_artefacts/Release/VST3/` e `Standalone/`.

## Controles

- Posição: ponto de excitação e cancelamento de harmônicos.
- Brilho: filtro de excitação e perdas da corda.
- Sustain: tempo de decaimento da energia.
- Captador: posição de leitura da corda pelo filtro comb.
- Corpo: componente filtrado da ressonância.
- Saída: -36 a +6 dB, com saturação suave de proteção.
- Técnicas: fingerstyle, palheta, slap e abafado. São aproximações por parâmetros da excitação; não reproduzem todos os ruídos de articulação de um baixista.
- Seis presets, velocidade MIDI, pitch bend ±2 semitons, sustain CC64, teclado virtual e parâmetros automatizáveis; estado salvo pela DAW.

### Presets de baixo acústico

- **Acoustic Warm:** ataque suave, menos brilho, corpo acentuado e sustain médio, inspirado em baixo acústico de timbre quente.
- **Acoustic Pizzicato:** ataque mais definido, corpo acentuado e decaimento mais curto, inspirado em notas dedilhadas de contrabaixo acústico.

Os quatro presets originais permanecem na mesma ordem e com os mesmos parâmetros. Os dois novos usam a modelagem de corda existente: são aproximações de timbre acústico, sem samples ou uma nova simulação de caixa acústica. O controle Saída permanece no valor escolhido pelo usuário ao trocar de preset.

Parâmetros físicos são lidos ao iniciar cada nota; saída é atualizada durante a reprodução. Mudanças de timbre valem para notas novas. A modelagem é uma implementação inicial, não uma simulação completa de cordas acopladas, trastes ou captadores eletromagnéticos.

## Verificação e licença

Testes independentes cobrem afinação em A2, estabilidade, taxas de amostragem, note-off e E1. A compilação Windows e a integração com sua DAW devem ser confirmadas pelo workflow; não é fornecido binário pré-compilado, certificado ou instalador.

O código próprio está sob GPL-3.0-or-later (veja LICENSE). JUCE 8 é uma dependência externa sob suas condições de licença, AGPLv3 ou licença comercial; consulte https://juce.com/legal/juce-8-licence/ antes de redistribuir, especialmente em produtos fechados. Este ZIP não inclui JUCE nem seu SDK; o download ocorre ao compilar. Imagem do instrumento gerada para este projeto.
