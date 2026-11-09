#include "shapecreator.h"

ShapeCreator::ShapeCreator() {
    pse = nullptr;
}

ShapeCreator::~ShapeCreator() {
    delete pse;
    if (hToolbarBmp) DeleteObject(hToolbarBmp);
    ShapeEditor::CleanUp();
}

HBITMAP ShapeCreator::CreateToolbarIcons(HWND hWnd) {
    HDC hdcScreen = GetDC(hWnd);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, 64, 16);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hdcMem, hBmp);

    RECT rc = { 0, 0, 64, 16 };
    FillRect(hdcMem, &rc, (HBRUSH)(COLOR_BTNFACE + 1));

    HPEN hPen = CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
    HPEN hOldPen = (HPEN)SelectObject(hdcMem, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdcMem, GetStockObject(NULL_BRUSH));

    HBRUSH hBlackBrush = (HBRUSH)GetStockObject(BLACK_BRUSH);
    SelectObject(hdcMem, hBlackBrush);
    Ellipse(hdcMem, 6, 6, 11, 11);

    MoveToEx(hdcMem, 19, 13, NULL);
    LineTo(hdcMem, 29, 3);

    SelectObject(hdcMem, GetStockObject(WHITE_BRUSH));
    Rectangle(hdcMem, 35, 3, 45, 13);

    SelectObject(hdcMem, GetStockObject(NULL_BRUSH));
    Ellipse(hdcMem, 50, 3, 62, 13);

    SelectObject(hdcMem, hOldBrush);
    SelectObject(hdcMem, hOldPen);
    DeleteObject(hPen);
    SelectObject(hdcMem, hOldBmp);
    DeleteDC(hdcMem);
    ReleaseDC(hWnd, hdcScreen);

    return hBmp;
}

void ShapeCreator::OnCreate(HWND hWnd) {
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
    SendMessage(hWndToolbar, TB_ADDBITMAP, 4, (LPARAM)&tbab);

    TBBUTTON tbb[4] = {};
    const UINT ids[4] = { IDM_POINT, IDM_LINE, IDM_RECT, IDM_ELLIPSE };
    for (int i = 0; i < 4; ++i) {
        tbb[i].iBitmap = i;
        tbb[i].idCommand = ids[i];
        tbb[i].fsState = TBSTATE_ENABLED;
        tbb[i].fsStyle = TBSTYLE_BUTTON;
    }

    SendMessage(hWndToolbar, TB_ADDBUTTONSW, 4, (LPARAM)&tbb);
    SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);
}

void ShapeCreator::OnSize(HWND hWnd) {
    if (hWndToolbar) {
        SendMessage(hWndToolbar, TB_AUTOSIZE, 0, 0);
    }
}

void ShapeCreator::OnNotify(HWND hWnd, WPARAM wParam, LPARAM lParam) {
    LPNMHDR pnmh = reinterpret_cast<LPNMHDR>(lParam);
    if (pnmh->code == TTN_GETDISPINFO) {
        LPNMTTDISPINFOW ptti = reinterpret_cast<LPNMTTDISPINFOW>(lParam);
        switch (ptti->hdr.idFrom) {
        case IDM_POINT:   wcscpy_s(ptti->szText, L"Крапка"); break;
        case IDM_LINE:    wcscpy_s(ptti->szText, L"Лінія"); break;
        case IDM_RECT:    wcscpy_s(ptti->szText, L"Прямокутник"); break;
        case IDM_ELLIPSE: wcscpy_s(ptti->szText, L"Еліпс"); break;
        }
    }
}

void ShapeCreator::OnInitMenuPopup(HWND hWnd, WPARAM wParam) {
    HMENU hMenu = reinterpret_cast<HMENU>(wParam);
    CheckMenuItem(hMenu, IDM_POINT,   (currentToolID == IDM_POINT)   ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hMenu, IDM_LINE,    (currentToolID == IDM_LINE)    ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hMenu, IDM_RECT,    (currentToolID == IDM_RECT)    ? MF_CHECKED : MF_UNCHECKED);
    CheckMenuItem(hMenu, IDM_ELLIPSE, (currentToolID == IDM_ELLIPSE) ? MF_CHECKED : MF_UNCHECKED);
}

void ShapeCreator::UpdateToolbarState(UINT id) {
    currentToolID = id;
    if (!hWndToolbar) return;
    SendMessage(hWndToolbar, TB_PRESSBUTTON, IDM_POINT,   MAKELONG(id == IDM_POINT, 0));
    SendMessage(hWndToolbar, TB_PRESSBUTTON, IDM_LINE,    MAKELONG(id == IDM_LINE, 0));
    SendMessage(hWndToolbar, TB_PRESSBUTTON, IDM_RECT,    MAKELONG(id == IDM_RECT, 0));
    SendMessage(hWndToolbar, TB_PRESSBUTTON, IDM_ELLIPSE, MAKELONG(id == IDM_ELLIPSE, 0));
}

void ShapeCreator::StartPointEditor(HWND hWnd) {
    delete pse;
    pse = new PointEditor();
    UpdateToolbarState(IDM_POINT);
}

void ShapeCreator::StartLineEditor(HWND hWnd) {
    delete pse;
    pse = new LineEditor();
    UpdateToolbarState(IDM_LINE);
}

void ShapeCreator::StartRectEditor(HWND hWnd) {
    delete pse;
    pse = new RectEditor();
    UpdateToolbarState(IDM_RECT);
}

void ShapeCreator::StartEllipseEditor(HWND hWnd) {
    delete pse;
    pse = new EllipseEditor();
    UpdateToolbarState(IDM_ELLIPSE);
}

void ShapeCreator::OnLBdown(HWND hWnd) {
    if (pse) pse->OnLBdown(hWnd);
}

void ShapeCreator::OnLBup(HWND hWnd) {
    if (pse) pse->OnLBup(hWnd);
}

void ShapeCreator::OnMouseMove(HWND hWnd) {
    if (pse) pse->OnMouseMove(hWnd);
}

void ShapeCreator::OnPaint(HWND hWnd) {
    if (pse) {
        pse->OnPaint(hWnd);
    } else {
        PAINTSTRUCT ps;
        BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
    }
}