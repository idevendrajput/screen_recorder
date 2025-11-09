#ifndef RUNNER_WIN32_WINDOW_H_
#define RUNNER_WIN32_WINDOW_H_

#include <windows.h>

#include <functional>
#include <memory>
#include <string>

// A class abstraction for a high DPI-aware Win32 Window. Performs
// registration and creation of a Win32 window with an optional
// child content area.
class Win32Window {
 public:
  struct Point {
    unsigned int x;
    unsigned int y;
    Point(unsigned int x, unsigned int y) : x(x), y(y) {}
  };

  struct Size {
    unsigned int width;
    unsigned int height;
    Size(unsigned int width, unsigned int height)
        : width(width), height(height) {}
  };

  Win32Window();
  virtual ~Win32Window();

  // Creates a win32 window with |title| that is positioned and sized using
  // |origin| and |size|. New windows are created on the default monitor. The
  // window will be resizable; use GetHandle() to find the window's HWND and
  // adjust its style as needed.
  bool Create(const std::wstring& title, const Point& origin, const Size& size);

  // Shows the window.
  void Show();

  // Queries the window's current position and size in screen coordinates.
  bool GetClientArea(Point& origin, Size& size) const;
  RECT GetClientArea() const;

  // Returns the backing Window handle to enable clients to set icon and other
  // window properties. Returns nullptr if the window has been destroyed.
  HWND GetHandle();

  // If true, closing this window will quit the application.
  void SetQuitOnClose(bool quit_on_close);
  bool GetQuitOnClose() const;

  // Sets the child window content.
  void SetChildContent(HWND child);

  // Returns a function pointer that can be used to query the window's
  // registrar. Intended for use in plugins to register themselves.
  void* GetRegistrarForPlugin(const std::string& plugin_name);

 protected:
  // Override to handle window-specific messages.
  virtual LRESULT MessageHandler(HWND window, UINT const message,
                                 WPARAM const wparam, LPARAM const lparam);

  // Processes and route salient window messages for subclass processing.
  // This method is called by MessageHandler and is not intended to be called
  // directly or subclassed.
  virtual LRESULT Win32Proc(HWND window, UINT const message,
                            WPARAM const wparam, LPARAM const lparam);

 private:
  friend class WindowClassRegistrar;

  // OS callback called by message pump. It forwards messages to
  // Win32Proc for routing to MessageHandler.
  static LRESULT CALLBACK WndProc(HWND const window, UINT const message,
                                  WPARAM const wparam, LPARAM const lparam);

  // Retrieves a class instance pointer for |window|
  static Win32Window* GetThisFromHandle(HWND const window) noexcept;

  bool quit_on_close_ = false;

  // window handle for top-level window.
  HWND window_handle_ = nullptr;

  // window handle for child content area.
  HWND child_content_ = nullptr;
};

#endif  // RUNNER_WIN32_WINDOW_H_

