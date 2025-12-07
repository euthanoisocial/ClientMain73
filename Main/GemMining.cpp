// GemMining.cpp - Fixed version with GetHeroObject() conflict resolved

#include "StdAfx.h"
#include "GemMining.h"
//#include "ZtFunction.h"
#include "Interface.h"
#include "Protocol.h"
//#include "ZtLicense.h"
//#include "Chat.h"
//#include "DSPlaySound.h"
//#include "MapManager.h"
#include "CustomMap.h"
#include "User.h"
#include "CustomEffectRemake.h"
#include "ItemManager.h"
//#include "ZtText.h"
//#include "Quest.h"

//=============================================================================
// Global Variables Initialization
//=============================================================================

bool g_bGemMiningEnabled = true;
DWORD g_dwLastMiningTime = 0;
int g_iMiningDelay = MINING_DEFAULT_DELAY;
int g_iAutoMiningAttempts = 0;

// Pickaxe information
bool g_bHasPickaxe = false;
BYTE g_PickaxeType = 0;
BYTE g_PickaxeIndex = 0;
BYTE g_PickaxeDurability = 0;
BYTE g_PickaxeLevel = 0;
BYTE g_PickaxeSlot = 0xFF;
bool g_bPickaxeEquipped = false;
BYTE g_PickaxeExcellent = 0;
BYTE g_PickaxeAncient = 0;

// Mining statistics
int g_iTotalMiningAttempts = 0;
int g_iSuccessfulMines = 0;
int g_iJewelsFound[JEWEL_COUNT] = { 0 };
int g_iPickaxesBroken = 0;

// Configuration
bool g_bShowMiningEffects = true;
bool g_bPlayMiningSounds = true;
bool g_bShowFloatingText = true;
bool g_bAutoCloseWindow = false;
bool g_bShowPickaxeWarning = true;

// Effect object
cCreateEffect g_GemMiningEffect;

// Window object
CMiningWindow* g_pMiningWindow = NULL;

//=============================================================================
// Hero Object Helper Functions - FIXED: Renamed to avoid conflict
//=============================================================================

// Changed from GetHeroObject() to GetMiningHeroObject() to avoid conflict
lpViewObj GetMiningHeroObject()
{
    return (lpViewObj)oUserPreviewStruct;
}

bool IsPlayerAlive()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj) return false;
    return (lpObj->IsLiveObject == 1);
}

bool IsPlayerInSafeZone()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj) return false;
    return lpObj->InSafeZone;
}

bool IsPlayerInCombat()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj) return false;

    // Check PK status
    if (lpObj->CtlCode & 0x08)
        return true;

    return false;
}

void GetPlayerPosition(int& x, int& y)
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (lpObj)
    {
        x = lpObj->MapPosX;
        y = lpObj->MapPosY;
    }
    else
    {
        x = y = 0;
    }
}

BYTE GetPlayerMapNumber()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (lpObj)
    {
        // Get map from current position or other field
        // This needs adjustment based on your EMU structure
        return 0;
    }
    return 0;
}

const char* GetPlayerName()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (lpObj) return lpObj->Name;
    return "";
}

int GetPlayerLevel()
{
    // Placeholder - needs implementation based on your EMU
    return 1;
}

BYTE GetPlayerClass()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (lpObj) return lpObj->Class;
    return 0;
}

//=============================================================================
// Pickaxe Check Functions
//=============================================================================

bool CheckItemIsPickaxe(WORD itemID, BYTE* outType, BYTE* outIndex)
{
    if (itemID == 0 || itemID == 0xFFFF) return false;

    // Decode itemID
    BYTE itemType = (itemID >> 9) & 0x1F;
    BYTE itemIndex = itemID & 0x1FF;

    if (outType) *outType = itemType;
    if (outIndex) *outIndex = itemIndex;

    return (itemType == ITEM_PICKAXE_TYPE && itemIndex == ITEM_PICKAXE_INDEX);
}

bool CheckWeaponSlotForPickaxe(lpViewObj lpObj)
{
    if (!lpObj) return false;

    // Check primary weapon
    if (lpObj->WeaponFirstSlot != -1 && lpObj->WeaponFirstSlot != 0)
    {
        if (CheckItemIsPickaxe(lpObj->WeaponFirstSlot, &g_PickaxeType, &g_PickaxeIndex))
        {
            g_PickaxeSlot = MINING_PICKAXE_SLOT_PRIMARY;
            g_PickaxeLevel = lpObj->WeaponFirstLevel;
            g_PickaxeExcellent = lpObj->WeaponFirstExcellent;
            g_PickaxeAncient = lpObj->WeaponFirstAncient;
            g_bPickaxeEquipped = true;
            return true;
        }
    }

    // Check secondary weapon
    if (lpObj->WeaponSecondSlot != -1 && lpObj->WeaponSecondSlot != 0)
    {
        if (CheckItemIsPickaxe(lpObj->WeaponSecondSlot, &g_PickaxeType, &g_PickaxeIndex))
        {
            g_PickaxeSlot = MINING_PICKAXE_SLOT_SECONDARY;
            g_PickaxeLevel = lpObj->WeaponSecondLevel;
            g_PickaxeExcellent = lpObj->WeaponSecondExcellent;
            g_PickaxeAncient = lpObj->WeaponSecondAncient;
            g_bPickaxeEquipped = true;
            return true;
        }
    }

    return false;
}

bool CheckAllEquippedSlotsForPickaxe(lpViewObj lpObj)
{
    if (!lpObj) return false;

    struct EquipSlot {
        short slot;
        BYTE level;
        BYTE excellent;
        BYTE ancient;
    } slots[] = {
        {lpObj->WeaponFirstSlot, lpObj->WeaponFirstLevel,
         lpObj->WeaponFirstExcellent, lpObj->WeaponFirstAncient},
        {lpObj->WeaponSecondSlot, lpObj->WeaponSecondLevel,
         lpObj->WeaponSecondExcellent, lpObj->WeaponSecondAncient},
        {lpObj->HelmSlot, lpObj->HelmLevel,
         lpObj->HelmExcellent, lpObj->HelmAncient},
        {lpObj->ArmorSlot, lpObj->ArmorLevel,
         lpObj->ArmorExcellent, lpObj->ArmorAncient},
        {lpObj->PantsSlot, lpObj->PantsLevel,
         lpObj->PantsExcellent, lpObj->PantsAncient},
        {lpObj->GlovesSlot, lpObj->GlovesLevel,
         lpObj->GlovesExcellent, lpObj->GlovesAncient},
        {lpObj->BootsSlot, lpObj->BootsLevel,
         lpObj->BootsExcellent, lpObj->BootsAncient},
        {lpObj->WingsSlot, lpObj->WingsLevel,
         lpObj->WingsExcellent, lpObj->WingsAncient},
        {lpObj->PetSlot, lpObj->PetLevel,
         lpObj->PetExcellent, lpObj->PetAncient}
    };

    for (int i = 0; i < sizeof(slots) / sizeof(slots[0]); i++)
    {
        if (slots[i].slot != -1 && slots[i].slot != 0)
        {
            if (CheckItemIsPickaxe(slots[i].slot, &g_PickaxeType, &g_PickaxeIndex))
            {
                g_PickaxeLevel = slots[i].level;
                g_PickaxeExcellent = slots[i].excellent;
                g_PickaxeAncient = slots[i].ancient;
                g_PickaxeSlot = i;
                g_bPickaxeEquipped = (i < 2);
                return true;
            }
        }
    }

    return false;
}

bool CheckPlayerHasPickaxe(bool bForceServerCheck)
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj)
    {
        g_bHasPickaxe = false;
        return false;
    }

    g_bHasPickaxe = false;
    g_bPickaxeEquipped = false;
    g_PickaxeSlot = 0xFF;

    g_bHasPickaxe = CheckWeaponSlotForPickaxe(lpObj);

    if (!g_bHasPickaxe)
    {
        g_bHasPickaxe = CheckAllEquippedSlotsForPickaxe(lpObj);
    }

    if (g_bHasPickaxe)
    {
        g_PickaxeDurability = EstimateDurabilityFromLevel(g_PickaxeLevel);

        if (g_PickaxeExcellent > 0)
            g_PickaxeDurability = (BYTE)(g_PickaxeDurability * 1.2f);
        if (g_PickaxeAncient > 0)
            g_PickaxeDurability = (BYTE)(g_PickaxeDurability * 1.3f);

        if (g_PickaxeDurability > 255) g_PickaxeDurability = 255;
    }
    else if (bForceServerCheck)
    {
        SendPickaxeCheckRequest(PICKAXE_CHECK_FULL, 1);
    }

    return g_bHasPickaxe;
}

