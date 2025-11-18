package com.example.opengl_android

import android.util.Log
import android.view.Surface
import io.flutter.embedding.android.FlutterActivity
import io.flutter.embedding.engine.FlutterEngine
import io.flutter.plugin.common.MethodChannel
import io.flutter.view.TextureRegistry

class MainActivity : FlutterActivity() {

    private var textureEntry: TextureRegistry.SurfaceTextureEntry? = null
    private var nativeSurface: Surface? = null

    private external fun onSurfaceCreated(surface: Surface)
    private external fun onSurfaceDestroyed()
    private external fun onSurfaceUpdate()

    companion object {
        init {
            try {
                System.loadLibrary("opengl_native")
            } catch (t: Throwable) {
                Log.e("NDK", "Failed to load native lib", t)
                throw t
            }
        }
    }

    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)

        MethodChannel(
            flutterEngine.dartExecutor.binaryMessenger,
            "com.example.opengl_android/native"
        ).setMethodCallHandler { call, result ->
            when (call.method) {
                "create" -> {

                    cleanupNativeResources()

                    textureEntry = flutterEngine.renderer.createSurfaceTexture()

                    val surfaceTexture = textureEntry!!.surfaceTexture()
                    surfaceTexture.setDefaultBufferSize(512, 512)

                    nativeSurface = Surface(surfaceTexture)
                    onSurfaceCreated(nativeSurface!!)

                    result.success(textureEntry!!.id())
                }
                "update" -> {
                    onSurfaceUpdate()
                    result.success(null)
                }
                "dispose" -> {
                    cleanupNativeResources()
                    result.success(null)
                }
                else -> result.notImplemented()
            }
        }
    }

    private fun cleanupNativeResources() {

        if (textureEntry == null && nativeSurface == null) { return }

        onSurfaceDestroyed()

        nativeSurface?.release()
        textureEntry?.release()

        nativeSurface = null
        textureEntry  = null
    }

    override fun onDestroy() {
        cleanupNativeResources()
        super.onDestroy()
    }
}
