#ifndef RUNNER_WIN32_WINDOW_H_
#define RUNNER_WIN32_WINDOW_H_

#include <windows.h>

#include <functional>
#include <memory>
#include <string>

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

  bool Create(const std::wstring& title, const Point& origin, const Size& size);

  bool Show();

  void Destroy();

  void SetChildContent(HWND content);

  HWND GetHandle();

  bool IsWindowMaximized() const;
  void Minimize();
  bool ToggleMaximize();
  void Close();
  void StartDragging();
  void StartResizing(WPARAM hit);

  void SetQuitOnClose(bool quit_on_close);

  RECT GetClientArea();

 protected:

  virtual LRESULT MessageHandler(HWND window,
                                 UINT const message,
                                 WPARAM const wparam,
                                 LPARAM const lparam) noexcept;

  bool IsMaximizeButtonPressed() const;

  virtual bool OnCreate();

  virtual void OnDestroy();

 private:
  friend class WindowClassRegistrar;

  static LRESULT CALLBACK WndProc(HWND const window,
                                  UINT const message,
                                  WPARAM const wparam,
                                  LPARAM const lparam) noexcept;

  static LRESULT CALLBACK ChildContentSubclassProc(
      HWND const window, UINT const message, WPARAM const wparam,
      LPARAM const lparam, UINT_PTR const subclass_id,
      DWORD_PTR const reference_data) noexcept;

  LRESULT HandleChildContentMessage(HWND const window, UINT const message,
                                   WPARAM const wparam,
                                   LPARAM const lparam) noexcept;
  bool IsMaximizeButtonHit(HWND const window, LPARAM const lparam) const;
  bool IsWindowControlsHit(HWND const window, LPARAM const lparam) const;
  void CompleteMaximizeButtonClick(HWND const window, POINT screen_point);
  void ForwardNonClientMouseMove(HWND const window, LPARAM const lparam,
                                 WPARAM const button_state);

  static Win32Window* GetThisFromHandle(HWND const window) noexcept;

  static void UpdateTheme(HWND const window);

  bool quit_on_close_ = false;
  bool maximize_button_pressed_ = false;

  HWND window_handle_ = nullptr;

  HWND child_content_ = nullptr;
};

#endif
