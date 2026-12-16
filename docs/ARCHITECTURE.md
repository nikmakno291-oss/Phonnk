# Phonnk architecture
Phonnk is a desktop-only Android screen mirroring and input application. No companion APK is installed on the phone.

## Runtime components
- Desktop UI (Qt 6): cross-platform Windows/Linux interface and settings.
- ADB transport: discovers USB-authorized Android devices using Android Platform Tools.
- Mirror backend: launches the separately installed scrcpy desktop executable. scrcpy temporarily starts its server through ADB; this is not a permanently installed Android app.
- Input: scrcpy UHID keyboard/mouse forwarding, where supported by the Android device.
- Profiles (planned): per-game key layouts, mouse sensitivity, and import/export.

## Current implementation
The first desktop milestone discovers authorized USB devices, selects a device, and launches/stops scrcpy with resolution, frame-rate, bitrate, keyboard and mouse settings.

## Requirements
- Qt 6.4+ development libraries to build Phonnk.
- Android Platform Tools (adb) on PATH.
- scrcpy on PATH.
- Android device with USB debugging enabled and the computer authorized.

Set PHONNK_ADB or PHONNK_SCRCPY to override executable paths.

## Roadmap
1. Device discovery and reliable mirror lifecycle (current).
2. Native embedded video surface and device status/error reporting.
3. Key mapping editor with saved game profiles.
4. Audio controls, wireless ADB pairing, and multi-device sessions.
5. Signed release packages for Windows and Linux.

High FPS depends on the phone, USB connection, codec, and host hardware; selectable FPS is not a guarantee.
