# Neon Runner — Unreal Engine 5

A native UE5 Android game prototype on branch `ue5-neon-runner`.

## Direction
A 3-lane 3D endless runner: automatic forward movement, lane switching, jumps, obstacles and collectible energy orbs. The project is configured for Android ARM64 and mobile rendering.

## Engine
Project descriptor targets Unreal Engine 5.4. Open `NeonRunner.uproject` in UE 5.4 or a compatible later 5.x release.

## Current implementation status
This is an initial C++ foundation, not a finished or tested game. The character, follow camera, procedural track tiles, obstacle/pickup spawning and game mode are present. Touch gesture routing, obstacle hit/game-over handling, pickup scoring, UI, materials, sound, polished level design and device performance testing remain to be implemented.

## Android packaging
A valid APK must be packaged by Unreal Automation Tool (UAT) from an installed UE5 environment with Android SDK/NDK configured. A standard GitHub-hosted runner does not include Unreal Engine. The workflow `.github/workflows/build-android.yml` expects a self-hosted Windows runner labelled `self-hosted, windows, unreal-engine-5, android` and repository variable `UE_ROOT` pointing to the UE installation.
