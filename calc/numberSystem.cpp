#include "numberSystem.h"
#include <sstream>
#include <iomanip>
#include <cmath>
#include <algorithm>

// DEC
bool DecSystem::IsCharAllowed(wchar_t ch) const {
    return (ch >= L'0' && ch <= L'9') || ch == L'.';
}

std::wstring DecSystem::Format(double value) const {
    if (std::fabs(value) < 1e-12) return L"0";
    std::wostringstream oss;
    oss << std::setprecision(10) << value;
    return oss.str();
}

double DecSystem::Parse(const std::wstring& text) const {
    if (text.empty() || text == L"-" || text == L".") return 0.0;
    try { return std::stod(text); } catch (...) { return 0.0; }
}

// BIN
bool BinSystem::IsCharAllowed(wchar_t ch) const {
    return ch == L'0' || ch == L'1';
}

std::wstring BinSystem::Format(double value) const {
    long long v = std::llround(value);
    if (v == 0) return L"0";
    bool neg = v < 0;
    unsigned long long uv = neg ? static_cast<unsigned long long>(-v) : static_cast<unsigned long long>(v);
    std::wstring res;
    while (uv > 0) {
        res.push_back((uv & 1) ? L'1' : L'0');
        uv >>= 1;
    }
    if (neg) res.push_back(L'-');
    std::reverse(res.begin(), res.end());
    return res;
}

double BinSystem::Parse(const std::wstring& text) const {
    if (text.empty() || text == L"-") return 0.0;
    try { return static_cast<double>(std::stoll(text, nullptr, 2)); } catch (...) { return 0.0; }
}

// HEX
bool HexSystem::IsCharAllowed(wchar_t ch) const {
    return (ch >= L'0' && ch <= L'9') || (ch >= L'A' && ch <= L'F');
}

std::wstring HexSystem::Format(double value) const {
    long long v = std::llround(value);
    if (v == 0) return L"0";
    bool neg = v < 0;
    unsigned long long uv = neg ? static_cast<unsigned long long>(-v) : static_cast<unsigned long long>(v);
    std::wostringstream oss;
    if (neg) oss << L'-';
    oss << std::uppercase << std::hex << uv;
    return oss.str();
}

double HexSystem::Parse(const std::wstring& text) const {
    if (text.empty() || text == L"-") return 0.0;
    try { return static_cast<double>(std::stoll(text, nullptr, 16)); } catch (...) { return 0.0; }
}