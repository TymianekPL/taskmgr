export module UI.MainWindow;

import UI.Window;
import Windows.Static;

namespace ui
{
     export class MainWindow : public VirtualWindow
     {
     public:
          using VirtualWindow::VirtualWindow;

     private:
          win32::LRESULT HandleMessage(win32::WindowMessage message, win32::WPARAM wParam,
                                       win32::LPARAM lParam) override
          {
               switch (message)
               {
               default: return NativeWindow::HandleMessage(message, wParam, lParam);
               }
               return 0;
          }
     };
} // namespace ui
