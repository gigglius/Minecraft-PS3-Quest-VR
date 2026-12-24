# Quest 3 port status

Date: 2026-12-24

This repository is a fork of Noext/mc-ps3-port. Upstream main is retained unchanged; Quest work is isolated on vr/quest3-android-foundation.

Added: Android Gradle application skeleton for arm64-v8a, NativeActivity entry point, runtime OpenXR loader discovery probe, GitHub Actions bootstrap APK workflow, and port/testing documentation.

Not implemented: OpenXR instance/system/session, OpenXR Vulkan enable2 integration, RSX/Vulkan device and queue adaptation, stereo eye rendering, head-pose camera injection, Touch controller mapping, or Android ARM64 build of the PS3 runtime/lifted game.

Next engineering task: audit third_party/ps3base, generated PPU/SPU code, SDL3 and Vulkan integration. Do not merge this foundation into upstream main until CI and review pass.
