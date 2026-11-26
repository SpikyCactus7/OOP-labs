#pragma once
#include <windows.h>

class Shape {
protected:
    long xs1 = 0, ys1 = 0, xs2 = 0, ys2 = 0;
public:
    virtual ~Shape() = default;
    void Set(long x1, long y1, long x2, long y2);
    virtual void Show(HDC hdc, bool isRubber = false) = 0;
    virtual Shape* Clone() = 0;
};

class PointShape : public Shape {
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() override;
};

class LineShape : virtual public Shape {
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() override;
};

class RectShape : virtual public Shape {
protected:
    bool isTransparent = false;
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() override;
};

class EllipseShape : virtual public Shape {
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() override;
};

class LineOOShape : public LineShape, public EllipseShape {
public:
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() override;
};

class CubeShape : public RectShape, public LineShape {
public:
    CubeShape();
    void Show(HDC hdc, bool isRubber = false) override;
    Shape* Clone() override;
};