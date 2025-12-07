// MsgBox.h
#pragma once

#include "StdAfx.h"

#define MAX_MSG_BOX_MESSAGES      10
#define MSG_BOX_DISPLAY_TIME      5000
#define MSG_BOX_FADE_TIME         500

struct MSG_BOX_MESSAGE
{
    char    Message[256];
    DWORD   DisplayTime;
    BYTE    Type;
    float   PositionY;
    float   TargetYY;
};

class CMsgBox
{
public:
    CMsgBox();
    ~CMsgBox();

    void Init();
    void Cleanup();

    void AddMessage(const char* message, BYTE type);
    void AddMessageFormatted(BYTE type, const char* format, ...);

    void Info(const char* format, ...);
    void Warning(const char* format, ...);
    void Error(const char* format, ...);
    void Success(const char* format, ...);

    // Phương thức an toàn - không dùng format string
    void InfoSafe(const char* message);
    void WarningSafe(const char* message);
    void ErrorSafe(const char* message);
    void SuccessSafe(const char* message);

    void Render();
    void Update();

    void SetPosition(float x, float y);
    void SetMaxMessages(int max);
    void SetDisplayTime(DWORD time);

private:
    void ArrangeMessages();
    DWORD GetMessageColor(BYTE type);
    float CalculateMessageAlpha(DWORD displayTime);
    bool IsValidString(const char* str);
    bool SafeFormatString(char* buffer, size_t bufferSize, const char* format, va_list args);

private:
    int                 m_iMessageCount;
    float               m_fPosX;
    float               m_fPosY;
    float               m_fWidth;
    float               m_fHeight;
    DWORD               m_dwDisplayTime;
    DWORD               m_dwLastUpdate;
    MSG_BOX_MESSAGE     m_Messages[MAX_MSG_BOX_MESSAGES];
};
extern CMsgBox g_MsgBox;