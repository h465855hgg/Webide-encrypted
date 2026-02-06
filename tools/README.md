# Asset Encryptor Tool

This tool encrypts (virtualizes) your HTML/JS/CSS files into a custom binary format that is decrypted at runtime by the Android C++ JNI layer.

## Compilation

You can compile the encryptor using any C++ compiler (e.g., g++, clang, MSVC).

```bash
g++ encryptor.cpp -o encryptor.exe
```

## Usage

```bash
./encryptor.exe <input_file> <output_file>
```

Example:

```bash
./encryptor.exe ../app/src/main/assets/index.html ../app/src/main/assets/index.bin
```

## How it works

The tool converts the source file into a stream of custom VM opcodes. The Android app contains a C++ interpreter that executes these opcodes to reconstruct the original file in memory, which is then served to the WebView.
