#pragma once
#include <windows.h>
#include <commctrl.h>
#include <functional>

class MyTable {
private:
    HWND hDlg = NULL;
    HWND hList = NULL;
    HWND hBtnDelete = NULL;

    std::function<void(int)> onSelectCallback;
    std::function<void(int)> onDeleteCallback;

    static INT_PTR CALLBACK DlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    void InitControls(HWND hWnd);
    void ResizeControls(HWND hWnd);
public:
    MyTable() = default;
    ~MyTable();

    void Create(HWND hParent);
    void Toggle(HWND hParent);
    bool IsVisible() const;
    void Close();

    void AddRow(const wchar_t* name, long x1, long y1, long x2, long y2);
    void RemoveRow(int index);
    void Clear();

    void SetOnSelect(std::function<void(int)> cb);
    void SetOnDelete(std::function<void(int)> cb);
};