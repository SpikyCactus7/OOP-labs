#include <windows.h>
#include <commdlg.h>
#include "myeditor.h"
#include "mytable.h"

static MyTable g_Table;

static bool OpenFileDialog(HWND hWnd, wchar_t* path, DWORD size, bool save) {
    OPENFILENAMEW ofn = { sizeof(ofn) };
    ofn.hwndOwner = hWnd;
    ofn.lpstrFilter = L"CSV файли (*.csv)\0*.csv\0Усі файли (*.*)\0*.*\0";
    ofn.lpstrFile = path;
    ofn.nMaxFile = size;
    ofn.lpstrDefExt = L"csv";
    ofn.Flags = save ? (OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST) : (OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST);
    return save ? GetSaveFileNameW(&ofn) : GetOpenFileNameW(&ofn);
}

static LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    MyEditor& editor = MyEditor::getInstance();

    switch (uMsg) {
    case WM_CREATE:
        editor.OnCreate(hWnd);
        editor.Start(new PointShape(), IDM_POINT);
        g_Table.Create(hWnd);

        editor.SetOnShapeAdded([](const wchar_t* name, long x1, long y1, long x2, long y2) {
            g_Table.AddRow(name, x1, y1, x2, y2);
        });
        g_Table.SetOnSelect([hWnd](int index) {
            MyEditor::getInstance().SelectShape(index, hWnd);
        });
        g_Table.SetOnDelete([hWnd](int index) {
            MyEditor::getInstance().DeleteShape(index, hWnd);
            g_Table.RemoveRow(index);
        });
        return 0;

    case WM_SIZE:
        editor.OnSize(hWnd);
        return 0;

    case WM_NOTIFY:
        editor.OnNotify(hWnd, wParam, lParam);
        return 0;

    case WM_INITMENUPOPUP:
        editor.OnInitMenuPopup(hWnd, wParam, g_Table.IsVisible());
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_POINT:
            editor.Start(new PointShape(), IDM_POINT);
            break;
        case IDM_LINE:
            editor.Start(new LineShape(), IDM_LINE);
            break;
        case IDM_RECT:
            editor.Start(new RectShape(), IDM_RECT);
            break;
        case IDM_ELLIPSE:
            editor.Start(new EllipseShape(), IDM_ELLIPSE);
            break;
        case IDM_LINEOO:
            editor.Start(new LineOOShape(), IDM_LINEOO);
            break;
        case IDM_CUBE:
            editor.Start(new CubeShape(), IDM_CUBE);
            break;
        case IDM_TABLE:
            g_Table.Toggle(hWnd);
            break;

        case IDM_SAVE: {
            wchar_t path[MAX_PATH] = L"shapes.csv";
            if (OpenFileDialog(hWnd, path, MAX_PATH, true)) {
                editor.SaveToCSV(path);
            }
            break;
        }
        case IDM_LOAD: {
            wchar_t path[MAX_PATH] = L"";
            if (OpenFileDialog(hWnd, path, MAX_PATH, false)) {
                g_Table.Clear();
                editor.LoadFromCSV(path, hWnd);
            }
            break;
        }
        case IDM_ABOUT:
            MessageBoxW(hWnd, L"Лабораторна робота №5\nВаріант: №9 (Singleton Меєрса + 3 бонуси)", L"Довідка", MB_OK | MB_ICONINFORMATION);
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        }
        return 0;

    case WM_LBUTTONDOWN:
        editor.OnLBdown(hWnd);
        return 0;
    case WM_LBUTTONUP:
        editor.OnLBup(hWnd);
        return 0;
    case WM_MOUSEMOVE:
        editor.OnMouseMove(hWnd);
        return 0;
    case WM_PAINT:
        editor.OnPaint(hWnd);
        return 0;

    case WM_DESTROY:
        g_Table.Close();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"Lab5WindowClass";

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
    HMENU hTableMenu = CreatePopupMenu();
    HMENU hHelpMenu = CreatePopupMenu();

    AppendMenuW(hFileMenu, MF_STRING, IDM_SAVE, L"Зберегти (CSV)...");
    AppendMenuW(hFileMenu, MF_STRING, IDM_LOAD, L"Завантажити (CSV)...");
    AppendMenuW(hFileMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hFileMenu, MF_STRING, IDM_EXIT, L"Вихід");

    AppendMenuW(hObjMenu, MF_STRING, IDM_POINT,   L"Крапка");
    AppendMenuW(hObjMenu, MF_STRING, IDM_LINE,    L"Лінія");
    AppendMenuW(hObjMenu, MF_STRING, IDM_RECT,    L"Прямокутник");
    AppendMenuW(hObjMenu, MF_STRING, IDM_ELLIPSE, L"Еліпс");
    AppendMenuW(hObjMenu, MF_STRING, IDM_LINEOO,  L"Лінія з кружечками");
    AppendMenuW(hObjMenu, MF_STRING, IDM_CUBE,    L"Каркас куба");

    AppendMenuW(hTableMenu, MF_STRING, IDM_TABLE, L"Показати / Сховати таблицю");
    AppendMenuW(hHelpMenu,  MF_STRING, IDM_ABOUT, L"Про програму...");

    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hFileMenu,  L"Файл");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hObjMenu,   L"Об'єкти");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hTableMenu, L"Таблиця");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hHelpMenu,  L"Довідка");

    HWND hWnd = CreateWindowExW(
        0, CLASS_NAME, L"Лабораторна робота №5",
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