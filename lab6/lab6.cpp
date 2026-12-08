#include <windows.h>
#include <string>
#include "common.h"

#define IDM_START    1001
#define IDM_EXIT     1002
#define IDC_EDIT_N   2001
#define IDC_EDIT_MIN 2002
#define IDC_EDIT_MAX 2003

static MatrixParams g_Params = { 3, -10, 10 };

static HWND EnsureProcessWindow(const wchar_t* className, const wchar_t* exeName) {
    HWND hTarget = FindWindowW(className, NULL);
    if (hTarget) return hTarget;

    STARTUPINFOW si = { sizeof(si) };
    PROCESS_INFORMATION pi = {};
    wchar_t cmd[MAX_PATH];
    wcscpy_s(cmd, exeName);

    if (CreateProcessW(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);

        for (int i = 0; i < 60; ++i) {
            Sleep(50);
            hTarget = FindWindowW(className, NULL);
            if (hTarget) break;
        }
    }
    return hTarget;
}

static INT_PTR CALLBACK ParamsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_INITDIALOG:
        SetWindowTextW(hDlg, L"Параметри матриці (Варіант 1)");

        CreateWindowW(L"STATIC", L"Розмір n (1..15):", WS_CHILD | WS_VISIBLE, 15, 18, 120, 20, hDlg, NULL, NULL, NULL);
        CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", std::to_wstring(g_Params.n).c_str(),
            WS_CHILD | WS_VISIBLE | ES_NUMBER, 145, 15, 90, 22, hDlg, (HMENU)IDC_EDIT_N, NULL, NULL);

        CreateWindowW(L"STATIC", L"Мінімум (Min):", WS_CHILD | WS_VISIBLE, 15, 48, 120, 20, hDlg, NULL, NULL, NULL);
        CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", std::to_wstring(g_Params.minVal).c_str(),
            WS_CHILD | WS_VISIBLE, 145, 45, 90, 22, hDlg, (HMENU)IDC_EDIT_MIN, NULL, NULL);

        CreateWindowW(L"STATIC", L"Максимум (Max):", WS_CHILD | WS_VISIBLE, 15, 78, 120, 20, hDlg, NULL, NULL, NULL);
        CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", std::to_wstring(g_Params.maxVal).c_str(),
            WS_CHILD | WS_VISIBLE, 145, 75, 90, 22, hDlg, (HMENU)IDC_EDIT_MAX, NULL, NULL);

        CreateWindowW(L"BUTTON", L"Виконати", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
            30, 115, 90, 28, hDlg, (HMENU)IDOK, NULL, NULL);
        CreateWindowW(L"BUTTON", L"Скасувати", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            135, 115, 90, 28, hDlg, (HMENU)IDCANCEL, NULL, NULL);
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            BOOL ok1, ok2, ok3;
            int n = GetDlgItemInt(hDlg, IDC_EDIT_N, &ok1, FALSE);
            int mn = GetDlgItemInt(hDlg, IDC_EDIT_MIN, &ok2, TRUE);
            int mx = GetDlgItemInt(hDlg, IDC_EDIT_MAX, &ok3, TRUE);

            if (!ok1 || !ok2 || !ok3 || n < 1 || n > 15 || mn > mx) {
                MessageBoxW(hDlg, L"Перевірте коректність даних (1 <= n <= 15, Min <= Max).", L"Помилка", MB_OK | MB_ICONWARNING);
                return TRUE;
            }
            g_Params = { n, mn, mx };
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static bool ShowParamsDialog(HWND hParent) {
    alignas(4) struct {
        DLGTEMPLATE dt;
        WORD menu, cls, title;
    } tmpl = {};
    tmpl.dt.style = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_CENTER;
    tmpl.dt.cx = 135;
    tmpl.dt.cy = 85;

    return DialogBoxIndirectParamW(GetModuleHandle(NULL), &tmpl.dt, hParent, ParamsDlgProc, 0) == IDOK;
}

static void RunPipeline(HWND hWnd) {
    HWND hObj2 = EnsureProcessWindow(OBJ2_CLASS, L"Object2.exe");
    HWND hObj3 = EnsureProcessWindow(OBJ3_CLASS, L"Object3.exe");

    if (!hObj2 || !hObj3) {
        MessageBoxW(hWnd, L"Не вдалося запустити Object2.exe або Object3.exe.\nПеревірте, що вони в одній папці з Lab6.exe.", L"Помилка", MB_OK | MB_ICONERROR);
        return;
    }

    COPYDATASTRUCT cds = {};
    cds.dwData = 1;
    cds.cbData = sizeof(MatrixParams);
    cds.lpData = &g_Params;
    SendMessageW(hObj2, WM_COPYDATA, (WPARAM)hWnd, (LPARAM)&cds);

    SendMessageW(hObj3, WM_OBJECT3_CALC, (WPARAM)hWnd, 0);

    ShowWindow(hObj2, SW_RESTORE);
    ShowWindow(hObj3, SW_RESTORE);
    SetWindowPos(hObj2, HWND_TOP, 50, 260, 440, 340, SWP_NOACTIVATE);
    SetWindowPos(hObj3, HWND_TOP, 510, 260, 380, 340, SWP_NOACTIVATE);
    SetForegroundWindow(hWnd);
}

static LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDM_START:
            if (ShowParamsDialog(hWnd)) {
                RunPipeline(hWnd);
            }
            break;
        case IDM_EXIT:
            DestroyWindow(hWnd);
            break;
        }
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        const wchar_t* info = L"Менеджер Lab6 (Варіант 1: Матриця n×n -> Детермінант)\n\n"
                              L"Оберіть «Робота -> Запустити...» у меню зверху.";
        RECT rc;
        GetClientRect(hWnd, &rc);
        InflateRect(&rc, -15, -15);
        DrawTextW(hdc, info, -1, &rc, DT_LEFT | DT_WORDBREAK);
        EndPaint(hWnd, &ps);
        return 0;
    }

    case WM_DESTROY: {
        HWND hObj2 = FindWindowW(OBJ2_CLASS, NULL);
        if (hObj2) PostMessageW(hObj2, WM_CLOSE, 0, 0);
        HWND hObj3 = FindWindowW(OBJ3_CLASS, NULL);
        if (hObj3) PostMessageW(hObj3, WM_CLOSE, 0, 0);

        PostQuitMessage(0);
        return 0;
    }
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"Lab6_Manager_WindowClass";

    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassExW(&wc);

    HMENU hMenuBar = CreateMenu();
    HMENU hWorkMenu = CreatePopupMenu();
    AppendMenuW(hWorkMenu, MF_STRING, IDM_START, L"Запустити...");
    AppendMenuW(hWorkMenu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(hWorkMenu, MF_STRING, IDM_EXIT, L"Вихід");
    AppendMenuW(hMenuBar, MF_POPUP, (UINT_PTR)hWorkMenu, L"Робота");

    HWND hWnd = CreateWindowExW(
        0, CLASS_NAME, L"Лабораторна робота №6",
        WS_OVERLAPPEDWINDOW, 50, 50, 440, 190,
        NULL, hMenuBar, hInstance, NULL
    );

    ShowWindow(hWnd, nCmdShow);
    UpdateWindow(hWnd);

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}