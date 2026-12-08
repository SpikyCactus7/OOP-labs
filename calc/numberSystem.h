#pragma once
#include <string>

enum class CalcMode { DEC, BIN, HEX };

class NumberSystem {
public:
    virtual ~NumberSystem() = default;
    virtual int GetBase() const = 0;
    virtual bool IsCharAllowed(wchar_t ch) const = 0;
    virtual std::wstring Format(double value) const = 0;
    virtual double Parse(const std::wstring& text) const = 0;
};

class DecSystem : public NumberSystem {
public:
    int GetBase() const override { return 10; }
    bool IsCharAllowed(wchar_t ch) const override;
    std::wstring Format(double value) const override;
    double Parse(const std::wstring& text) const override;
};

class BinSystem : public NumberSystem {
public:
    int GetBase() const override { return 2; }
    bool IsCharAllowed(wchar_t ch) const override;
    std::wstring Format(double value) const override;
    double Parse(const std::wstring& text) const override;
};

class HexSystem : public NumberSystem {
public:
    int GetBase() const override { return 16; }
    bool IsCharAllowed(wchar_t ch) const override;
    std::wstring Format(double value) const override;
    double Parse(const std::wstring& text) const override;
};