
package com.example.opengl_android

import android.util.Log
import android.view.Surface
import io.flutter.embedding.android.FlutterActivity
import io.flutter.embedding.engine.FlutterEngine
import io.flutter.plugin.common.MethodChannel

class MainActivity : FlutterActivity() {

    companion object {
        init {
            try {
                System.loadLibrary("opengl_native")
            } catch (t: Throwable) {
                Log.e("NDK", "Failed to load native lib", t)
                throw t
            }
        }

        @JvmStatic
        external fun setupSurface(surface: Surface)
    }

    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)

        MethodChannel(
            flutterEngine.dartExecutor.binaryMessenger,
            "com.example.opengl_android/native"
        ).setMethodCallHandler { call, result ->
            when (call.method) {
                "createTexture" -> {
                    val textureEntry = flutterEngine.renderer.createSurfaceTexture()
                    val surfaceTexture = textureEntry.surfaceTexture()
                    surfaceTexture.setDefaultBufferSize(512, 512)

                    // Create a Surface from the SurfaceTexture
                    val surface = Surface(surfaceTexture)
                    setupSurface(surface)

                    result.success(textureEntry.id())
                }
                else -> result.notImplemented()
            }
        }
    }
}