bool GetPickaxeDetailedInfo(lpViewObj lpObj)
{
    if (!lpObj || !g_bHasPickaxe) return false;

    if (g_bPickaxeEquipped && g_PickaxeSlot < 2)
    {
        if (g_PickaxeSlot == MINING_PICKAXE_SLOT_PRIMARY)
        {
            g_PickaxeLevel = lpObj->WeaponFirstLevel;
            g_PickaxeExcellent = lpObj->WeaponFirstExcellent;
            g_PickaxeAncient = lpObj->WeaponFirstAncient;
        }
        else if (g_PickaxeSlot == MINING_PICKAXE_SLOT_SECONDARY)
        {
            g_PickaxeLevel = lpObj->WeaponSecondLevel;
            g_PickaxeExcellent = lpObj->WeaponSecondExcellent;
            g_PickaxeAncient = lpObj->WeaponSecondAncient;
        }

        return true;
    }

    SendPickaxeCheckRequest(PICKAXE_CHECK_FULL, 2);
    return false;
}

int CalculatePickaxeBonusRate()
{
    int bonus = 0;

    bonus += g_PickaxeLevel * 2;

    if (g_PickaxeExcellent > 0)
        bonus += 10;

    if (g_PickaxeAncient > 0)
        bonus += 15;

    if (g_bPickaxeEquipped && g_PickaxeSlot < 2)
        bonus += 5;

    return bonus;
}

BYTE EstimateDurabilityFromLevel(BYTE level)
{
    BYTE baseDurability = 100;

    if (level >= 10) return 240;
    if (level >= 8) return 200;
    if (level >= 6) return 160;
    if (level >= 4) return 130;
    if (level >= 2) return 110;

    return baseDurability;
}

void SendPickaxeCheckRequest(BYTE checkType, BYTE source)
{
    PMSG_PICKAXE_CHECK_REQ pMsg;
    pMsg.h.set(CG_MINING_PICKAXE_CHECK, sizeof(pMsg));
    pMsg.checkType = checkType;
    pMsg.requestSource = source;

    DataSend((BYTE*)&pMsg, pMsg.h.size);
}

//=============================================================================
// Packet Handling Functions
//=============================================================================

void RecvGemMiningResult(BYTE* Data)
{
    PMSG_GEM_MINING_ANS* lpMsg = (PMSG_GEM_MINING_ANS*)Data;

    if (lpMsg->pickaxeSlot != 0xFF)
    {
        g_PickaxeSlot = lpMsg->pickaxeSlot;
        g_bPickaxeEquipped = (lpMsg->pickaxeSlot < 2);
    }

    if (lpMsg->newDurability != 0xFF)
    {
        g_PickaxeDurability = lpMsg->newDurability;
        g_bHasPickaxe = (g_PickaxeDurability > 0);
    }

    g_iTotalMiningAttempts++;

    if (lpMsg->result == MINING_RESULT_SUCCESS)
    {
        g_iSuccessfulMines++;

        BYTE jewelType = GetJewelTypeFromID(lpMsg->jewelType);
        if (jewelType < JEWEL_COUNT)
        {
            g_iJewelsFound[jewelType] += lpMsg->jewelCount;
        }
    }
    else if (lpMsg->result == MINING_RESULT_PICKAXE_BROKE)
    {
        g_iPickaxesBroken++;
        g_bHasPickaxe = false;
        g_PickaxeDurability = 0;
    }

    DisplayGemMiningResult(lpMsg->result, lpMsg->jewelType, lpMsg->jewelCount);
    UpdateMiningWindow(lpMsg->result);
    UpdateMiningStatistics();
}

void RecvPickaxeInfo(BYTE* Data)
{
    PMSG_PICKAXE_INFO_ANS* lpMsg = (PMSG_PICKAXE_INFO_ANS*)Data;

    g_bHasPickaxe = (lpMsg->hasPickaxe == 1);
    g_PickaxeType = lpMsg->pickaxeType;
    g_PickaxeIndex = lpMsg->pickaxeIndex;
    g_PickaxeDurability = lpMsg->durability;
    g_PickaxeLevel = lpMsg->pickaxeLevel;
    g_bPickaxeEquipped = (lpMsg->isEquipped == 1);
    g_PickaxeSlot = lpMsg->equippedSlot;
    g_PickaxeExcellent = lpMsg->excellentOption;
    g_PickaxeAncient = lpMsg->ancientOption;

    if (g_pMiningWindow)
    {
        g_pMiningWindow->UpdatePickaxeInfo(g_bHasPickaxe, g_PickaxeLevel,
            g_PickaxeDurability,
            g_PickaxeExcellent, g_PickaxeAncient);
    }
}

void SendGemMiningRequest(BYTE npcType, BYTE npcMap, BYTE npcX, BYTE npcY)
{
    if (!g_bGemMiningEnabled)
    {
        ChatAddTextGlobal("^1[Gem Mining] Feature is disabled");
        return;
    }

    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj || !IsPlayerAlive())
    {
        ChatAddTextGlobal("^1[Gem Mining] Player not available");
        return;
    }

    if (IsMiningCooldownActive())
    {
        int remaining = GetMiningCooldownRemaining();
        char szMsg[128];
        sprintf(szMsg, "^1[Gem Mining] Please wait %d seconds", remaining);
        ChatAddTextGlobal(szMsg);
        return;
    }

    if (IsPlayerInSafeZone())
    {
        ChatAddTextGlobal("^1[Gem Mining] Cannot mine in safe zone");
        return;
    }

    if (IsPlayerInCombat())
    {
        ChatAddTextGlobal("^1[Gem Mining] Cannot mine while in combat");
        return;
    }

    if (!CheckPlayerHasPickaxe(false))
    {
        ChatAddTextGlobal("^1[Gem Mining] You need a mining pickaxe equipped!");
        return;
    }

    if (g_PickaxeDurability == 0)
    {
        ChatAddTextGlobal("^1[Gem Mining] Your pickaxe is broken!");
        return;
    }

    if (IsPickaxeAlmostBroken() && g_bShowPickaxeWarning)
    {
        ChatAddTextGlobal("^3[Warning] Pickaxe durability is low!");
    }

    if (npcType == NPC_GEM_MINER)
    {
        int playerX, playerY;
        GetPlayerPosition(playerX, playerY);

        float distance = CalculateDistance(playerX, playerY, npcX, npcY);
        if (distance > GEM_MINING_RANGE)
        {
            ChatAddTextGlobal("^1[Gem Mining] Too far from gem miner");
            return;
        }
    }

    PMSG_GEM_MINING_REQ pMsg;
    pMsg.h.set(CG_GEM_MINING_REQ, sizeof(pMsg));
    pMsg.npcType = npcType;
    pMsg.npcMap = npcMap;
    pMsg.npcX = npcX;
    pMsg.npcY = npcY;

    DataSend((BYTE*)&pMsg, pMsg.h.size);

    g_dwLastMiningTime = GetTickCount();

    if (g_bPlayMiningSounds)
        PlayBuffer(SOUND_GEM_MINING_START);

    if (g_bShowMiningEffects)
    {
        CreateMiningStartEffect(lpObj);
        CreatePickaxeSwingEffect(lpObj);
    }

    ChatAddTextGlobal("^7[Gem Mining] Mining for gems...");

    if (g_iAutoMiningAttempts > 0)
        g_iAutoMiningAttempts--;
}

void SendPickaxePositionUpdate(BYTE action, WORD posX, WORD posY)
{
    PMSG_PICKAXE_POSITION_UPDATE pMsg;
    pMsg.h.set(0x00, sizeof(pMsg));
    pMsg.action = action;
    pMsg.mapNumber = GetPlayerMapNumber();
    pMsg.posX = posX;
    pMsg.posY = posY;

    DataSend((BYTE*)&pMsg, pMsg.h.size);
}

void OnPacketGemMining(BYTE* Data, int Length)
{
    if (Length < 3) return;

    switch (Data[0])
    {
    case GC_GEM_MINING_ANS:
        if (Length >= sizeof(PMSG_GEM_MINING_ANS))
            RecvGemMiningResult(Data);
        break;

    case GC_MINING_PICKAXE_INFO:
        if (Length >= sizeof(PMSG_PICKAXE_INFO_ANS))
            RecvPickaxeInfo(Data);
        break;
    }
}

