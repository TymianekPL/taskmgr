import Windows.Static;
import UI.MainWindow;
import UI.Component;
import std;

int wWinMain(win32::HINSTANCE hInstance, win32::HINSTANCE hPrevInstance, win32::CharType* lpCmdLine, int nShowCmd)
{
     try
     {
          ui::MainWindow wnd{L"meow", L"MainWindow"};
          wnd.AppendChild(std::make_unique<ui::Label>(L"lblMeow", L"meow"));
          auto* label = wnd.FindOne<ui::Label>(L"lblMeow");

          wnd.Show();

          return ui::MainWindow::MessageLoop();
     }
     catch (const std::system_error& e)
     {
          win32::MessageBoxA(
               nullptr,
               std::format("Caught system_error with code [{}] meaning [{}]", e.code().message(), e.what()).c_str(),
               e.code().category().name(), 0);

          return e.code().value();
     }
     catch (const std::runtime_error& e)
     {
          win32::MessageBoxA(nullptr, std::format("Caught runtime_error {}", e.what()).c_str(), "Runtime Error", 0);

          return -1;
     }
     return 0;
}
