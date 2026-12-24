#include <android/log.h>
#include <android/native_activity.h>
#include <dlfcn.h>
#include <openxr/openxr.h>

namespace {
constexpr const char* kTag = "PS3QuestVR";
void log_info(const char* message) { __android_log_write(ANDROID_LOG_INFO, kTag, message); }
void inspect_openxr_loader() {
    // Use the headset system loader; do not bundle or replace the vendor loader.
    void* loader = dlopen("libopenxr_loader.so", RTLD_NOW | RTLD_LOCAL);
    if (!loader) { __android_log_print(ANDROID_LOG_WARN, kTag, "OpenXR loader unavailable: %s", dlerror()); return; }
    auto get_proc_addr = reinterpret_cast<PFN_xrGetInstanceProcAddr>(dlsym(loader, "xrGetInstanceProcAddr"));
    if (!get_proc_addr) { log_info("Loader found, but xrGetInstanceProcAddr is missing."); return; }
    PFN_xrEnumerateInstanceExtensionProperties enumerate_extensions = nullptr;
    const XrResult lookup = get_proc_addr(XR_NULL_HANDLE, "xrEnumerateInstanceExtensionProperties", reinterpret_cast<PFN_xrVoidFunction*>(&enumerate_extensions));
    if (XR_FAILED(lookup) || !enumerate_extensions) { __android_log_print(ANDROID_LOG_WARN, kTag, "Could not resolve extension enumeration: %d", static_cast<int>(lookup)); return; }
    uint32_t count = 0;
    const XrResult result = enumerate_extensions(nullptr, 0, &count, nullptr);
    if (XR_SUCCEEDED(result)) __android_log_print(ANDROID_LOG_INFO, kTag, "OpenXR loader ready; extensions: %u", count);
    else __android_log_print(ANDROID_LOG_WARN, kTag, "OpenXR extension probe returned %d", static_cast<int>(result));
    // Keep the loader resident for the activity lifetime.
}
void on_destroy(ANativeActivity*) { log_info("Native activity destroyed."); }
}
extern "C" void ANativeActivity_onCreate(ANativeActivity* activity, void*, size_t) {
    activity->callbacks->onDestroy = on_destroy;
    log_info("Minecraft PS3 Quest VR Android bootstrap started (ARM64).");
    inspect_openxr_loader();
}