//=============================================================================
// Effect Functions
//=============================================================================

void CreateMiningStartEffect(lpViewObj lpObj)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t Position;
    vec3_t Color;

    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 100.0f, Position);
    Vector(0.2f, 0.6f, 0.2f, Color);

    pPlayStaticEffect(EFFECT_GEM_MINING_START, Position, 1.5f, Color,
        (int)lpObj, 0.0f, 0);

    CreateMiningParticleEffects(lpObj, 8, 0.3f);
}

void CreateMiningSuccessEffect(lpViewObj lpObj, BYTE jewelType)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t Position;
    vec3_t Color;

    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 110.0f, Position);

    DWORD jewelColor = GetJewelColor(jewelType);
    Color[0] = ((jewelColor >> 16) & 0xFF) / 255.0f;
    Color[1] = ((jewelColor >> 8) & 0xFF) / 255.0f;
    Color[2] = (jewelColor & 0xFF) / 255.0f;

    pPlayStaticEffect(EFFECT_GEM_MINING_SUCCESS, Position, 2.0f, Color,
        (int)lpObj, 0.0f, 0);

    for (int i = 0; i < 12; i++)
    {
        vec3_t sparklePos;
        VectorCopy(Position, sparklePos);

        float angle = (i * 30.0f) * 3.14159f / 180.0f;
        float radius = 35.0f;

        sparklePos[0] += cosf(angle) * radius;
        sparklePos[1] += sinf(angle) * radius;
        sparklePos[2] += (i % 4) * 10.0f;

        pPlayStaticEffect(MODEL_SPARKLE_EFFECT, sparklePos, 0.4f, Color,
            (int)lpObj, angle * 180.0f / 3.14159f, 0);
    }

    if (IsJewelRare(GetJewelTypeFromID(jewelType)))
    {
        CreateRareJewelEffect(lpObj, jewelType);
    }
}

void CreateMiningFailEffect(lpViewObj lpObj)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t Position;
    vec3_t Color;

    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 100.0f, Position);
    Vector(0.8f, 0.1f, 0.1f, Color);

    pPlayStaticEffect(EFFECT_GEM_MINING_FAIL, Position, 1.2f, Color,
        (int)lpObj, 0.0f, 0);
}

void CreatePickaxeBreakEffect(lpViewObj lpObj)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t Position;
    vec3_t Color;

    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 110.0f, Position);
    Vector(0.6f, 0.3f, 0.1f, Color);

    pPlayStaticEffect(EFFECT_GEM_BREAK, Position, 1.8f, Color,
        (int)lpObj, 0.0f, 0);
}

void CreatePickaxeSwingEffect(lpViewObj lpObj)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t Position;
    vec3_t Color;

    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 95.0f, Position);
    Vector(1.0f, 0.8f, 0.2f, Color);

    for (int i = 0; i < 3; i++)
    {
        vec3_t swingPos;
        VectorCopy(Position, swingPos);

        float angle = (45.0f + i * 45.0f) * 3.14159f / 180.0f;
        float radius = 25.0f + i * 5.0f;

        swingPos[0] += cosf(angle) * radius;
        swingPos[1] += sinf(angle) * radius;

        pPlayStaticEffect(MODEL_PICKAXE_SWING, swingPos, 0.6f - i * 0.1f, Color,
            (int)lpObj, angle * 180.0f / 3.14159f, 0);
    }

    SendPickaxePositionUpdate(1, (WORD)lpObj->MapPosX, (WORD)lpObj->MapPosY);
}

void CreateRareJewelEffect(lpViewObj lpObj, BYTE jewelType)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t Position;
    vec3_t Color;

    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 120.0f, Position);
    Vector(1.0f, 0.0f, 1.0f, Color);

    pPlayStaticEffect(EFFECT_RARE_JEWEL, Position, 2.5f, Color,
        (int)lpObj, 0.0f, 0);
}

void CreateMiningFloatingText(const char* text, lpViewObj lpObj, DWORD color)
{
    if (!lpObj || !g_bShowFloatingText) return;

    ChatAddTextGlobal(text);
}

void CreateMiningParticleEffects(lpViewObj lpObj, int count, float size)
{
    if (!lpObj || !g_bShowMiningEffects) return;

    vec3_t basePos;
    Vector((float)lpObj->MapPosX, (float)lpObj->MapPosY, 105.0f, basePos);

    for (int i = 0; i < count; i++)
    {
        vec3_t particlePos;
        VectorCopy(basePos, particlePos);

        particlePos[0] += (rand() % 50 - 25);
        particlePos[1] += (rand() % 50 - 25);
        particlePos[2] += (rand() % 30);

        vec3_t particleColor;
        float r = 0.3f + (rand() % 70) / 100.0f;
        float g = 0.2f + (rand() % 60) / 100.0f;
        float b = 0.1f + (rand() % 40) / 100.0f;
        Vector(r, g, b, particleColor);

        pPlayStaticEffect(MODEL_GEM_PARTICLE, particlePos,
            size + (rand() % 100) / 500.0f,
            particleColor, (int)lpObj, 0.0f, 0);
    }
}

//=============================================================================
// Display Functions
//=============================================================================

void DisplayGemMiningResult(BYTE result, BYTE jewelType, BYTE jewelCount)
{
    char szMessage[256];
    lpViewObj lpObj = GetMiningHeroObject();

    if (!lpObj) return;

    if (g_bPlayMiningSounds)
    {
        int soundID = GetMiningSoundID(result, jewelType);
        PlayBuffer(soundID);
    }

    switch (result)
    {
    case MINING_RESULT_SUCCESS:
    {
        char szJewelName[50];
        GetJewelName(jewelType, szJewelName, sizeof(szJewelName));

        BYTE jewelTypeEnum = GetJewelTypeFromID(jewelType);
        bool isRare = IsJewelRare(jewelTypeEnum);

        if (jewelCount > 1)
        {
            sprintf(szMessage, "^4[Gem Mining]^7 Found ^2%d^7 x %s!", jewelCount, szJewelName);
        }
        else
        {
            sprintf(szMessage, "^4[Gem Mining]^7 Found ^2%s^7!", szJewelName);
        }

        int bonusRate = CalculatePickaxeBonusRate();
        if (bonusRate > 0)
        {
            char szBonus[64];
            sprintf(szBonus, " (Bonus: +%d%%)", bonusRate);
            strcat(szMessage, szBonus);
        }

        ChatAddTextGlobal(szMessage);

        if (g_bShowFloatingText)
        {
            DWORD color = isRare ? 0xFFFF00FF : 0xFF00FF00;
            CreateMiningFloatingText(szMessage, lpObj, color);
        }

        if (g_bShowMiningEffects)
        {
            CreateMiningSuccessEffect(lpObj, jewelType);

            if (isRare)
            {
                char szBroadcast[256];
                sprintf(szBroadcast, "^5[System]^7 %s found a rare %s!",
                    lpObj->Name, szJewelName);
                ChatAddTextGlobal(szBroadcast);
            }
        }
    }
    break;

    case MINING_RESULT_FAIL:
        sprintf(szMessage, "^1[Gem Mining]^7 Found nothing...");
        ChatAddTextGlobal(szMessage);

        if (g_bShowMiningEffects)
            CreateMiningFailEffect(lpObj);
        break;

    case MINING_RESULT_NO_PICKAXE:
        ChatAddTextGlobal("^1[Gem Mining] No pickaxe equipped!");
        ChatAddTextGlobal("^7Equip mining pickaxe in weapon slot.");
        break;

    case MINING_RESULT_PICKAXE_BROKE:
        sprintf(szMessage, "^1[Gem Mining]^7 Your pickaxe broke!");
        ChatAddTextGlobal(szMessage);

        if (g_bShowMiningEffects)
            CreatePickaxeBreakEffect(lpObj);
        break;

    case MINING_RESULT_LOW_DURABILITY:
        ChatAddTextGlobal("^1[Gem Mining] Pickaxe durability too low!");
        break;

    case MINING_RESULT_IN_COMBAT:
        ChatAddTextGlobal("^1[Gem Mining] Cannot mine while in combat!");
        break;

    case MINING_RESULT_IN_SAFEZONE:
        ChatAddTextGlobal("^1[Gem Mining] Cannot mine in safe zone!");
        break;

    case MINING_RESULT_INVENTORY_FULL:
        ChatAddTextGlobal("^1[Gem Mining] Inventory is full!");
        break;

    default:
        sprintf(szMessage, "^1[Gem Mining] Error: Code %d", result);
        ChatAddTextGlobal(szMessage);
    }

    if (g_bShowPickaxeWarning && g_PickaxeDurability > 0 && GetPickaxeDurabilityPercent() < 20)
    {
        ShowPickaxeWarning(g_PickaxeDurability);
    }
}

