#include "StdAfx.h"
#include "Text.h"
#include "macros.h"
#include "Interface.h"
#include "ServerInfo.h"
#include <sstream>
#include <string>
#include <atlbase.h>
#include <Windows.h>
#include <gl/GL.h>

#define SAFE_DELETE_OBJECT(obj) if(obj) { DeleteObject(obj); obj = NULL; }

CMuText* g_Text = new CMuText;
CGlFont* g_Font2[100];

void CMuText::Out(char* text, int x, int y) {
    __asm {
        PUSH 0;
        PUSH 0;
        PUSH 0;
        PUSH 0;
        PUSH text;
        PUSH y;
        PUSH x;
        MOV EDX, TEXT_GET_CONTEXT;
        CALL EDX;
        MOV ECX, EAX;
        MOV EDX, TEXT_PRINT;
        CALL EDX;
    }
}

void CMuText::SetFont(HFONT hFont) {
    __asm {
        PUSH hFont;
        MOV EDX, TEXT_GET_CONTEXT;
        CALL EDX;
        MOV ECX, EAX;
        MOV EDX, TEXT_SET_FONT;
        CALL EDX;
    }
}

void CMuText::SetColor(COLORREF color) {
    __asm {
        PUSH color;
        MOV EAX, TEXT_GET_CONTEXT;
        CALL EAX;
        MOV ECX, EAX;
        MOV EAX, TEXT_SET_COLOR;
        CALL EAX;
    }
}

void CMuText::SetBack(COLORREF color) {
    BYTE r = GetRValue(color);
    BYTE g = GetGValue(color);
    BYTE b = GetBValue(color);
    BYTE a = GetAValue(color);
    __asm {
        PUSH a;
        PUSH b;
        PUSH g;
        PUSH r;
        MOV EDX, TEXT_GET_CONTEXT;
        CALL EDX;
        MOV ECX, EAX;
        MOV EDX, TEXT_SET_BK_COLOR;
        CALL EDX;
    }
}

CGlFont::CGlFont(const wchar_t* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset)
{
    m_Font = CreateFontW(
        Size, 0, 0, 0, Weight,
        bItalic, bUnderline, FALSE,
        charset,
        OUT_TT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        Name
    );

    if (!m_Font) {
        DWORD err = GetLastError();
        char msg[256];
        sprintf_s(msg, "CreateFontW failed (Error: %d)", err);
        OutputDebugStringA(msg);
        return;
    }

    texture_ = 0;
    width_ = 256;
    height_ = 256;
}

CGlFont::~CGlFont()
{
    if (m_Font) {
        DeleteObject(m_Font);
        m_Font = NULL;
    }
    if (texture_) {
        glDeleteTextures(1, &texture_);
        texture_ = 0;
    }
}

bool CGlFont::IsValid() const
{
    return m_Font != NULL;
}

int CGlFont::GetTextWidthW(const wchar_t* text)
{
    if (!text || !m_Font) return 0;

    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
    SIZE size = { 0 };
    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);
    SelectObject(hDC, hOldFont);
    DeleteDC(hDC);

    int WindowSize[2] = { 800, 600 };
    gInterface.muGetWindowSize(WindowSize);
    return (int)(size.cx * 640.0f / WindowSize[0]);
}

void CGlFont::DrawUnicode(int x, int y, COLORREF color, const wchar_t* text)
{
    if (!text || !*text || !m_Font || !wglGetCurrentContext()) return;

    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    SIZE size;
    if (!GetTextExtentPoint32W(hDC, text, wcslen(text), &size)) {
        SelectObject(hDC, hOldFont);
        DeleteDC(hDC);
        return;
    }

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size.cx;
    bmi.bmiHeader.biHeight = -size.cy; // Không lật dọc
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits;
    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    if (!hBmp || !pBits) {
        SelectObject(hDC, hOldFont);
        DeleteDC(hDC);
        return;
    }

    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);
    memset(pBits, 0, size.cx * size.cy * 4);

    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkMode(hDC, TRANSPARENT);
    TextOutW(hDC, 0, 0, text, wcslen(text));

    DWORD* pixels = (DWORD*)pBits;
    BYTE r = GetRValue(color);
    BYTE g = GetGValue(color);
    BYTE b = GetBValue(color);
    for (int i = 0; i < size.cx * size.cy; i++) {
        BYTE alpha = pixels[i] & 0xFF;
        if (alpha > 0) {
            pixels[i] = (alpha << 24) | (r << 16) | (g << 8) | b;
        }
    }

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, 0x1908, size.cx, size.cy, 0, 0x80E1, GL_UNSIGNED_BYTE, pBits);

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2i(x, y);
    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y);
    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y + size.cy);
    glTexCoord2f(0, 1); glVertex2i(x, y + size.cy);
    glEnd();

    glDeleteTextures(1, &texture);
    SelectObject(hDC, hOldBmp);
    SelectObject(hDC, hOldFont);
    DeleteObject(hBmp);
    DeleteDC(hDC);
}

