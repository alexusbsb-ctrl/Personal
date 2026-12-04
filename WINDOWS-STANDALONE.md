# Resonanz Bass — Windows standalone

Aplicativo nativo Windows x64, independente de DAW, navegador, Electron e conexão com a internet durante o uso. A imagem e o instrumento estão embutidos no executável. O plugin VST3 continua disponível separadamente.

## Obter o executável

Este pacote de fontes **não contém um .exe pré-compilado**.

1. Envie o conteúdo deste diretório para a raiz de um repositório GitHub, incluindo `.github/workflows/build-windows.yml`.
2. Abra **Actions → Compilar Windows Standalone e VST3 → Run workflow**.
3. Após a conclusão, baixe **Resonanz-Bass-Standalone-Windows-x64** em **Artifacts**.
4. Extraia o download do GitHub e depois o ZIP portátil incluído. Abra `Resonanz Bass.exe` na pasta extraída. Não é necessário instalar o VST3.

O aplicativo não é assinado: o Windows pode mostrar aviso de editor desconhecido. Confira a origem antes de permitir sua execução.

## Som e MIDI

Abra **Options → Audio/MIDI Settings** na janela standalone e selecione a saída de áudio e, se necessário, seu controlador MIDI. Use o teclado virtual para tocar sem controlador externo. Comece com o volume baixo. Não requer entrada de microfone.

## Notebook

O editor abre em 960 × 540 unidades lógicas e pode ser reduzido até 760 × 460. A área de controles tem altura fixa; a foto adapta-se ao espaço restante. O teclado mostra toda a tessitura E1–G4. O tamanho inicial deixa espaço para barras da janela e taskbar em telas de 1366 × 768; em escala de 125%, reduza a janela se necessário. Escalas maiores podem exigir uma resolução maior ou reduzir a escala do Windows.

## Compilar localmente

Instale Visual Studio 2022 com **Desenvolvimento para desktop com C++**, Windows SDK e CMake 3.22+. Abra PowerShell no diretório do projeto e execute:

```powershell
./build-windows.ps1
```

O script gera somente o standalone por padrão, executa os testes e cria `release/Resonanz-Bass-Standalone-Windows-x64.zip`. Para gerar também o VST3, execute `./build-windows.ps1 -IncludeVST3`. A primeira compilação baixa JUCE 8.0.6 e exige internet; o uso do aplicativo não exige internet. O runtime Microsoft é vinculado estaticamente.

## Verificação

Os testes de DSP passaram durante esta revisão. O standalone completo compilou em Linux; a janela foi aberta em tela de 1366 × 768 e inspecionada nos tamanhos inicial e compacto, sem sobreposição dos controles. O teclado virtual recebeu um clique sem encerrar o aplicativo. Isso não substitui a validação Windows: compilação pelo GitHub, seleção dos dispositivos e reprodução audível de notas ainda devem ser confirmadas no seu notebook, pois não há dispositivo de áudio neste ambiente. Licenças: veja `LICENSE` e as condições do JUCE indicadas no README.