# CHOGEMARD PREMIUM EQUALIZER

Ecualizador paramétrico de 5 bandas (Low Shelf, Low Mid, Mid, High Mid, High Shelf)
en C++ con JUCE 8 y CMake. Formatos: VST3 (Windows/macOS), AU y Standalone (macOS).

## Compilar en local
    cmake -B build -DCMAKE_BUILD_TYPE=Release
    cmake --build build --config Release

Los binarios quedan en `build/ChogemardPremiumEqualizer_artefacts/Release/`.

## Estado
Primera versión funcional del DSP y de la interfaz básica. Pendiente: curva EQ,
analizador de espectro, banco de 300 presets y el diseño final de la UI.
