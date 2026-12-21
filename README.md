# MORTUA INFLATOR — Analog Edition

An original JUCE VST3/Standalone effect for Windows 64-bit and other JUCE-supported platforms. It is inspired by the general concept of perceived-loudness enhancement, but does not contain Oxford/Sonnox code, presets, or assets.

## Controls

- **Input / Output:** input and output gain in dB.
- **Effect:** parallel density and loudness shaping.
- **Curve:** changes the intensity/shape of the nonlinear curve.
- **Tape Drive / Tape Mix:** tape-inspired asymmetric saturation and parallel blend.
- **Analog Warmth:** additional soft harmonic coloration.
- **Tape Bias:** adjustable asymmetry in the tape saturation path.
- **Low Warmth:** restrained low-frequency parallel enhancement.
- **Peak Soften:** adjustable soft clipping/peak rounding.

## Build a Windows VST3

1. Install **Visual Studio 2022** with **Desktop development with C++**, the MSVC toolchain, and the Windows 10/11 SDK.
2. Install **CMake 3.22+** and **Git**.
3. Open an x64 Developer PowerShell in this folder.
4. Run:

   ```powershell
   cmake -S . -B build -A x64
   cmake --build build --config Release --target MortuaInflator_VST3
   ```

5. The VST3 bundle will be under `build/MortuaInflator_artefacts/Release/VST3/` (exact intermediate path can vary by generator).
6. Copy the `.vst3` bundle to `C:\Program Files\Common Files\VST3`, then rescan plugins in FL Studio.

CMake downloads JUCE 8.0.4 from its official Git repository during configuration, so the first build requires internet access.

## Notes

- This source project is provided; a compiled Windows `.vst3` binary is not included.
- This is an initial DSP implementation, not a bit-for-bit recreation or an endorsed Sonnox product.
- For mastering, level-match bypass and processed signals. Peak softening is not a substitute for a true-peak limiter; monitor true peaks and loudness in your mastering chain.
