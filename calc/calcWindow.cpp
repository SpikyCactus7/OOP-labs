#include "calcWindow.h"

enum ControlID {
    IDC_DISPLAY = 100,
    IDC_MODE_DEC = 101, IDC_MODE_BIN = 102, IDC_MODE_HEX = 103,
    IDC_OP_ADD = 201, IDC_OP_SUB = 202, IDC_OP_MUL = 203, IDC_OP_DIV = 204,
    IDC_OP_EQ = 205, IDC_OP_RECIP = 206, IDC_OP_SIGN = 207,
    IDC_OP_CLEAR = 208, IDC_OP_BACK = 209,
    IDC_CHAR_BASE = 300
};

CalcWindow::~CalcWindow() {
    if (hDisplayFont) DeleteObject(hDisplayFont);
    if (hBtnFont) DeleteObject(hBtnFont);
}

bool CalcWindow::Create(HINSTANCE hInstance) {
    const wchar_t CLASS_NAME[] = L"OOP_CalcWindowClass";
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = StaticWndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        return false;
    }

    hWnd = CreateWindowExW(
        0, CLASS_NAME, L"Калькулятор (РГР, Варіант 9)",
        WS_VISIBLE | WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 360, 445,
        NULL, NULL, hInstance, this
    );
    if (!hWnd) return false;

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);
    return true;
}

bool CalcWindow::HandleKeyboardMessage(const MSG& msg) {
    if (msg.message == WM_KEYDOWN) {
        switch (msg.wParam) {
        case VK_RETURN:
            engine.Calculate();
            break;
        case VK_BACK:
            engine.Backspace();
            break;
        case VK_ESCAPE:
        case VK_DELETE:
            engine.Clear();
            break;
        case VK_TAB:
            engine.ToggleSign();
            break;
        default:
            return false;
        }
        UpdateUI();
        return true;
    }

    if (msg.message != WM_CHAR) return false;

    const wchar_t ch = static_cast<wchar_t>(msg.wParam);
    switch (ch) {
    case L'+': engine.SetOperation(CalcOp::ADD); break;
    case L'-': engine.SetOperation(CalcOp::SUB); break;
    case L'*': engine.SetOperation(CalcOp::MUL); break;
    case L'/': engine.SetOperation(CalcOp::DIV); break;
    case L'=': engine.Calculate(); break;
    case L',': engine.InputChar(L'.'); break;
    default:
        if ((ch >= L'a' && ch <= L'f')) {
            engine.InputChar(ch - (L'a' - L'A'));
        } else if ((ch >= L'A' && ch <= L'F') ||
                   (ch >= L'0' && ch <= L'9') || ch == L'.') {
            engine.InputChar(ch);
        } else {
            return false;
        }
        break;
    }

    UpdateUI();
    return true;
}

HWND CalcWindow::CreateBtn(const wchar_t* text, int x, int y, int w, int h, int id, DWORD style) {
    HWND hBtn = CreateWindowW(L"BUTTON", text, WS_CHILD | WS_VISIBLE | style,
        x, y, w, h, hWnd, (HMENU)(INT_PTR)id, GetModuleHandle(NULL), NULL);
    SendMessageW(hBtn, WM_SETFONT, (WPARAM)hBtnFont, TRUE);
    return hBtn;
}

