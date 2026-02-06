# encryptor.cpp 文档

此文件是**宿主端加密工具**的源码。它运行在开发者的 PC（Windows/Linux/Mac）上，用于在构建阶段将源代码文件（HTML/JS/CSS）预编译为 Chaos VM 字节码。

## 1. 作用

在 Android App 打包之前，开发者需要运行此工具处理 `assets` 目录下的原始文件。它将 `index.html` 转换为 `index.html.bin`。

## 2. 与 `native-lib.cpp` 的关系

`encryptor.cpp` 包含了与 `native-lib.cpp` 中 `compile_vm` 函数**完全相同**的编译逻辑。

*   **encryptor.cpp**: 用于**预编译**静态资源。
*   **native-lib.cpp**: 包含**解释器**（用于运行资源）和**即时编译器**（用于处理运行时产生的动态数据）。

两者共享 `vm_defs.h` 定义的指令集和 S-Box。如果修改了 `vm_defs.h`，必须重新编译 `encryptor` 工具和 Android App 的 `.so` 库，否则会导致编解码不匹配。

## 3. 主要逻辑

1.  **文件 IO**: 读取命令行参数指定的输入文件。
2.  **VM 编译**:
    *   初始化寄存器。
    *   遍历输入文件的每一个字节。
    *   生成混淆指令和解密指令。
3.  **写入输出**: 将生成的二进制 Opcode 写入输出文件。

## 4. 使用方法

编译工具：
```bash
g++ encryptor.cpp -o encryptor.exe -std=c++11
```

运行工具：
```bash
./encryptor.exe input_file output_file
# 示例
./encryptor.exe ../app/src/main/assets/index.html ../app/src/main/assets/index.html.bin
```

## 5. 注意事项

*   **同步更新**: 修改加密算法时，必须同时更新本工具和 App 端的解释器。
*   **随机性**: 每次运行工具生成的 `.bin` 文件内容都**完全不同**（因为使用了随机种子和随机垃圾指令），即使源文件没有变化。这导致每次发布的 APK 二进制指纹都不同，具有一定的多态性。
