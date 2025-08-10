#include "TrayApp.h"

#include <Windows.h>
#include <ShellApi.h>

// Custom Windows message for tray icon interaction
#define WM_TRAYICON (WM_USER + 1)

// Menu command ID for "Exit"
#define ID_TRAY_EXIT 1001

using namespace xe;

struct TrayApp::Data
{
	NOTIFYICONDATA nid;
	HMENU hTrayMenu;
	HWND hWnd;
	HINSTANCE hInstance;
};

struct TrayApp::WndProcContext
{
    HWND hWnd;
    UINT msg;
    WPARAM wParam;
    LPARAM lParam;

    constexpr WndProcContext(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
        :hWnd(hwnd), msg(msg), wParam(wParam), lParam(lParam) {}
};

static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    TrayApp* self = reinterpret_cast<TrayApp*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    return self->__WndProc(&TrayApp::WndProcContext(hwnd, msg, wParam, lParam));
}

void xe::TrayApp::Initialize(const Description& desc)
{
    LRESULT res;
    m_data = new Data();

    m_data->hInstance = GetModuleHandle(NULL);

    std::wstring className = desc.title + L"_Class";

    WNDCLASS wc{};
    wc.lpfnWndProc = StaticWndProc;
    wc.hInstance = m_data->hInstance;
    wc.lpszClassName = className.c_str();

    RegisterClass(&wc);

    m_data->hWnd = CreateWindow(className.c_str(), desc.title.c_str(), 0, 0, 0, 0, 0, HWND_MESSAGE, NULL, m_data->hInstance, NULL);
    SetWindowLongPtr(m_data->hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

    ZeroMemory(&m_data->nid, sizeof(m_data->nid));
    m_data->nid.cbSize = sizeof(m_data->nid);
	m_data->nid.hWnd = m_data->hWnd;
	m_data->nid.uID = 1;
	m_data->nid.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
	m_data->nid.uCallbackMessage = WM_TRAYICON;

	m_data->nid.hIcon = (desc.iconResource == 0)
		? LoadIcon(NULL, MAKEINTRESOURCE(IDI_APPLICATION))
		: LoadIcon(m_data->hInstance, MAKEINTRESOURCE(desc.iconResource));

	lstrcpy(m_data->nid.szTip, desc.title.c_str());

    Shell_NotifyIcon(NIM_ADD, &m_data->nid);

    m_data->hTrayMenu = CreatePopupMenu();
    for (size_t i = 0; i < desc.menuItems.size(); ++i)
    {
        AppendMenu(m_data->hTrayMenu, MF_STRING, (int64_t)i, desc.menuItems[i].c_str());
    }
    AppendMenu(m_data->hTrayMenu, MF_STRING, ID_TRAY_EXIT, TEXT("Exit"));
}

bool xe::TrayApp::PollEvent(TrayApp::Event& event)
{
    MSG msg;
    while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
    {
        m_activeEvent = &event;
        m_activeEvent->type = Event::None;
        TranslateMessage(&msg); // Translates keyboard input messages
        DispatchMessage(&msg);  // Sends message to WndProc
        bool result = (m_activeEvent->type != Event::None);
        m_activeEvent = nullptr;
        return result;
    }
    return false;
}

void xe::TrayApp::Shutdown()
{
    if (m_data != nullptr)
    {
        Shell_NotifyIcon(NIM_DELETE, &m_data->nid);
        PostQuitMessage(0);
        DestroyWindow(m_data->hWnd);
        delete m_data;
        m_data = nullptr;
    }
}

int64_t xe::TrayApp::__WndProc(const WndProcContext* ctx)
{
    switch (ctx->msg)
    {
    case WM_TRAYICON:
        // This is triggered when the user interacts with the tray icon
        if (ctx->lParam == WM_RBUTTONUP)
        {
            // User released the right mouse button over the tray icon

            // Get the mouse cursor position
            POINT pt;
            GetCursorPos(&pt);

            // Required to make the context menu behave correctly on some systems
            SetForegroundWindow(ctx->hWnd);

            // Display the popup menu at the cursor position
            TrackPopupMenu(this->m_data->hTrayMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN,
                pt.x, pt.y, 0, ctx->hWnd, NULL);
        }
        break;

    case WM_COMMAND:
        // Handle menu item selection
        if (LOWORD(ctx->wParam) == ID_TRAY_EXIT)
        {
            m_activeEvent->type = Event::Type::Close();
        }
        else
        {
            m_activeEvent->type = Event::MenuItem;
            m_activeEvent->menuItemIndex = (size_t)LOWORD(ctx->wParam);
        }
        break;

    case WM_DESTROY:
        // Clean up if the window is destroyed
        Shell_NotifyIcon(NIM_DELETE, &m_data->nid);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(ctx->hWnd, ctx->msg, ctx->wParam, ctx->lParam);
    }
}
