# BassCalibrator (VST3 / Standalone - JUCE)

Prosta wtyczka-miernik RMS i Delta dB do wyrównywania głośności presetów basowych.

## Jak skompilować do pliku `.vst3` (CMake)

Wymagania:
- CMake (>= 3.22)
- Git (CMake sam pobierze JUCE 8.0.4)
- Kompilator C++17 (Windows: Visual Studio 2022 / Build Tools, macOS: Xcode)

W katalogu `BassCalibrator` uruchom:

```bash
cmake -B build
cmake --build build --config Release
```

Po zakończeniu kompilacji gotowy plik `.vst3` znajdziesz w katalogu:
`build/BassCalibrator_artefacts/Release/VST3/`
