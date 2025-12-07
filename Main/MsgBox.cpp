// MsgBox.cpp
#include "StdAfx.h"
#include "MsgBox.h"
#include "Util.h"
#include "UIControl.h"
#include "Extras.h"
#include <stdarg.h>

#include "CustomFont.h"

#if !defined(va_copy)
    #if defined(_MSC_VER)
        #define va_copy(dest, src) ((dest) = (src))
    #endif
#endif

CMsgBox g_MsgBox;

CMsgBox::CMsgBox()
{
    Init();
}

CMsgBox::~CMsgBox()
{
    Cleanup();
}

void CMsgBox::Init()
{
    m_iMessageCount = 0;
    m_fPosX = 20.0f;
    m_fPosY = 100.0f;
    m_fWidth = 400.0f;
    m_fHeight = 20.0f;
    m_dwDisplayTime = MSG_BOX_DISPLAY_TIME;
    m_dwLastUpdate = GetTickCount();

    memset(m_Messages, 0, sizeof(m_Messages));
}

bool CMsgBox::IsValidString(const char* str)
{
    if (str == NULL)
        return false;

    __try
    {
        // Kiểm tra 4 byte đầu tiên
        if (IsBadReadPtr(str, 4))
            return false;

        // Kiểm tra null terminator trong 256 byte đầu
        for (int i = 0; i < 256; i++)
        {
            if (str[i] == '\0')
                return true;
        }
        return false; // String quá dài hoặc không có null terminator
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return false;
    }
}

bool CMsgBox::SafeFormatString(char* buffer, size_t bufferSize, const char* format, va_list args)
{
    if (buffer == NULL || bufferSize == 0 || !IsValidString(format))
        return false;

    __try
    {
        // Tạo va_list copy để tránh corrupt
        va_list args_copy;
        va_copy(args_copy, args);

        int result = _vsnprintf_s(buffer, bufferSize, _TRUNCATE, format, args_copy);

        va_end(args_copy);

        return (result >= 0);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        // Fallback: copy format string trực tiếp
        strncpy_s(buffer, bufferSize, "[Format Error] ", _TRUNCATE);
        strncat_s(buffer, bufferSize, format, _TRUNCATE);
        return false;
    }
}

void CMsgBox::AddMessage(const char* message, BYTE type)
{
    if (!IsValidString(message) || strlen(message) == 0)
        return;

    // Shift existing messages if array is full
    if (m_iMessageCount >= MAX_MSG_BOX_MESSAGES)
    {
        for (int i = 0; i < MAX_MSG_BOX_MESSAGES - 1; i++)
        {
            memcpy(&m_Messages[i], &m_Messages[i + 1], sizeof(MSG_BOX_MESSAGE));
        }
        m_iMessageCount--;
    }

    // Add new message
    MSG_BOX_MESSAGE* pMsg = &m_Messages[m_iMessageCount];
    strncpy_s(pMsg->Message, sizeof(pMsg->Message), message, _TRUNCATE);
    pMsg->DisplayTime = GetTickCount();
    pMsg->Type = type;
    pMsg->PositionY = m_fPosY + (m_iMessageCount * 25.0f);
    pMsg->TargetYY = pMsg->PositionY;

    m_iMessageCount++;

    // Rearrange messages
    ArrangeMessages();
}

void CMsgBox::AddMessageFormatted(BYTE type, const char* format, ...)
{
    if (!IsValidString(format))
    {
        AddMessage("Invalid format string", type);
        return;
    }

    char buffer[256] = { 0 };
    va_list args;
    va_start(args, format);

    if (!SafeFormatString(buffer, sizeof(buffer), format, args))
    {
        // Format failed, use fallback
        strncpy_s(buffer, sizeof(buffer), "[Error] ", _TRUNCATE);
        strncat_s(buffer, sizeof(buffer), format, _TRUNCATE);
    }

    va_end(args);

    AddMessage(buffer, type);
}

void CMsgBox::Info(const char* format, ...)
{
    if (!IsValidString(format))
    {
        AddMessage("Invalid info message", 1);
        return;
    }

    char buffer[256] = { 0 };
    va_list args;
    va_start(args, format);

    if (!SafeFormatString(buffer, sizeof(buffer), format, args))
    {
        strncpy_s(buffer, sizeof(buffer), "[Info] ", _TRUNCATE);
        strncat_s(buffer, sizeof(buffer), format, _TRUNCATE);
    }

    va_end(args);

    AddMessage(buffer, 1);
}

