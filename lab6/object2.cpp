#include <windows.h>
#include <random>
#include <sstream>
#include <iomanip>
#include <string>
#include "common.h"

static HWND g_hEdit = NULL;
static HFONT g_hFont = NULL;

static void PutTextToClipboard(HWND hWnd, const std::wstring& text) {
    if (!OpenClipboard(hWnd)) return;
    EmptyClipboard();

    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hMem) {
        void* ptr = GlobalLock(hMem);
        memcpy(ptr, text.c_str(), bytes);
        GlobalUnlock(hMem);
        SetClipboardData(CF_UNICODETEXT, hMem);
    }
    CloseClipboard();
}

static void GenerateAndCopyMatrix(HWND hWnd, const MatrixParams& p) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(p.minVal, p.maxVal);

    std::wstringstream displayStream;
    std::wstringstream clipStream;

    for (int i = 0; i < p.n; ++i) {
        for (int j = 0; j < p.n; ++j) {
            int val = dist(gen);
            displayStream << std::setw(6) << val;
            clipStream << val << (j + 1 < p.n ? L"\t" : L"");
        }
        if (i + 1 < p.n) {
            displayStream << L"\r\n";
            clipStream << L"\r\n";
        }
    }

    SetWindowTextW(g_hEdit, displayStream.str().c_str());
    PutTextToClipboard(hWnd, clipStream.str());
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        g_hEdit = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", L"Очікування параметрів від lab6...",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOHSCROLL,
            0, 0, 100, 100, hWnd, NULL, GetModuleHandle(NULL), NULL
        );
        g_hFont = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
        SendMessageW(g_hEdit, WM_SETFONT, (WPARAM)g_hFont, TRUE);
        return 0;

    case WM_SIZE:
        if (g_hEdit) {
            RECT rc;
            GetClientRect(hWnd, &rc);
            MoveWindow(g_hEdit, 0, 0, rc.right, rc.bottom, TRUE);
        }
        return 0;

    case WM_COPYDATA: {
        COPYDATASTRUCT* pCds = reinterpret_cast<COPYDATASTRUCT*>(lParam);
        if (pCds && pCds->cbData == sizeof(MatrixParams)) {
            MatrixParams* p = reinterpret_cast<MatrixParams*>(pCds->lpData);
            GenerateAndCopyMatrix(hWnd, *p);
        }
        return TRUE;
    }

    case WM_DESTROY:
        if (g_hFont) DeleteObject(g_hFont);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = OBJ2_CLASS;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassExW(&wc);

    HWND hWnd = CreateWindowExW(
        0, OBJ2_CLASS, L"Object2 - Матриця n×n",
        WS_OVERLAPPEDWINDOW, 50, 260, 440, 340,
        NULL, NULL, hInstance, NULL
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