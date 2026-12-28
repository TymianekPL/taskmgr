module;
#include <Windows.h>
export module Windows.Static;
#undef CreateWindow

import std;

export namespace win32
{
     // reexport
     using ::BeginPaint;
     using ::CloseHandle;
     using ::CreateCompatibleDC;
     using ::CreateFontIndirectW;
     using ::CreateFontW;
     using ::CreateSolidBrush;
     using ::CREATESTRUCT;
     using ::CreateWindowExW;
     using ::DefWindowProcW;
     using ::DeleteDC;
     using ::DeleteObject;
     using ::DispatchMessageW;
     using ::EndPaint;
     using ::ExtTextOutW;
     using ::FillRect;
     using ::GetLastError;
     using ::GetMessageW;
     using ::GetTextExtentPoint32W;
     using ::GetWindowLongPtr;
     using ::HDC;
     using ::HFONT;
     using ::HINSTANCE;
     using ::HMENU;
     using ::HWND;
     using ::IntersectClipRect;
     using ::InvalidateRect;
     using ::LOGFONTW;
     using ::LPARAM;
     using ::LRESULT;
     using ::MessageBoxA;
     using ::MSG;
     using ::PAINTSTRUCT;
     using ::PostQuitMessage;
     using ::RECT;
     using ::RegisterClassExW;
     using ::RestoreDC;
     using ::SaveDC;
     using ::SelectObject;
     using ::SetViewportOrgEx;
     using ::SetWindowLongPtr;
     using ::ShowWindow;
     using ::SIZE;
     using ::TranslateMessage;
     using ::WNDCLASSEX;
     using ::WPARAM;

     constexpr auto UserDataLP = GWLP_USERDATA;

     // utility types
     using CharType = ::TCHAR;
     using String = std::basic_string<CharType>;
     using StringView = std::basic_string_view<CharType>;
     template <typename T>
     concept StringLike = std::convertible_to<T, const CharType*> || requires(const T& o) {
          { o.c_str() } -> std::convertible_to<const CharType*>;
     };
     constexpr const CharType* AsPointer(const StringLike auto& str) noexcept
     {
          if constexpr (std::convertible_to<decltype(str), const CharType*>) return str;
          else
               return str.c_str();
     }
     constexpr int GetXLParam(LPARAM lp) noexcept
     {
          return static_cast<int>(static_cast<std::int16_t>(lp & 0xFFFF));
     }

     constexpr int GetYLParam(LPARAM lp) noexcept
     {
          return static_cast<int>(static_cast<std::int16_t>((lp >> 16) & 0xFFFF));
     }

