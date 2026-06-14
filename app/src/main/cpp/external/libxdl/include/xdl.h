/**
 * xdl - Android Dynamic Linker Helper Library
 *
 * A helper library for interacting with the Android dynamic linker (linker/linker64).
 * Provides APIs to open libraries, resolve symbols, iterate loaded libraries, etc.
 *
 * Source: https://github.com/nicetester/xdl
 *
 * Usage:
 *   void *handle = xdl_open("libtarget.so", XDL_DEFAULT);
 *   void *sym = xdl_dsym(handle, "symbol_name", XDL_DEFAULT);
 *   xdl_close(handle);
 */

#pragma once

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// ---- Flags ----
#define XDL_DEFAULT     0x0000
#define XDL_TRY_FORCE   0x0001  // Try to force loading even if already loaded
#define XDL_FULL_PATH   0x0002  // Use full path for matching

// ---- Info Types ----
#define XDL_DI_DLPI_ADDR    0   // Base address (uintptr_t)
#define XDL_DI_DLPI_NAME    1   // Library name (const char *)
#define XDL_DI_DLPI_PHDR    2   // Program headers (const ElfW(Phdr) *)
#define XDL_DI_DLPI_PHNUM   3   // Number of program headers (size_t)

// ---- Structures ----

// Callback for xdl_iterate()
// Return 0 to continue iteration, non-zero to stop.
typedef int (*xdl_iterate_cb)(uintptr_t dlpi_addr, const char *dlpi_name, void *arg);

// Callback for xdl_addr()
// Return 0 to continue, non-zero to stop.
typedef int (*xdl_addr_cb)(uintptr_t dlpi_addr, const char *dlpi_name, void *dlpi_phdr, size_t dlpi_phnum, void *arg);

// ---- API Functions ----

/**
 * Open a shared library by name or path.
 * Similar to dlopen(), but uses the Android linker directly.
 *
 * @param filename  Library name (e.g., "libtarget.so") or full path.
 * @param flags     XDL_DEFAULT or XDL_TRY_FORCE.
 * @return          Handle on success, NULL on failure.
 */
void *xdl_open(const char *filename, int flags);

/**
 * Close a handle obtained from xdl_open().
 *
 * @param handle    Handle from xdl_open().
 * @return          0 on success, -1 on failure.
 */
int xdl_close(void *handle);

/**
 * Get the address of a symbol in a loaded library.
 * Similar to dlsym().
 *
 * @param handle    Handle from xdl_open(), or NULL to search all.
 * @param symbol    Symbol name to look up.
 * @param flags     XDL_DEFAULT.
 * @return          Symbol address on success, NULL on failure.
 */
void *xdl_dsym(void *handle, const char *symbol, int flags);

/**
 * Resolve an address to a symbol name and info.
 *
 * @param addr      Address to resolve.
 * @param info      Callback to receive symbol info.
 * @param arg       User data passed to callback.
 * @return          0 on success, -1 on failure.
 */
int xdl_addr(void *addr, xdl_addr_cb info, void *arg);

/**
 * Iterate over all loaded shared libraries.
 *
 * @param callback  Called for each loaded library.
 * @param arg       User data passed to callback.
 * @return          0 on success, -1 on failure.
 */
int xdl_iterate(xdl_iterate_cb callback, void *arg);

/**
 * Get information about a loaded library.
 *
 * @param handle    Handle from xdl_open().
 * @param info_type One of XDL_DI_DLPI_* constants.
 * @param out       Output pointer.
 * @return          0 on success, -1 on failure.
 */
int xdl_info(void *handle, int info_type, void *out);

/**
 * Get the path of a loaded library by name.
 *
 * @param filename  Library name to search for.
 * @param out_path  Output buffer for the full path.
 * @param out_size  Size of the output buffer.
 * @return          0 on success, -1 on failure.
 */
int xdl_get_path(const char *filename, char *out_path, size_t out_size);

#ifdef __cplusplus
}
#endif
