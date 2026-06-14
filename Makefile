# ============================================================
# NERZyPatch Makefile
# Cross-compile Zygisk module using Android NDK toolchain
# ============================================================
#
# Usage:
#   make                    # Build all architectures
#   make arm64-v8a          # Build arm64 only
#   make armeabi-v7a        # Build armv7 only
#   make clean              # Clean build artifacts
#   make zip                # Build all + package flashable ZIP
#
# Prerequisites:
#   - Android NDK r26+ installed
#   - Set ANDROID_NDK_HOME env var, or install NDK via sdkmanager
#
# ============================================================

# ---- NDK Detection ----
ifdef ANDROID_NDK_HOME
  NDK_DIR := $(ANDROID_NDK_HOME)
else ifneq ($(wildcard ~/Library/Android/sdk/ndk),)
  NDK_DIR := $(shell ls -d ~/Library/Android/sdk/ndk/*/ 2>/dev/null | sort -V | tail -1)
else ifneq ($(wildcard ~/Android/Sdk/ndk),)
  NDK_DIR := $(shell ls -d ~/Android/Sdk/ndk/*/ 2>/dev/null | sort -V | tail -1)
else ifneq ($(wildcard /opt/android-ndk),)
  NDK_DIR := /opt/android-ndk
else
  $(error Android NDK not found. Set ANDROID_NDK_HOME or install NDK via sdkmanager)
endif

$(info Using NDK: $(NDK_DIR))

# ---- Toolchain ----
TOOLCHAIN_PREFIX := $(NDK_DIR)/toolchains/llvm/prebuilt/darwin-x86_64
CLANG           := $(TOOLCHAIN_PREFIX)/bin/clang
CLANGXX         := $(TOOLCHAIN_PREFIX)/bin/clang++

# ---- Source & Output ----
SRC_DIR         := app/src/main/cpp
SRC_CPP         := $(SRC_DIR)/nerZy_patch.cpp
SRC_C           := $(SRC_DIR)/external/libxdl/source/xdl.c
HEADERS         := $(SRC_DIR)/zygisk.hpp \
                   $(SRC_DIR)/external/libxdl/include/xdl.h
OUTPUT_DIR      := module/zygisk

# ---- Common Compiler Flags ----
COMMON_CFLAGS   := -Wall -Wextra -Werror -O2 -fPIC -fshort-wchar
COMMON_CPPFLAGS := -std=c++20 -fno-exceptions -fno-rtti \
                   -I$(SRC_DIR) \
                   -I$(SRC_DIR)/external/libxdl/include \
                   -I$(TOOLCHAIN_PREFIX)/sysroot/usr/include
COMMON_C_CFLAGS := -Wall -Wextra -O2 -fPIC \
                   -I$(SRC_DIR)/external/libxdl/include \
                   -I$(TOOLCHAIN_PREFIX)/sysroot/usr/include
COMMON_LDFLAGS  := -shared -Wl,--gc-sections -Wl,-z,relro,-z,now -llog -ldl

# Prebuilt libc++ static libraries
LIBCXX_ARM64    := $(SRC_DIR)/external/libcxx/libs/arm64-v8a
LIBCXX_ARMV7    := $(SRC_DIR)/external/libcxx/libs/armeabi-v7a

# ---- Architecture Configs ----
ARM64_TARGET    := aarch64-linux-android35
ARM64_CFLAGS    := --target=$(ARM64_TARGET)
ARM64_OUT       := $(OUTPUT_DIR)/arm64-v8a.so

ARMV7_TARGET    := armv7a-linux-androideabi35
ARMV7_CFLAGS    := --target=$(ARMV7_TARGET) -mfloat-abi=softfp -mfpu=vfpv3-d16
ARMV7_OUT       := $(OUTPUT_DIR)/armeabi-v7a.so

BUILD_DIR       := build

# ============================================================
# Targets
# ============================================================

.PHONY: all arm64-v8a armeabi-v7a clean zip check-ndk

