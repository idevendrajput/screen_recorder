#include "run_loop.h"

#include <algorithm>

RunLoop::RunLoop() {}

RunLoop::~RunLoop() {}

void RunLoop::Run() {
  bool keep_running = true;
  TimePoint next_flutter_event_time = TimePoint::max();

  while (keep_running) {
    TimePoint current_time = std::chrono::steady_clock::now();
    TimePoint wait_time = next_flutter_event_time;

    // Process Flutter messages
    next_flutter_event_time = ProcessFlutterMessages(current_time);

    // Calculate the time to wait
    if (next_flutter_event_time != TimePoint::max()) {
      wait_time = std::min(wait_time, next_flutter_event_time);
    }

    // Wait for messages
    DWORD timeout_ms = 0;
    if (wait_time != TimePoint::max()) {
      auto timeout_duration =
          std::chrono::duration_cast<std::chrono::milliseconds>(
              wait_time - current_time);
      if (timeout_duration.count() > 0) {
        timeout_ms = static_cast<DWORD>(timeout_duration.count());
      }
    }

    MSG message;
    BOOL result = ::PeekMessage(&message, nullptr, 0, 0, PM_REMOVE);
    if (result) {
      if (message.message == WM_QUIT) {
        keep_running = false;
      } else {
        ::TranslateMessage(&message);
        ::DispatchMessage(&message);
      }
    } else if (timeout_ms > 0) {
      ::MsgWaitForMultipleObjectsEx(0, nullptr, timeout_ms, QS_ALLINPUT,
                                     MWMO_INPUTAVAILABLE);
    }
  }
}

void RunLoop::RegisterFlutterInstance(
    flutter::FlutterEngine* flutter_instance) {
  flutter_instances_.insert(flutter_instance);
}

void RunLoop::UnregisterFlutterInstance(
    flutter::FlutterEngine* flutter_instance) {
  flutter_instances_.erase(flutter_instance);
}

RunLoop::TimePoint RunLoop::ProcessFlutterMessages(TimePoint current_time) {
  TimePoint next_event_time = TimePoint::max();

  for (auto* instance : flutter_instances_) {
    std::chrono::nanoseconds wait_duration = instance->ProcessMessages();
    if (wait_duration != std::chrono::nanoseconds::max()) {
      TimePoint event_time = current_time + wait_duration;
      if (next_event_time > event_time) {
        next_event_time = event_time;
      }
    }
  }

  return next_event_time;
}