     // utility functions
     enum struct WindowExtendedStyles : DWORD
     {
          None = 0,
          AcceptFiles = WS_EX_ACCEPTFILES,
          AppWindow = WS_EX_APPWINDOW,
          ClientEdge = WS_EX_CLIENTEDGE,
          Composited = WS_EX_COMPOSITED,
          ContextHelp = WS_EX_CONTEXTHELP,
          ControlParent = WS_EX_CONTROLPARENT,
          DlgModalFrame = WS_EX_DLGMODALFRAME,
          Layered = WS_EX_LAYERED,
          LayoutRtl = WS_EX_LAYOUTRTL,
          Left = WS_EX_LEFT,
          LeftScrollBar = WS_EX_LEFTSCROLLBAR,
          LtrReading = WS_EX_LTRREADING,
          MDIChild = WS_EX_MDICHILD,
          NoActive = WS_EX_NOACTIVATE,
          NoInheritLayout = WS_EX_NOINHERITLAYOUT,
          NoNotifyParent = WS_EX_NOPARENTNOTIFY,
          NoRedirectionBitmap = WS_EX_NOREDIRECTIONBITMAP,
          OverlappedWindow = WS_EX_OVERLAPPEDWINDOW,
          PaletteWindow = WS_EX_PALETTEWINDOW,
          Right = WS_EX_RIGHT,
          RightScrollBar = WS_EX_RIGHTSCROLLBAR,
          RtlReading = WS_EX_RTLREADING,
          StaticEdge = WS_EX_STATICEDGE,
          ToolWindow = WS_EX_TOOLWINDOW,
          TopMost = WS_EX_TOPMOST,
          Transparent = WS_EX_TRANSPARENT,
          WindowEdge = WS_EX_WINDOWEDGE,
     };
     enum struct WindowStyle : DWORD
     {
          Border = WS_BORDER,
          Caption = WS_CAPTION,
          Child = WS_CHILD,
          ChildWindow = WS_CHILDWINDOW,
          ClipChildren = WS_CLIPCHILDREN,
          ClipSiblings = WS_CLIPSIBLINGS,
          Disabled = WS_DISABLED,
          DlgFrame = WS_DLGFRAME,
          Group = WS_GROUP,
          HScroll = WS_HSCROLL,
          Iconic = WS_ICONIC,
          Maximise = WS_MAXIMIZE,
          MaximiseBox = WS_MAXIMIZEBOX,
          Minimise = WS_MINIMIZE,
          MinimiseBox = WS_MINIMIZEBOX,
          Overlapped = WS_OVERLAPPED,
          OverlappedWindow = WS_OVERLAPPEDWINDOW,
          Popup = WS_POPUP,
          PopupWindow = WS_POPUPWINDOW,
          SideBox = WS_SIZEBOX,
          SysMenu = WS_SYSMENU,
          TabStop = WS_TABSTOP,
          ThickFrame = WS_THICKFRAME,
          Tiled = WS_TILED,
          TiledWindow = WS_TILEDWINDOW,
          Visible = WS_VISIBLE,
          VScroll = WS_VSCROLL,
     };
     enum struct WindowMessage : UINT
     {
          null = WM_NULL,
          create = WM_CREATE,
          destroy = WM_DESTROY,
          move = WM_MOVE,
          size = WM_SIZE,
          activate = WM_ACTIVATE,
          setFocus = WM_SETFOCUS,
          killFocus = WM_KILLFOCUS,
          enable = WM_ENABLE,
          setRedraw = WM_SETREDRAW,
          setText = WM_SETTEXT,
          getText = WM_GETTEXT,
          getTextLength = WM_GETTEXTLENGTH,
          paint = WM_PAINT,
          close = WM_CLOSE,
          queryEndSession = WM_QUERYENDSESSION,
          queryOpen = WM_QUERYOPEN,
          endSession = WM_ENDSESSION,
          quit = WM_QUIT,
          eraseBkgnd = WM_ERASEBKGND,
          sysColourChange = WM_SYSCOLORCHANGE,
          showWindow = WM_SHOWWINDOW,
          winIniChange = WM_WININICHANGE,
          settingChange = WM_SETTINGCHANGE,
          devModeChange = WM_DEVMODECHANGE,
          activateApp = WM_ACTIVATEAPP,
          fontChange = WM_FONTCHANGE,
          timeChange = WM_TIMECHANGE,
          cancelMode = WM_CANCELMODE,
          setCursor = WM_SETCURSOR,
          mouseActivate = WM_MOUSEACTIVATE,
          childActivate = WM_CHILDACTIVATE,
          queueSync = WM_QUEUESYNC,
          getMinMaxInfo = WM_GETMINMAXINFO,
          paintIcon = WM_PAINTICON,
          iconEraseBkgnd = WM_ICONERASEBKGND,
          nextDlgCtl = WM_NEXTDLGCTL,
          spoolerStatus = WM_SPOOLERSTATUS,
          drawItem = WM_DRAWITEM,
          measureItem = WM_MEASUREITEM,
          deleteItem = WM_DELETEITEM,
          vKeyToItem = WM_VKEYTOITEM,
          charToItem = WM_CHARTOITEM,
          setFont = WM_SETFONT,
          getFont = WM_GETFONT,
          setHotKey = WM_SETHOTKEY,
          getHotKey = WM_GETHOTKEY,
          queryDragIcon = WM_QUERYDRAGICON,
          compareItem = WM_COMPAREITEM,
          getObject = WM_GETOBJECT,
          compacting = WM_COMPACTING,
          commNotify = WM_COMMNOTIFY,
          windowPosChanging = WM_WINDOWPOSCHANGING,
          windowPosChanged = WM_WINDOWPOSCHANGED,
          power = WM_POWER,
          copyData = WM_COPYDATA,
          cancelJournal = WM_CANCELJOURNAL,
          notify = WM_NOTIFY,
          inputLangChangeRequest = WM_INPUTLANGCHANGEREQUEST,
          inputLangChange = WM_INPUTLANGCHANGE,
          tCard = WM_TCARD,
          help = WM_HELP,
          userChanged = WM_USERCHANGED,
          notifyFormat = WM_NOTIFYFORMAT,
          contextMenu = WM_CONTEXTMENU,
          styleChanging = WM_STYLECHANGING,
          styleChanged = WM_STYLECHANGED,
          displayChange = WM_DISPLAYCHANGE,
          getIcon = WM_GETICON,
          setIcon = WM_SETICON,
          ncCreate = WM_NCCREATE,
          ncDestroy = WM_NCDESTROY,
          ncCalcSize = WM_NCCALCSIZE,
          ncHitTest = WM_NCHITTEST,
          ncPaint = WM_NCPAINT,
          ncActivate = WM_NCACTIVATE,
          getDlgCode = WM_GETDLGCODE,
          syncPaint = WM_SYNCPAINT,
          ncMouseMove = WM_NCMOUSEMOVE,
          ncLButtonDown = WM_NCLBUTTONDOWN,
          ncLButtonUp = WM_NCLBUTTONUP,
          ncLButtonDblClk = WM_NCLBUTTONDBLCLK,
          ncRButtonDown = WM_NCRBUTTONDOWN,
          ncRButtonUp = WM_NCRBUTTONUP,
          ncRButtonDblClk = WM_NCRBUTTONDBLCLK,
          ncMButtonDown = WM_NCMBUTTONDOWN,
          ncMButtonUp = WM_NCMBUTTONUP,
          ncMButtonDblClk = WM_NCMBUTTONDBLCLK,
          ncXButtonDown = WM_NCXBUTTONDOWN,
          ncXButtonUp = WM_NCXBUTTONUP,
          ncXButtonDblClk = WM_NCXBUTTONDBLCLK,
          inputDeviceChange = WM_INPUT_DEVICE_CHANGE,
          input = WM_INPUT,
          keyFirst = WM_KEYFIRST,
          keyDown = WM_KEYDOWN,
          keyUp = WM_KEYUP,
          character = WM_CHAR,
          deadChar = WM_DEADCHAR,
          sysKeyDown = WM_SYSKEYDOWN,
          sysKeyUp = WM_SYSKEYUP,
          sysChar = WM_SYSCHAR,
          sysDeadChar = WM_SYSDEADCHAR,
          unichar = WM_UNICHAR,
          keyLast = WM_KEYLAST,
          imeStartComposition = WM_IME_STARTCOMPOSITION,
          imeEndComposition = WM_IME_ENDCOMPOSITION,
          imeComposition = WM_IME_COMPOSITION,
          imeKeyLast = WM_IME_KEYLAST,
          initDialog = WM_INITDIALOG,
          command = WM_COMMAND,
          sysCommand = WM_SYSCOMMAND,
          timer = WM_TIMER,
          hScroll = WM_HSCROLL,
          vScroll = WM_VSCROLL,
          initMenu = WM_INITMENU,
          initMenuPopup = WM_INITMENUPOPUP,
          gesture = WM_GESTURE,
          gestureNotify = WM_GESTURENOTIFY,
          menuSelect = WM_MENUSELECT,
          menuChar = WM_MENUCHAR,
          enterIdle = WM_ENTERIDLE,
          menuRButtonUp = WM_MENURBUTTONUP,
          menuDrag = WM_MENUDRAG,
          menuGetObject = WM_MENUGETOBJECT,
          uninitMenuPopup = WM_UNINITMENUPOPUP,
          menuCommand = WM_MENUCOMMAND,
          changeUiState = WM_CHANGEUISTATE,
          updateUiState = WM_UPDATEUISTATE,
          queryUiState = WM_QUERYUISTATE,
          ctlColourMsgBox = WM_CTLCOLORMSGBOX,
          ctlColourEdit = WM_CTLCOLOREDIT,
          ctlColourListBox = WM_CTLCOLORLISTBOX,
          ctlColourBtn = WM_CTLCOLORBTN,
          ctlColourDlg = WM_CTLCOLORDLG,
          ctlColourScrollBar = WM_CTLCOLORSCROLLBAR,
          ctlColourStatic = WM_CTLCOLORSTATIC,
          mouseFirst = WM_MOUSEFIRST,
          mouseMove = WM_MOUSEMOVE,
          lButtonDown = WM_LBUTTONDOWN,
          lButtonUp = WM_LBUTTONUP,
          lButtonDblClk = WM_LBUTTONDBLCLK,
          rButtonDown = WM_RBUTTONDOWN,
          rButtonUp = WM_RBUTTONUP,
          rButtonDblClk = WM_RBUTTONDBLCLK,
          mButtonDown = WM_MBUTTONDOWN,
          mButtonUp = WM_MBUTTONUP,
          mButtonDblClk = WM_MBUTTONDBLCLK,
          mouseWheel = WM_MOUSEWHEEL,
          xButtonDown = WM_XBUTTONDOWN,
          xButtonUp = WM_XBUTTONUP,
          xButtonDblClk = WM_XBUTTONDBLCLK,
          mouseHWheel = WM_MOUSEHWHEEL,
          mouseLast = WM_MOUSELAST,
          parentNotify = WM_PARENTNOTIFY,
          enterMenuLoop = WM_ENTERMENULOOP,
          exitMenuLoop = WM_EXITMENULOOP,
          nextMenu = WM_NEXTMENU,
          sizing = WM_SIZING,
          captureChanged = WM_CAPTURECHANGED,
          moving = WM_MOVING,
          powerBroadcast = WM_POWERBROADCAST,
          deviceChange = WM_DEVICECHANGE,
          mdiCreate = WM_MDICREATE,
          mdiDestroy = WM_MDIDESTROY,
          mdiActivate = WM_MDIACTIVATE,
          mdiRestore = WM_MDIRESTORE,
          mdiNext = WM_MDINEXT,
          mdiMaximise = WM_MDIMAXIMIZE,
          mdiTile = WM_MDITILE,
          mdiCascade = WM_MDICASCADE,
          mdiIconArrange = WM_MDIICONARRANGE,
          mdiGetActive = WM_MDIGETACTIVE,
          mdiSetMenu = WM_MDISETMENU,
          enterSizeMove = WM_ENTERSIZEMOVE,
          exitSizeMove = WM_EXITSIZEMOVE,
          dropFiles = WM_DROPFILES,
          mdiRefreshMenu = WM_MDIREFRESHMENU,
          pointerDeviceChange = WM_POINTERDEVICECHANGE,
          pointerDeviceInRange = WM_POINTERDEVICEINRANGE,
          pointerDeviceOutOfRange = WM_POINTERDEVICEOUTOFRANGE,
          stopInertia = WM_STOPINERTIA,
          endInertia = WM_ENDINERTIA,
          touch = WM_TOUCH,
          ncPointerUpdate = WM_NCPOINTERUPDATE,
          ncPointerDown = WM_NCPOINTERDOWN,
          ncPointerUp = WM_NCPOINTERUP,
          pointerUpdate = WM_POINTERUPDATE,
          pointerDown = WM_POINTERDOWN,
          pointerUp = WM_POINTERUP,
          pointerEnter = WM_POINTERENTER,
          pointerLeave = WM_POINTERLEAVE,
          pointerActivate = WM_POINTERACTIVATE,
          pointerCaptureChanged = WM_POINTERCAPTURECHANGED,
          touchHitTesting = WM_TOUCHHITTESTING,
          pointerWheel = WM_POINTERWHEEL,
          pointerHWheel = WM_POINTERHWHEEL,
          pointerRoutedTo = WM_POINTERROUTEDTO,
          pointerRoutedAway = WM_POINTERROUTEDAWAY,
          pointerRoutedReleased = WM_POINTERROUTEDRELEASED,
          imeSetContext = WM_IME_SETCONTEXT,
          imeNotify = WM_IME_NOTIFY,
          imeControl = WM_IME_CONTROL,
          imeCompositionFull = WM_IME_COMPOSITIONFULL,
          imeSelect = WM_IME_SELECT,
          imeChar = WM_IME_CHAR,
          imeRequest = WM_IME_REQUEST,
          imeKeyDown = WM_IME_KEYDOWN,
          imeKeyUp = WM_IME_KEYUP,
          mouseHover = WM_MOUSEHOVER,
          mouseLeave = WM_MOUSELEAVE,
          ncMouseHover = WM_NCMOUSEHOVER,
          ncMouseLeave = WM_NCMOUSELEAVE,
          wtsSessionChange = WM_WTSSESSION_CHANGE,
          tabletFirst = WM_TABLET_FIRST,
          tabletLast = WM_TABLET_LAST,
          dpiChanged = WM_DPICHANGED,
          dpiChangedBeforeParent = WM_DPICHANGED_BEFOREPARENT,
          dpiChangedAfterParent = WM_DPICHANGED_AFTERPARENT,
          getDpiScaledSize = WM_GETDPISCALEDSIZE,
          cut = WM_CUT,
          copy = WM_COPY,
          paste = WM_PASTE,
          clear = WM_CLEAR,
          undo = WM_UNDO,
          renderFormat = WM_RENDERFORMAT,
          renderAllFormats = WM_RENDERALLFORMATS,
          destroyClipboard = WM_DESTROYCLIPBOARD,
          drawClipboard = WM_DRAWCLIPBOARD,
          paintClipboard = WM_PAINTCLIPBOARD,
          vScrollClipboard = WM_VSCROLLCLIPBOARD,
          sizeClipboard = WM_SIZECLIPBOARD,
          askCbFormatName = WM_ASKCBFORMATNAME,
          changeCbChain = WM_CHANGECBCHAIN,
          hScrollClipboard = WM_HSCROLLCLIPBOARD,
          queryNewPalette = WM_QUERYNEWPALETTE,
          paletteIsChanging = WM_PALETTEISCHANGING,
          paletteChanged = WM_PALETTECHANGED,
          hotKey = WM_HOTKEY,
          print = WM_PRINT,
          printClient = WM_PRINTCLIENT,
          appCommand = WM_APPCOMMAND,
          themeChanged = WM_THEMECHANGED,
          clipboardUpdate = WM_CLIPBOARDUPDATE,
          dwmCompositionChanged = WM_DWMCOMPOSITIONCHANGED,
          dwmNcRenderingChanged = WM_DWMNCRENDERINGCHANGED,
          dwmColourisationColourChanged = WM_DWMCOLORIZATIONCOLORCHANGED,
          dwmWindowMaximisedChange = WM_DWMWINDOWMAXIMIZEDCHANGE,
          dwmSendIconicThumbnail = WM_DWMSENDICONICTHUMBNAIL,
          dwmSendIconicLivePreviewBitmap = WM_DWMSENDICONICLIVEPREVIEWBITMAP,
          getTitleBarInfoEx = WM_GETTITLEBARINFOEX,
          handheldFirst = WM_HANDHELDFIRST,
          handheldLast = WM_HANDHELDLAST,
          afxFirst = WM_AFXFIRST,
          afxLast = WM_AFXLAST,
          penWinFirst = WM_PENWINFIRST,
          penWinLast = WM_PENWINLAST,
          ddeFirst = WM_DDE_FIRST,
          ddeInitiate = WM_DDE_INITIATE,
          ddeTerminate = WM_DDE_TERMINATE,
          ddeAdvise = WM_DDE_ADVISE,
          ddeUnadvise = WM_DDE_UNADVISE,
          ddeAck = WM_DDE_ACK,
          ddeData = WM_DDE_DATA,
          ddeRequest = WM_DDE_REQUEST,
          ddePoke = WM_DDE_POKE,
          ddeExecute = WM_DDE_EXECUTE,
          ddeLast = WM_DDE_LAST,
          app = WM_APP,
          user = WM_USER,
          interceptedWindowAction = WM_INTERCEPTED_WINDOW_ACTION,
          tooltipDismiss = WM_TOOLTIPDISMISS,
          cloakedStateChanged = WM_CLOAKED_STATE_CHANGED,
     };
     HWND CreateWindow(WindowExtendedStyles extendedStyle, const StringLike auto& className,
                       const StringLike auto& windowName, WindowStyle style, int x, int y, int width, int height,
                       HWND hParent, HMENU hMenu, HINSTANCE hInstance, void* lpParam)
     {
          return ::CreateWindowExW(std::to_underlying(extendedStyle), AsPointer(className), AsPointer(windowName),
                                   std::to_underlying(style), x, y, width, height, hParent, hMenu, hInstance, lpParam);
     }

     [[nodiscard]] constexpr std::string ToUTF8(std::wstring wide)
     {
          if (wide.empty()) return {};

          if (wide.size() > static_cast<size_t>((std::numeric_limits<int>::max)()))
               throw std::length_error("Input string exceeds Win32 INT_MAX limit");

          const auto utf8Length = ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(),
                                                        static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);

          if (utf8Length <= 0) throw std::runtime_error("WideCharToMultiByte failed during size calculation");

          std::string result{};
          result.resize_and_overwrite(static_cast<std::size_t>(utf8Length),
                                      [&](char* buffer, std::size_t size) noexcept -> size_t
                                      {
                                           const int written =
                                                ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide.data(),
                                                                      static_cast<int>(wide.size()), buffer,
                                                                      static_cast<int>(size), nullptr, nullptr);
                                           return written > 0 ? static_cast<size_t>(written) : 0;
                                      });

          return result.empty() ? throw std::runtime_error("WideCharToMultiByte failed during conversion") : result;
     }
} // namespace win32
