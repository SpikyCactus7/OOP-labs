#include <windows.h>
#include "calcWindow.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    CalcWindow window;
    if (!window.Create(hInstance)) return 0;

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        if (window.HandleKeyboardMessage(msg)) continue;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}