void CMsgBox::Warning(const char* format, ...)
{
    if (!IsValidString(format))
    {
        AddMessage("Invalid warning message", 2);
        return;
    }

    char buffer[256] = { 0 };
    va_list args;
    va_start(args, format);

    if (!SafeFormatString(buffer, sizeof(buffer), format, args))
    {
        strncpy_s(buffer, sizeof(buffer), "[Warning] ", _TRUNCATE);
        strncat_s(buffer, sizeof(buffer), format, _TRUNCATE);
    }

    va_end(args);

    AddMessage(buffer, 2);
}

void CMsgBox::Error(const char* format, ...)
{
    if (!IsValidString(format))
    {
        AddMessage("Invalid error message", 3);
        return;
    }

    char buffer[256] = { 0 };
    va_list args;
    va_start(args, format);

    if (!SafeFormatString(buffer, sizeof(buffer), format, args))
    {
        strncpy_s(buffer, sizeof(buffer), "[Error] ", _TRUNCATE);
        strncat_s(buffer, sizeof(buffer), format, _TRUNCATE);
    }

    va_end(args);

    AddMessage(buffer, 3);
}

void CMsgBox::Success(const char* format, ...)
{
    if (!IsValidString(format))
    {
        AddMessage("Invalid success message", 4);
        return;
    }

    char buffer[256] = { 0 };
    va_list args;
    va_start(args, format);

    if (!SafeFormatString(buffer, sizeof(buffer), format, args))
    {
        strncpy_s(buffer, sizeof(buffer), "[Success] ", _TRUNCATE);
        strncat_s(buffer, sizeof(buffer), format, _TRUNCATE);
    }

    va_end(args);

    AddMessage(buffer, 4);
}

// Phương thức an toàn - không dùng format string
void CMsgBox::InfoSafe(const char* message)
{
    if (IsValidString(message))
        AddMessage(message, 1);
    else
        AddMessage("Info message", 1);
}

void CMsgBox::WarningSafe(const char* message)
{
    if (IsValidString(message))
        AddMessage(message, 2);
    else
        AddMessage("Warning message", 2);
}

void CMsgBox::ErrorSafe(const char* message)
{
    if (IsValidString(message))
        AddMessage(message, 3);
    else
        AddMessage("Error message", 3);
}

void CMsgBox::SuccessSafe(const char* message)
{
    if (IsValidString(message))
        AddMessage(message, 4);
    else
        AddMessage("Success message", 4);
}
#include "Text.h"
// Các hàm Render(), Update(), Cleanup() giữ nguyên
void CMsgBox::Render()
{
    if (m_iMessageCount == 0) return;

    DWORD currentTime = GetTickCount();
    float currentY = m_fPosY;

    for (int i = 0; i < m_iMessageCount; i++)
    {
        MSG_BOX_MESSAGE* pMsg = &m_Messages[i];

        // Check if message expired
        if (currentTime - pMsg->DisplayTime > m_dwDisplayTime)
        {
            // Remove expired message
            for (int j = i; j < m_iMessageCount - 1; j++)
            {
                memcpy(&m_Messages[j], &m_Messages[j + 1], sizeof(MSG_BOX_MESSAGE));
            }
            m_iMessageCount--;
            i--;
            continue;
        }

        // Calculate fade effect
        float timePassed = currentTime - pMsg->DisplayTime;
        float alpha = 1.0f;

        if (timePassed > m_dwDisplayTime - MSG_BOX_FADE_TIME)
        {
            // Fade out
            alpha = 1.0f - ((timePassed - (m_dwDisplayTime - MSG_BOX_FADE_TIME)) / (float)MSG_BOX_FADE_TIME);
        }
        else if (timePassed < MSG_BOX_FADE_TIME)
        {
            // Fade in
            alpha = timePassed / (float)MSG_BOX_FADE_TIME;
        }

        if (alpha < 0.1f) alpha = 0.1f;
        if (alpha > 1.0f) alpha = 1.0f;

        // Smooth position animation
        if (fabs(pMsg->PositionY - pMsg->TargetYY) > 0.1f)
        {
            pMsg->PositionY += (pMsg->TargetYY - pMsg->PositionY) * 0.2f;
        }
        else
        {
            pMsg->PositionY = pMsg->TargetYY;
        }

        // Get color based on message type
        DWORD color = GetMessageColor(pMsg->Type);
        BYTE r = (color >> 16) & 0xFF;
        BYTE g = (color >> 8) & 0xFF;
        BYTE b = color & 0xFF;
        BYTE a = (BYTE)(alpha * 255);

        //// Draw message background
        ////RenderColor(m_fPosX, pMsg->PositionY, m_fWidth, m_fHeight, (BYTE)(150 * alpha), 0);
        //RenderColor(m_fPosX, pMsg->PositionY, m_fWidth, m_fHeight, 0.0, 0);

        //// Draw message border based on type
        //switch (pMsg->Type)
        //{
        //case 1: // Info - Blue border
        //    //RenderColor(m_fPosX, pMsg->PositionY, 3, m_fHeight, a, 0);
        //    RenderColor(m_fPosX, pMsg->PositionY, 3, m_fHeight, 0.0, 0);
        //    break;
        //case 2: // Warning - Yellow border
        //    RenderColor(m_fPosX, pMsg->PositionY, 3, m_fHeight, a, 0);
        //    break;
        //case 3: // Error - Red border
        //    RenderColor(m_fPosX, pMsg->PositionY, 3, m_fHeight, a, 0);
        //    break;
        //case 4: // Success - Green border
        //    RenderColor(m_fPosX, pMsg->PositionY, 3, m_fHeight, a, 0);
        //    break;
        //default: // Normal - White border
        //    RenderColor(m_fPosX, pMsg->PositionY, 3, m_fHeight, a, 0);
        //    break;
        //}

        // Draw message text
        //g_pRenderText.SetFont(g_hFont);
        //g_pRenderText.SetTextColor(r, g, b, a);
        g_pRenderText.SetTextColor(81, 137, 255, 0xFF);
        g_pRenderText.RenderText(m_fPosX + 10, pMsg->PositionY + 5,
            pMsg->Message, (int)m_fWidth - 20, 0, RT3_SORT_LEFT);

        wchar_t dateStr[32];
        swprintf(dateStr, 32, L"%s", pMsg->Message);
        //g_Font2[ARIAL_14]->DrawUnicode(contentX, contentY + yOffset, news.dateColor, dateStr);
        g_Font2[ARIAL_14]->DrawUnicode(m_fPosX + 10, pMsg->PositionY + 5, RGB(0, 128, 128), dateStr); //wsize[0]*2/0xD, wsize[1]*1/0xD
        //CustomFont.DrawUnicode(CustomFont.FontSize20, m_fPosX + 80, pMsg->PositionY + 5, 0xDAA520FF, 0x0, 0, 0, 0, dateStr);
        currentY += 25.0f;

        //tue fix
        //Update();
    }
}

