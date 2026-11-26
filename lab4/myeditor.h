#pragma once
#include <windows.h>
#include <commctrl.h>
#include "shape.h"

#define IDM_EXIT     1001
#define IDM_POINT    2001
#define IDM_LINE     2002
#define IDM_RECT     2003
#define IDM_ELLIPSE  2004
#define IDM_LINEOO   2005
#define IDM_CUBE     2006
#define IDM_ABOUT    3001
#define IDC_TOOLBAR  4001

const int MY_SHAPE_ARRAY_SIZE = 110;

class MyEditor {
private:
    Shape* pcshape[MY_SHAPE_ARRAY_SIZE] = { nullptr };
    int count = 0;

    Shape* pCurrentShape = nullptr;
    long x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    bool isDrawing = false;

    HWND hWndToolbar = NULL;
    HBITMAP hToolbarBmp = NULL;
    UINT currentToolID = 0;

    HBITMAP CreateToolbarIcons(HWND hWnd);
    void UpdateToolbarState(UINT id);
public:
    MyEditor() = default;
    ~MyEditor();

    void Start(Shape* pShape, UINT toolID);

    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam);

    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};