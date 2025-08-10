#include "TrayApp.h"

#include <Windows.h>
#include "resource.h"

int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int)
{
    xe::TrayApp::Description appDesc;
    appDesc.title = L"Hello Tray";
    appDesc.menuItems.push_back(L"Option 1");
    appDesc.menuItems.push_back(L"Option 2");
    appDesc.menuItems.push_back(L"Option 3");
    appDesc.iconResource = IDI_ICON1;

    xe::TrayApp app;
    app.Initialize(appDesc);
    while (app.IsOpen())
    {
        xe::TrayApp::Event event;
        while (app.PollEvent(event))
        {
            if (event.type == xe::TrayApp::Event::Close)
                app.Close();
            if (event.type == xe::TrayApp::Event::MenuItem)
            {
                switch (event.menuItemIndex)
                {
                case 0:
                    MessageBoxA(NULL, "Option 1 was pressed", "Message", MB_OK);
                    break;
                case 1:
                    MessageBoxA(NULL, "Option 2 was pressed", "Message", MB_OK);
                    break;
                case 2:
                    MessageBoxA(NULL, "Option 3 was pressed", "Message", MB_OK);
                    break;
                default:
                    MessageBoxA(NULL, "Option with extra index was pressed", "Message", MB_OK);
                    break;
                }
            }
        }
    }

    app.Shutdown();
    return 0;
}