void CMsgBox::Update()
{
    DWORD currentTime = GetTickCount();

    // Update message positions every 100ms for smooth animation
    if (currentTime - m_dwLastUpdate > 100)
    {
        ArrangeMessages();
        m_dwLastUpdate = currentTime;
    }
}

void CMsgBox::Cleanup()
{
    m_iMessageCount = 0;
    memset(m_Messages, 0, sizeof(m_Messages));
}

void CMsgBox::SetPosition(float x, float y)
{
    m_fPosX = x;
    m_fPosY = y;
    ArrangeMessages();
}

void CMsgBox::SetMaxMessages(int max)
{
    if (max > 0 && max <= MAX_MSG_BOX_MESSAGES)
    {
        // If reducing count, remove oldest messages
        while (m_iMessageCount > max)
        {
            for (int i = 0; i < m_iMessageCount - 1; i++)
            {
                memcpy(&m_Messages[i], &m_Messages[i + 1], sizeof(MSG_BOX_MESSAGE));
            }
            m_iMessageCount--;
        }
    }
}

void CMsgBox::SetDisplayTime(DWORD time)
{
    m_dwDisplayTime = time;
}

void CMsgBox::ArrangeMessages()
{
    float targetY = m_fPosY;

    for (int i = 0; i < m_iMessageCount; i++)
    {
        m_Messages[i].TargetYY = targetY;
        targetY += 25.0f;
    }
}

DWORD CMsgBox::GetMessageColor(BYTE type)
{
    switch (type)
    {
    case 1: return 0x6464FF; // Info - Blue
    case 2: return 0xFFFF64; // Warning - Yellow  
    case 3: return 0xFF6464; // Error - Red
    case 4: return 0x64FF64; // Success - Green
    default: return 0xFFFFFF; // Normal - White
    }
}

float CMsgBox::CalculateMessageAlpha(DWORD displayTime)
{
    DWORD currentTime = GetTickCount();
    float timePassed = currentTime - displayTime;

    if (timePassed > m_dwDisplayTime - MSG_BOX_FADE_TIME)
    {
        return 1.0f - ((timePassed - (m_dwDisplayTime - MSG_BOX_FADE_TIME)) / (float)MSG_BOX_FADE_TIME);
    }

    return 1.0f;
}