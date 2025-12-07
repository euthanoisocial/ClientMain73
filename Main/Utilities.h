#pragma once
#include "stdafx.h"
#include "Protocol.h"

class CRenderUtilities
{
public:
    static void RenderColor(float x, float y, float width, float height,
        BYTE r, BYTE g, BYTE b, BYTE a);
    static void RenderBorder(float x, float y, float width, float height,
        float borderSize, BYTE r, BYTE g, BYTE b, BYTE a);
    static void RenderGradient(float x, float y, float width, float height,
        BYTE r1, BYTE g1, BYTE b1, BYTE a1,
        BYTE r2, BYTE g2, BYTE b2, BYTE a2,
        bool vertical = true);
    static bool MouseIn(float x, float y, float width, float height);
    static bool IsPressRightMouse();
    static bool IsPressLeftMouse();
};

extern CRenderUtilities g_RenderUtilities;