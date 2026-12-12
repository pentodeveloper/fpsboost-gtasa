# GTA SA Performance Overdrive

Native C++17 ASI project for classic 32-bit GTA San Andreas 1.0 US.

> **Status: early development / diagnostic foundation.** This repository does not yet claim an FPS increase. It deliberately avoids changing game visuals or moving GTA engine work to background threads.

## Current implementation

- ASI DLL entry point (`PerformanceOverdrive.asi`).
- Configurable background telemetry workers (1–4, automatic by default).
- Background workers collect Windows system telemetry only; they never access GTA memory, rendering, physics, entities, or streaming internals.
- Low-priority workers and a bounded, clean shutdown signal.
- INI configuration and a diagnostic log.
- Windows x86 CI build that publishes the compiled ASI as a GitHub Actions artifact.

Background threads do not automatically make a single-threaded game faster. Real optimization requires profiling the target executable and carefully validated, version-specific changes. No visual settings are modified.

## Build locally

Install Visual Studio 2022 with **Desktop development with C++** and CMake, then run in Developer PowerShell:

```powershell
cmake -S . -B build -A Win32
cmake --build build --config Release
```

The output is `build/Release/PerformanceOverdrive.asi`.

## Install

1. Back up the game folder.
2. Install a compatible ASI Loader.
3. Copy `PerformanceOverdrive.asi` beside `gta_sa.exe`.
4. Copy `PerformanceOverdrive.ini` beside the game executable (optional; defaults are used if absent).
5. Launch the game and inspect `PerformanceOverdrive.log` if diagnostics are enabled.

Target: classic **GTA San Andreas 1.0 US, 32-bit**. Other executables and mod combinations are not yet validated.