void GetJewelName(BYTE jewelType, char* buffer, int bufferSize)
{
    const char* name = GetJewelTypeName(GetJewelTypeFromID(jewelType));
    strncpy(buffer, name, bufferSize - 1);
    buffer[bufferSize - 1] = '\0';
}

DWORD GetJewelColor(BYTE jewelType)
{
    BYTE type = GetJewelTypeFromID(jewelType);

    switch (type)
    {
    case JEWEL_BLESS:		return 0xFF00FFFF;
    case JEWEL_SOUL:		return 0xFFFF8000;
    case JEWEL_CHAOS:		return 0xFFFF00FF;
    case JEWEL_LIFE:		return 0xFFFF0000;
    case JEWEL_CREATION:	return 0xFF8080FF;
    case JEWEL_HARMONY:	return 0xFF00FF00;
    case JEWEL_GUARDIAN:	return 0xFFFFFF00;
    default:				return 0xFFFFFFFF;
    }
}

void UpdateMiningWindow(BYTE result)
{
    if (g_pMiningWindow && g_pMiningWindow->IsVisible())
    {
        g_pMiningWindow->UpdateResult(result);

        g_pMiningWindow->UpdatePickaxeInfo(g_bHasPickaxe, g_PickaxeLevel,
            g_PickaxeDurability,
            g_PickaxeExcellent, g_PickaxeAncient);

        int sessionJewels[JEWEL_COUNT];
        for (int i = 0; i < JEWEL_COUNT; i++)
            sessionJewels[i] = g_iJewelsFound[i];

        g_pMiningWindow->UpdateStatistics(g_iTotalMiningAttempts,
            g_iSuccessfulMines, sessionJewels);
    }
}

void UpdateMiningStatistics()
{
    // Statistics update implementation
}

void ShowPickaxeWarning(BYTE durability)
{
    int percent = GetPickaxeDurabilityPercent();

    if (percent < 10)
    {
        ChatAddTextGlobal("^1[Warning] Pickaxe is about to break!");
    }
    else if (percent < 20)
    {
        ChatAddTextGlobal("^3[Warning] Pickaxe durability is very low!");
    }
    else if (percent < 30)
    {
        ChatAddTextGlobal("^6[Notice] Pickaxe durability is getting low");
    }
}

//=============================================================================
// Utility Functions
//=============================================================================

float CalculateDistance(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y2 - y1;
    return sqrtf((float)(dx * dx + dy * dy));
}

bool IsValidMiningPosition(int x, int y, BYTE mapNumber)
{
    return true;
}

int GetMiningCooldownRemaining()
{
    if (!IsMiningCooldownActive())
        return 0;

    DWORD elapsed = GetTickCount() - g_dwLastMiningTime;
    int remaining = g_iMiningDelay - (elapsed / 1000);

    return remaining > 0 ? remaining : 0;
}

bool CanPlayerMineNow(bool showMessage)
{
    if (!g_bGemMiningEnabled)
    {
        if (showMessage) ChatAddTextGlobal("^1[Gem Mining] Feature disabled");
        return false;
    }

    if (!IsPlayerAlive())
    {
        if (showMessage) ChatAddTextGlobal("^1[Gem Mining] Player not alive");
        return false;
    }

    if (IsMiningCooldownActive())
    {
        if (showMessage)
        {
            int remaining = GetMiningCooldownRemaining();
            char szMsg[128];
            sprintf(szMsg, "^1[Gem Mining] Wait %d seconds", remaining);
            ChatAddTextGlobal(szMsg);
        }
        return false;
    }

    if (IsPlayerInSafeZone())
    {
        if (showMessage) ChatAddTextGlobal("^1[Gem Mining] Cannot mine in safe zone");
        return false;
    }

    if (IsPlayerInCombat())
    {
        if (showMessage) ChatAddTextGlobal("^1[Gem Mining] Cannot mine in combat");
        return false;
    }

    if (!CheckPlayerHasPickaxe(false))
    {
        if (showMessage) ChatAddTextGlobal("^1[Gem Mining] No pickaxe equipped");
        return false;
    }

    if (g_PickaxeDurability == 0)
    {
        if (showMessage) ChatAddTextGlobal("^1[Gem Mining] Pickaxe broken");
        return false;
    }

    return true;
}

int GetMiningVIPBonus()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj) return 0;

    if (lpObj->CtlCode & 0x80)
        return 10;

    return 0;
}

int GetMiningLuckBonus()
{
    lpViewObj lpObj = GetMiningHeroObject();
    if (!lpObj) return 0;

    if (lpObj->WeaponFirstExcellent & 0x01)
        return 15;

    return 0;
}

int CalculateTotalMiningRate()
{
    int baseRate = 50;

    baseRate += CalculatePickaxeBonusRate();
    baseRate += GetMiningVIPBonus();
    baseRate += GetMiningLuckBonus();

    int playerLevel = GetPlayerLevel();
    if (playerLevel > 100) baseRate += 10;
    else if (playerLevel > 50) baseRate += 5;

    if (baseRate > 95) baseRate = 95;
    if (baseRate < 5) baseRate = 5;

    return baseRate;
}

//=============================================================================
// Configuration Functions
//=============================================================================

void LoadGemMiningConfig()
{
    FILE* file = fopen("Data\\Local\\GemMining.ini", "r");
    if (!file)
    {
        SaveGemMiningConfig();
        return;
    }

    char line[256];
    char section[64] = { 0 };

    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\r\n")] = 0;

        if (line[0] == ';' || line[0] == '#' || line[0] == 0)
            continue;

        if (line[0] == '[' && strchr(line, ']'))
        {
            strncpy(section, line + 1, strchr(line, ']') - line - 1);
            section[strchr(line, ']') - line - 1] = 0;
            continue;
        }

        char* equals = strchr(line, '=');
        if (!equals) continue;

        *equals = 0;
        char* key = line;
        char* value = equals + 1;

        while (*key && isspace(*key)) key++;
        char* key_end = key + strlen(key) - 1;
        while (key_end > key && isspace(*key_end)) *key_end-- = 0;

        while (*value && isspace(*value)) value++;
        char* value_end = value + strlen(value) - 1;
        while (value_end > value && isspace(*value_end)) *value_end-- = 0;

        if (strcmp(section, "GemMining") == 0)
        {
            if (strcmp(key, "Enable") == 0)
                g_bGemMiningEnabled = atoi(value);
            else if (strcmp(key, "Delay") == 0)
                g_iMiningDelay = atoi(value);
            else if (strcmp(key, "ShowEffects") == 0)
                g_bShowMiningEffects = atoi(value);
            else if (strcmp(key, "PlaySounds") == 0)
                g_bPlayMiningSounds = atoi(value);
            else if (strcmp(key, "ShowFloatingText") == 0)
                g_bShowFloatingText = atoi(value);
            else if (strcmp(key, "AutoCloseWindow") == 0)
                g_bAutoCloseWindow = atoi(value);
            else if (strcmp(key, "ShowPickaxeWarning") == 0)
                g_bShowPickaxeWarning = atoi(value);
        }
    }

    fclose(file);
}

