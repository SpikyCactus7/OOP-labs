#define UNICODE
#define _UNICODE

#include "mytable.h"
#include <string>

#define IDC_LISTVIEW   5001
#define IDC_BTN_DELETE 5002

MyTable::~MyTable() {
    Close();
}

void MyTable::SetOnSelect(std::function<void(int)> cb) { onSelectCallback = cb; }
void MyTable::SetOnDelete(std::function<void(int)> cb) { onDeleteCallback = cb; }

void MyTable::Create(HWND hParent) {
    if (hDlg) return;

    alignas(4) struct {
        DLGTEMPLATE dt;
        WORD menu;
        WORD cls;
        WORD title;
    } tmpl = {};

    tmpl.dt.style = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | DS_SETFONT;
    tmpl.dt.x = 50;
    tmpl.dt.y = 50;
    tmpl.dt.cx = 260;
    tmpl.dt.cy = 180;

    hDlg = CreateDialogIndirectParamW(
        GetModuleHandle(NULL),
        &tmpl.dt,
        hParent,
        DlgProc,
        reinterpret_cast<LPARAM>(this)
    );
}

void MyTable::Toggle(HWND hParent) {
    if (!hDlg) Create(hParent);
    if (IsWindowVisible(hDlg)) {
        ShowWindow(hDlg, SW_HIDE);
    } else {
        ShowWindow(hDlg, SW_SHOW);
    }
}

bool MyTable::IsVisible() const {
    return hDlg && IsWindowVisible(hDlg);
}

void MyTable::Close() {
    if (hDlg) {
        DestroyWindow(hDlg);
        hDlg = NULL;
    }
}

void MyTable::InitControls(HWND hWnd) {
    SetWindowTextW(hWnd, L"Таблиця графічних об'єктів");

    hList = CreateWindowExW(
        WS_EX_CLIENTEDGE, WC_LISTVIEWW, L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
        0, 0, 100, 100,
        hWnd, (HMENU)IDC_LISTVIEW, GetModuleHandle(NULL), NULL
    );
    ListView_SetExtendedListViewStyle(hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);

    const wchar_t* headers[5] = { L"Назва", L"x1", L"y1", L"x2", L"y2" };
    const int widths[5] = { 140, 55, 55, 55, 55 };

    LVCOLUMNW lvc = {};
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    for (int i = 0; i < 5; ++i) {
        lvc.pszText = const_cast<LPWSTR>(headers[i]);
        lvc.cx = widths[i];
        lvc.iSubItem = i;
        ListView_InsertColumn(hList, i, &lvc);
    }

    hBtnDelete = CreateWindowExW(
        0, L"BUTTON", L"Видалити виділений об'єкт",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0, 0, 100, 30,
        hWnd, (HMENU)IDC_BTN_DELETE, GetModuleHandle(NULL), NULL
    );

    ResizeControls(hWnd);
}

void MyTable::ResizeControls(HWND hWnd) {
    RECT rc;
    GetClientRect(hWnd, &rc);
    int btnH = 30;
    int margin = 6;
    if (hList) {
        MoveWindow(hList, margin, margin, rc.right - 2 * margin, rc.bottom - btnH - 3 * margin, TRUE);
    }
    if (hBtnDelete) {
        MoveWindow(hBtnDelete, margin, rc.bottom - btnH - margin, rc.right - 2 * margin, btnH, TRUE);
    }
}

void MyTable::AddRow(const wchar_t* name, long x1, long y1, long x2, long y2) {
    if (!hList) return;
    int idx = ListView_GetItemCount(hList);

    LVITEMW lvi = {};
    lvi.mask = LVIF_TEXT;
    lvi.iItem = idx;
    lvi.pszText = const_cast<LPWSTR>(name);
    ListView_InsertItem(hList, &lvi);

    std::wstring s[4] = { std::to_wstring(x1), std::to_wstring(y1), std::to_wstring(x2), std::to_wstring(y2) };
    for (int i = 0; i < 4; ++i) {
        ListView_SetItemText(hList, idx, i + 1, const_cast<LPWSTR>(s[i].c_str()));
    }
}

void MyTable::RemoveRow(int index) {
    if (hList && index >= 0) {
        ListView_DeleteItem(hList, index);
    }
}

void MyTable::Clear() {
    if (hList) {
        ListView_DeleteAllItems(hList);
    }
}

INT_PTR CALLBACK MyTable::DlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    MyTable* pThis = reinterpret_cast<MyTable*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

    switch (uMsg) {
    case WM_INITDIALOG:
        pThis = reinterpret_cast<MyTable*>(lParam);
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        if (pThis) pThis->InitControls(hWnd);
        return TRUE;

    case WM_SIZE:
        if (pThis) pThis->ResizeControls(hWnd);
        return TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_BTN_DELETE && pThis && pThis->hList) {
            int sel = ListView_GetNextItem(pThis->hList, -1, LVNI_SELECTED);
            if (sel >= 0 && pThis->onDeleteCallback) {
                pThis->onDeleteCallback(sel);
            }
        }
        return TRUE;

    case WM_NOTIFY:
        if (pThis && reinterpret_cast<LPNMHDR>(lParam)->idFrom == IDC_LISTVIEW) {
            LPNMHDR pnm = reinterpret_cast<LPNMHDR>(lParam);
            if (pnm->code == LVN_ITEMCHANGED) {
                LPNMLISTVIEW pnmv = reinterpret_cast<LPNMLISTVIEW>(lParam);
                if (pnmv->uChanged & LVIF_STATE) {
                    int sel = ListView_GetNextItem(pThis->hList, -1, LVNI_SELECTED);
                    if (pThis->onSelectCallback) pThis->onSelectCallback(sel);
                }
            } else if (pnm->code == LVN_KEYDOWN) {
                LPNMLVKEYDOWN pkd = reinterpret_cast<LPNMLVKEYDOWN>(lParam);
                if (pkd->wVKey == VK_DELETE) {
                    int sel = ListView_GetNextItem(pThis->hList, -1, LVNI_SELECTED);
                    if (sel >= 0 && pThis->onDeleteCallback) pThis->onDeleteCallback(sel);
                }
            }
        }
        return TRUE;

    case WM_CLOSE:
        ShowWindow(hWnd, SW_HIDE);
        return TRUE;
    }
    return FALSE;
}