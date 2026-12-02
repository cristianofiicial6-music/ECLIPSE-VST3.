# ECLIPSE — Spatial Echo Engine

An experimental spatial reverb + delay audio effect built with C++ and JUCE.

**Formats:** VST3 and Audio Unit (AU)  
**Platforms:** macOS (Apple Silicon and Intel)  
**Build system:** CMake + JUCE

## Sound concept

ECLIPSE is designed as a playable spatial instrument rather than a conventional reverb. Its sound engine combines:

- **Spectral Space** — frequency-shaped reverberant space.
- **Ghost Echo** — diffuse, evolving repeats.
- **Orbit** — stereo motion and spatial modulation.
- **Infinite Void** — a feedback-driven sustain texture.
- **Texture** — subtle modulation and saturation character.
- **Blend** — dry/wet balance.

The first development milestone establishes a clean, compilable JUCE plugin foundation. The DSP and interface will be developed incrementally, with CPU safety and parameter automation treated as first-class requirements.

## Build

Requirements:
- CMake 3.22+
- A C++17 compiler
- macOS 11 or later (deployment target can be adjusted)
- Xcode Command Line Tools
- JUCE (fetched by CMake)

From the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

The build creates VST3 and AU targets on macOS. To build only one format, configure with `-DECLIPSE_BUILD_AU=OFF` or `-DECLIPSE_BUILD_VST3=OFF`.

## Status

Early development. Not yet a release build. DSP, presets, visual polish, automated tests, and signing/notarization workflows remain in progress.

## License

Project source is currently provided under the MIT License. JUCE is fetched separately and remains subject to its own licensing terms.