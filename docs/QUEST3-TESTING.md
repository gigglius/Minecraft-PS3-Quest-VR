# Quest 3 bootstrap testing

The Quest 3 Android bootstrap workflow builds an arm64-v8a debug APK. This artifact is a platform probe, not a playable Minecraft port.

After CI succeeds, download the APK artifact and install it with SideQuest or ADB. Launch Minecraft PS3 Quest VR from the headset library. Filter Android logcat for PS3QuestVR.

Expected log: Minecraft PS3 Quest VR Android bootstrap started (ARM64). If the headset exposes the system OpenXR loader, the log should report that the loader is ready and show the extension count. Otherwise it reports that the loader is unavailable.

The probe does not prove OpenXR instance/session creation, Vulkan device selection, swapchain creation, stereo rendering or game execution. Those require later implementation and hardware validation.
