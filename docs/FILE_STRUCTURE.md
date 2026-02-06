# 项目文件结构说明

本文档详细介绍了项目中关键文件的用途和职责。

## 根目录

*   **`README.md`**: 项目总览和快速开始指南。
*   **`tools/`**: 存放 PC 端加密工具源码。
    *   **`encryptor.cpp`**: C++ 编写的加密编译器。它读取源文件，生成包含随机混淆指令的 VM 字节码，并输出为二进制文件。

## Android 工程 (`app/`)

### Native 层 (`app/src/main/cpp/`)

这是核心安全逻辑所在目录，编译后生成 `libwebide_encrypted.so`。

*   **`vm_defs.h`**: **虚拟机指令集定义**。
    *   定义了 VM 的 Opcode（操作码），如 `OP_MOV_IMM` (立即数加载), `OP_XOR_REG` (寄存器异或), `OP_SBOX_SUB` (S盒替换) 等。
    *   定义了静态 S-Box 表（用于非线性变换）。
    *   此文件被 PC 端加密工具和 Android 端解密库共享。

*   **`native-lib.cpp`**: **JNI 接口与 VM 解释器**。
    *   `check_signature()`: 环境检测函数。检查当前 App 包名是否合法。如果不合法，会返回 false，导致后续 VM 初始化使用错误的 Key。
    *   `run_vm()`: **核心解释器**。它模拟 CPU 执行字节码。包含一个 `while` 循环和 `switch-case` 结构，逐条执行 Opcode，还原数据。
    *   `compile_vm()`: (可选) 端侧加密编译器。允许 Android App 在手机上把明文数据编译成字节码。
    *   `Java_..._decryptAsset`: JNI 导出函数，供 Java 层调用。读取 Asset -> 运行 VM -> 返回 `byte[]`。

*   **`CMakeLists.txt`**: CMake 构建脚本。定义了如何编译上述 C++ 代码并链接 Android 系统库 (log, android)。

### Java/Kotlin 层 (`app/src/main/java/...`)

*   **`MainActivity.kt`**: **主界面与 WebView 桥接**。
    *   `System.loadLibrary("webide_encrypted")`: 加载 Native 库。
    *   `external fun decryptAsset(...)`: 声明 JNI 接口。
    *   `WebViewClient.shouldInterceptRequest`: **资源拦截器**。
        *   它拦截所有 `https://app.local/` 开头的请求。
        *   根据 URL 后缀（如 `.css`）推断 MIME 类型。
        *   调用 Native 接口读取对应的 `.bin` 文件并解密。
        *   将解密后的内存数据流 (`ByteArrayInputStream`) 直接返回给 WebView。

### 资源目录 (`app/src/main/assets/`)

*   **`index.html.bin`**: 加密后的 HTML 主页。
*   **`style.css.bin`**: 加密后的样式表。
*   **`script.js.bin`**: 加密后的脚本文件。
*   *(注意：原始的 .html, .css, .js 文件在加密后已被删除，以防泄露)*
