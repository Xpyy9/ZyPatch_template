# NERZyPatch

A Zygisk module for APatch.

## Project Structure

```
NERZyPatch/
├── app/
│   └── src/main/
│       ├── cpp/
│       │   ├── CMakeLists.txt        # CMake build for native code
│       │   ├── zygisk.hpp            # Zygisk API header
│       │   └── nerZy_patch.cpp       # Main module source
│       └── AndroidManifest.xml
├── module/
│   ├── module.prop                   # Module metadata
│   └── customize.sh                  # Installation script
├── build.gradle.kts                  # Root Gradle build
├── settings.gradle.kts               # Gradle settings
└── gradle.properties                 # Gradle properties
```

## Building

### Prerequisites

- Android SDK with NDK (API 27+)
- JDK 17+

### Build Steps

1. **Build the native library:**
   ```bash
   ./gradlew assembleRelease
   ```

2. **Package as flashable ZIP:**
   ```bash
   mkdir -p module/zygisk
   cp app/build/intermediates/cmake/release/obj/arm64-v8a/libnerzypatch.so module/zygisk/arm64-v8a.so
   cp app/build/intermediates/cmake/release/obj/armeabi-v7a/libnerzypatch.so module/zygisk/armeabi-v7a.so

   cd module && zip -r ../NERZyPatch-v1.0.0.zip . && cd ..
   ```

3. **Flash via APatch:**
   - Transfer `NERZyPatch-v1.0.0.zip` to your device
   - Open APatch Manager → Modules → Install from storage
   - Select the ZIP file and reboot

## Zygisk API

The module uses the Zygisk API v4. Key lifecycle methods:

- `onLoad()` — Module initialization
- `preAppSpecialize()` — Before app process fork
- `postAppSpecialize()` — After app process fork (install hooks)
- `preServerSpecialize()` — Before system server specialization
- `postServerSpecialize()` — After system server specialization

## License

MIT
