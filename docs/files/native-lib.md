# native-lib.cpp 文档

此文件是本项目的**核心引擎**，实现了基于 JNI (Java Native Interface) 的 C++ 层逻辑。它不仅负责与 Android Java 层交互，还包含了完整的 Chaos VM 编译器和解释器实现。

## 1. 职责概览

*   **VM 编译器 (Compiler)**: 将原始数据（明文）编译成自定义的 Chaos VM 字节码。
*   **VM 解释器 (Interpreter)**: 解析字节码，执行虚拟指令，还原原始数据。
*   **环境绑定 (Environment Binding)**: 检查 Android 应用的包名/签名，确保代码只在授权的 App 中运行。
*   **JNI 接口**: 暴露 Java 方法供 Kotlin 调用 (`encryptData`, `decryptData`, `decryptAsset`)。
*   **字符串混淆**: 使用 C++ 模板在编译期对敏感字符串（如 Log Tag、包名）进行 XOR 加密，防止 `strings` 命令扫描。

## 2. 核心函数详解

### 2.1 `check_signature`
```cpp
bool check_signature(JNIEnv* env, jobject context)
```
*   **功能**: 安全检查。获取当前 App 的包名，并与硬编码的允许包名 (`com.example.webide_encrypted`) 进行比对。
*   **混淆**: 包名字符串在编译时被加密，运行时解密。
*   **作用**: 如果包名不匹配（例如 APK 被篡改或重打包），返回 `false`。这会导致解密函数初始化错误的 VM 寄存器，从而解密出乱码。

### 2.2 `compile_vm`
```cpp
std::vector<uint8_t> compile_vm(const std::vector<uint8_t>& plaintext)
```
*   **功能**: 将输入数据转化为 VM 指令流。
*   **流程**:
    1.  **随机初始化**: 生成 4 个随机数作为寄存器 `R0-R3` 的初始值，并生成对应的 `MOV_IMM` 指令。
    2.  **插入垃圾指令 (Junk Code)**: 在有效指令间随机插入无意义的计算（如 `ADD R1, R2`），增加逆向难度。
    3.  **计算密文**: 利用当前寄存器状态生成掩码 (`mask = R0^R1^R2^R3`)，与明文异或得到密文块。
    4.  **状态滚动**: 更新寄存器状态（模拟 VM 执行），确保后续计算基于最新的上下文。
    5.  **输出**: 生成 `OP_DECRYPT_BLOCK` 指令。

### 2.3 `run_vm`
```cpp
std::vector<uint8_t> run_vm(const std::vector<uint8_t>& bytecode, bool env_valid)
```
*   **功能**: 虚拟 CPU，执行字节码。
*   **参数**: `env_valid` 决定了是否正确加载初始密钥。如果为 `false`，它会加载错误的密钥，导致解密失败（但不会 Crash，增加调试困惑）。
*   **指令集支持**: 
    *   `MOV_IMM`: 加载立即数。
    *   `MOV_REG`, `ADD_REG`, `XOR_REG`: 寄存器运算。
    *   `SBOX_SUB`: S-Box 非线性变换。
    *   `DECRYPT_BLOCK`: 核心解密指令，还原数据并输出。

### 3. JNI 导出方法

| Java 方法名 | C++ 实现函数 | 描述 |
| :--- | :--- | :--- |
| `initRandom` | `Java_..._initRandom` | 初始化随机数种子 (srand)。 |
| `encryptData` | `Java_..._encryptData` | **动态加密**。接收 ByteArray，返回编译后的字节码。用于将用户生成的内容转为受保护格式。 |
| `decryptData` | `Java_..._decryptData` | **动态解密**。接收字节码，返回明文。 |
| `decryptAsset` | `Java_..._decryptAsset` | **静态资源解密**。直接从 `AssetManager` 读取 `.bin` 文件并解密，无需 Java 层读取文件，效率更高。 |

## 4. 安全特性总结

1.  **无明文密钥**: 密钥是动态生成的指令序列，没有固定的 Key 存储在 `.so` 中。
2.  **状态依赖**: 每一个字节的解密都依赖于前一个字节导致的寄存器状态变化。
3.  **环境感知**: 只有在正确的 App 包名下运行，解密逻辑才正确。
