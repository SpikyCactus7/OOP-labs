#pragma once
#include <windows.h>

#define OBJ2_CLASS L"Lab6_Object2_WindowClass"
#define OBJ3_CLASS L"Lab6_Object3_WindowClass"

#define WM_OBJECT3_CALC (WM_APP + 1)

struct MatrixParams {
    int n;
    int minVal;
    int maxVal;
};