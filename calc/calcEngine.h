#pragma once
#include <string>
#include "numberSystem.h"

enum class CalcOp { NONE, ADD, SUB, MUL, DIV };

class CalcEngine {
private:
    DecSystem decSys;
    BinSystem binSys;
    HexSystem hexSys;
    NumberSystem* currentSystem = &decSys;
    CalcMode mode = CalcMode::DEC;

    double accumulator = 0.0;
    CalcOp pendingOp = CalcOp::NONE;
    std::wstring inputBuffer = L"0";
    bool newEntry = true;
    bool hasError = false;

    double ApplyOperation(double a, double b, CalcOp op);
public:
    CalcEngine() = default;

    void SetMode(CalcMode newMode);
    CalcMode GetMode() const { return mode; }
    bool IsCharAllowed(wchar_t ch) const { return currentSystem->IsCharAllowed(ch); }

    void InputChar(wchar_t ch);
    void SetOperation(CalcOp op);
    void Calculate();
    void Reciprocal();
    void ToggleSign();
    void Backspace();
    void Clear();

    std::wstring GetDisplayText() const;
};