void CalcWindow::InitControls() {
    hDisplayFont = CreateFontW(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
    hBtnFont = CreateFontW(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");

    hDisplay = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"0",
        WS_CHILD | WS_VISIBLE | ES_RIGHT | ES_READONLY,
        15, 15, 315, 42, hWnd, (HMENU)IDC_DISPLAY, GetModuleHandle(NULL), NULL);
    SendMessageW(hDisplay, WM_SETFONT, (WPARAM)hDisplayFont, TRUE);

    HWND hDec = CreateBtn(L"DEC", 15, 68, 95, 25, IDC_MODE_DEC, BS_AUTORADIOBUTTON | WS_GROUP);
    CreateBtn(L"BIN", 125, 68, 95, 25, IDC_MODE_BIN, BS_AUTORADIOBUTTON);
    CreateBtn(L"HEX", 235, 68, 95, 25, IDC_MODE_HEX, BS_AUTORADIOBUTTON);
    SendMessageW(hDec, BM_SETCHECK, BST_CHECKED, 0);

    const int bw = 58, bh = 42, gx = 6, gy = 6, x0 = 15, y0 = 105;
    auto addCharBtn = [&](wchar_t ch, int col, int row) {
        wchar_t label[2] = { ch, L'\0' };
        digitButtons[ch] = CreateBtn(label, x0 + col * (bw + gx), y0 + row * (bh + gy), bw, bh, IDC_CHAR_BASE + ch);
    };

    addCharBtn(L'A', 0, 0); addCharBtn(L'B', 1, 0); addCharBtn(L'C', 2, 0);
    CreateBtn(L"←", x0 + 3 * (bw + gx), y0, bw, bh, IDC_OP_BACK);
    CreateBtn(L"C", x0 + 4 * (bw + gx), y0, bw, bh, IDC_OP_CLEAR);

    addCharBtn(L'D', 0, 1); addCharBtn(L'E', 1, 1); addCharBtn(L'F', 2, 1);
    CreateBtn(L"±", x0 + 3 * (bw + gx), y0 + (bh + gy), bw, bh, IDC_OP_SIGN);
    hBtnRecip = CreateBtn(L"1/X", x0 + 4 * (bw + gx), y0 + (bh + gy), bw, bh, IDC_OP_RECIP);

    addCharBtn(L'7', 0, 2); addCharBtn(L'8', 1, 2); addCharBtn(L'9', 2, 2);
    CreateBtn(L"/", x0 + 3 * (bw + gx), y0 + 2 * (bh + gy), bw, bh, IDC_OP_DIV);
    CreateBtn(L"×", x0 + 4 * (bw + gx), y0 + 2 * (bh + gy), bw, bh, IDC_OP_MUL);

    addCharBtn(L'4', 0, 3); addCharBtn(L'5', 1, 3); addCharBtn(L'6', 2, 3);
    CreateBtn(L"-", x0 + 3 * (bw + gx), y0 + 3 * (bh + gy), bw, bh, IDC_OP_SUB);
    CreateBtn(L"+", x0 + 4 * (bw + gx), y0 + 3 * (bh + gy), bw, bh, IDC_OP_ADD);

    addCharBtn(L'1', 0, 4); addCharBtn(L'2', 1, 4); addCharBtn(L'3', 2, 4);
    CreateBtn(L"=", x0 + 3 * (bw + gx), y0 + 4 * (bh + gy), bw * 2 + gx, bh * 2 + gy, IDC_OP_EQ);

    digitButtons[L'0'] = CreateBtn(L"0", x0, y0 + 5 * (bh + gy), bw * 2 + gx, bh, IDC_CHAR_BASE + L'0');
    addCharBtn(L'.', 2, 5);

    UpdateUI();
}

void CalcWindow::UpdateUI() {
    SetWindowTextW(hDisplay, engine.GetDisplayText().c_str());
    for (auto& kv : digitButtons) {
        EnableWindow(kv.second, engine.IsCharAllowed(kv.first) ? TRUE : FALSE);
    }
    EnableWindow(hBtnRecip, engine.GetMode() == CalcMode::DEC ? TRUE : FALSE);
}

LRESULT CALLBACK CalcWindow::StaticWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    CalcWindow* pThis = nullptr;
    if (uMsg == WM_NCCREATE) {
        CREATESTRUCTW* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        pThis = static_cast<CalcWindow*>(cs->lpCreateParams);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        pThis->hWnd = hWnd;
    } else {
        pThis = reinterpret_cast<CalcWindow*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    }
    return pThis ? pThis->HandleMessage(uMsg, wParam, lParam) : DefWindowProcW(hWnd, uMsg, wParam, lParam);
}

LRESULT CalcWindow::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE:
        InitControls();
        return 0;

    case WM_COMMAND: {
        if (lParam == 0 || HIWORD(wParam) != BN_CLICKED) return 0;
        int id = LOWORD(wParam);
        if (id >= IDC_CHAR_BASE) {
            engine.InputChar(static_cast<wchar_t>(id - IDC_CHAR_BASE));
        } else {
            switch (id) {
            case IDC_MODE_DEC: engine.SetMode(CalcMode::DEC); break;
            case IDC_MODE_BIN: engine.SetMode(CalcMode::BIN); break;
            case IDC_MODE_HEX: engine.SetMode(CalcMode::HEX); break;
            case IDC_OP_ADD:   engine.SetOperation(CalcOp::ADD); break;
            case IDC_OP_SUB:   engine.SetOperation(CalcOp::SUB); break;
            case IDC_OP_MUL:   engine.SetOperation(CalcOp::MUL); break;
            case IDC_OP_DIV:   engine.SetOperation(CalcOp::DIV); break;
            case IDC_OP_EQ:    engine.Calculate(); break;
            case IDC_OP_RECIP: engine.Reciprocal(); break;
            case IDC_OP_SIGN:  engine.ToggleSign(); break;
            case IDC_OP_BACK:  engine.Backspace(); break;
            case IDC_OP_CLEAR: engine.Clear(); break;
            }
        }
        UpdateUI();
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, uMsg, wParam, lParam);
}