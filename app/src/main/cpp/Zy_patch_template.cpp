/**
 * zy_patch_template
 *
 * Main module source file.
 * Uses the official Zygisk API from topjohnwu/Magisk.
 */

// Required for dev_t, ino_t (used by zygisk.hpp pltHookRegister)
#include <sys/types.h>

#include "zygisk.hpp"
#include <android/log.h>
#include <cstring>
#include <unistd.h>
#include <nrlog.h>

#define LOG_TAG "ZyPatch_template"

using namespace zygisk;

/**
 * NERZModule
 *
 * Implements the Zygisk ModuleBase interface.
 * Use REGISTER_ZYGISK_MODULE() to register with the framework.
 */
class zyPatchModule : public ModuleBase {
private:
    Api *api = nullptr;
    JNIEnv *env = nullptr;

public:
    /**
     * Called when the module is first loaded into a process.
     * 模块初始化加载
     */
    void onLoad(Api *api, JNIEnv *env) override {
        this->api = api;
        this->env = env;
        //LOGI("NERZyPatch loaded in process (pid=%d)", getpid());
    }

    /**
     * Called before the app process is specialized (before forking).
     * The process still has zygote's privilege here.
     * Use api->connectCompanion() here if you need root access.
     * fork后，app初始化前 app筛选
     */
    void preAppSpecialize(AppSpecializeArgs *args) override {
#ifdef __aarch64__ // 保证只在arm64中编译和加载
        if (!args || !env) return;

        // Read the nice_name (process name) to decide whether to hook
        if (args->nice_name) {
            const char *name = env->GetStringUTFChars(args->nice_name, nullptr);
            if (name) {
                LOGI("preAppSpecialize: nice_name=%s, uid=%d", name, args->uid);

                // TODO: Add your package filtering logic here
                // Example: only hook specific packages
                // if (strcmp(name, "com.target.app") != 0) {
                //     env->ReleaseStringUTFChars(args->nice_name, name);
                //     return;
                // }

                env->ReleaseStringUTFChars(args->nice_name, name);
            }
        }
        else
        {
#endif
END:
            // 没有命中注入的卸载模块
            api->setOption(zygisk::Option::DLCLOSE_MODULE_LIBRARY);
#ifdef __aarch64__
        }
#endif
    }

    /**
     * Called after the app process is specialized.
     * The process is now sandboxed with the app's permissions.
     * Install your hooks here.
     * APP初始化完成 执行具体逻辑
     */
    void postAppSpecialize(const AppSpecializeArgs *args) override {
        if (!args || !env) return;

        if (args->nice_name) {
            const char *name = env->GetStringUTFChars(args->nice_name, nullptr);
            if (name) {
                LOGI("postAppSpecialize: nice_name=%s, uid=%d", name, args->uid);

                // TODO: Implement your hooking logic here
                //
                // JNI Native Method Hooking:
                //   JNINativeMethod methods[] = {
                //       { "target_method", "(I)V", (void *) my_hook },
                //   };
                //   api->hookJniNativeMethods(env, "com/target/Class", methods, 1);
                //   *(void **) &orig_func = methods[0].fnPtr;
                //
                // PLT Hooking:
                //   api->pltHookRegister(dev, inode, "symbol", (void *) my_hook, (void **) &orig);
                //   api->pltHookCommit();
                //
                // Set denylist unmount:
                //   api->setOption(FORCE_DENYLIST_UNMOUNT);

                LOGI("postAppSpecialize done for %s", name);

                env->ReleaseStringUTFChars(args->nice_name, name);
            }
        }
    }

    /**
     * Called before the system server process is specialized.
     */
    void preServerSpecialize(ServerSpecializeArgs *args) override {
        LOGI("preServerSpecialize: uid=%d", args ? (int) args->uid : -1);
    }

    /**
     * Called after the system server process is specialized.
     */
    void postServerSpecialize([[maybe_unused]] const ServerSpecializeArgs *args) override {
        LOGI("postServerSpecialize");

        // TODO: Add system server hooks if needed
    }
};

// Register the module with Zygisk
REGISTER_ZYGISK_MODULE(NERZModule)