void SaveGemMiningConfig()
{
    FILE* file = fopen("Data\\Local\\GemMining.ini", "w");
    if (!file) return;

    fprintf(file, "; Gem Mining Configuration File\n");
    fprintf(file, "; Created automatically\n\n");

    fprintf(file, "[GemMining]\n");
    fprintf(file, "Enable=%d\n", g_bGemMiningEnabled);
    fprintf(file, "Delay=%d\n", g_iMiningDelay);
    fprintf(file, "ShowEffects=%d\n", g_bShowMiningEffects);
    fprintf(file, "PlaySounds=%d\n", g_bPlayMiningSounds);
    fprintf(file, "ShowFloatingText=%d\n", g_bShowFloatingText);
    fprintf(file, "AutoCloseWindow=%d\n", g_bAutoCloseWindow);
    fprintf(file, "ShowPickaxeWarning=%d\n", g_bShowPickaxeWarning);

    fprintf(file, "\n[Window]\n");
    if (g_pMiningWindow)
    {
        int x, y, w, h;
        g_pMiningWindow->GetPosition(x, y);
        g_pMiningWindow->GetSize(w, h);
        fprintf(file, "PositionX=%d\n", x);
        fprintf(file, "PositionY=%d\n", y);
        fprintf(file, "Width=%d\n", w);
        fprintf(file, "Height=%d\n", h);
    }

    fclose(file);
}

void SetGemMiningEnabled(bool enabled)
{
    g_bGemMiningEnabled = enabled;
    SaveGemMiningConfig();

    ChatAddTextGlobal(enabled ?
        "^2[Gem Mining] Feature enabled" :
        "^1[Gem Mining] Feature disabled");
}

void SetMiningDelay(int seconds)
{
    if (seconds < 1) seconds = 1;
    if (seconds > 60) seconds = 60;

    g_iMiningDelay = seconds;
    SaveGemMiningConfig();

    char szMsg[128];
    sprintf(szMsg, "^2[Gem Mining] Cooldown set to %d seconds", seconds);
    ChatAddTextGlobal(szMsg);
}

void SetMiningEffectsEnabled(bool enabled)
{
    g_bShowMiningEffects = enabled;
    SaveGemMiningConfig();
}

void SetMiningSoundsEnabled(bool enabled)
{
    g_bPlayMiningSounds = enabled;
    SaveGemMiningConfig();
}

//=============================================================================
// Initialization and Cleanup
//=============================================================================

void InitGemMining()
{
    LoadGemMiningConfig();

    if (!g_pMiningWindow)
    {
        g_pMiningWindow = new CMiningWindow();

        FILE* file = fopen("Data\\Local\\GemMining.ini", "r");
        if (file)
        {
            char line[256];
            int x = 100, y = 100, w = 300, h = 220;

            while (fgets(line, sizeof(line), file))
            {
                if (strstr(line, "PositionX="))
                    sscanf(line, "PositionX=%d", &x);
                else if (strstr(line, "PositionY="))
                    sscanf(line, "PositionY=%d", &y);
                else if (strstr(line, "Width="))
                    sscanf(line, "Width=%d", &w);
                else if (strstr(line, "Height="))
                    sscanf(line, "Height=%d", &h);
            }
            fclose(file);

            g_pMiningWindow->SetPosition(x, y);
            g_pMiningWindow->SetSize(w, h);
        }
    }

    CheckPlayerHasPickaxe(true);
}

void CleanupGemMining()
{
    SaveGemMiningConfig();

    if (g_pMiningWindow)
    {
        delete g_pMiningWindow;
        g_pMiningWindow = NULL;
    }
}

void ToggleMiningWindow()
{
    if (g_pMiningWindow)
    {
        g_pMiningWindow->Toggle();

        if (g_pMiningWindow->IsVisible())
        {
            CheckPlayerHasPickaxe(true);
        }
    }
}

void RenderMiningInterface()
{
    if (g_pMiningWindow && g_pMiningWindow->IsVisible())
    {
        g_pMiningWindow->Render();
    }
}

void UpdateGemMining()
{
    if (g_iAutoMiningAttempts > 0)
    {
        if (!IsMiningCooldownActive() && CanPlayerMineNow(false))
        {
            SendGemMiningRequest();
        }
    }

    if (g_pMiningWindow && g_pMiningWindow->IsVisible() && g_iAutoMiningAttempts > 0)
    {
        g_pMiningWindow->UpdateAutoMiningState(true, g_iAutoMiningAttempts);
    }
}

//=============================================================================
// Chat Command Handler
//=============================================================================

void HandleMiningCommand(const char* command)
{
    const char* space = strchr(command, ' ');

    if (space)
    {
        char cmd[64];
        strncpy(cmd, command, space - command);
        cmd[space - command] = 0;

        ProcessMiningCommand(cmd, space + 1);
    }
    else
    {
        ProcessMiningCommand(command, "");
    }
}

void ProcessMiningCommand(const char* command, const char* params)
{
    if (strcmp(command, "mine") == 0)
    {
        if (params[0] == 0)
        {
            ToggleMiningWindow();
        }
        else if (strcmp(params, "start") == 0)
        {
            SendGemMiningRequest();
        }
        else if (strcmp(params, "check") == 0)
        {
            bool hasPickaxe = CheckPlayerHasPickaxe(true);
            if (hasPickaxe)
            {
                char szMsg[256];
                sprintf(szMsg, "^2[Gem Mining] Pickaxe: Level %d, Durability %d%%",
                    g_PickaxeLevel, GetPickaxeDurabilityPercent());
                ChatAddTextGlobal(szMsg);
            }
            else
            {
                ChatAddTextGlobal("^1[Gem Mining] No pickaxe found");
            }
        }
        else if (strcmp(params, "stats") == 0)
        {
            ShowMiningStatistics();
        }
        else if (strcmp(params, "help") == 0)
        {
            ShowMiningHelp();
        }
        else if (strncmp(params, "auto", 4) == 0)
        {
            if (strcmp(params, "auto") == 0)
            {
                StartAutoMining(10);
            }
            else
            {
                int attempts = atoi(params + 5);
                if (attempts > 0)
                    StartAutoMining(attempts);
                else
                    StopAutoMining();
            }
        }
        else if (strcmp(params, "stop") == 0)
        {
            StopAutoMining();
        }
        else if (strncmp(params, "delay", 5) == 0)
        {
            if (strlen(params) > 6)
            {
                int delay = atoi(params + 6);
                SetMiningDelay(delay);
            }
        }
        else if (strcmp(params, "enable") == 0)
        {
            SetGemMiningEnabled(true);
        }
        else if (strcmp(params, "disable") == 0)
        {
            SetGemMiningEnabled(false);
        }
        else
        {
            ChatAddTextGlobal("^1[Gem Mining] Unknown command. Use /mine help");
        }
    }
}

void ShowMiningHelp()
{
    ChatAddTextGlobal("^2=== Gem Mining Commands ===");
    ChatAddTextGlobal("^7/mine - Toggle mining window");
    ChatAddTextGlobal("^7/mine start - Start mining once");
    ChatAddTextGlobal("^7/mine check - Check pickaxe status");
    ChatAddTextGlobal("^7/mine stats - Show mining statistics");
    ChatAddTextGlobal("^7/mine auto [count] - Start auto mining");
    ChatAddTextGlobal("^7/mine stop - Stop auto mining");
    ChatAddTextGlobal("^7/mine delay [seconds] - Set cooldown");
    ChatAddTextGlobal("^7/mine enable/disable - Enable/disable feature");
    ChatAddTextGlobal("^7/mine help - Show this help");
    ChatAddTextGlobal("^2=== Requirements ===");
    ChatAddTextGlobal("^7- Equip mining pickaxe in weapon slot");
    ChatAddTextGlobal("^7- Not in safe zone or combat");
    ChatAddTextGlobal("^7- Pickaxe durability > 0");
}

void ShowMiningStatistics()
{
    int successRate = (g_iTotalMiningAttempts > 0) ?
        (g_iSuccessfulMines * 100) / g_iTotalMiningAttempts : 0;

    char szStats[512];
    sprintf(szStats, "^2=== Mining Statistics ===\n"
        "^7Total Attempts: ^2%d\n"
        "^7Successful: ^2%d (^2%d%%^7)\n"
        "^7Pickaxes Broken: ^2%d",
        g_iTotalMiningAttempts, g_iSuccessfulMines,
        successRate, g_iPickaxesBroken);

    ChatAddTextGlobal(szStats);

    for (int i = 0; i < JEWEL_COUNT; i++)
    {
        if (g_iJewelsFound[i] > 0)
        {
            char szJewel[64];
            sprintf(szJewel, "^7%s: ^2%d", GetJewelTypeName((BYTE)i), g_iJewelsFound[i]);
            ChatAddTextGlobal(szJewel);
        }
    }
}

