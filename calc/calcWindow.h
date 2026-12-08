#pragma once
#include <windows.h>
#include <map>
#include "calcEngine.h"

class CalcWindow {
private:
    HWND hWnd = NULL;
    HWND hDisplay = NULL;
    HFONT hDisplayFont = NULL;
    HFONT hBtnFont = NULL;

    CalcEngine engine;
    std::map<wchar_t, HWND> digitButtons;
    HWND hBtnRecip = NULL;

    static LRESULT CALLBACK StaticWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    LRESULT HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void InitControls();
    void UpdateUI();
    HWND CreateBtn(const wchar_t* text, int x, int y, int w, int h, int id, DWORD style = BS_PUSHBUTTON);
public:
    CalcWindow() = default;
    ~CalcWindow();

    bool Create(HINSTANCE hInstance);
    bool HandleKeyboardMessage(const MSG& msg);
};