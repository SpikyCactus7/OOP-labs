#include <windows.h>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include "common.h"

static std::wstring g_ResultText = L"Очікування даних у буфері обміну...";

static std::wstring GetTextFromClipboard(HWND hWnd) {
    std::wstring result;
    if (!OpenClipboard(hWnd)) return result;

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData) {
        const wchar_t* ptr = static_cast<const wchar_t*>(GlobalLock(hData));
        if (ptr) {
            result = ptr;
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return result;
}

static double ComputeDeterminant(std::vector<std::vector<double>> a) {
    int n = static_cast<int>(a.size());
    double det = 1.0;

    for (int i = 0; i < n; ++i) {
        int pivot = i;
        for (int j = i + 1; j < n; ++j) {
            if (std::fabs(a[j][i]) > std::fabs(a[pivot][i])) {
                pivot = j;
            }
        }
        if (std::fabs(a[pivot][i]) < 1e-12) return 0.0;

        if (pivot != i) {
            std::swap(a[i], a[pivot]);
            det = -det;
        }
        det *= a[i][i];

        for (int j = i + 1; j < n; ++j) {
            double factor = a[j][i] / a[i][i];
            for (int k = i + 1; k < n; ++k) {
                a[j][k] -= factor * a[i][k];
            }
        }
    }
    return det;
}

static void ReadAndCalculate(HWND hWnd) {
    std::wstring text = GetTextFromClipboard(hWnd);
    if (text.empty()) {
        g_ResultText = L"Буфер обміну порожній.";
        InvalidateRect(hWnd, NULL, TRUE);
        return;
    }

    std::vector<std::vector<double>> matrix;
    std::wstringstream ss(text);
    std::wstring line;

    while (std::getline(ss, line)) {
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        if (line.empty()) continue;

        std::wstringstream rowStream(line);
        std::vector<double> row;
        double val;
        while (rowStream >> val) {
            row.push_back(val);
        }
        if (!row.empty()) matrix.push_back(row);
    }

    int n = static_cast<int>(matrix.size());
    if (n == 0 || static_cast<int>(matrix[0].size()) != n) {
        g_ResultText = L"Помилка: матриця не квадратна.";
    } else {
        double det = ComputeDeterminant(matrix);
        long long rounded = std::llround(det);

        std::wstringstream out;
        out << L"Розмірність матриці: " << n << L" × " << n << L"\n\n"
            << L"Детермінант (det A) = " << rounded;
        g_ResultText = out.str();
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_OBJECT3_CALC:
        ReadAndCalculate(hWnd);
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        HFONT hFont = CreateFontW(22, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        HFONT hOldFont = (HFONT)SelectObject(hdc, hFont);

        RECT rc;
        GetClientRect(hWnd, &rc);
        InflateRect(&rc, -15, -15);
        DrawTextW(hdc, g_ResultText.c_str(), -1, &rc, DT_LEFT | DT_WORDBREAK);

        SelectObject(hdc, hOldFont);
        DeleteObject(hFont);
        EndPaint(hWnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    WNDCLASSEXW wc = { sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = OBJ3_CLASS;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassExW(&wc);

    HWND hWnd = CreateWindowExW(
        0, OBJ3_CLASS, L"Object3 - Детермінант",
        WS_OVERLAPPEDWINDOW, 510, 260, 380, 340,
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