void StartAutoMining(int attempts)
{
    if (attempts <= 0) attempts = 1;
    if (attempts > 100) attempts = 100;

    g_iAutoMiningAttempts = attempts;

    char szMsg[128];
    sprintf(szMsg, "^2[Gem Mining] Auto mining started: %d attempts", attempts);
    ChatAddTextGlobal(szMsg);

    if (g_pMiningWindow)
    {
        g_pMiningWindow->UpdateAutoMiningState(true, attempts);
    }
}

void StopAutoMining()
{
    g_iAutoMiningAttempts = 0;
    ChatAddTextGlobal("^2[Gem Mining] Auto mining stopped");

    if (g_pMiningWindow)
    {
        g_pMiningWindow->UpdateAutoMiningState(false, 0);
    }
}

//=============================================================================
// Mining Window Class Implementation
//=============================================================================

CMiningWindow::CMiningWindow()
{
    m_bVisible = false;
    m_iX = 100;
    m_iY = 100;
    m_iWidth = 300;
    m_iHeight = 220;

    m_LastResult = 0;
    m_dwResultTime = 0;
    memset(m_szLastResult, 0, sizeof(m_szLastResult));

    m_bHasPickaxe = false;
    m_PickaxeLevel = 0;
    m_PickaxeDurability = 0;
    m_PickaxeExcellent = 0;
    m_PickaxeAncient = 0;

    m_iSessionAttempts = 0;
    m_iSessionSuccess = 0;
    for (int i = 0; i < JEWEL_COUNT; i++)
        m_iSessionJewels[i] = 0;

    m_bAutoMining = false;
    m_iAutoRemaining = 0;
    m_dwAutoNextTime = 0;

    m_dwNormalColor = 0xFFFFFFFF;
    m_dwSuccessColor = 0xFF00FF00;
    m_dwFailColor = 0xFFFF0000;
    m_dwWarningColor = 0xFFFFFF00;

    m_bShowTooltip = false;
    memset(m_szTooltip, 0, sizeof(m_szTooltip));
}

CMiningWindow::~CMiningWindow()
{
}

void CMiningWindow::Render()
{
    if (!m_bVisible) return;

    // Calculate button positions
    m_btnCloseX = m_iX + m_iWidth - 25;
    m_btnCloseY = m_iY + 5;
    m_btnCloseW = 20;
    m_btnCloseH = 20;

    m_btnMineX = m_iX + 50;
    m_btnMineY = m_iY + m_iHeight - 40;
    m_btnMineW = 100;
    m_btnMineH = 30;

    m_btnAutoX = m_iX + 160;
    m_btnAutoY = m_iY + m_iHeight - 40;
    m_btnAutoW = 80;
    m_btnAutoH = 30;

    m_btnRefreshX = m_iX + 10;
    m_btnRefreshY = m_iY + m_iHeight - 40;
    m_btnRefreshW = 30;
    m_btnRefreshH = 20;

    m_btnHelpX = m_iX + m_iWidth - 40;
    m_btnHelpY = m_iY + m_iHeight - 25;
    m_btnHelpW = 30;
    m_btnHelpH = 20;

    // Render all components
    RenderBackground();
    RenderTitleBar();
    RenderPickaxeInfo();
    RenderCooldownInfo();
    RenderLastResult();
    RenderStatistics();
    RenderButtons();
    RenderAutoMiningInfo();

    if (m_bShowTooltip)
    {
        RenderTooltip(m_iTooltipX, m_iTooltipY, m_szTooltip);
    }
}

void CMiningWindow::RenderBackground()
{
    EnableAlphaTest();

    // Main background
    glColor4f(0.08f, 0.08f, 0.12f, 0.95f);
    RenderColor(m_iX, m_iY, m_iWidth, m_iHeight);

    // Border
    if (m_bHasPickaxe && m_PickaxeDurability > 0)
    {
        if (GetPickaxeDurabilityPercent() > 50)
            glColor4f(0.2f, 0.7f, 0.2f, 1.0f); // Green
        else if (GetPickaxeDurabilityPercent() > 20)
            glColor4f(1.0f, 0.7f, 0.2f, 1.0f); // Orange
        else
            glColor4f(0.7f, 0.2f, 0.2f, 1.0f); // Red
    }
    else
    {
        glColor4f(0.5f, 0.5f, 0.5f, 1.0f); // Gray
    }

    RenderBox(m_iX, m_iY, m_iWidth, m_iHeight);

    DisableAlphaBlend();
}

void CMiningWindow::RenderTitleBar()
{
    EnableAlphaTest();

    // Title bar background
    glColor4f(0.1f, 0.2f, 0.3f, 0.9f);
    RenderColor(m_iX, m_iY, m_iWidth, 25);

    // Title text
    g_pRenderText->SetFont(g_hFontBold);
    g_pRenderText->SetTextColor(255, 215, 0, 255);
    g_pRenderText->SetBgColor(0, 0, 0, 0);
    g_pRenderText->RenderText(m_iX + 10, m_iY + 5, "Gem Mining System",
        m_iWidth - 20, 0, RT3_SORT_CENTER);

    DisableAlphaBlend();
}

void CMiningWindow::RenderPickaxeInfo()
{
    EnableAlphaTest();

    g_pRenderText->SetFont(g_hFont);

    // Pickaxe status
    int textY = m_iY + 35;

    if (m_bHasPickaxe)
    {
        if (m_PickaxeDurability > 0)
        {
            // Pickaxe info
            char szInfo[128];
            sprintf(szInfo, "Pickaxe: Level %d", m_PickaxeLevel);

            if (m_PickaxeExcellent > 0)
                strcat(szInfo, " (+Exc)");
            if (m_PickaxeAncient > 0)
                strcat(szInfo, " (+Anc)");

            g_pRenderText->SetTextColor(100, 255, 100, 255);
            g_pRenderText->RenderText(m_iX + 10, textY, szInfo);

            // Durability bar
            int barX = m_iX + 10;
            int barY = textY + 20;
            int barW = m_iWidth - 20;
            int barH = 12;

            RenderProgressBar(barX, barY, barW, barH,
                GetPickaxeDurabilityPercent(), 100,
                m_PickaxeDurability > 0 ? 0xFF00FF00 : 0xFFFF0000);

            // Durability text
            char szDura[64];
            sprintf(szDura, "Durability: %d%%", GetPickaxeDurabilityPercent());

            if (GetPickaxeDurabilityPercent() > 50)
                g_pRenderText->SetTextColor(100, 255, 100, 255);
            else if (GetPickaxeDurabilityPercent() > 20)
                g_pRenderText->SetTextColor(255, 255, 100, 255);
            else
                g_pRenderText->SetTextColor(255, 100, 100, 255);

            g_pRenderText->RenderText(m_iX + 10, barY + barH + 2, szDura);

            textY = barY + barH + 20;
        }
        else
        {
            // Broken pickaxe
            g_pRenderText->SetTextColor(255, 100, 100, 255);
            g_pRenderText->RenderText(m_iX + 10, textY, "Pickaxe: BROKEN");
            textY += 20;
        }
    }
    else
    {
        // No pickaxe
        g_pRenderText->SetTextColor(255, 100, 100, 255);
        g_pRenderText->RenderText(m_iX + 10, textY, "No Pickaxe Equipped");
        g_pRenderText->SetTextColor(255, 200, 200, 255);
        g_pRenderText->RenderText(m_iX + 10, textY + 15, "Equip in weapon slot");
        textY += 35;
    }

    DisableAlphaBlend();
}

void CMiningWindow::RenderCooldownInfo()
{
    EnableAlphaTest();

    int textY = m_iY + (m_bHasPickaxe ? 120 : 100);

    g_pRenderText->SetFont(g_hFont);

    // Cooldown
    if (IsMiningCooldownActive())
    {
        int remaining = GetMiningCooldownRemaining();

        char szCooldown[64];
        sprintf(szCooldown, "Cooldown: %d seconds", remaining);

        g_pRenderText->SetTextColor(255, 100, 100, 255);
        g_pRenderText->RenderText(m_iX + 10, textY, szCooldown);

        // Progress bar
        int barX = m_iX + 10;
        int barY = textY + 15;
        int barW = m_iWidth - 20;
        int barH = 8;

        float progress = GetMiningCooldownProgress();
        RenderProgressBar(barX, barY, barW, barH,
            (int)(progress * 100), 100, 0xFFFF8000);

        textY = barY + barH + 5;
    }
    else
    {
        g_pRenderText->SetTextColor(100, 255, 100, 255);
        g_pRenderText->RenderText(m_iX + 10, textY, "Ready to mine!");
        textY += 20;
    }

    // Success rate
    int successRate = CalculateTotalMiningRate();
    char szRate[64];
    sprintf(szRate, "Success Rate: %d%%", successRate);

    g_pRenderText->SetTextColor(200, 200, 255, 255);
    g_pRenderText->RenderText(m_iX + 10, textY, szRate);

    DisableAlphaBlend();
}

