#pragma once
#include <windows.h>
#include <commctrl.h>
#include <functional>
#include "shape.h"

#define IDM_SAVE     1001
#define IDM_LOAD     1002
#define IDM_EXIT     1003
#define IDM_POINT    2001
#define IDM_LINE     2002
#define IDM_RECT     2003
#define IDM_ELLIPSE  2004
#define IDM_LINEOO   2005
#define IDM_CUBE     2006
#define IDM_TABLE    2501
#define IDM_ABOUT    3001
#define IDC_TOOLBAR  4001

const int MY_SHAPE_ARRAY_SIZE = 110;

class MyEditor {
private:
    Shape* pcshape[MY_SHAPE_ARRAY_SIZE] = { nullptr };
    int count = 0;
    int selectedIndex = -1;

    Shape* pCurrentShape = nullptr;
    long x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    bool isDrawing = false;

    HWND hWndToolbar = NULL;
    HBITMAP hToolbarBmp = NULL;
    UINT currentToolID = 0;

    std::function<void(const wchar_t*, long, long, long, long)> onShapeAdded;

    MyEditor() = default;
    ~MyEditor();
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

    HBITMAP CreateToolbarIcons(HWND hWnd);
    void UpdateToolbarState(UINT id);
    void ClearAll();
public:
    static MyEditor& getInstance() {
        static MyEditor instance;
        return instance;
    }

    void SetOnShapeAdded(std::function<void(const wchar_t*, long, long, long, long)> cb);
    void Start(Shape* pShape, UINT toolID);

    void SelectShape(int index, HWND hWnd);
    void DeleteShape(int index, HWND hWnd);

    bool SaveToCSV(const wchar_t* filename);
    bool LoadFromCSV(const wchar_t* filename, HWND hWnd);

    void OnCreate(HWND hWnd);
    void OnSize(HWND hWnd);
    void OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam);
    void OnInitMenuPopup(HWND hWnd, WPARAM wParam, bool isTableVisible);

    void OnLBdown(HWND hWnd);
    void OnLBup(HWND hWnd);
    void OnMouseMove(HWND hWnd);
    void OnPaint(HWND hWnd);
};