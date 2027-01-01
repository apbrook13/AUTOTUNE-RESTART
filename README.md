# HEFNERTUNE

HEFNERTUNE is a HEFNER Audio JUCE plugin project targeting macOS Audio Unit and VST3.

## Build on macOS

Requirements:
- Xcode Command Line Tools
- CMake 3.22+
- Git
- Internet access for the first configure (JUCE is fetched by CMake)

```bash
brew install cmake ninja
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

Plugin bundles are generated under `build/HEFNERTUNE_artefacts/`.

## Current alpha scope

This restart provides a clean JUCE/CMake foundation, parameter state, and the HEFNERTUNE interface. Audio currently passes through unchanged. Pitch detection, automatic correction, and independent formant DSP are not implemented yet.
