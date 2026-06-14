/**
 * Zygisk API Header - Compatible with APatch / KernelSU / Magisk
 *
 * This header defines the Zygisk module interface.
 * Reference: https://github.com/topjohnwu/Magisk/blob/master/native/src/zygisk/api.h
 */

#pragma once

#include <jni.h>
#include <cstdint>
#include <string>
#include <vector>

// ---- API Version ----
#define ZYGISK_API_VERSION 4

namespace zygisk {

struct Api;
struct AppSpecializeArgs;
struct ServerSpecializeArgs;

// ---- Module Base Class ----
// All Zygisk modules must inherit from this
struct Module {
    // Called when the module is loaded into the target process.
    virtual int onLoad([[maybe_unused]] Api *api, [[maybe_unused]] JNIEnv *env) { return ZYGISK_API_VERSION; }

    // Called before the app process is specialized (before Zygote forks).
    virtual void preAppSpecialize([[maybe_unused]] AppSpecializeArgs *args) {}

    // Called after the app process is specialized (after Zygote forks).
    virtual void postAppSpecialize([[maybe_unused]] AppSpecializeArgs *args) {}

    // Called before the system server process is specialized.
    virtual void preServerSpecialize([[maybe_unused]] ServerSpecializeArgs *args) {}

    // Called after the system server process is specialized.
    virtual void postServerSpecialize([[maybe_unused]] ServerSpecializeArgs *args) {}

    virtual ~Module() = default;
};

// ---- App Specialize Args ----
struct AppSpecializeArgs {
    void *_app_specialize_args;

    // The following fields are populated by the framework before preAppSpecialize
    jint uid;
    jint gids_count;
    jint *gids;
    jint runtimeFlags;
    jint mountExternal;
    jstring seInfo;
    jstring niceName;
    jstring instructionSet;
    jstring appDataDir;
    jboolean isTopApp;
    jobject pkgDataInfo;
    jobject whitelistedDataInfo;
    jobject bindMountAppDataDirs;
    jobject bindMountSdkDirs;

    // Package name accessible in preAppSpecialize via JNI
    jstring packageName;
};

// ---- Server Specialize Args ----
struct ServerSpecializeArgs {
    jint uid;
    jint gid;
    jintArray gids;
    jint runtimeFlags;
    jlong permittedCapabilities;
    jlong effectiveCapabilities;
};

// ---- Zygisk API ----
struct Api {
    // Get the file descriptor of the module's directory
    int getModuleDir();

    // Check if a class exists in the current classloader
    bool classExists(const char *className);

    // Inline hooking: hook a native function
    void hookFunction(void *func, void *replace, void **original);

    // PLT hooking: register a PLT hook
    void pltHookRegister(const char *lib, const char *symbol, void *replace, void **original);

    // Commit all registered PLT hooks
    void pltHookCommit();

    // Connect to the companion daemon (runs in the module daemon process)
    int connectCompanion();

    // Set whether to use deny list mode (hides module from listed processes)
    void setDenyList(bool deny);

    // Get the JNIEnv for the current thread
    JNIEnv *getJNIEnv();
};

} // namespace zygisk

// ---- Entry Point ----
// Implement this function to return your Module instance.
// extern "C" [[gnu::visibility("default")]] zygisk::Module *zygisk_module_entry();
