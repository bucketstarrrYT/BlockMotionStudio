# BlockMotion Studio

BlockMotion Studio pairs a Windows desktop avatar app with an Android camera tracker.

## Downloads

**Download the latest PC and mobile installers from the [GitHub Releases page](https://github.com/bucketstarrrYT/BlockMotionStudio/releases/latest).**

- **PC / Windows 64-bit:** `BlockMotion-Studio-PC-Windows-x64.exe`
- **Mobile / Android:** `BlockMotion-Tracker-Android.apk`

The two files are published as separate release assets. The latest release is refreshed automatically after successful Windows and Android builds on the `main` branch.

## Automated builds

The [Actions page](https://github.com/bucketstarrrYT/BlockMotionStudio/actions) shows build progress and downloadable workflow artifacts.

## Important testing notes

These are prototype builds, not fully device-tested production releases. The Windows installer is unsigned and may trigger a Windows SmartScreen warning. The Android APK is a debug build for sideloading, not a Play Store release. Camera tracking, local Wi-Fi connectivity, and avatar behavior should be tested on your devices.

## OBS

The desktop app serves an OBS Browser Source at `http://127.0.0.1:8766/obs.html`. Add that URL as a Browser Source in OBS. To use the OBS composition as a webcam, start OBS Virtual Camera from OBS.
