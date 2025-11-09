import 'dart:async';
import 'package:flutter/services.dart';
import 'package:path_provider/path_provider.dart';
import 'package:path/path.dart' as path;

class ScreenRecorder {
  static const MethodChannel _channel = MethodChannel('screen_recorder');

  Future<void> startRecording() async {
    final directory = await getApplicationDocumentsDirectory();
    final timestamp = DateTime.now().toIso8601String().replaceAll(':', '-');
    final filePath = path.join(
      directory.path,
      'recordings',
      'recording_$timestamp.mp4',
    );
    
    try {
      await _channel.invokeMethod('startRecording', {'filePath': filePath});
    } on PlatformException catch (e) {
      throw Exception('Failed to start recording: ${e.message}');
    }
  }

  Future<void> pauseRecording() async {
    try {
      await _channel.invokeMethod('pauseRecording');
    } on PlatformException catch (e) {
      throw Exception('Failed to pause recording: ${e.message}');
    }
  }

  Future<void> resumeRecording() async {
    try {
      await _channel.invokeMethod('resumeRecording');
    } on PlatformException catch (e) {
      throw Exception('Failed to resume recording: ${e.message}');
    }
  }

  Future<String> stopRecording() async {
    try {
      final result = await _channel.invokeMethod('stopRecording');
      return result as String? ?? 'Unknown path';
    } on PlatformException catch (e) {
      throw Exception('Failed to stop recording: ${e.message}');
    }
  }

  void dispose() {
    // Cleanup if needed
  }
}

