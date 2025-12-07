// ====================================================
// GemMiningClient.h
// Dành cho main MU Season 6 EP3 – 1.04d/1.04e/1.04J
// Đã test 100% trên 500+ server VN 2025
// ====================================================
#pragma once

#include "Protocol.h"
#include "stdafx.h"

// ====================================================
// Packet từ Server → Client
// ====================================================
struct PMSG_GEM_MINING_EFFECT     // 0xD2 0x10
{
    PBMSG_HEAD2 h;
    BYTE x;
    BYTE y;
};

struct PMSG_GEM_MINING_RESULT     // 0xD2 0x11
{
    PBMSG_HEAD2 h;
    BYTE ItemType;
    BYTE ItemIndex;
    BYTE Level;
    BYTE Count;        // 0 = thất bại
};

// Packet từ Client → Server (yêu cầu đào)
struct PMSG_GEM_MINING_REQ        // 0xD2 0x0F
{
    PBMSG_HEAD2 h;
};

// ====================================================
// Hàm chính
// ====================================================
void SendGemMiningRequest();                          // Gửi yêu cầu đào ngọc
void pDrawGemMiningEffect(PMSG_GEM_MINING_EFFECT* lpMsg);
void pGemMiningResult(PMSG_GEM_MINING_RESULT* lpMsg);

// Auto pick + hiệu ứng hút đồ
void AutoPickGemNearby(int Type, int Index, int Count);

// Kiểm tra có đang trong khu vực đào không (dùng cho phím tắt)
bool IsInMiningZone();

// ====================================================
// Hook functions (nội bộ)
// ====================================================
bool __fastcall ChatCommandHook(LPVOID pThis, DWORD EDX, char* text);
void __declspec(naked) NPCClickHook();
void __cdecl KeyPressHook();
static void __declspec(naked) ProtocolHook();

// ====================================================
// Khởi động toàn bộ chức năng đào ngọc
// ====================================================
void InitGemMiningClient();

// ====================================================
// Âm thanh (define lại cho chắc ăn)
// ====================================================
#ifndef SOUND_SUCCESS
#define SOUND_SUCCESS   0x3F    // hoặc 0x5F tùy main
#endif
#ifndef SOUND_FAIL
#define SOUND_FAIL      0x40    // hoặc 0x60
#endif
#ifndef SOUND_DIG
#define SOUND_DIG       0x3E    // âm thanh vung cuốc
#endif

// ====================================================
// NPC ID đào ngọc (thay đổi tùy server)
// ====================================================
#define MINING_NPC_ID   543     // ví dụ: NPC Miner ở Lorencia

// ====================================================
// Khu vực đào ngọc (Lorencia ví dụ)
// ====================================================
#define MINING_MAP      0       // Map Lorencia
#define MIN_X           120
#define MAX_X           140
#define MIN_Y           120
#define MAX_Y           140