export module UI.Window;

import Windows.Static;
import std;

namespace ui
{
     export enum struct MouseButton : std::uint8_t
     {
          Left,
          Middle,
          Right
     };

     export template <typename TWindow> class NativeWindow
     {
     public:
          explicit NativeWindow(win32::String name, win32::String className) : _name(name), _class(className)
          {
               win32::WNDCLASSEX wcx{
                    .cbSize = sizeof(wcx),
                    .lpfnWndProc = &NativeWindow::StaticWindowProcedure,
                    .lpszClassName = className.c_str(),
               };
               if (win32::RegisterClassExW(&wcx) == 0)
               {
                    const auto error = win32::GetLastError();

                    throw std::system_error(static_cast<int>(error), std::system_category(), "RegisterClass failed");
               }

               this->_width = 800;
               this->_height = 600;

               this->_handle = win32::CreateWindow(win32::WindowExtendedStyles::None, className, name,
                                                   win32::WindowStyle::OverlappedWindow, -1, -1, 800, 600, nullptr,
                                                   nullptr, nullptr, this);
               if (this->_handle == nullptr)
               {
                    const auto error = win32::GetLastError();

                    throw std::system_error(static_cast<int>(error), std::system_category(), "CreateWindow failed");
               }
          }

          void Show(void)
          {
               win32::ShowWindow(this->_handle, 5);
          }
          void Hide(void)
          {
               win32::ShowWindow(this->_handle, 0);
          }
          static int MessageLoop(void)
          {
               win32::MSG msg{};
               while (win32::GetMessageW(&msg, nullptr, 0, 0) != 0)
               {
                    win32::TranslateMessage(&msg);
                    win32::DispatchMessageW(&msg);
               }
               return static_cast<int>(msg.wParam);
          }

          [[nodiscard]] win32::HWND GetHandle(void) const noexcept
          {
               return this->_handle;
          }
          [[nodiscard]] std::uint32_t GetWidth(void) const noexcept
          {
               return this->_width;
          }
          [[nodiscard]] std::uint32_t GetHeight(void) const noexcept
          {
               return this->_height;
          }

     protected:
          virtual win32::LRESULT HandleMessage(win32::WindowMessage message, win32::WPARAM wParam, win32::LPARAM lParam)
          {
               switch (message)
               {
               case win32::WindowMessage::destroy:
               {
                    win32::PostQuitMessage(0);
               }
               break;
               case win32::WindowMessage::paint:
               {
                    win32::PAINTSTRUCT ps{};
                    auto hDeviceContext = win32::BeginPaint(this->_handle, &ps);
                    static_cast<TWindow*>(this)->Render(hDeviceContext);
                    win32::EndPaint(this->_handle, &ps);
               }
               break;
               case win32::WindowMessage::lButtonDown:
               {
                    static_cast<TWindow*>(this)->OnMouseDown(MouseButton::Left, win32::GetXLParam(lParam),
                                                             win32::GetYLParam(lParam));
               }
               break;
               case win32::WindowMessage::lButtonUp:
               {
                    static_cast<TWindow*>(this)->OnMouseUp(MouseButton::Left, win32::GetXLParam(lParam),
                                                           win32::GetYLParam(lParam));
               }
               break;
               case win32::WindowMessage::size:
               {
                    this->_width = static_cast<std::uint16_t>(lParam & 0xFFFF);
                    this->_height = static_cast<std::uint16_t>((lParam >> 16) & 0xFFFF);
               }
               break;
               default: return win32::DefWindowProcW(this->_handle, std::to_underlying(message), wParam, lParam);
               }
               return 0;
          }

     private:
          win32::String _name;
          win32::String _class;
          win32::HWND _handle;
          std::uint32_t _width;
          std::uint32_t _height;

          static win32::LRESULT StaticWindowProcedure(win32::HWND handle, unsigned uMessage, win32::WPARAM wParam,
                                                      win32::LPARAM lParam)
          {
               auto message = win32::WindowMessage{uMessage};
               NativeWindow* self = nullptr;
               if (message == win32::WindowMessage::ncCreate)
               {
                    auto* create = reinterpret_cast<win32::CREATESTRUCT*>(lParam);
                    self = static_cast<NativeWindow*>(create->lpCreateParams);
                    self->_handle = handle;
                    win32::SetWindowLongPtrW(handle, win32::UserDataLP,
                                             reinterpret_cast<std::uintptr_t>(create->lpCreateParams));
               }
               else
                    self = reinterpret_cast<NativeWindow*>(win32::GetWindowLongPtrW(handle, win32::UserDataLP));
               if (self == nullptr) return win32::DefWindowProcW(handle, uMessage, wParam, lParam);

               return self->HandleMessage(message, wParam, lParam);
          }
     };
} // namespace ui
