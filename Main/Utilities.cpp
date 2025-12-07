#include "StdAfx.h"
#include "Utilities.h"
#include "Interface/NewUiBase.h"

CRenderUtilities g_RenderUtilities;

void CRenderUtilities::RenderColor(float x, float y, float width, float height,
    BYTE r, BYTE g, BYTE b, BYTE a)
{
    glColor4ub(r, g, b, a);

    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    glColor4ub(255, 255, 255, 255);
}

void CRenderUtilities::RenderBorder(float x, float y, float width, float height,
    float borderSize, BYTE r, BYTE g, BYTE b, BYTE a)
{
    glColor4ub(r, g, b, a);

    // Top border
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + borderSize);
    glVertex2f(x, y + borderSize);
    glEnd();

    // Bottom border
    glBegin(GL_QUADS);
    glVertex2f(x, y + height - borderSize);
    glVertex2f(x + width, y + height - borderSize);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();

    // Left border
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + borderSize, y);
    glVertex2f(x + borderSize, y + height);
    glVertex2f(x, y + height);
    glEnd();

    // Right border
    glBegin(GL_QUADS);
    glVertex2f(x + width - borderSize, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x + width - borderSize, y + height);
    glEnd();

    glColor4ub(255, 255, 255, 255);
}

void CRenderUtilities::RenderGradient(float x, float y, float width, float height,
    BYTE r1, BYTE g1, BYTE b1, BYTE a1,
    BYTE r2, BYTE g2, BYTE b2, BYTE a2,
    bool vertical)
{
    if (vertical)
    {
        glBegin(GL_QUADS);
        glColor4ub(r1, g1, b1, a1);
        glVertex2f(x, y);
        glVertex2f(x + width, y);
        glColor4ub(r2, g2, b2, a2);
        glVertex2f(x + width, y + height);
        glVertex2f(x, y + height);
        glEnd();
    }
    else
    {
        glBegin(GL_QUADS);
        glColor4ub(r1, g1, b1, a1);
        glVertex2f(x, y);
        glVertex2f(x, y + height);
        glColor4ub(r2, g2, b2, a2);
        glVertex2f(x + width, y + height);
        glVertex2f(x + width, y);
        glEnd();
    }

    glColor4ub(255, 255, 255, 255);
}

bool CRenderUtilities::MouseIn(float x, float y, float width, float height)
{
    if (MouseX >= x && MouseX <= x + width &&
        MouseY >= y && MouseY <= y + height)
    {
        return true;
    }
    return false;
}

bool CRenderUtilities::IsPressRightMouse()
{
    return (MouseRight != 0);
}

bool CRenderUtilities::IsPressLeftMouse()
{
    return (MouseLeft != 0);
}