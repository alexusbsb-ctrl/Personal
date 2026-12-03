# Revisão acústica — Resonanz D-274

## O que foi melhorado

Os oito presets de piano acústico foram revisados em conjunto com o motor de síntese:

1. **Grave e peso:** o fundamental das notas graves não é mais atenuado. O acoplamento entre cordas, ponte e tampo reforça as frequências graves, e um filtro de prateleira baixa representa a resposta ampla do tampo de abeto.
2. **Sustain de piano de cauda:** a curva de decaimento foi refeita. A referência do Concert D-274 passa de aproximadamente 1,6 s para mais de 8 s no C4, antes do abafador, com graves ainda mais longos.
3. **Decaimento em dois estágios:** cada parcial combina uma queda inicial rápida com uma ressonância posterior longa, evitando a cauda estática de uma única exponencial.
4. **Uníssono físico:** o som soma uma segunda corda levemente desafinada, com fase e cancelamento naturais. O antigo efeito de modulação periódica foi removido dos pianos acústicos.
5. **Espectro mais completo:** os pianos acústicos usam até 20 parciais, com martelo, ponto de ataque, rigidez e abertura da tampa controlando o brilho.
6. **Oito personalidades preservadas:** Concert, Studio, Chamber, Feltro, Upright, Jazz, Cathedral e Pop receberam ajustes próprios de martelo, cordas, tampo, decaimento e sala.

Os modelos Rhodes, Synth e Pad mantêm seus 14 parciais e não recebem o reforço grave exclusivo dos pianos acústicos.

## Verificação

- Testes C++ de afinação, inarmonicidade, ponto de ataque, abafadores, pedais, graves, decaimento e estabilidade: aprovados.
- Os oito presets acústicos renderizaram áudio estéreo finito, audível e limitado, sem clipping.
- Comparação sintetizada com os mesmos acordes, velocidades e tempo:
  - banda de 30–150 Hz: aproximadamente **+8,2 dB**;
  - trecho sustentado: aproximadamente **+7,3 dB**;
  - pico máximo da revisão: **0,647** em escala de 0 a 1.

Essas medições descrevem apenas a passagem de teste incluída na comparação, não uma promessa de ganho fixo para qualquer execução.

## Arquivo de comparação

`Resonanz-D274-comparacao-antes-depois.mp3` contém:

1. 9 segundos da versão original;
2. 1 segundo de silêncio;
3. 9 segundos da versão revisada.

## Compilação

Este pacote contém o código-fonte revisado, não um binário VST3 já compilado. Siga as instruções do `README.md` para compilar localmente ou usar o workflow do GitHub Actions.
