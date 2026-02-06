# CMakeLists.txt 文档

此文件是 Android NDK 构建系统的配置文件，指导 CMake 如何编译 C++ 代码并生成 `.so` 动态库。

## 1. 核心配置

### 1.1 `cmake_minimum_required`
指定 CMake 的最低版本要求（通常由 Android Studio 自动生成）。

### 1.2 `add_library`
```cmake
add_library(
        webide_encrypted
        SHARED
        native-lib.cpp)
```
*   **库名称**: `webide_encrypted`。生成的库文件名为 `libwebide_encrypted.so`。
*   **类型**: `SHARED` (动态链接库)。
*   **源文件**: 指定包含 `native-lib.cpp`。

### 1.3 `find_library`
查找 Android 系统提供的日志库 `liblog`，用于在 C++ 代码中输出 Logcat 日志。

### 1.4 `target_link_libraries`
将我们的 `webide_encrypted` 库与 Android 系统库（`log`, `android`）链接。
*   `log`: 用于 `__android_log_print`。
*   `android`: 用于 AssetManager API (`AAssetManager_fromJava` 等)。

## 2. 编译选项

虽然当前文件主要使用默认配置，但如果需要开启高级优化或安全特性，可以在此添加：
*   `-fvisibility=hidden`: 隐藏非 JNI 导出符号，防止被轻易分析内部函数。
*   `-O3`: 开启最高级优化，不仅提高运行速度，有时也会让汇编代码更难阅读。
*   `-s`: 去除符号表（通常在 Gradle 的 release配置中处理，但也可以在此强制）。

## 3. 构建产物

构建完成后，Gradle 会将生成的 `.so` 文件打包进 APK 的 `lib/<abi>/` 目录下（如 `lib/arm64-v8a/libwebide_encrypted.so`）。
