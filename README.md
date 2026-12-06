# BlockMotion Studio

This repository packages the BlockMotion Studio desktop app and Android camera tracker.

## Automated builds

GitHub Actions builds two separate files on pushes to `main`:
- Windows: `BlockMotion-Studio-Setup-1.0.0.exe`
- Android: debug APK (`app-debug.apk`)

Open the repository's **Actions** tab, select the latest successful run, and download the Windows and Android artifacts independently.

## Important

The Android APK is a debug build for testing and sideloading, not a Play Store release. The Windows installer is an unsigned test installer. Test camera tracking and local Wi-Fi connectivity on your own devices before relying on it for recording.

## OBS

The desktop app serves an OBS Browser Source at `http://127.0.0.1:8766/obs.html`. Add that URL as a Browser Source in OBS. To use the OBS composition as a webcam, start OBS Virtual Camera from OBS.
