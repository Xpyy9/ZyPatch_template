/**
 * xdl.c - xdl library stub implementation
 *
 * TODO: Replace this with the actual xdl source from:
 *   https://github.com/nicetester/xdl
 *
 * This stub provides basic implementations using standard dlopen/dlsym
 * for development and testing. The real xdl uses Android linker internals
 * for more reliable behavior in injected processes.
 */

#include "xdl.h"

#include <dlfcn.h>
#include <string.h>
#include <stdio.h>
#include <link.h>
#include <android/log.h>

#define XDL_LOG_TAG "xdl"
#define XDL_LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, XDL_LOG_TAG, __VA_ARGS__)
#define XDL_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, XDL_LOG_TAG, __VA_ARGS__)

void *xdl_open(const char *filename, int flags) {
    (void)flags;
    if (!filename) return NULL;

    void *handle = dlopen(filename, RTLD_NOW);
    if (!handle) {
        XDL_LOGE("xdl_open(%s) failed: %s", filename, dlerror());
    } else {
        XDL_LOGD("xdl_open(%s) -> %p", filename, handle);
    }
    return handle;
}

int xdl_close(void *handle) {
    if (!handle) return -1;
    int ret = dlclose(handle);
    XDL_LOGD("xdl_close(%p) -> %d", handle, ret);
    return ret;
}

void *xdl_dsym(void *handle, const char *symbol, int flags) {
    (void)flags;
    if (!symbol) return NULL;

    void *addr = dlsym(handle, symbol);
    if (!addr) {
        XDL_LOGD("xdl_dsym(%p, %s) not found", handle, symbol);
    } else {
        XDL_LOGD("xdl_dsym(%p, %s) -> %p", handle, symbol, addr);
    }
    return addr;
}

int xdl_addr(void *addr, xdl_addr_cb info, void *arg) {
    (void)addr;
    (void)info;
    (void)arg;
    // TODO: Implement using dl_iterate_phdr or linker internals
    XDL_LOGD("xdl_addr: not yet implemented");
    return -1;
}

int xdl_iterate(xdl_iterate_cb callback, void *arg) {
    // TODO: Implement using dl_iterate_phdr
    (void)callback;
    (void)arg;
    XDL_LOGD("xdl_iterate: not yet implemented");
    return -1;
}

int xdl_info(void *handle, int info_type, void *out) {
    (void)handle;
    (void)info_type;
    (void)out;
    // TODO: Implement using linker internals
    XDL_LOGD("xdl_info: not yet implemented");
    return -1;
}

int xdl_get_path(const char *filename, char *out_path, size_t out_size) {
    (void)filename;
    (void)out_path;
    (void)out_size;
    // TODO: Implement using /proc/self/maps or linker internals
    XDL_LOGD("xdl_get_path: not yet implemented");
    return -1;
}
