#include "myeditor.h"

MyEditor::~MyEditor() {
    delete pCurrentShape;
    for (int i = 0; i < count; ++i) {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }
    if (hToolbarBmp) DeleteObject(hToolbarBmp);
}

void MyEditor::Start(Shape* pShape, UINT toolID) {
    delete pCurrentShape;
    pCurrentShape = pShape;
    UpdateToolbarState(toolID);
}

HBITMAP MyEditor::CreateToolbarIcons(HWND hWnd) {
    HDC hdcScreen = GetDC(hWnd);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, 96, 16);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hdcMem, hBmp);

    RECT rc = { 0, 0, 96, 16 };
    FillRect(hdcMem, &rc, (HBRUSH)(COLOR_BTNFACE + 1));

    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN hThinPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdcMem, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdcMem, GetStockObject(NULL_BRUSH));

    SelectObject(hdcMem, GetStockObject(BLACK_BRUSH));
    Ellipse(hdcMem, 6, 6, 11, 11);

    MoveToEx(hdcMem, 19, 13, NULL);
    LineTo(hdcMem, 29, 3);

    SelectObject(hdcMem, GetStockObject(WHITE_BRUSH));
    Rectangle(hdcMem, 35, 3, 45, 13);

    SelectObject(hdcMem, GetStockObject(NULL_BRUSH));
    Ellipse(hdcMem, 50, 3, 62, 13);

    SelectObject(hdcMem, hThinPen);
    MoveToEx(hdcMem, 67, 12, NULL);
    LineTo(hdcMem, 76, 4);
    SelectObject(hdcMem, GetStockObject(WHITE_BRUSH));
    Ellipse(hdcMem, 65, 10, 70, 15);
    Ellipse(hdcMem, 73, 2, 78, 7);

    SelectObject(hdcMem, GetStockObject(NULL_BRUSH));
    Rectangle(hdcMem, 82, 6, 90, 14);
    Rectangle(hdcMem, 86, 2, 94, 10);
    MoveToEx(hdcMem, 82, 6, NULL);  LineTo(hdcMem, 86, 2);
    MoveToEx(hdcMem, 90, 6, NULL);  LineTo(hdcMem, 94, 2);
    MoveToEx(hdcMem, 82, 14, NULL); LineTo(hdcMem, 86, 10);
    MoveToEx(hdcMem, 90, 14, NULL); LineTo(hdcMem, 94, 10);

    SelectObject(hdcMem, hOldBrush);
    SelectObject(hdcMem, hOldPen);
    DeleteObject(hPen);
    DeleteObject(hThinPen);
    SelectObject(hdcMem, hOldBmp);
    DeleteDC(hdcMem);
    ReleaseDC(hWnd, hdcScreen);

    return hBmp;
}

void MyEditor::OnCreate(HWND hWnd) {
    InitCommonControls();

    hWndToolbar = CreateWindowExW(
        0, TOOLBARCLASSNAMEW, NULL,
        WS_CHILD | WS_VISIBLE | WS_BORDER | TBSTYLE_TOOLTIPS | TBSTYLE_FLAT,
        0, 0, 0, 0,
        hWnd, (HMENU)IDC_TOOLBAR, GetModuleHandle(NULL), NULL
    );

    SendMessage(hWndToolbar, TB_BUTTONSTRUCTSIZE, sizeof(TBBUTTON), 0);
    SendMessage(hWndToolbar, TB_SETBITMAPSIZE, 0, MAKELONG(16, 16));

    hToolbarBmp = CreateToolbarIcons(hWnd);
    TBADDBITMAP tbab = { NULL, (UINT_PTR)hToolbarBmp };
    SendMessage(hWndToolbar, TB_ADDBITMAP, 6, (LPARAM)&tbab);

    TBBUTTON tbb[6] = {};
    const UINT ids[6] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINEOO, IDM_CUBE };
    for (int i = 0; i < 6; ++i) {
        tbb[i].iBitmap = i;
        tbb[i].idCommand = ids[i];
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
    }

    SendMessage(hWndToolbar, TB_ADDBUTTONSW, 6, (LPARAM)&tbb);
    SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);
}

void MyEditor::OnSize(HWND hWnd) {
    if (hWndToolbar) {
        SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);
    }
}

void MyEditor::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
    if (pnmh->code == TTN_GETDISPINFO) {
        LPNMTTDISPINFOW ptti = reinterpret_cast<LPNMTTDISPINFOW>(lParam);
        switch (ptti->hdr.idFrom) {
        case IDM_POINT:   wcscpy_s(ptti->szText, L"Крапка"); break;
        case IDM_LINE:    wcscpy_s(ptti->szText, L"Лінія"); break;
        case IDM_RECT:    wcscpy_s(ptti->szText, L"Прямокутник"); break;
        case IDM_ELLIPSE: wcscpy_s(ptti->szText, L"Еліпс"); break;
        case IDM_LINEOO:  wcscpy_s(ptti->szText, L"Лінія з кружечками"); break;
        case IDM_CUBE:    wcscpy_s(ptti->szText, L"Каркас куба"); break;
        }
    }
}

void MyEditor::OnInitMenuPopup(HWND hWnd, WPARAM wParam) {
    HMENU hMenu = reinterpret_cast<HMENU>(wParam);
    const UINT ids[6] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINEOO, IDM_CUBE };
    for (UINT id : ids) {
        CheckMenuItem(hMenu, id, (currentToolID == id) ? MF_CHECKED : MF_UNCHECKED);
    }
}

void MyEditor::UpdateToolbarState(UINT id) {
    currentToolID = id;
    if (!hWndToolbar) return;
    const UINT ids[6] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE, IDM_LINEOO, IDM_CUBE };
    for (UINT btnId : ids) {
        SendMessage(hWndToolbar, TB_PRESSBUTTON, btnId, MAKELONG(id == btnId, 0));
    }
}

void MyEditor::OnLBdown(HWND hWnd) {
    if (!pCurrentShape) return;
    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    x1 = x2 = pt.x;
    y1 = y2 = pt.y;
    isDrawing = true;
    SetCapture(hWnd);
}

void MyEditor::OnMouseMove(HWND hWnd) {
    if (!isDrawing || !pCurrentShape) return;

    HDC hdc = GetDC(hWnd);
    SetROP2(hdc, R2_NOTXORPEN);

    HPEN hPen = CreatePen(PS_DOT, 1, RGB(0, 0, 255));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    pCurrentShape->Set(x1, y1, x2, y2);
    pCurrentShape->Show(hdc, true);

    POINT pt;
    GetCursorPos(&pt);
    ScreenToClient(hWnd, &pt);
    x2 = pt.x;
    y2 = pt.y;

    pCurrentShape->Set(x1, y1, x2, y2);
    pCurrentShape->Show(hdc, true);

    SelectObject(hdc, hOldBrush);
    SelectObject(hdc, hOldPen);
    DeleteObject(hPen);
    ReleaseDC(hWnd, hdc);
}

void MyEditor::OnLBup(HWND hWnd) {
    if (!isDrawing || !pCurrentShape) return;
    isDrawing = false;
    ReleaseCapture();

    if (count < MY_SHAPE_ARRAY_SIZE) {
        Shape* s = pCurrentShape->Clone();
        s->Set(x1, y1, x2, y2);
        pcshape[count++] = s;
    }
    InvalidateRect(hWnd, NULL, TRUE);
}

void MyEditor::OnPaint(HWND hWnd) {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    for (int i = 0; i < count; ++i) {
        if (pcshape[i]) {
            pcshape[i]->Show(hdc, false);
        }
    }

    EndPaint(hWnd, &ps);
}