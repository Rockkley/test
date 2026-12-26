# Ashen Grove — Adventure RPG (Unreal Engine 5)

A native Unreal Engine 5 third-person adventure RPG prototype for Android. Project branch: `ue5-adventure-rpg`.

## Vertical slice
- Third-person character with follow camera and free movement.
- Starting forest grove with a path, trees, a keeper's cabin, treasure and hostile forest wisps.
- First quest: speak with the Forest Keeper, collect three Moonleaf herbs, return for a reward.
- Inventory counters for herbs and gold, character level, XP and health.
- Simple melee combat against forest wisps.
- On-screen touch buttons for movement, interaction and attack; keyboard controls for editor testing.

## Controls
- WASD: move; Space: jump; E: interact; F: attack.
- Android: use the on-screen directional, INTERACT and ATTACK buttons.

## Engine and Android
The project targets Unreal Engine 5.4 and Android ARM64. It currently uses engine primitive meshes as blockout art. This is a playable-systems prototype, not a polished or content-complete RPG.

## Build requirements and status
APK packaging requires a licensed UE5 installation plus Android SDK/NDK and Java configured for the selected engine release. Unreal Engine 5 is not installed in the available build environment, so no compile or Android package has been produced or tested.

The workflow at `.github/workflows/build-android.yml` is a self-hosted packaging template. It requires a self-hosted Windows runner labelled `self-hosted, windows, unreal-engine-5, android` and the repository variable `UE_ROOT` pointing to the Unreal Engine installation directory. Ordinary GitHub-hosted runners do not provide UE5.

## Known prototype limitations
- Temporary primitive art; no production character/environment assets or animation blueprint.
- Combat is proximity-based. Enemies do not yet have AI or damage the player.
- Touch movement buttons are discrete movement taps; there is no virtual joystick or camera swipe.
- No save/load, audio, map transitions, crafting or extended questline.
- The C++ project has not been compiled or tested in UE5 or on a physical Android device.
