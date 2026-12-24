# Quest 3 port status

Last reviewed: 2026-12-24

## Completed

- [x] Separate fork from Project Creeper; upstream files/history retained.
- [x] Isolated `vr/quest3-android-foundation` branch.
- [x] Android NativeActivity ARM64 bootstrap project.
- [x] OpenXR loader discovery and extension-enumeration probe.
- [x] GitHub Actions bootstrap APK workflow.
- [x] Repository audit: confirmed the ps3base runtime source is absent from this checkout and documented the verified desktop assumptions and blockers in [QUEST3-RUNTIME-AUDIT.md](QUEST3-RUNTIME-AUDIT.md).

## Not completed

- [ ] Verify CI and install the bootstrap on Quest 3.
- [ ] Restore/pin ps3base runtime source and inspect its Vulkan backend.
- [ ] Inventory x86-64-only dependencies and compiler assumptions in the runtime source.
- [ ] Port runtime and generated PPU/SPU code to ARM64.
- [ ] Create a real OpenXR instance/system/session and handle Android lifecycle.
- [ ] Connect Vulkan using Quest runtime requirements and runtime-compatible device/queue.
- [ ] Create OpenXR eye swapchains and render the Minecraft world independently for both eyes.
- [ ] Controller input, in-game VR camera/UI, Quest 3 performance and hardware validation.

## Build boundary

The current CI workflow builds only the Android/OpenXR discovery bootstrap, not Minecraft. The current Android native code does not create an OpenXR session or Vulkan swapchains. No playable Minecraft APK is available from this branch yet. Game code, keys, firmware and assets remain user-supplied and are excluded from CI.

See [QUEST3-ANDROID-PORT.md](QUEST3-ANDROID-PORT.md) for the architecture and [QUEST3-RUNTIME-AUDIT.md](QUEST3-RUNTIME-AUDIT.md) for source-level findings.
