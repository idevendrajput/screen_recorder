#ifndef SCREEN_RECORDER_PLUGIN_H_
#define SCREEN_RECORDER_PLUGIN_H_

#include <flutter/method_channel.h>
#include <flutter/plugin_registrar_windows.h>
#include <memory>
#include <string>

class ScreenRecorderPlugin : public flutter::Plugin {
 public:
  static void RegisterWithRegistrar(
      flutter::PluginRegistrarWindows *registrar);

  ScreenRecorderPlugin();

  virtual ~ScreenRecorderPlugin();

 private:
  void HandleMethodCall(
      const flutter::MethodCall<flutter::EncodableValue> &method_call,
      std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

  flutter::MethodChannel<flutter::EncodableValue>* channel_;
  
  // Recording state
  bool is_recording_ = false;
  bool is_paused_ = false;
  std::wstring output_path_;
  
  // Windows Media Foundation objects
  void* mf_platform_ = nullptr;
  void* sink_writer_ = nullptr;
  void* media_source_ = nullptr;
  void* session_ = nullptr;
  
  void StartRecording(const std::string& file_path);
  void PauseRecording();
  void ResumeRecording();
  void StopRecording(std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
  void Cleanup();
};

#endif  // SCREEN_RECORDER_PLUGIN_H_

