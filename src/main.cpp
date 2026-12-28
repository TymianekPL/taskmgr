import Windows.Static;
import UI.MainWindow;
import std;

int wWinMain(win32::HINSTANCE hInstance, win32::HINSTANCE hPrevInstance, win32::CharType* lpCmdLine, int nShowCmd)
{
     try
     {
          ui::MainWindow wnd{L"meow", L"MainWindow"};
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
     return 0;
}
