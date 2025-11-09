# Screen Recorder - Flutter Windows App

A Flutter application for Windows that provides screen recording functionality with play, pause, and resume options.

## Features

- ✅ Start/Stop screen recording
- ✅ Pause/Resume recording during capture
- ✅ Pause/Resume control strip that appears when recording is active
- 🔜 Webcam support (coming soon)
- 🔜 Additional features (coming soon)

## Requirements

- Flutter SDK (3.0.0 or higher)
- Windows 10 or later
- Visual Studio 2019 or later with C++ desktop development tools

## Getting Started

1. **Install Flutter dependencies:**
   ```bash
   flutter pub get
   ```

2. **Run the app:**
   ```bash
   flutter run -d windows
   ```

## Project Structure

- `lib/main.dart` - Main Flutter UI with recording controls
- `lib/screen_recorder.dart` - Dart interface for screen recording
- `windows/runner/` - Windows native implementation

## Usage

1. Click "Start Recording" to begin screen capture
2. When recording, a pause/resume strip appears at the bottom
3. Use "Pause" to temporarily stop recording
4. Use "Resume" to continue recording
5. Click "Stop" to end recording and save the file

Recordings are saved to the Documents folder in a `recordings` subdirectory.

## Building for Release

```bash
flutter build windows --release
```

The built executable will be in `build\windows\x64\runner\Release\`.

## Notes

- The current implementation uses Windows Media Foundation APIs
- Screen recording requires appropriate Windows permissions
- Recordings are saved as MP4 files

