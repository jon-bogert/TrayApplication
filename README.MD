# Tray Application - Readme

## Description
C++ tray application framework for Windows.

## Example
```cpp
#include "TrayApp.h"

#include <Windows.h>
#include "resource.h" // Resources required for setting icons

int WINAPI wWinMain(HINSTANCE, HINSTANCE, LPWSTR, int)
{
    // Set initial values with decription struct
    xe::TrayApp::Description appDesc;
    appDesc.title = L"Hello Tray";
    // Push menu items in order ("Exit" will be included last by default)
    appDesc.menuItems.push_back(L"Option 1");
    appDesc.menuItems.push_back(L"Option 2");
    appDesc.menuItems.push_back(L"Option 3");
    appDesc.iconResource = IDI_ICON1; // Resource ID

    // Create and Initialize the  app
    xe::TrayApp app;
    app.Initialize(appDesc);

    // Application loop
    while (app.IsOpen())
    {
        // Poll events
        xe::TrayApp::Event event;
        while (app.PollEvent(event))
        {
            // Process events
            if (event.type == xe::TrayApp::Event::Close)
                app.Close();
            if (event.type == xe::TrayApp::Event::MenuItem)
            {
                // Menu item index as initialized xe::TrayApp::Description (excluding "Exit")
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
```

## Repository
This repository uses the [premake5](https://premake.github.io/) build system. Run `generate-vs2022.bat` to generate a Visual Studio 2022 solution.