# Ashen Grove — Android Adventure RPG

A self-contained third-person 3D adventure RPG vertical slice built with Godot 4.4.1. The world, characters, props, lighting and UI are generated from source code, so the project has no external art or asset dependencies.

## Gameplay
- Explore a forest clearing from a third-person camera.
- Speak to the Forest Keeper and accept the Moonleaf quest.
- Gather three Moonleaf herbs and return to complete the quest.
- Open an old chest for gold and a healing potion.
- Fight roaming forest wisps; enemies pursue the player and deal damage at close range.
- Earn experience, level up, manage health, gold, herbs and potions.
- A compact inventory panel, quest tracker, health/XP bars and touch controls are included.

## Controls
- Android: hold the directional buttons to move; drag in the upper part of the screen to rotate the camera; use INTERACT, ATTACK, JUMP and POTION.
- Desktop test: WASD, Space, E, F and H. Use the mouse to rotate the camera.

## Build
The GitHub Actions workflow `.github/workflows/build-godot-android.yml` installs JDK 17, Android SDK platform/build-tools/NDK and the matching Godot 4.4.1 editor/export templates, then exports an ARM64 debug APK.

This is a playable first chapter / vertical slice, not a full-length RPG. Art is stylized procedural low-poly geometry rather than imported character animation or hand-painted assets. No save system or multiple maps are included in this build.
