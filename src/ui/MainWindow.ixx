export module UI.MainWindow;

import UI.Window;
import Windows.Static;
import std;
import UI.Component;

namespace ui
{
     export class MainWindow : public VirtualWindow
     {
     public:
          explicit MainWindow(win32::String name, win32::String className)
              : VirtualWindow(std::move(name), std::move(className))
          {
          }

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
