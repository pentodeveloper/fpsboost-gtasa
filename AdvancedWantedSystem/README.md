# Advanced Wanted System

Native C++17 ASI project for classic GTA San Andreas 1.0 US (32-bit), built against DK22Pac Plugin-SDK.

## Planned gameplay

- Extend the native wanted/pursuit system rather than replace it.
- Evidence, witnesses, last-known-position search and suspect identification.
- Dispatch and bounded patrol coordination.
- FBI support at five stars: FBI Rancher units and an FBI Interceptor Unit using skins 165/166 with black Turismo (model 451).
- Roadblocks, helicopter search, arrest/escape rules and difficulty profiles.

## Current implementation status

This first code milestone integrates Plugin-SDK's game-process event and reads the native wanted level through the player's CWanted instance. It detects the configured FBI activation threshold, tracks dispatch cooldown state, and writes diagnostics.

IMPORTANT: this milestone does NOT yet spawn FBI vehicles or agents. The vehicle/crew creation adapter is deliberately not enabled until model loading, vehicle ownership, ped task setup, cleanup and mission-compatibility paths are implemented and tested in-game. The INI limits are reserved for that adapter. Do not treat this build as a completed gameplay release.

The plugin does not change wanted stars, replace models, or patch the vanilla wanted system in this milestone.

## Build requirements

- Visual Studio 2022 with Desktop development with C++.
- CMake 3.20+.
- A configured 32-bit GTA San Andreas Plugin-SDK checkout.
- Matching 32-bit plugin_sa.lib.

Configure CMake with PLUGIN_SDK_ROOT pointing to the SDK checkout and PLUGIN_SDK_LIB pointing to its matching 32-bit plugin_sa.lib. Build the Release configuration. Output: build/Release/AdvancedWantedSystem.asi.

Copy the ASI and AdvancedWantedSystem.ini beside gta_sa.exe. Keep a clean backup of the game directory.


## Automated build

The dedicated GitHub Actions workflow `Build Advanced Wanted System (GTA SA 1.0)` builds this module as a 32-bit ASI against a pinned DK22Pac/plugin-sdk revision. Its artifact is named `AdvancedWantedSystem-GTA-SA-1.0-Win32`. This first milestone currently contains wanted-level monitoring and FBI dispatch-state logging; it does not yet spawn FBI units or vehicles in-game.
