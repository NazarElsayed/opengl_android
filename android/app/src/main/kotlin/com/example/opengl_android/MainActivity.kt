package com.example.opengl_android

import android.content.Context
import android.util.Log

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
        external fun entry()
    }

    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)

        MethodChannel(
            flutterEngine.dartExecutor.binaryMessenger,
            "com.example.opengl_android/native"
        ).setMethodCallHandler { call, result ->
            when (call.method) {
                "entry" -> result.success(entry())
                else -> result.notImplemented()
            }
        }
    }
}
