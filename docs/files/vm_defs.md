# vm_defs.h 文档

此头文件定义了 **Chaos VM** 的指令集架构 (ISA) 和关键常量。它是编译器 (`encryptor.cpp` / `native-lib.cpp`) 和解释器之间的协议。

## 1. 核心常量

*   `SBOX[256]`: 一个 256 字节的静态查找表 (Substitution Box)。
    *   **作用**: 提供非线性变换。线性运算（如 XOR, ADD）容易被数学分析推导，S-Box 通过查表替换打破这种线性关系，类似于 AES 算法中的 SubBytes 步骤。
    *   **生成**: 这里的 S-Box 是硬编码的乱序数组。

## 2. 操作码 (Opcodes)

VM 支持以下指令，每个指令占 1 字节：

| Opcode | 十六进制 | 操作数 | 描述 |
| :--- | :--- | :--- | :--- |
| `OP_HALT` | `0x00` | 无 | 停止 VM 执行。 |
| `OP_MOV_IMM` | `0x10` | `reg_idx`, `imm8` | `R[reg] = imm8`。将立即数加载到寄存器。 |
| `OP_MOV_REG` | `0x11` | `dst_idx`, `src_idx` | `R[dst] = R[src]`。寄存器间赋值。 |
| `OP_ADD_REG` | `0x20` | `dst_idx`, `src_idx` | `R[dst] += R[src]`。寄存器加法 (模 256)。 |
| `OP_SUB_REG` | `0x21` | `dst_idx`, `src_idx` | `R[dst] -= R[src]`。寄存器减法。 |
| `OP_XOR_REG` | `0x22` | `dst_idx`, `src_idx` | `R[dst] ^= R[src]`。寄存器异或。 |
| `OP_SBOX_SUB`| `0x30` | `reg_idx` | `R[reg] = SBOX[R[reg]]`。对寄存器值进行 S-Box 替换。 |
| `OP_DECRYPT_BLOCK` | `0x40` | `cipher8` | 解密指令。计算 Mask，还原明文，输出，并更新寄存器状态。 |
| `OP_OUT` | `0x50` | `char8` | 直接输出字符（旧版本指令，现主要由 DECRYPT_BLOCK 替代）。 |

## 3. 寄存器定义

虽然 `vm_defs.h` 没有显式定义寄存器结构体（在实现文件中定义），但它隐含了 VM 拥有 **4 个通用寄存器 (R0-R3)** 的假设。

## 4. 使用指南

如果你需要扩展 VM 的指令集（例如增加乘法指令或跳转指令），需要在：
1.  本文件中添加新的 Opcode 宏定义。
2.  在 `native-lib.cpp` 的 `run_vm` switch-case 中添加对应的处理逻辑。
3.  在 `encryptor.cpp` 或 `compile_vm` 中添加生成该指令的逻辑（如果用于混淆）。
