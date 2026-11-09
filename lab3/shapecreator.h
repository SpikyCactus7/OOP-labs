#pragma once
#include <windows.h>
#include <commctrl.h>
#include "editor.h"

#define IDM_EXIT     1001
#define IDM_POINT    2001
#define IDM_LINE     2002
#define IDM_RECT     2003
#define IDM_ELLIPSE  2004
#define IDM_ABOUT    3001
#define IDC_TOOLBAR  4001

class ShapeCreator {
private:
    ShapeEditor* pse = nullptr;
    HWND hWndToolbar = NULL;
    HBITMAP hToolbarBmp = NULL;
    UINT currentToolID = 0;

    HBITMAP CreateToolbarIcons(HWND hWnd);
    void UpdateToolbarState(UINT id);
public:
    ShapeCreator();
    ~ShapeCreator();

    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);

    void StartPointEditor(HWND hWnd);
    void StartLineEditor(HWND hWnd);
    void StartRectEditor(HWND hWnd);
    void StartEllipseEditor(HWND hWnd);

    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};