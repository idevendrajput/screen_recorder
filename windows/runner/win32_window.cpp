#include "win32_window.h"

#include <dwmapi.h>
#include <flutter_windows.h>

namespace {

// The number of Win32Window instances that currently exist.
static int g_active_window_count = 0;

using EnableNonClientDpiScaling = BOOL __stdcall(HWND hwnd);

// Scale helper to convert logical scaler values to physical using passed in
// scale factor
int Scale(int source, double scale_factor) {
  return static_cast<int>(source * scale_factor);
}

// Dynamically loads the |EnableNonClientDpiScaling| from the user32 module.
// This API is only needed for PerMonitor V1 awareness mode.
void EnableFullDpiSupportIfAvailable(HWND hwnd) {
  HMODULE user32_module = LoadLibraryA("user32.dll");
  if (!user32_module) {
    return;
  }
  EnableNonClientDpiScaling* enable_non_client_dpi_scaling =
      reinterpret_cast<EnableNonClientDpiScaling*>(
          GetProcAddress(user32_module, "EnableNonClientDpiScaling"));
  if (enable_non_client_dpi_scaling != nullptr) {
    enable_non_client_dpi_scaling(hwnd);
  }
  FreeLibrary(user32_module);
}

// Window class registration helper
class WindowClassRegistrar {
 public:
  static WindowClassRegistrar* GetInstance() {
    static WindowClassRegistrar instance;
    return &instance;
  }

  const wchar_t* GetClass() { return class_name_.c_str(); }

 private:
  WindowClassRegistrar() {
    WNDCLASS window_class{};
    window_class.hCursor = LoadCursor(nullptr, IDC_ARROW);
    window_class.lpszClassName = L"FLUTTER_RUNNER_WIN32_WINDOW";
    window_class.style = CS_HREDRAW | CS_VREDRAW;
    window_class.cbClsExtra = 0;
    window_class.cbWndExtra = 0;
    window_class.hInstance = GetModuleHandle(nullptr);
    window_class.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    window_class.hbrBackground = 0;
    window_class.lpszMenuName = nullptr;
    window_class.lpfnWndProc = Win32Window::WndProc;
    RegisterClass(&window_class);
    class_name_ = L"FLUTTER_RUNNER_WIN32_WINDOW";
  }

  std::wstring class_name_;
};

}  // namespace

Win32Window::Win32Window() {}

Win32Window::~Win32Window() {
  --g_active_window_count;
  Destroy();
}

bool Win32Window::Create(const std::wstring& title, const Point& origin,
                         const Size& size) {
  Destroy();

  const wchar_t* window_class =
      WindowClassRegistrar::GetInstance()->GetClass();

  const POINT target_point = {static_cast<LONG>(origin.x),
                               static_cast<LONG>(origin.y)};
  HMONITOR monitor = MonitorFromPoint(target_point, MONITOR_DEFAULTTONEAREST);
  UINT dpi = FlutterDesktopGetDpiForMonitor(monitor);
  double scale_factor = dpi / 96.0;

  HWND window = CreateWindow(
      window_class, title.c_str(), WS_OVERLAPPEDWINDOW | WS_VISIBLE,
      Scale(origin.x, scale_factor), Scale(origin.y, scale_factor),
      Scale(size.width, scale_factor), Scale(size.height, scale_factor),
      nullptr, nullptr, GetModuleHandle(nullptr), this);

  if (!window) {
    return false;
  }

  window_handle_ = window;
  EnableFullDpiSupportIfAvailable(window_handle_);
  return OnCreate();
}

void Win32Window::Show() {
  if (window_handle_) {
    ::ShowWindow(window_handle_, SW_SHOW);
    ::UpdateWindow(window_handle_);
  }
}

bool Win32Window::OnCreate() {
  // No-op; provided for subclasses.
  return true;
}

void Win32Window::Destroy() {
  if (window_handle_) {
    DestroyWindow(window_handle_);
    window_handle_ = nullptr;
  }
  if (child_content_) {
    DestroyWindow(child_content_);
    child_content_ = nullptr;
  }
}

bool Win32Window::GetClientArea(Point& origin, Size& size) const {
  RECT frame = {};
  GetClientRect(window_handle_, &frame);
  origin = Point(frame.left, frame.top);
  size = Size(frame.right - frame.left, frame.bottom - frame.top);
  return true;
}

RECT Win32Window::GetClientArea() const {
  RECT frame = {};
  GetClientRect(window_handle_, &frame);
  return frame;
}

HWND Win32Window::GetHandle() { return window_handle_; }

void Win32Window::SetChildContent(HWND child) {
  child_content_ = child;
  SetParent(child, window_handle_);
  RECT frame = GetClientArea();
  SetWindowPos(child, nullptr, 0, 0, frame.right - frame.left,
               frame.bottom - frame.top, SW_NOZORDER | SW_NOACTIVATE);
}

void Win32Window::SetQuitOnClose(bool quit_on_close) {
  quit_on_close_ = quit_on_close;
}

bool Win32Window::GetQuitOnClose() const { return quit_on_close_; }

void* Win32Window::GetRegistrarForPlugin(const std::string& plugin_name) {
  // This will be set by FlutterWindow
  return nullptr;
}

LRESULT Win32Window::MessageHandler(HWND hwnd, UINT const message,
                                    WPARAM const wparam, LPARAM const lparam) {
  switch (message) {
    case WM_DESTROY:
      window_handle_ = nullptr;
      Destroy();
      if (quit_on_close_) {
        PostQuitMessage(0);
      }
      return 0;

    case WM_DPICHANGED: {
      RECT* suggested_rect = reinterpret_cast<RECT*>(lparam);
      SetWindowPos(hwnd, nullptr, suggested_rect->left, suggested_rect->top,
                   suggested_rect->right - suggested_rect->left,
                   suggested_rect->bottom - suggested_rect->top,
                   SW_NOZORDER | SW_NOACTIVATE);
      return 0;
    }

    case WM_SIZE:
      if (child_content_ != nullptr) {
        RECT frame = GetClientArea();
        SetWindowPos(child_content_, nullptr, 0, 0, frame.right - frame.left,
                     frame.bottom - frame.top, SW_NOZORDER | SW_NOACTIVATE);
      }
      return 0;

    case WM_ACTIVATE:
      return 0;
  }

  return DefWindowProc(window_handle_, message, wparam, lparam);
}

LRESULT Win32Window::Win32Proc(HWND const window, UINT const message,
                                WPARAM const wparam, LPARAM const lparam) {
  Win32Window* that =
      const_cast<Win32Window*>(GetThisFromHandle(window));

  if (that == nullptr) {
    return DefWindowProc(window, message, wparam, lparam);
  }

  return that->MessageHandler(window, message, wparam, lparam);
}

LRESULT CALLBACK Win32Window::WndProc(HWND const window, UINT const message,
                                      WPARAM const wparam, LPARAM const lparam) {
  if (message == WM_NCCREATE) {
    CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lparam);
    SetWindowLongPtr(window, GWLP_USERDATA,
                     reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
  } else if (Win32Window* that = GetThisFromHandle(window)) {
    return that->Win32Proc(window, message, wparam, lparam);
  }

  return DefWindowProc(window, message, wparam, lparam);
}

Win32Window* Win32Window::GetThisFromHandle(HWND const window) noexcept {
  return reinterpret_cast<Win32Window*>(
      GetWindowLongPtr(window, GWLP_USERDATA));
}