//void CGlFont::DrawColor(int x, int y, COLORREF color, TCHAR* text)
//{
//    if (!text || !m_Font) return;
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//    // Implement ANSI drawing if needed
//   
//}
void CGlFont::DrawColor(int x, int y, COLORREF color, TCHAR* text)
{
    if (!text || !m_Font || !wglGetCurrentContext()) return;

    // Chuyển TCHAR* thành char* (giả sử ASCII)
    char* asciiText = (char*)text;
    int len = strlen(asciiText);

    // Tạo HDC và bitmap
    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    SIZE size;
    if (!GetTextExtentPoint32A(hDC, asciiText, len, &size)) {
        SelectObject(hDC, hOldFont);
        DeleteDC(hDC);
        return;
    }

    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size.cx;
    bmi.bmiHeader.biHeight = -size.cy; // Từ trên xuống dưới
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* pBits;
    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    if (!hBmp || !pBits) {
        SelectObject(hDC, hOldFont);
        DeleteDC(hDC);
        return;
    }

    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);
    memset(pBits, 0, size.cx * size.cy * 4);

    // Vẽ text lên bitmap
    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkMode(hDC, TRANSPARENT);
    TextOutA(hDC, 0, 0, asciiText, len);

    // Áp dụng màu từ COLORREF
    DWORD* pixels = (DWORD*)pBits;
    BYTE r = GetRValue(color);
    BYTE g = GetGValue(color);
    BYTE b = GetBValue(color);
    BYTE a = (color >> 24) & 0xFF;
    if (a == 0) a = 255;
    for (int i = 0; i < size.cx * size.cy; i++) {
        BYTE alpha = pixels[i] & 0xFF;
        if (alpha > 0) {
            pixels[i] = (a << 24) | (r << 16) | (g << 8) | b;
        }
    }

    // Tạo và vẽ texture OpenGL
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0, 0x80E1, GL_UNSIGNED_BYTE, pBits);

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Đảo ngược tọa độ texture y
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex2i(x, y);              // Góc trên trái
    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);    // Góc trên phải
    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy); // Góc dưới phải
    glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);    // Góc dưới trái
    glEnd();

    // Dọn dẹp
    glDeleteTextures(1, &texture);
    SelectObject(hDC, hOldBmp);
    SelectObject(hDC, hOldFont);
    DeleteObject(hBmp);
    DeleteDC(hDC);
}

void CGlFont::Print(int xs, int ys, TCHAR* text)
{
  
    int WindowSize[2];
    gInterface.muGetWindowSize(WindowSize);
    float x = (float)xs * (float)WindowSize[0] / 640.0f;
    float y = (float)WindowSize[1] - ((float)WindowSize[1] * (float)ys / 480.0f);
    y -= fontSize_;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_COLOR, GL_ONE);
    //	glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glBegin(GL_QUADS);

    //	glColor4f(1.0f, 1.0f, 1.0, 0.7f);

    //	glColor4f(0.0f, 0.0f, 0.0, 1.0f);
    for (const TCHAR* ptr = text; *ptr; ++ptr)
    {
        if (*ptr == ' ')
        {
            x += spacing_;
        }
        else if (*ptr == '\n')
        {
            y += fontSize_;
            x = (float)xs * (float)WindowSize[0] / 640.0f;
        }
        else if ((*ptr - 32) < 0 || (*ptr - 32) >= 128 - 32)
        {
            x += RenderChar(*ptr, x, y);
        }
        else
        {
            x += RenderChar(*ptr, x, y);
        }
    }
    glEnd();
    //	glDisable(GL_TEXTURE_2D);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);

    //	glPopMatrix();
    //	glMatrixMode(GL_MODELVIEW);
}
float CGlFont::RenderChar(BYTE ch, float x, float y) const
{
    float tx1 = texCoords_[ch - 32][0];
    float ty1 = texCoords_[ch - 32][1];
    float tx2 = texCoords_[ch - 32][2];
    float ty2 = texCoords_[ch - 32][3];

    float w = (tx2 - tx1) * width_;
    float h = (ty2 - ty1) * height_;

    glTexCoord2f(tx1, ty2);
    glVertex2f(x, y);

    glTexCoord2f(tx2, ty2);
    glVertex2f(x + w, y);

    glTexCoord2f(tx2, ty1);
    glVertex2f(x + w, y + h);

    glTexCoord2f(tx1, ty1);
    glVertex2f(x, y + h);

    return w;
}



void CGlFont::GetTextSize(TCHAR* text, SIZE& tsize)
{
    tsize.cx = 0;
    tsize.cy = 0;
    if (!text || !m_Font) return;

    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
    GetTextExtentPoint32A(hDC, text, strlen(text), &tsize);
    SelectObject(hDC, hOldFont);
    DeleteDC(hDC);
}
// Implementation
void pDrawMessageW(const wchar_t* msg, int level) {
    // Chuyển đổi Unicode sang ANSI nếu cần
    char buffer[512];
    WideCharToMultiByte(CP_ACP, 0, msg, -1, buffer, sizeof(buffer), NULL, NULL);
    pDrawMessage(buffer, level);
}