void CMiningWindow::RenderLastResult()
{
    if (strlen(m_szLastResult) == 0) return;

    DWORD currentTime = GetTickCount();
    if (currentTime - m_dwResultTime > 8000) return; // Show for 8 seconds

    EnableAlphaTest();

    int textY = m_iY + (m_bHasPickaxe ? 150 : 130);

    g_pRenderText->SetFont(g_hFont);
    g_pRenderText->SetTextColor(255, 255, 200, 255);
    g_pRenderText->RenderText(m_iX + 10, textY, "Last Result:");

    DWORD resultColor = (m_LastResult == MINING_RESULT_SUCCESS) ?
        m_dwSuccessColor : m_dwFailColor;

    g_pRenderText->SetTextColor(
        (resultColor >> 16) & 0xFF,
        (resultColor >> 8) & 0xFF,
        resultColor & 0xFF,
        255);

    g_pRenderText->RenderText(m_iX + 90, textY, m_szLastResult);

    DisableAlphaBlend();
}

void CMiningWindow::RenderStatistics()
{
    // Show simple session stats if space allows
    if (m_iHeight > 180 && m_iSessionAttempts > 0)
    {
        int textY = m_iY + m_iHeight - 70;

        EnableAlphaTest();

        g_pRenderText->SetFont(g_hFontSmall);
        g_pRenderText->SetTextColor(200, 200, 255, 255);

        char szStats[64];
        int successRate = (m_iSessionAttempts > 0) ?
            (m_iSessionSuccess * 100) / m_iSessionAttempts : 0;

        sprintf(szStats, "Session: %d/%d (%d%%)",
            m_iSessionSuccess, m_iSessionAttempts, successRate);

        g_pRenderText->RenderText(m_iX + 10, textY, szStats);

        DisableAlphaBlend();
    }
}

void CMiningWindow::RenderButtons()
{
    EnableAlphaTest();

    // Mine button
    bool canMine = CanMineNow(false) && m_bHasPickaxe && m_PickaxeDurability > 0;
    RenderButton(m_btnMineX, m_btnMineY, m_btnMineW, m_btnMineH,
        "MINE", canMine, canMine ? 0xFF00AA00 : 0xFF555555);

    // Auto button
    RenderButton(m_btnAutoX, m_btnAutoY, m_btnAutoW, m_btnAutoH,
        m_bAutoMining ? "STOP" : "AUTO",
        m_bHasPickaxe && m_PickaxeDurability > 0,
        m_bAutoMining ? 0xFFFF0000 : 0xFF0088AA);

    // Refresh button
    RenderButton(m_btnRefreshX, m_btnRefreshY, m_btnRefreshW, m_btnRefreshH,
        "R", true, 0xFF6666AA);

    // Help button
    RenderButton(m_btnHelpX, m_btnHelpY, m_btnHelpW, m_btnHelpH,
        "?", true, 0xFFAA66AA);

    // Close button (X)
    RenderButton(m_btnCloseX, m_btnCloseY, m_btnCloseW, m_btnCloseH,
        "X", true, 0xFFAA4444);

    DisableAlphaBlend();
}

void CMiningWindow::RenderAutoMiningInfo()
{
    if (!m_bAutoMining || m_iAutoRemaining <= 0) return;

    EnableAlphaTest();

    int infoY = m_iY + (m_bHasPickaxe ? 170 : 150);

    g_pRenderText->SetFont(g_hFontSmall);
    g_pRenderText->SetTextColor(255, 255, 100, 255);

    char szAuto[64];
    sprintf(szAuto, "Auto: %d remaining", m_iAutoRemaining);
    g_pRenderText->RenderText(m_iX + 10, infoY, szAuto);

    DisableAlphaBlend();
}

void CMiningWindow::RenderTooltip(int x, int y, const char* text)
{
    if (!text || !text[0]) return;

    // Calculate text size
    g_pRenderText->SetFont(g_hFontSmall);
    int textWidth = g_pRenderText->GetTextWidth(text);
    int textHeight = 20;
    int lines = 1;

    // Count lines
    const char* p = text;
    while ((p = strchr(p, '\n')) != NULL)
    {
        lines++;
        p++;
    }

    textHeight = lines * 12 + 10;
    textWidth += 20;

    // Adjust position if near screen edge
    int screenWidth = 800; // Default screen width
    if (x + textWidth > screenWidth)
        x = screenWidth - textWidth - 10;

    // Tooltip background
    EnableAlphaTest();
    glColor4f(0.1f, 0.1f, 0.15f, 0.95f);
    RenderColor(x, y, textWidth, textHeight);

    // Border
    glColor4f(0.3f, 0.6f, 0.9f, 1.0f);
    RenderBox(x, y, textWidth, textHeight);

    // Text
    g_pRenderText->SetTextColor(255, 255, 200, 255);
    g_pRenderText->RenderText(x + 5, y + 5, text, textWidth - 10, 0, RT3_SORT_LEFT);

    DisableAlphaBlend();
}

void CMiningWindow::RenderButton(int x, int y, int width, int height,
    const char* text, bool enabled, DWORD color)
{
    EnableAlphaTest();

    // Button background
    float r = ((color >> 16) & 0xFF) / 255.0f;
    float g = ((color >> 8) & 0xFF) / 255.0f;
    float b = (color & 0xFF) / 255.0f;
    float a = 0.8f;

    if (!enabled)
    {
        r *= 0.5f;
        g *= 0.5f;
        b *= 0.5f;
        a = 0.5f;
    }

    glColor4f(r, g, b, a);
    RenderColor(x, y, width, height);

    // Button border
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    RenderBox(x, y, width, height);

    // Button text
    g_pRenderText->SetFont(g_hFont);
    g_pRenderText->SetTextColor(enabled ? 255 : 150,
        enabled ? 255 : 150,
        enabled ? 255 : 150,
        255);
    g_pRenderText->RenderText(x + width / 2, y + height / 2 - 6, text,
        width - 10, 0, RT3_SORT_CENTER);

    DisableAlphaBlend();
}

void CMiningWindow::RenderProgressBar(int x, int y, int width, int height,
    int value, int max, DWORD color)
{
    if (max <= 0) return;

    EnableAlphaTest();

    // Background
    glColor4f(0.2f, 0.2f, 0.2f, 0.8f);
    RenderColor(x, y, width, height);

    // Foreground
    float fillWidth = (float)(width * value) / max;
    if (fillWidth > width) fillWidth = (float)width;

    float r = ((color >> 16) & 0xFF) / 255.0f;
    float g = ((color >> 8) & 0xFF) / 255.0f;
    float b = (color & 0xFF) / 255.0f;

    glColor4f(r, g, b, 0.8f);
    RenderColor(x, y, (int)fillWidth, height);

    // Border
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    RenderBox(x, y, width, height);

    DisableAlphaBlend();
}

void CMiningWindow::RenderIcon(int x, int y, int size, DWORD iconId)
{
    // Placeholder for icon rendering
    // In real implementation, you would render a texture
    EnableAlphaTest();

    glColor4f(0.5f, 0.5f, 0.5f, 0.5f);
    RenderColor(x, y, size, size);

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    RenderBox(x, y, size, size);

    DisableAlphaBlend();
}

void CMiningWindow::UpdateResult(BYTE result)
{
    m_LastResult = result;
    m_dwResultTime = GetTickCount();

    m_iSessionAttempts++;
    if (result == MINING_RESULT_SUCCESS)
        m_iSessionSuccess++;

    switch (result)
    {
    case MINING_RESULT_SUCCESS:
        strcpy(m_szLastResult, "Success!");
        break;
    case MINING_RESULT_FAIL:
        strcpy(m_szLastResult, "Failed");
        break;
    case MINING_RESULT_PICKAXE_BROKE:
        strcpy(m_szLastResult, "Pickaxe broke!");
        m_bHasPickaxe = false;
        m_PickaxeDurability = 0;
        break;
    case MINING_RESULT_NO_PICKAXE:
        strcpy(m_szLastResult, "No pickaxe");
        break;
    default:
        sprintf(m_szLastResult, "Error: %d", result);
    }
}