all: arm64-v8a armeabi-v7a
	@echo ""
	@echo "========================================"
	@echo "  Build complete!"
	@echo "  Output: $(ARM64_OUT)"
	@echo "          $(ARMV7_OUT)"
	@echo "========================================"

arm64-v8a: check-ndk $(ARM64_OUT)

$(ARM64_OUT): $(SRC_CPP) $(SRC_C) $(HEADERS)
	@mkdir -p $(OUTPUT_DIR)
	@mkdir -p $(BUILD_DIR)/arm64-v8a
	@echo "[arm64-v8a] Compiling xdl.c..."
	$(CLANG) \
		$(COMMON_CFLAGS) $(ARM64_CFLAGS) \
		$(COMMON_C_CFLAGS) \
		-c $(SRC_C) \
		-o $(BUILD_DIR)/arm64-v8a/xdl.o
	@echo "[arm64-v8a] Compiling nerZy_patch.cpp..."
	$(CLANGXX) \
		$(COMMON_CFLAGS) $(ARM64_CFLAGS) \
		$(COMMON_CPPFLAGS) \
		-c $(SRC_CPP) \
		-o $(BUILD_DIR)/arm64-v8a/nerZy_patch.o
	@echo "[arm64-v8a] Linking..."
	$(CLANGXX) \
		--target=$(ARM64_TARGET) \
		-shared -Wl,--gc-sections -Wl,-z,relro,-z,now \
		$(BUILD_DIR)/arm64-v8a/nerZy_patch.o \
		$(BUILD_DIR)/arm64-v8a/xdl.o \
		$(LIBCXX_ARM64)/libc++_static.a \
		$(LIBCXX_ARM64)/libc++abi.a \
		-llog -ldl \
		-o $@
	@echo "[arm64-v8a] -> $@"

armeabi-v7a: check-ndk $(ARMV7_OUT)

$(ARMV7_OUT): $(SRC_CPP) $(SRC_C) $(HEADERS)
	@mkdir -p $(OUTPUT_DIR)
	@mkdir -p $(BUILD_DIR)/armeabi-v7a
	@echo "[armeabi-v7a] Compiling xdl.c..."
	$(CLANG) \
		$(COMMON_CFLAGS) $(ARMV7_CFLAGS) \
		$(COMMON_C_CFLAGS) \
		-c $(SRC_C) \
		-o $(BUILD_DIR)/armeabi-v7a/xdl.o
	@echo "[armeabi-v7a] Compiling nerZy_patch.cpp..."
	$(CLANGXX) \
		$(COMMON_CFLAGS) $(ARMV7_CFLAGS) \
		$(COMMON_CPPFLAGS) \
		-c $(SRC_CPP) \
		-o $(BUILD_DIR)/armeabi-v7a/nerZy_patch.o
	@echo "[armeabi-v7a] Linking..."
	$(CLANGXX) \
		--target=$(ARMV7_TARGET) \
		-shared -Wl,--gc-sections -Wl,-z,relro,-z,now \
		$(BUILD_DIR)/armeabi-v7a/nerZy_patch.o \
		$(BUILD_DIR)/armeabi-v7a/xdl.o \
		$(LIBCXX_ARMV7)/libc++_static.a \
		$(LIBCXX_ARMV7)/libc++abi.a \
		-llog -ldl \
		-o $@
	@echo "[armeabi-v7a] -> $@"

# ---- Package flashable ZIP ----
ZIP_NAME := NERZyPatch-v1.0.0.zip

zip: all
	@echo "[zip] Packaging $(ZIP_NAME)..."
	@cd module && zip -r9 ../$(ZIP_NAME) . -x "*.DS_Store"
	@echo "[zip] -> $(ZIP_NAME)"
	@echo "Flash this ZIP via APatch Manager."

clean:
	rm -rf $(BUILD_DIR) $(OUTPUT_DIR) $(ZIP_NAME)
	@echo "Cleaned build artifacts."

check-ndk:
	@test -f "$(CLANGXX)" || { \
		echo "Error: clang++ not found at $(CLANGXX)"; \
		echo "Please verify ANDROID_NDK_HOME or reinstall the NDK."; \
		exit 1; \
	}
