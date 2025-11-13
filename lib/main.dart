import 'package:flutter/material.dart';
import 'package:flutter/services.dart';

void main() {
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      debugShowCheckedModeBanner: false,
      title: 'Flutter Demo',
      theme: ThemeData(
        colorScheme: ColorScheme.fromSeed(seedColor: Colors.deepPurple),
      ),
      home: const MyHomePage(),
    );
  }
}

class MyHomePage extends StatefulWidget {
  const MyHomePage({super.key});

  @override
  State<MyHomePage> createState() => _MyHomePageState();
}

class _MyHomePageState extends State<MyHomePage> {
  int? _textureId;

  @override
  void initState() {
    super.initState();
    _createTexture();
  }

  Future<void> _createTexture() async {
    final textureId = await NativeOpenGL.createTexture();
    setState(() {
      _textureId = textureId;
    });
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      body: Column(
        mainAxisAlignment: MainAxisAlignment.center,
        spacing: 100,
        children: [
          Center(
            child: _textureId == null
              ? const Text('Creating texture...')
              : AspectRatio(
              // This widget forces its child to have a 1:1 aspect ratio.
              aspectRatio: 1.0,
              child: Container(
                // Width is now determined by the parent (Column),
                // and height is calculated by AspectRatio.
                decoration: BoxDecoration(
                  border: Border.all(color: Colors.red, width: 4),
                  color: Colors.grey,
                ),
                child: Texture(textureId: _textureId!),
              ),
            ),
          ),
          Container(
            width: 50,
            height: 50,
            decoration: BoxDecoration(
              color: Colors.green,
            ),
            child: InkWell(
              onTap: _createTexture,
            )
          )
        ],
      ),
    );
  }
}

class NativeOpenGL {
  static const _channel = MethodChannel('com.example.opengl_android/native');

  static Future<int> createTexture() async {
    final textureId = await _channel.invokeMethod('createTexture');
    return textureId as int;
  }
}
