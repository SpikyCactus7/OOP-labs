#include "shape.h"

void Shape::Set(long x1, long y1, long x2, long y2) {
    xs1 = x1; ys1 = y1; xs2 = x2; ys2 = y2;
}

void Shape::GetCoords(long& x1, long& y1, long& x2, long& y2) const {
    x1 = xs1; y1 = ys1; x2 = xs2; y2 = ys2;
}

void PointShape::Show(HDC hdc, bool isRubber, bool isSelected) {
    if (isRubber) return;
    if (isSelected) {
        HBRUSH hBrush = CreateSolidBrush(RGB(255, 0, 0));
        RECT r = { xs1 - 3, ys1 - 3, xs1 + 4, ys1 + 4 };
        FillRect(hdc, &r, hBrush);
        DeleteObject(hBrush);
    } else {
        SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
        SetPixel(hdc, xs1 + 1, ys1, RGB(0, 0, 0));
        SetPixel(hdc, xs1, ys1 + 1, RGB(0, 0, 0));
        SetPixel(hdc, xs1 + 1, ys1 + 1, RGB(0, 0, 0));
    }
}
Shape* PointShape::Clone() { return new PointShape(); }

void LineShape::Show(HDC hdc, bool isRubber, bool isSelected) {
    HPEN hPen = nullptr, hOldPen = nullptr;
    if (!isRubber) {
        hPen = CreatePen(PS_SOLID, isSelected ? 2 : 1, isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
        hOldPen = (HPEN)SelectObject(hdc, hPen);
    }

    MoveToEx(hdc, xs1, ys1, NULL);
    LineTo(hdc, xs2, ys2);

    if (!isRubber) {
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}
Shape* LineShape::Clone() { return new LineShape(); }

void RectShape::Show(HDC hdc, bool isRubber, bool isSelected) {
    HPEN hPen = nullptr, hOldPen = nullptr;
    HBRUSH hOldBrush = nullptr;

    if (!isRubber) {
        hPen = CreatePen(PS_SOLID, isSelected ? 2 : 1, isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
        hOldPen = (HPEN)SelectObject(hdc, hPen);
        HBRUSH hBrush = (HBRUSH)GetStockObject(isTransparent ? NULL_BRUSH : WHITE_BRUSH);
        hOldBrush = (HBRUSH)SelectObject(hdc, hBrush);
    }

    Rectangle(hdc, xs1, ys1, xs2, ys2);

    if (!isRubber) {
        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}
Shape* RectShape::Clone() { return new RectShape(); }

void EllipseShape::Show(HDC hdc, bool isRubber, bool isSelected) {
    HPEN hPen = nullptr, hOldPen = nullptr;
    HBRUSH hOldBrush = nullptr;

    if (!isRubber) {
        hPen = CreatePen(PS_SOLID, isSelected ? 2 : 1, isSelected ? RGB(255, 0, 0) : RGB(0, 0, 0));
        hOldPen = (HPEN)SelectObject(hdc, hPen);
        hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    }

    long left = 2 * xs1 - xs2;
    long top = 2 * ys1 - ys2;
    Ellipse(hdc, left, top, xs2, ys2);

    if (!isRubber) {
        SelectObject(hdc, hOldBrush);
        SelectObject(hdc, hOldPen);
        DeleteObject(hPen);
    }
}
Shape* EllipseShape::Clone() { return new EllipseShape(); }

void LineOOShape::Show(HDC hdc, bool isRubber, bool isSelected) {
    long ox1 = xs1, oy1 = ys1, ox2 = xs2, oy2 = ys2;
    const long r = 10;

    LineShape::Show(hdc, isRubber, isSelected);

    Set(ox1, oy1, ox1 + r, oy1 + r);
    EllipseShape::Show(hdc, isRubber, isSelected);

    Set(ox2, oy2, ox2 + r, oy2 + r);
    EllipseShape::Show(hdc, isRubber, isSelected);

    Set(ox1, oy1, ox2, oy2);
}
Shape* LineOOShape::Clone() { return new LineOOShape(); }

CubeShape::CubeShape() {
    isTransparent = true;
}

void CubeShape::Show(HDC hdc, bool isRubber, bool isSelected) {
    long ox1 = xs1, oy1 = ys1, ox2 = xs2, oy2 = ys2;
    long dx = (ox2 - ox1) / 3;
    long dy = -(oy2 - oy1) / 3;

    RectShape::Show(hdc, isRubber, isSelected);

    Set(ox1 + dx, oy1 + dy, ox2 + dx, oy2 + dy);
    RectShape::Show(hdc, isRubber, isSelected);

    Set(ox1, oy1, ox1 + dx, oy1 + dy); LineShape::Show(hdc, isRubber, isSelected);
    Set(ox2, oy1, ox2 + dx, oy1 + dy); LineShape::Show(hdc, isRubber, isSelected);
    Set(ox1, oy2, ox1 + dx, oy2 + dy); LineShape::Show(hdc, isRubber, isSelected);
    Set(ox2, oy2, ox2 + dx, oy2 + dy); LineShape::Show(hdc, isRubber, isSelected);

    Set(ox1, oy1, ox2, oy2);
}
Shape* CubeShape::Clone() { return new CubeShape(); }

Shape* CreateShapeByName(const std::wstring& name) {
    if (name == L"Крапка")             return new PointShape();
    if (name == L"Лінія")              return new LineShape();
    if (name == L"Прямокутник")        return new RectShape();
    if (name == L"Еліпс")              return new EllipseShape();
    if (name == L"Лінія з кружечками") return new LineOOShape();
    if (name == L"Каркас куба")        return new CubeShape();
    return nullptr;
}