export module UI.Component:Label;

import Windows.Static;
import std;
import UI.Window;
import Utils.Fonts;
import :Base;

namespace ui
{
     export struct Label : IComponent
     {
          explicit Label(win32::String name, win32::String contents)
              : IComponent(std::move(name)), _contents(std::move(contents)),
                _fontHandle(fonts::Fonts::Get({.face = L"Segoe UI",
                                               .height = 48,
                                               .weight = fonts::FontWeight::Normal,
                                               .quality = fonts::FontQuality::ClearType}))
          {
          }

          void OnPaint(win32::HDC hDeviceContext) override
          {
               static auto blackBrush = win32::CreateSolidBrush(0);

               win32::RECT rect{
                    .right = static_cast<long>(GetWidth()),
                    .bottom = static_cast<long>(GetHeight()),
               };
               win32::SelectObject(hDeviceContext, this->_fontHandle);
               win32::ExtTextOutW(hDeviceContext, 0, 0, 0, &rect, this->_contents.data(), this->_contents.size(),
                                  nullptr);
          }
          void OnMouseDown(MouseButton button, std::size_t x, std::size_t y) override
          {
               this->Move(this->GetX() + 10, this->GetY());
          }
          void OnMouseUp(MouseButton button, std::size_t x, std::size_t y) override
          {
               this->Move(this->GetX() - 10, this->GetY());
          }
          [[nodiscard]] std::size_t GetWidth(void) const override
          {
               if (this->_cacheWidth == 0)
               {
                    auto hDeviceContext = win32::CreateCompatibleDC(nullptr);
                    if (hDeviceContext == nullptr)
                         throw std::system_error(static_cast<int>(win32::GetLastError()), std::system_category(),
                                                 "CreateCompatibleDC failed");
                    win32::SelectObject(hDeviceContext, this->_fontHandle);
                    win32::SIZE size{};
                    win32::GetTextExtentPoint32W(hDeviceContext, this->_contents.data(), this->_contents.size(), &size);
                    win32::DeleteDC(hDeviceContext);
                    this->_cacheWidth = size.cx;
                    this->_cacheHeight = size.cy;
               }
               return this->_cacheWidth;
          }
          [[nodiscard]] std::size_t GetHeight(void) const override
          {
               if (this->_cacheHeight == 0)
               {
                    auto hDeviceContext = win32::CreateCompatibleDC(nullptr);
                    if (hDeviceContext == nullptr)
                         throw std::system_error(static_cast<int>(win32::GetLastError()), std::system_category(),
                                                 "CreateCompatibleDC failed");
                    win32::SelectObject(hDeviceContext, this->_fontHandle);
                    win32::SIZE size{};
                    win32::GetTextExtentPoint32W(hDeviceContext, this->_contents.data(), this->_contents.size(), &size);
                    win32::DeleteDC(hDeviceContext);
                    this->_cacheWidth = size.cx;
                    this->_cacheHeight = size.cy;
               }
               return this->_cacheHeight;
          }
          ~Label(void)
          {
               if (this->_fontHandle != nullptr) win32::CloseHandle(this->_fontHandle);
          }

     private:
          mutable std::size_t _cacheWidth = 0;
          mutable std::size_t _cacheHeight = 0;
          win32::String _contents;
          win32::HFONT _fontHandle{}; // TODO: abstract out
     };
} // namespace ui
