param([switch]$IncludeVST3)
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$standaloneOnly = if ($IncludeVST3) { 'OFF' } else { 'ON' }
cmake -S . -B build -A x64 -DBUILD_TESTING=ON "-DBASS_STANDALONE_ONLY=$standaloneOnly"
if ($LASTEXITCODE -ne 0) { throw 'Falha na configuração do CMake.' }
cmake --build build --config Release --parallel 2
if ($LASTEXITCODE -ne 0) { throw 'Falha na compilação.' }
ctest --test-dir build -C Release --output-on-failure
if ($LASTEXITCODE -ne 0) { throw 'Os testes falharam.' }
$destination = 'release/Resonanz-Bass-Standalone'
New-Item -ItemType Directory -Force $destination | Out-Null
Copy-Item 'build/ResonanzBass_artefacts/Release/Standalone/*.exe' $destination -Force
Copy-Item WINDOWS-STANDALONE.md,LICENSE $destination -Force
Compress-Archive -Path $destination -DestinationPath 'release/Resonanz-Bass-Standalone-Windows-x64.zip' -Force
Write-Host 'Pronto: release/Resonanz-Bass-Standalone-Windows-x64.zip'