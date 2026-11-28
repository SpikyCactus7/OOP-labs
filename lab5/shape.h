#pragma once
#include <windows.h>
#include <string>

class Shape {
protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
public:
    virtual ~Shape() = default;
    void Set(long x1, long y1, long x2, long y2);
    void GetCoords(long& x1, long& y1, long& x2, long& y2) const;

    virtual const wchar_t* GetName() const = 0;
    virtual void Show(HDC hdc, bool isRubber = false, bool isSelected = false) = 0;
    virtual Shape* Clone() = 0;
};

class PointShape : public Shape {
public:
    const wchar_t* GetName() const override { return L"Крапка"; }
    void Show(HDC hdc, bool isRubber = false, bool isSelected = false) override;
    Shape* Clone() override;
};

class LineShape : virtual public Shape {
public:
    const wchar_t* GetName() const override { return L"Лінія"; }
    void Show(HDC hdc, bool isRubber = false, bool isSelected = false) override;
    Shape* Clone() override;
};

class RectShape : virtual public Shape {
protected:
    bool isTransparent = false;
public:
    const wchar_t* GetName() const override { return L"Прямокутник"; }
    void Show(HDC hdc, bool isRubber = false, bool isSelected = false) override;
    Shape* Clone() override;
};

class EllipseShape : virtual public Shape {
public:
    const wchar_t* GetName() const override { return L"Еліпс"; }
    void Show(HDC hdc, bool isRubber = false, bool isSelected = false) override;
    Shape* Clone() override;
};

class LineOOShape : public LineShape, public EllipseShape {
public:
    const wchar_t* GetName() const override { return L"Лінія з кружечками"; }
    void Show(HDC hdc, bool isRubber = false, bool isSelected = false) override;
    Shape* Clone() override;
};

class CubeShape : public RectShape, public LineShape {
public:
    CubeShape();
    const wchar_t* GetName() const override { return L"Каркас куба"; }
    void Show(HDC hdc, bool isRubber = false, bool isSelected = false) override;
    Shape* Clone() override;
};

Shape* CreateShapeByName(const std::wstring& name);