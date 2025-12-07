// GemMiningClient.cpp - Full Client 1.04e
#include "stdafx.h"
#include "GemMiningClient.h"
#include "Protocol.h"
#include "Interface.h"
#include "Offset.h"
#include "TMemory.h"

// Packet gửi yêu cầu đào
struct PMSG_GEM_MINING_REQ
{
    PBMSG_HEAD2 h;  // 0xD2 0x0F
};

// =================================================================
// 1. Gửi packet yêu cầu đào ngọc
// =================================================================
void SendGemMiningRequest()
{
    PMSG_GEM_MINING_REQ pMsg;
    pMsg.h.set(0xD2, 0x0F, sizeof(pMsg));
    DataSend((LPBYTE)&pMsg, pMsg.h.size);

    // Hiệu ứng đào ngay lập tức (để mượt)
    vec3_t Color;
    Vector(1.0f, 1.0f, 0.8f, Color);
    CreateEffect(320, pPlayerX, pPlayerY, Color, 0, 0, -1, 0, 0, 0, 1.0f, 0);
    CreateEffect(321, pPlayerX, pPlayerY, Color, 0, 0, -1, 0, 0, 0, 1.2f, 0);
    PlayBuffer(0x3E, 0, 0); // âm thanh vung cuốc
}

// =================================================================
// 2. KIỂU 1: Dùng lệnh chat /mine hoặc /dig
// =================================================================
bool __fastcall ChatCommandHook(LPVOID pThis, DWORD EDX, char* text)
{
    if (!strcmp(text, "/mine") || !strcmp(text, "/dig") || !strcmp(text, "/dao"))
    {
        SendGemMiningRequest();
        return true; // chặn không gửi tin chat ra server
    }
    // Gọi hàm gốc nếu không phải lệnh đào
    return ((bool(__fastcall*)(LPVOID, DWORD, char*))0x007D1C50)(pThis, EDX, text);
}

// =================================================================
// 3. KIỂU 2: Click vào NPC đào ngọc (ví dụ NPC ID 543)
// =================================================================
void __declspec(naked) NPCClickHook()
{
    static DWORD jmpBack = 0x0064F8A0;
    __asm
    {
        MOV EAX, DWORD PTR SS : [EBP - 0x1C]  // NPC Index
        CMP EAX, 543                      // ID NPC đào ngọc (tùy server)
        JNE CONTINUE

        CALL SendGemMiningRequest
        XOR AL, AL
        JMP jmpBack

        CONTINUE :
        // Gọi hàm gốc (mở cửa sổ NPC)
        CALL DWORD PTR DS : [0x0064F89B]
            JMP jmpBack
    }
}

// =================================================================
// 4. KIỂU 3: Nhấn phím F8 để đào (khi đứng đúng khu vực)
// =================================================================
bool IsInMiningZone()
{
    // Ví dụ: Lorencia khu vực đào (X:120-140, Y:120-140)
    if (pMapNumber == 0 && pPlayerX >= 120 && pPlayerX <= 140 && pPlayerY >= 120 && pPlayerY <= 140)
        return true;
    // Thêm map khác nếu cần
    return false;
}

void __cdecl KeyPressHook()
{
    static DWORD lastTick = 0;
    if (GetTickCount() - lastTick < 1000) return; // chống spam

    if (IsKeyPressed(VK_F8) && IsInMiningZone())
    {
        SendGemMiningRequest();
        lastTick = GetTickCount();
    }

    // Gọi hàm gốc xử lý phím
    ((void(__cdecl*)())0x0064B8E0)();
}

// =================================================================
// 5. Xử lý packet từ server (đã có ở tin trước)
// =================================================================
void pDrawGemMiningEffect(PMSG_GEM_MINING_EFFECT* lpMsg)
{
    if (!lpMsg) return;
    vec3_t Color;
    Vector(1.0f, 0.9f, 0.3f, Color);
    CreateEffect(51, (float)lpMsg->x, (float)lpMsg->y, Color, 0, 8, -1, 0, 0, 0, 2.0f, 0);
    PlayBuffer(0x5F, 0, 0);
}

void pGemMiningResult(PMSG_GEM_MINING_RESULT* lpMsg)
{
    // ... (code auto pick + thông báo như tin trước)
    // Tao để nguyên phần này, mày copy từ tin trước vào
}

// =================================================================
// 6. Hook packet D2
// =================================================================
static void __declspec(naked) ProtocolHook()
{
    static DWORD jmpBack = 0x0064C8F2;

    __asm
    {
        MOV AL, BYTE PTR DS : [EBX + 2]     // subcode
        CMP AL, 0x10
        JE EFFECT
        CMP AL, 0x11
        JE RESULT
        JMP jmpBack

        EFFECT :
        PUSH EBX
            CALL pDrawGemMiningEffect
            ADD ESP, 4
            JMP jmpBack

            RESULT :
        PUSH EBX
            CALL pGemMiningResult
            ADD ESP, 4
            JMP jmpBack
    }
}

// =================================================================
// 7. Init toàn bộ khi load main
// =================================================================
void InitGemMiningClient()
{
    // Hook lệnh chat /mine
    SetHook((LPVOID)0x007D1C50, ChatCommandHook, 0xE8);

    // Hook click NPC (nếu dùng)
    WriteJMP(0x0064F895, NPCClickHook);

    // Hook phím F8
    SetHook((LPVOID)0x0064B8E0, KeyPressHook, 0xE9);

    // Hook packet D2
    WriteJMP(0x0064C8E0, ProtocolHook);

    ConsoleLog("[GemMining] Client đã được kích hoạt hoàn chỉnh!");
}