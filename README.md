# WebIDE Encrypted (Chaos VM Edition)

本项目实现了一套基于 **C++ 混沌虚拟机 (Chaos VM)** 的 Android 资源保护方案。它能够将 HTML/JS/CSS 等前端资源编译成自定义的虚拟指令集 (Bytecode)，并在 Android Native 层 (JNI) 通过内置虚拟机实时解释还原，直接流式传输给 WebView 渲染。

整个过程**内存不落地**，极大增加了逆向分析的难度。

## 核心特性

1.  **Chaos VM (混沌虚拟机)**:
    *   拥有 4 个 32 位动态寄存器 (`R0`-`R3`)。
    *   基于 AES S-Box 的非线性变换。
    *   指令流中包含大量随机生成的“垃圾指令” (Junk Code)，混淆视听。
    *   状态随数据流实时滚动 (Rolling State)，无固定密钥。

2.  **环境绑定 (Anti-Tamper)**:
    *   Native 层校验 App 包名/签名。
    *   校验失败不会直接崩溃，而是**污染 VM 初始状态**，导致解密出乱码，让攻击者难以定位检测点（软性防御）。

3.  **全链路加密**:
    *   PC 端/手机端均可生成加密字节码。
    *   WebView 拦截请求 -> JNI 读取加密 Asset -> VM 解释 -> 返回内存流 -> 渲染。

## 快速开始

### 1. 编译加密工具 (PC 端)

如果你想在电脑上批量加密资源，请先编译工具：

```bash
g++ tools/encryptor.cpp -o tools/encryptor.exe
```

### 2. 加密资源

使用编译好的工具将 `html`, `js`, `css` 转换为 `.bin` 文件：

```bash
./tools/encryptor.exe input.js output.js.bin
```

### 3. Android 运行

直接使用 Android Studio 打开项目并运行。App 启动后会加载 `assets` 目录下的 `.bin` 文件并在内存中解密显示。

---

## 文档导航

*   [项目文件结构说明 (docs/FILE_STRUCTURE.md)](docs/FILE_STRUCTURE.md)
*   [加密与虚拟化实现原理 (docs/ARCHITECTURE.md)](docs/ARCHITECTURE.md)
