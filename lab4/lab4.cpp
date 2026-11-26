#include <windows.h>
#include "myeditor.h"

static MyEditor g_Editor;

static LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        g_Editor.OnCreate(hWnd);
        g_Editor.Start(new PointShape(), IDM_POINT);
        return 0;

    case WM_SIZE:
        g_Editor.OnSize(hWnd);
        return 0;

    case WM_NOTIFY:
        g_Editor.OnNotify(hWnd, wParam, lParam);
        return 0;

    case WM_INITMENUPOPUP:
        g_Editor.OnInitMenuPopup(hWnd, wParam);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_POINT:
            g_Editor.Start(new PointShape(), IDM_POINT);
            break;
        case IDM_LINE:
            g_Editor.Start(new LineShape(), IDM_LINE);
            break;
        case IDM_RECT:
            g_Editor.Start(new RectShape(), IDM_RECT);
            break;
        case IDM_ELLIPSE:
            g_Editor.Start(new EllipseShape(), IDM_ELLIPSE);
            break;
        case IDM_LINEOO:
            g_Editor.Start(new LineOOShape(), IDM_LINEOO);
            break;
        case IDM_CUBE:
            g_Editor.Start(new CubeShape(), IDM_CUBE);
            break;
        case IDM_ABOUT:
            MessageBoxW(hWnd, L"Лабораторна робота №4\nВаріант 9", L"Довідка", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        }
        return 0;

    case WM_LBUTTONDOWN:
        g_Editor.OnLBdown(hWnd);
        return 0;

    case WM_LBUTTONUP:
        g_Editor.OnLBup(hWnd);
        return 0;

    case WM_MOUSEMOVE:
        g_Editor.OnMouseMove(hWnd);
        return 0;

    case WM_PAINT:
        g_Editor.OnPaint(hWnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"Lab4WindowClass";

    WNDCLASSEXW wc = { sizeof(WNDCLASSEXW) };
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_CROSS);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    RegisterClassExW(&wc);

    HMENU hMenuBar = CreateMenu();
    HMENU hFileMenu = CreatePopupMenu();
    HMENU hObjMenu = CreatePopupMenu();
    HMENU hHelpMenu = CreatePopupMenu();

    AppendMenuW(hFileMenu, MF_STRING, IDM_EXIT, L"Вихід");

    AppendMenuW(hObjMenu, MF_STRING, IDM_POINT,   L"Крапка");
    AppendMenuW(hObjMenu, MF_STRING, IDM_LINE,    L"Лінія");
    AppendMenuW(hObjMenu, MF_STRING, IDM_RECT,    L"Прямокутник");
    AppendMenuW(hObjMenu, MF_STRING, IDM_ELLIPSE, L"Еліпс");
    AppendMenuW(hObjMenu, MF_STRING, IDM_LINEOO,  L"Лінія з кружечками");
    AppendMenuW(hObjMenu, MF_STRING, IDM_CUBE,    L"Каркас куба");

    AppendMenuW(hHelpMenu, MF_STRING, IDM_ABOUT, L"Про програму...");

    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hFileMenu, L"Файл");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hObjMenu,  L"Об'єкти");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hHelpMenu, L"Довідка");

    HWND hWnd = CreateWindowExW(
        0, CLASS_NAME, L"Лабораторна робота №4",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        NULL, hMenuBar, hInstance, NULL
    );

    if (!hWnd) return 0;
    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}