# index.html 文档

此文件是 Web 应用的入口页面。在本项目中，它代表了**受保护的源代码**。

## 1. 作用

它是标准的 HTML5 文件，包含网页结构、内联样式或脚本引用。在最终发布的 APK 中，**不应该包含原始的 `index.html`**。

## 2. 处理流程

1.  **开发阶段**: 开发者编辑 `index.html`。
2.  **构建阶段**: 运行 `encryptor` 工具，读取 `index.html`，生成 `index.html.bin`。
3.  **打包阶段**: 删除 `index.html`（或确保 Gradle 不打包它），仅保留 `index.html.bin`。
4.  **运行阶段**: Android App 读取 `index.html.bin`，通过 Chaos VM 还原为 HTML 内容，喂给 WebView。

## 3. 示例内容

```html
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <title>Encrypted WebIDE</title>
    <!-- 引用加密的 CSS -->
    <link rel="stylesheet" href="style.css"> 
</head>
<body>
    <h1>Hello from Encrypted World!</h1>
    <!-- 引用加密的 JS -->
    <script src="script.js"></script>
</body>
</html>
```

注意：HTML 中引用的资源（如 `style.css`）在 WebView 拦截请求时，也会被映射到对应的 `.bin` 文件（如 `style.css.bin`）进行解密。
