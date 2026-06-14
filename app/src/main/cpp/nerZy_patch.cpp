/**
 * NERZyPatch - Zygisk Module for APatch
 *
 * Main module source file.
 * This module runs inside Zygisk and is loaded by the APatch framework.
 */

#include "zygisk.hpp"
#include <nrlog.h>
#include <cstring>
#include <unistd.h>
#include <backdoor_syscall_num.h>

using namespace zygisk;

/**
 * NERZModule
 *
 * Implements the Zygisk Module interface.
 * Override the virtual methods to hook into the app lifecycle.
 */
class NERZModule : public Module {
private:
    Api *api = nullptr;
    JNIEnv *env = nullptr;

public:
    /**
     * Called when the module is first loaded into a process.
     */
    int onLoad(Api *api, JNIEnv *env) override {
        this->api = api;
        this->env = env;

        LOGI("NERZyPatch loaded in process (pid=%d)", getpid());

        return ZYGISK_API_VERSION;
    }

    /**
     * Called before the app process is specialized (before forking).
     * Read package info and decide whether to hook.
     */
    void preAppSpecialize(AppSpecializeArgs *args) override {
        if (!args || !env) return;

        if (args->packageName) {
            const char *pkgName = env->GetStringUTFChars(args->packageName, nullptr);
            if (pkgName) {
                LOGI("preAppSpecialize: packageName=%s", pkgName);

                // TODO: Add your package filtering logic here
                // Example: only hook specific packages
                // if (strcmp(pkgName, "com.target.app") != 0) {
                //     env->ReleaseStringUTFChars(args->packageName, pkgName);
                //     return;
                // }

                env->ReleaseStringUTFChars(args->packageName, pkgName);
            }
        }
    }

    /**
     * Called after the app process is specialized (after forking).
     * Install your hooks here.
     */
    void postAppSpecialize(AppSpecializeArgs *args) override {
        if (!args || !env) return;

        if (args->packageName) {
            const char *pkgName = env->GetStringUTFChars(args->packageName, nullptr);
            if (pkgName) {
                LOGI("postAppSpecialize: packageName=%s, uid=%d", pkgName, args->uid);

                // TODO: Implement your hooking logic here
                // - Native function hooking via api->hookFunction()
                // - PLT hooking via api->pltHookRegister() + api->pltHookCommit()
                // - Java method hooking via JNI reflection

                LOGI("Hooks installed for %s", pkgName);

                env->ReleaseStringUTFChars(args->packageName, pkgName);
            }
        }
    }

    /**
     * Called before the system server process is specialized.
     */
    void preServerSpecialize(ServerSpecializeArgs *args) override {
        LOGI("preServerSpecialize: uid=%d", args ? args->uid : -1);
    }

    /**
     * Called after the system server process is specialized.
     */
    void postServerSpecialize([[maybe_unused]] ServerSpecializeArgs *args) override {
        LOGI("postServerSpecialize");
    }
};

/**
 * Module entry point.
 * Called by the Zygisk framework to create the module instance.
 */
static NERZModule module_instance;

extern "C" __attribute__((visibility("default")))
Module *zygisk_module_entry() {
    LOGI("NERZyPatch entry point called");
    return &module_instance;
}
