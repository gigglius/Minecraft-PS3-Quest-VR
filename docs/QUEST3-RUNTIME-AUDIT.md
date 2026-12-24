# Quest 3 runtime audit — 2026-12-24

## Scope and evidence

Audited the repository tree at branch `vr/quest3-android-foundation` (tip before this audit: `26141d937fbab3804b03508f2b6c1172c580bffd`), plus `README.md`, `docs/BUILDING.md`, `docs/requirements.md`, `docs/HOW-IT-WORKS.md`, `tools/env.sh`, `tools/build.sh`, and the Android bootstrap sources.

## Critical source availability finding

The repository tree does **not** contain `third_party/ps3base`, a `.gitmodules` entry, or any runtime source tree. `tools/env.sh` defaults `PS3BASE` to `$ROOT/third_party/ps3base`; `tools/build.sh` fails unless that directory exists. The README identifies ps3base as a separate upstream runtime forked from `snuri00/GoWA-pc`.

Consequently, the actual runtime and its Vulkan backend cannot be inspected or patched from this checkout. No Vulkan backend file, platform abstraction, dependency list, or runtime CMake target is present in the branch. This is the immediate blocker for a truthful ARM64 runtime port and real game stereo rendering.

## Confirmed desktop assumptions

| Area | Repository-stated requirement | Quest consequence |
|---|---|---|
| CPU / generated code | Linux x64; x86-64 with AVX2 / x86-64-v3; generated code documented as targeting x86-64 | Existing generated output cannot be treated as arm64-v8a; the lifter/code generator and emitted code need an ARM64 target and architecture audit |
| Compiler | clang/clang++; GCC unsupported because SPU float helpers use a macro named `slow` that GCC mishandles | Keep Clang; test Android NDK Clang separately. The GCC note is not evidence that Clang is ARM-incompatible |
| Host OS | Linux x64 | Android platform and lifecycle implementation are absent from the game runtime |
| Graphics | SDL3 and Vulkan headers/loader; RSX command stream replayed through Vulkan | Need the actual RSX backend source to replace desktop surface/swapchain assumptions with OpenXR-owned Vulkan images |
| Build | CMake + Ninja; `tools/build.sh` configures sibling ps3base and builds `ps3base` | Existing Android CMake target builds only the NativeActivity bootstrap, not ps3base or the game |
| Dependencies | SDL3, Vulkan headers/loader documented; runtime dependency inventory absent | Full transitive dependency and POSIX/Linux API audit remains blocked until ps3base source is available |

## Current Android/OpenXR implementation boundary

`android/app/src/main/cpp/native_activity.cpp` dynamically loads `libopenxr_loader.so`, resolves `xrGetInstanceProcAddr`, and probes extension enumeration. It does not create an OpenXR instance, select a system, create a session/reference space, create a Vulkan instance/device, create eye swapchains, acquire/wait/release images, or submit frames.

The Android CMake target builds only `native_activity.cpp` and links Android/log/dl. The current manifest registers a NativeActivity. There is no game runtime target or connection from the bootstrap to RSX rendering.

## Required engineering sequence

1. Restore or vendor the correctly licensed ps3base runtime source as a pinned submodule/dependency, with its existing NOTICE attribution preserved. Do not guess at its Vulkan interfaces.
2. Establish a reproducible Linux x64 baseline build before changing shared runtime code.
3. Inventory runtime CMake targets, source files, host APIs, SIMD/intrinsics, inline assembly, compiler flags, atomics/alignment assumptions, and Vulkan/SDL surface ownership. Classify each as portable, conditional, or requiring an Android implementation.
4. Add an Android arm64-v8a toolchain/configuration and port runtime primitives incrementally. Keep the x64 target working.
5. Make the lifter/generated PPU and SPU code target ARM64. Audit generated intrinsics and any host-specific assembly; compile and run generated-code tests on ARM64.
6. Implement Android OpenXR lifecycle and a real Vulkan binding using the Quest runtime's Vulkan requirements. Use the runtime-selected Vulkan instance/device/queue and synchronize queue access with the runtime backend.
7. Add OpenXR swapchain acquire/wait/release and frame timing. Route the RSX renderer through each eye's runtime-owned swapchain image, rendering the game world independently for both `XrView` poses and FOVs.
8. Validate on Quest 3 hardware: session lifecycle, frame timing, both eye images, input, thermal/performance, and game behavior.

## Explicit non-claims

No ps3base source audit, runtime ARM64 port, real OpenXR session, Quest Vulkan interop, or Minecraft stereo rendering has been completed in this change. The existing bootstrap remains a loader-discovery probe only. No playable APK is claimed.
