#include "calcEngine.h"
#include <cmath>

double CalcEngine::ApplyOperation(double a, double b, CalcOp op) {
    switch (op) {
    case CalcOp::ADD: return a + b;
    case CalcOp::SUB: return a - b;
    case CalcOp::MUL: return a * b;
    case CalcOp::DIV:
        if (std::fabs(b) < 1e-12) {
            hasError = true;
            return 0.0;
        }
        return a / b;
    default: return b;
    }
}

void CalcEngine::SetMode(CalcMode newMode) {
    if (mode == newMode) return;
    double currentVal = hasError ? 0.0 : currentSystem->Parse(inputBuffer);

    mode = newMode;
    switch (mode) {
    case CalcMode::DEC: currentSystem = &decSys; break;
    case CalcMode::BIN: currentSystem = &binSys; break;
    case CalcMode::HEX: currentSystem = &hexSys; break;
    }

    if (!hasError) {
        inputBuffer = currentSystem->Format(currentVal);
        newEntry = true;
    }
}

void CalcEngine::InputChar(wchar_t ch) {
    if (hasError) Clear();
    if (!currentSystem->IsCharAllowed(ch)) return;

    if (newEntry) {
        inputBuffer = (ch == L'.') ? L"0." : std::wstring(1, ch);
        newEntry = false;
    } else {
        if (ch == L'.' && inputBuffer.find(L'.') != std::wstring::npos) return;
        if (inputBuffer == L"0" && ch != L'.') {
            inputBuffer = std::wstring(1, ch);
        } else if (inputBuffer.size() < 24) {
            inputBuffer.push_back(ch);
        }
    }
}

void CalcEngine::SetOperation(CalcOp op) {
    if (hasError) return;
    double val = currentSystem->Parse(inputBuffer);

    if (pendingOp != CalcOp::NONE && !newEntry) {
        accumulator = ApplyOperation(accumulator, val, pendingOp);
        if (!hasError) inputBuffer = currentSystem->Format(accumulator);
    } else {
        accumulator = val;
    }
    pendingOp = op;
    newEntry = true;
}

void CalcEngine::Calculate() {
    if (hasError || pendingOp == CalcOp::NONE) return;
    double val = currentSystem->Parse(inputBuffer);
    accumulator = ApplyOperation(accumulator, val, pendingOp);
    if (!hasError) {
        inputBuffer = currentSystem->Format(accumulator);
    }
    pendingOp = CalcOp::NONE;
    newEntry = true;
}

void CalcEngine::Reciprocal() {
    if (hasError) return;
    double val = currentSystem->Parse(inputBuffer);
    if (std::fabs(val) < 1e-12) {
        hasError = true;
    } else {
        inputBuffer = currentSystem->Format(1.0 / val);
        newEntry = true;
    }
}

void CalcEngine::ToggleSign() {
    if (hasError) return;
    double val = currentSystem->Parse(inputBuffer);
    if (std::fabs(val) < 1e-12) return;
    inputBuffer = currentSystem->Format(-val);
}

void CalcEngine::Backspace() {
    if (hasError) { Clear(); return; }
    if (newEntry) return;
    if (inputBuffer.size() > 1) {
        inputBuffer.pop_back();
        if (inputBuffer == L"-") inputBuffer = L"0";
    } else {
        inputBuffer = L"0";
        newEntry = true;
    }
}

void CalcEngine::Clear() {
    accumulator = 0.0;
    pendingOp = CalcOp::NONE;
    inputBuffer = L"0";
    newEntry = true;
    hasError = false;
}

std::wstring CalcEngine::GetDisplayText() const {
    return hasError ? L"Помилка" : inputBuffer;
}