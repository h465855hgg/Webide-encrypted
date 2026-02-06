# MainActivity.kt 文档

此文件是 Android 应用程序的入口点 (Entry Point)，负责 UI 展示、WebView 管理以及 Java 层与 Native 层的桥接。

## 1. 核心职责

*   **加载 Native 库**: 在 `companion object` 中加载 `libwebide_encrypted.so`。
*   **UI 渲染**: 使用 Jetpack Compose 构建现代化 UI。
*   **WebView 拦截**: 核心逻辑所在。拦截 WebView 的网络请求，将虚拟 URL 重定向到加密的 Assets 资源。
*   **资源解密**: 调用 Native 方法解密资源流，提供给 WebView 渲染。

## 2. 关键组件

### 2.1 Native 接口声明
```kotlin
external fun initRandom()
external fun encryptData(input: ByteArray): ByteArray?
external fun decryptData(input: ByteArray): ByteArray?
external fun decryptAsset(assetManager: AssetManager, filename: String): ByteArray?
```
这里声明了与 C++ 层对应的函数。`encryptData` 和 `decryptData` 提供了通用的加解密能力，而 `decryptAsset` 则是针对 Asset 文件的优化版本。

### 2.2 `WebViewComponent`与 `shouldInterceptRequest`

这是实现“无文件解密渲染”的关键。

```kotlin
webViewClient = object : WebViewClient() {
    override fun shouldInterceptRequest(view: WebView?, request: WebResourceRequest?): WebResourceResponse? {
        // ...
    }
}
```

**工作流程**:
1.  **拦截**: WebView 发起请求（如 `https://app.local/style.css`）。
2.  **识别**: 检查 URL 是否匹配虚拟域名 `app.local`。
3.  **映射**: 将 URL 路径映射到 Assets 中的加密文件（例如 `style.css` -> `style.css.bin`）。
4.  **解密**: 调用 `activity.decryptAsset(...)`。C++ 层读取文件、解密、返回明文 `ByteArray`。
5.  **响应**: 使用 `WebResourceResponse` 将解密后的内存流直接返回给 WebView。
    *   **重要**: 数据完全在内存中流转，**从未写入 SD 卡**。

### 2.3 `MainScreen`
简单的 Compose UI，包含一个按钮用于启动 WebView。这只是演示入口，实际应用中可能直接启动 WebView。

## 3. 安全性设计

*   **内存驻留**: 解密后的 HTML/JS/CSS 仅存在于内存流中，WebView 渲染完毕后即释放，无法被普通的文件管理器查看。
*   **虚拟域名**: 使用 `https://app.local` 既规避了跨域问题 (CORS)，又隐藏了真实的文件路径。

## 4. 扩展说明

如果需要支持 POST 请求加密或 WebSocket 加密，可以在此文件中利用 `encryptData` / `decryptData` 方法对网络层数据进行拦截和处理。
