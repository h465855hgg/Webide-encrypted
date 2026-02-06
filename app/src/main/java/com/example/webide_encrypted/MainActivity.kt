package com.example.webide_encrypted

import android.content.res.AssetManager
import android.os.Bundle
import android.webkit.MimeTypeMap
import android.webkit.WebResourceRequest
import android.webkit.WebResourceResponse
import android.webkit.WebView
import android.webkit.WebViewClient
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.compose.foundation.layout.*
import androidx.compose.material3.Button
import androidx.compose.material3.Text
import androidx.compose.material3.TextField
import androidx.compose.runtime.*
import androidx.compose.ui.Modifier
import androidx.compose.ui.unit.dp
import androidx.compose.ui.viewinterop.AndroidView
import com.example.webide_encrypted.ui.theme.WebideencryptedTheme
import java.io.ByteArrayInputStream
import java.nio.charset.StandardCharsets

class MainActivity : ComponentActivity() {

    // Load native library
    companion object {
        init {
            System.loadLibrary("webide_encrypted")
        }
    }

    // Native method declaration
    external fun initRandom()
    external fun encryptData(input: ByteArray): ByteArray?
    external fun decryptData(input: ByteArray): ByteArray?
    external fun decryptAsset(assetManager: AssetManager, filename: String): ByteArray?

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        initRandom() // Initialize RNG
        
        setContent {
            WebideencryptedTheme {
                MainScreen(this)
            }
        }
    }
}

@Composable
fun MainScreen(activity: MainActivity) {
    var showWebView by remember { mutableStateOf(false) }

    Column(modifier = Modifier.fillMaxSize().padding(16.dp)) {
        if (!showWebView) {
            Text("Encrypted Asset Demo")
            Text("This demo loads HTML, CSS, and JS from encrypted assets.")
            Spacer(modifier = Modifier.height(16.dp))
            Button(onClick = { showWebView = true }) {
                Text("Launch Encrypted App")
            }
        } else {
            Button(onClick = { showWebView = false }) {
                Text("Close")
            }
            WebViewComponent(activity)
        }
    }
}

@Composable
fun WebViewComponent(activity: MainActivity) {
    AndroidView(
        modifier = Modifier.fillMaxSize(),
        factory = { context ->
            WebView(context).apply {
                settings.javaScriptEnabled = true
                webViewClient = object : WebViewClient() {
                    override fun shouldInterceptRequest(
                        view: WebView?,
                        request: WebResourceRequest?
                    ): WebResourceResponse? {
                        val url = request?.url?.toString() ?: return null
                        
                        // Check if it's a request to our local virtual domain
                        if (url.startsWith("https://app.local/")) {
                            // Extract filename from URL (e.g., "style.css")
                            val filename = url.substring("https://app.local/".length)
                            
                            // Map to encrypted asset name: "style.css" -> "style.css.bin"
                            // You can define any mapping rule you want.
                            val encryptedAssetName = "$filename.bin"
                            
                            // Decrypt
                            val decryptedBytes = activity.decryptAsset(context.assets, encryptedAssetName)
                            
                            if (decryptedBytes != null) {
                                // Determine MIME Type
                                val extension = MimeTypeMap.getFileExtensionFromUrl(url)
                                val mimeType = MimeTypeMap.getSingleton().getMimeTypeFromExtension(extension) ?: "text/plain"
                                
                                return WebResourceResponse(
                                    mimeType,
                                    "utf-8",
                                    ByteArrayInputStream(decryptedBytes)
                                )
                            }
                        }
                        
                        return super.shouldInterceptRequest(view, request)
                    }
                }
                // Load the entry point
                loadUrl("https://app.local/index.html")
            }
        }
    )
}
