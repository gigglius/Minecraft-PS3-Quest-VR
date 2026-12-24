# Quest 3 Android / OpenXR port plan

## Verified upstream constraints

Project Creeper is a PS3 static recompilation, not a portable game engine. Its current build instructions require Linux x64, clang, SDL3, Vulkan headers, an AVX2 CPU, and a Vulkan-capable desktop GPU. The runtime replays the PS3 RSX command stream through Vulkan. PPU and SPU code is generated from the player's own decrypted BLES01976 v01.02 files.

The current tools/build.sh configures the sibling third_party/ps3base runtime and builds ps3base. tools/env.sh assumes that runtime checkout exists at that path unless PS3BASE is overridden. The existing repository tree does not expose an Android app or OpenXR layer. Android ARM64 therefore requires porting both the PS3 runtime and title-specific lifted output; an APK wrapper alone cannot run the desktop executable.

## Target architecture

- Android NativeActivity: lifecycle, storage and logging.
- OpenXR: Quest runtime discovery, Android instance extensions, instance/system/session lifecycle, reference spaces, view configuration, frame timing and pause/resume.
- Vulkan: adapt the PS3 RSX-to-Vulkan backend to OpenXR Vulkan requirements; use the runtime-compatible Vulkan instance/device/queue; render each XrView into its own swapchain image and synchronize queue submissions.
- Runtime: remove x86-64-only assumptions, compiler flags and host dependencies; build generated PPU/SPU code for arm64-v8a; audit SIMD, atomics, alignment and system-library replacements.
- Input: map tracked Quest Touch controllers to the PS3 pad model while preserving gamepad input.
- UX: stereo first-person camera, locomotion options, mining/placing, inventory, crafting, menus, HUD and supported vehicles/cutscenes.

## Stages

1. Bootstrap (started): Android ARM64 NativeActivity APK and OpenXR loader discovery probe. This validates packaging only; it does not create an OpenXR instance or render the game.
2. Runtime audit: identify x86-64 assumptions and exact runtime targets/dependencies; retain a desktop regression build.
3. ARM64 runtime: add Android toolchain support and port runtime plus generated code incrementally.
4. OpenXR session: initialize Android OpenXR, wait for READY, handle pause/resume and loss-pending, create session and spaces.
5. Vulkan interop: query OpenXR Vulkan requirements, use compatible device/queue, create eye swapchains and implement acquire/wait/release/frame submission.
6. Stereo camera: feed tracked head pose and per-eye FOV/projection into the game's camera without breaking non-VR mode.
7. Controllers/UI: map tracked controllers and implement VR gameplay, menus, inventory and crafting.
8. Performance: profile on Quest 3 hardware; validate thermal behavior, frame pacing and long sessions.
9. Release: package a user-installable ARM64 APK. Game code, keys, firmware and assets remain user-supplied and are excluded from CI.

## Status

- [x] Separate fork from Project Creeper; upstream files/history retained.
- [x] Isolated vr/quest3-android-foundation branch.
- [x] Android NativeActivity ARM64 bootstrap project.
- [x] OpenXR loader discovery and extension-enumeration probe.
- [x] GitHub Actions bootstrap APK workflow.
- [ ] Verify CI and install on Quest 3.
- [ ] OpenXR instance/session and Vulkan interop.
- [ ] ARM64 port of PS3 runtime and lifted game.
- [ ] Stereo rendering and controller gameplay.

## Build boundary

CI intentionally builds only the Android/OpenXR discovery bootstrap, not Minecraft. The upstream game build remains x86-64-only until its runtime, generated code and dependencies are ported and tested. No copyrighted game data is stored here.