void CMiningWindow::UpdatePickaxeInfo(bool hasPickaxe, BYTE level, BYTE durability,
    BYTE excellent, BYTE ancient)
{
    m_bHasPickaxe = hasPickaxe;
    m_PickaxeLevel = level;
    m_PickaxeDurability = durability;
    m_PickaxeExcellent = excellent;
    m_PickaxeAncient = ancient;
}

void CMiningWindow::UpdateStatistics(int attempts, int success, int jewels[JEWEL_COUNT])
{
    m_iSessionAttempts = attempts;
    m_iSessionSuccess = success;

    for (int i = 0; i < JEWEL_COUNT; i++)
        m_iSessionJewels[i] = jewels[i];
}

void CMiningWindow::UpdateAutoMiningState(bool active, int remaining)
{
    m_bAutoMining = active;
    m_iAutoRemaining = remaining;

    if (active)
        m_dwAutoNextTime = GetTickCount() + (g_iMiningDelay * 1000);
}

void CMiningWindow::Toggle()
{
    m_bVisible = !m_bVisible;

    if (m_bVisible)
    {
        if (m_iX == 100 && m_iY == 100)
            CenterWindow();

        CheckPlayerHasPickaxe(true);
    }
}

void CMiningWindow::SetVisible(bool visible)
{
    m_bVisible = visible;
}

bool CMiningWindow::IsVisible() const
{
    return m_bVisible;
}

void CMiningWindow::SetPosition(int x, int y)
{
    m_iX = x;
    m_iY = y;
}

void CMiningWindow::GetPosition(int& x, int& y) const
{
    x = m_iX;
    y = m_iY;
}

void CMiningWindow::SetSize(int width, int height)
{
    m_iWidth = width;
    m_iHeight = height;
}

void CMiningWindow::GetSize(int& width, int& height) const
{
    width = m_iWidth;
    height = m_iHeight;
}

void CMiningWindow::CenterWindow()
{
    int screenWidth = 800;
    int screenHeight = 600;

    m_iX = (screenWidth - m_iWidth) / 2;
    m_iY = (screenHeight - m_iHeight) / 2;
}

bool CMiningWindow::IsMouseInWindow(int x, int y) const
{
    return (x >= m_iX && x <= m_iX + m_iWidth &&
        y >= m_iY && y <= m_iY + m_iHeight);
}

bool CMiningWindow::HandleMouseClick(int x, int y)
{
    if (!m_bVisible) return false;

    if (x >= m_btnCloseX && x <= m_btnCloseX + m_btnCloseW &&
        y >= m_btnCloseY && y <= m_btnCloseY + m_btnCloseH)
    {
        m_bVisible = false;
        return true;
    }

    if (x >= m_btnMineX && x <= m_btnMineX + m_btnMineW &&
        y >= m_btnMineY && y <= m_btnMineY + m_btnMineH)
    {
        if (CanPlayerMineNow(false) && m_bHasPickaxe && m_PickaxeDurability > 0)
        {
            SendGemMiningRequest();
            return true;
        }
    }

    if (x >= m_btnAutoX && x <= m_btnAutoX + m_btnAutoW &&
        y >= m_btnAutoY && y <= m_btnAutoY + m_btnAutoH)
    {
        if (m_bAutoMining)
        {
            StopAutoMining();
        }
        else if (m_bHasPickaxe && m_PickaxeDurability > 0)
        {
            StartAutoMining(10);
        }
        return true;
    }

    if (x >= m_btnRefreshX && x <= m_btnRefreshX + m_btnRefreshW &&
        y >= m_btnRefreshY && y <= m_btnRefreshY + m_btnRefreshH)
    {
        CheckPlayerHasPickaxe(true);
        return true;
    }

    if (x >= m_btnHelpX && x <= m_btnHelpX + m_btnHelpW &&
        y >= m_btnHelpY && y <= m_btnHelpY + m_btnHelpH)
    {
        ShowMiningHelp();
        return true;
    }

    return false;
}

bool CMiningWindow::HandleMouseMove(int x, int y)
{
    if (!m_bVisible) return false;

    m_bShowTooltip = false;

    if (x >= m_btnMineX && x <= m_btnMineX + m_btnMineW &&
        y >= m_btnMineY && y <= m_btnMineY + m_btnMineH)
    {
        if (!CanPlayerMineNow(false))
        {
            strcpy(m_szTooltip, "Cannot mine now\nCheck requirements");
        }
        else if (!m_bHasPickaxe)
        {
            strcpy(m_szTooltip, "No pickaxe equipped\nEquip in weapon slot");
        }
        else if (m_PickaxeDurability == 0)
        {
            strcpy(m_szTooltip, "Pickaxe is broken\nGet a new pickaxe");
        }
        else
        {
            sprintf(m_szTooltip, "Start mining\nSuccess rate: %d%%",
                CalculateTotalMiningRate());
        }

        m_iTooltipX = m_btnMineX;
        m_iTooltipY = m_btnMineY - 70;
        m_bShowTooltip = true;
        return true;
    }

    if (x >= m_btnAutoX && x <= m_btnAutoX + m_btnAutoW &&
        y >= m_btnAutoY && y <= m_btnAutoY + m_btnAutoH)
    {
        if (m_bAutoMining)
        {
            sprintf(m_szTooltip, "Auto mining active\n%d attempts remaining\nClick to stop",
                m_iAutoRemaining);
        }
        else
        {
            strcpy(m_szTooltip, "Start auto mining\n10 attempts\nClick to start");
        }

        m_iTooltipX = m_btnAutoX;
        m_iTooltipY = m_btnAutoY - 60;
        m_bShowTooltip = true;
        return true;
    }

    return false;
}

bool CMiningWindow::CanMineNow() const
{
    return ::CanPlayerMineNow(false);
}

bool CMiningWindow::HasPickaxe() const
{
    return m_bHasPickaxe;
}

bool CMiningWindow::IsPickaxeBroken() const
{
    return (m_bHasPickaxe && m_PickaxeDurability == 0);
}

void CMiningWindow::StartAutoMining(int attempts)
{
    ::StartAutoMining(attempts);
    UpdateAutoMiningState(true, attempts);
}

void CMiningWindow::StopAutoMining()
{
    ::StopAutoMining();
    UpdateAutoMiningState(false, 0);
}

bool CMiningWindow::IsAutoMining() const
{
    return m_bAutoMining;
}

int CMiningWindow::GetAutoRemaining() const
{
    return m_iAutoRemaining;
}

void CMiningWindow::ResetSessionStats()
{
    m_iSessionAttempts = 0;
    m_iSessionSuccess = 0;

    for (int i = 0; i < JEWEL_COUNT; i++)
        m_iSessionJewels[i] = 0;
}

void CMiningWindow::RenderBackground()
{
    EnableAlphaTest();

    glColor4f(0.08f, 0.08f, 0.12f, 0.95f);
    RenderColor(m_iX, m_iY, m_iWidth, m_iHeight);

    if (m_bHasPickaxe && m_PickaxeDurability > 0)
    {
        if (GetPickaxeDurabilityPercent() > 50)
            glColor4f(0.2f, 0.7f, 0.2f, 1.0f);
        else if (GetPickaxeDurabilityPercent() > 20)
            glColor4f(1.0f, 0.7f, 0.2f, 1.0f);
        else
            glColor4f(0.7f, 0.2f, 0.2f, 1.0f);
    }
    else
    {
        glColor4f(0.5f, 0.5f, 0.5f, 1.0f);
    }

    RenderBox(m_iX, m_iY, m_iWidth, m_iHeight);

    DisableAlphaBlend();
}

void CMiningWindow::RenderTitleBar()
{
    EnableAlphaTest();

    glColor4f(0.1f, 0.2f, 0.3f, 0.9f);
    RenderColor(m_iX, m_iY, m_iWidth, 25);

    g_pRenderText->SetFont(g_hFontBold);
    g_pRenderText->SetTextColor(255, 215, 0, 255);
    g_pRenderText->SetBgColor(0, 0, 0, 0);
    g_pRenderText->RenderText(m_iX + 10, m_iY + 5, "Gem Mining System",
        m_iWidth - 20, 0, RT3_SORT_CENTER);

    DisableAlphaBlend();
}