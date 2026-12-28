export module UI.Component:Window;

import Windows.Static;
import std;
import UI.Window;
import :Base;

namespace ui
{
     export struct VirtualWindow : NativeWindow<VirtualWindow>, IContainer
     {
          explicit VirtualWindow(win32::String name, win32::String className)
              : NativeWindow(std::move(name), className), IContainer(std::move(className))
          {
               this->OnMount(this->_context);
          }
          [[nodiscard]] std::size_t GetWidth(void) const final
          {
               return NativeWindow::GetWidth();
          };
          [[nodiscard]] std::size_t GetHeight(void) const final
          {
               return NativeWindow::GetHeight();
          };

          void OnPaint(win32::HDC hDeviceContext) override
          {
               static auto whiteBrush = win32::CreateSolidBrush(0xffffff);
               win32::RECT rect{
                    .right = static_cast<long>(NativeWindow::GetWidth()),
                    .bottom = static_cast<long>(NativeWindow::GetHeight()),
               };
               win32::FillRect(hDeviceContext, &rect, whiteBrush);
               IContainer::OnPaint(hDeviceContext);
          }
          void Render(win32::HDC hDeviceContext)
          {
               if (this->_isRendering) throw std::runtime_error("cannot render while rendering");

               this->_isRendering = true;
               OnPaint(hDeviceContext);
               this->_isRendering = false;
          }
          void OnInvalidate(void) override
          {
               IContainer::OnInvalidate();
               win32::InvalidateRect(this->GetHandle(), nullptr, true); // TODO: dirty rect
          }

     private:
          bool _isRendering = false;
          UIContext _context{};
     };
} // namespace ui
