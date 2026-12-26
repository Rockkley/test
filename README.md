# Neon Drift
A native Android arcade game built with Kotlin Canvas.

## Play
Tap the left/right half of the screen to switch between three lanes. Avoid the red barriers and collect cyan energy orbs for bonus points. The game accelerates as the run continues. The best score is saved locally.

## Build
`gradle :app:assembleDebug`
APK: `app/build/outputs/apk/debug/app-debug.apk`

GitHub Actions builds the APK on pushes and uploads it as the `neon-drift-debug-apk` artifact.