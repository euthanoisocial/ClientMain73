// GemMining.h
// Client-side Gem Mining Function for MU EMU 1.04E
// Check Pickaxe through Hero's Weapon Slot

#ifndef __GEM_MINING_H__
#define __GEM_MINING_H__

#pragma once

#include "StdAfx.h"
#include "ItemRemake.h"
//=============================================================================
// Defines
//=============================================================================

// Packet Opcodes
#define CG_GEM_MINING_REQ			0x30	// Client -> Server: Mining Request
#define CG_MINING_PICKAXE_CHECK		0x31	// Client -> Server: Pickaxe Check Request
#define GC_GEM_MINING_ANS			0xFA	// Server -> Client: Mining Result
#define GC_MINING_PICKAXE_INFO		0xFB	// Server -> Client: Pickaxe Info

// NPC Information
#define NPC_GEM_MINER				259		// NPC type for Gem Miner
#define GEM_MINING_RANGE			5		// Max distance from NPC

// Item Definitions - Pickaxe
#define ITEM_PICKAXE_TYPE			14		// Item Type for Pickaxe
#define ITEM_PICKAXE_INDEX			96		// Item Index for Pickaxe

// Jewel Item IDs
#define ITEM_JEWEL_BLESS			0x0E40	// Jewel of Bless
#define ITEM_JEWEL_SOUL				0x0E41	// Jewel of Soul
#define ITEM_JEWEL_CHAOS			0x0E42	// Jewel of Chaos
#define ITEM_JEWEL_LIFE				0x0E43	// Jewel of Life
#define ITEM_JEWEL_CREATION			0x0E44	// Jewel of Creation
#define ITEM_JEWEL_HARMONY			0x0E45	// Jewel of Harmony
#define ITEM_JEWEL_GUARDIAN			0x0E46	// Jewel of Guardian

// Effect IDs
#define EFFECT_GEM_MINING_START		32001	// Mining start effect
#define EFFECT_GEM_MINING_SUCCESS	32002	// Mining success effect
#define EFFECT_GEM_MINING_FAIL		32003	// Mining fail effect
#define EFFECT_GEM_BREAK			32004	// Pickaxe break effect
#define EFFECT_RARE_JEWEL			32005	// Rare jewel found effect
#define MODEL_GEM_PARTICLE			32100	// Gem particle effect
#define MODEL_SPARKLE_EFFECT		32101	// Sparkle effect
#define MODEL_PICKAXE_SWING			32102	// Pickaxe swing effect

// Sound IDs (Add to sound list)
#define SOUND_GEM_MINING_START		200		// Mining start sound
#define SOUND_GEM_MINING_SUCCESS	201		// Mining success sound
#define SOUND_GEM_MINING_FAIL		202		// Mining fail sound
#define SOUND_GEM_BREAK				203		// Pickaxe break sound
#define SOUND_RARE_ITEM				204		// Rare item found sound

// Animation IDs
#define ANIM_MINING_ACTION			345		// Mining animation

// Mining Settings
#define MINING_DEFAULT_DELAY		10		// Default cooldown in seconds
#define MINING_PICKAXE_SLOT_PRIMARY	0		// Primary weapon slot
#define MINING_PICKAXE_SLOT_SECONDARY 1		// Secondary weapon slot

//=============================================================================
// Structures
//=============================================================================

#pragma pack(push, 1)

// Client -> Server: Mining Request
struct PMSG_GEM_MINING_REQ
{
	PBMSG_HEAD h;			// Packet header
	BYTE npcType;			// NPC type (0 = no NPC, direct mining)
	BYTE npcMap;			// NPC map number
	BYTE npcX;				// NPC X coordinate
	BYTE npcY;				// NPC Y coordinate
};

// Client -> Server: Pickaxe Check Request
struct PMSG_PICKAXE_CHECK_REQ
{
	PBMSG_HEAD h;			// Packet header
	BYTE checkType;			// 0 = Check only, 1 = Get full info
	BYTE requestSource;		// 0 = Auto, 1 = Manual, 2 = Window
};

// Server -> Client: Pickaxe Info Response
struct PMSG_PICKAXE_INFO_ANS
{
	PBMSG_HEAD h;			// Packet header
	BYTE hasPickaxe;		// 0 = No, 1 = Yes
	BYTE pickaxeType;		// Pickaxe item type
	BYTE pickaxeIndex;		// Pickaxe item index
	BYTE durability;		// Durability (0-255)
	BYTE pickaxeLevel;		// Pickaxe level (0-15)
	BYTE isEquipped;		// 0 = In inventory, 1 = Equipped
	BYTE equippedSlot;		// 0 = Primary, 1 = Secondary, 0xFF = Not equipped
	BYTE excellentOption;	// Excellent options
	BYTE ancientOption;		// Ancient option (0-5)
};

// Server -> Client: Mining Result
struct PMSG_GEM_MINING_ANS
{
	PBMSG_HEAD h;			// Packet header
	BYTE result;			// Result code (see MINING_RESULT enum)
	BYTE jewelType;			// Type of jewel found
	BYTE jewelCount;		// Count of jewels found
	BYTE pickaxeSlot;		// Slot where pickaxe is equipped (0xFF if none)
	BYTE newDurability;		// New durability after mining
	BYTE bonusRate;			// Bonus rate applied (0-100%)
};

// Client -> Server: Update Pickaxe Position (for animation)
struct PMSG_PICKAXE_POSITION_UPDATE
{
	PBMSG_HEAD h;			// Packet header
	BYTE action;			// 0 = Start mining, 1 = Swing, 2 = Finish
	BYTE mapNumber;			// Current map
	WORD posX;				// X position
	WORD posY;				// Y position
};

#pragma pack(pop)

//=============================================================================
// Enums
//=============================================================================

// Mining Result Codes
enum MINING_RESULT
{
	MINING_RESULT_FAIL = 0,			// Failed, found nothing
	MINING_RESULT_SUCCESS = 1,		// Success, found jewel
	MINING_RESULT_NO_PICKAXE = 2,	// No pickaxe equipped
	MINING_RESULT_NO_MONEY = 3,		// Not enough Zen
	MINING_RESULT_TOO_FAR = 4,		// Too far from NPC
	MINING_RESULT_INVENTORY_FULL = 5,	// Inventory full
	MINING_RESULT_PICKAXE_BROKE = 6,	// Pickaxe broke
	MINING_RESULT_LEVEL_REQUIRED = 7,	// Level requirement not met
	MINING_RESULT_LOW_DURABILITY = 8,	// Pickaxe durability too low
	MINING_RESULT_IN_COMBAT = 9,	// Cannot mine while in combat
	MINING_RESULT_IN_SAFEZONE = 10,	// Cannot mine in safe zone
	MINING_RESULT_SERVER_ERROR = 11,	// Server error
};

// Pickaxe Check Types
enum PICKAXE_CHECK_TYPE
{
	PICKAXE_CHECK_QUICK = 0,		// Quick check only
	PICKAXE_CHECK_FULL = 1,			// Full info check
	PICKAXE_CHECK_AUTO = 2,			// Auto check (background)
};

// Mining Modes
enum MINING_MODE
{
	MINING_MODE_NORMAL = 0,			// Normal mining
	MINING_MODE_AUTO = 1,			// Auto mining
	MINING_MODE_BURST = 2,			// Burst mining (multiple attempts)
};

// Jewel Types
enum JEWEL_TYPE
{
	JEWEL_BLESS = 0,
	JEWEL_SOUL = 1,
	JEWEL_CHAOS = 2,
	JEWEL_LIFE = 3,
	JEWEL_CREATION = 4,
	JEWEL_HARMONY = 5,
	JEWEL_GUARDIAN = 6,
	JEWEL_COUNT = 7
};

//=============================================================================
// Global Variables
//=============================================================================

extern bool g_bGemMiningEnabled;			// Is gem mining feature enabled
extern DWORD g_dwLastMiningTime;			// Last mining time (for cooldown)
extern int g_iMiningDelay;					// Mining cooldown in seconds
extern int g_iAutoMiningAttempts;			// Auto mining attempts remaining

// Pickaxe information
extern bool g_bHasPickaxe;					// Does player have pickaxe
extern BYTE g_PickaxeType;					// Pickaxe item type
extern BYTE g_PickaxeIndex;				// Pickaxe item index
extern BYTE g_PickaxeDurability;			// Current durability (0-255)
extern BYTE g_PickaxeLevel;				// Pickaxe level (0-15)
extern BYTE g_PickaxeSlot;					// Equipped slot (0,1,0xFF)
extern bool g_bPickaxeEquipped;			// Is pickaxe equipped
extern BYTE g_PickaxeExcellent;			// Excellent options
extern BYTE g_PickaxeAncient;				// Ancient option

// Mining statistics
extern int g_iTotalMiningAttempts;			// Total mining attempts
extern int g_iSuccessfulMines;				// Successful mines
extern int g_iJewelsFound[JEWEL_COUNT];	// Jewels found by type
extern int g_iPickaxesBroken;				// Pickaxes broken

// Configuration
extern bool g_bShowMiningEffects;			// Show visual effects
extern bool g_bPlayMiningSounds;			// Play sounds
extern bool g_bShowFloatingText;			// Show floating text
extern bool g_bAutoCloseWindow;			// Auto close window after mining
extern bool g_bShowPickaxeWarning;			// Show pickaxe durability warning

// Effect object
extern cCreateEffect g_GemMiningEffect;

// Window object
class CMiningWindow;
extern CMiningWindow* g_pMiningWindow;

//=============================================================================
// Hero Object Helper Functions
//=============================================================================

// Get Hero object from preview struct
lpViewObj GetMiningHeroObject();

// Check if player is alive
bool IsPlayerAlive();

// Check if player is in safe zone
bool IsPlayerInSafeZone();

// Check if player is in combat
bool IsPlayerInCombat();

// Get player's current position
void GetPlayerPosition(int& x, int& y);

// Get player's current map
BYTE GetPlayerMapNumber();

// Get player's name
const char* GetPlayerName();

// Get player's level
int GetPlayerLevel();

// Get player's class
BYTE GetPlayerClass();

//=============================================================================
// Pickaxe Check Functions
//=============================================================================

// Check if item ID corresponds to a pickaxe
bool CheckItemIsPickaxe(WORD itemID, BYTE* outType = NULL, BYTE* outIndex = NULL);

// Check weapon slots for pickaxe (primary and secondary)
bool CheckWeaponSlotForPickaxe(lpViewObj lpObj);

// Check all equipped slots for pickaxe
bool CheckAllEquippedSlotsForPickaxe(lpViewObj lpObj);

// Main function to check if player has pickaxe
bool CheckPlayerHasPickaxe(bool bForceServerCheck = false);

// Get detailed pickaxe information
bool GetPickaxeDetailedInfo(lpViewObj lpObj);

// Calculate pickaxe bonus rate based on level and options
int CalculatePickaxeBonusRate();

// Estimate durability from pickaxe level
BYTE EstimateDurabilityFromLevel(BYTE level);

// Send pickaxe check request to server
void SendPickaxeCheckRequest(BYTE checkType = PICKAXE_CHECK_QUICK, BYTE source = 0);

//=============================================================================
// Packet Handling Functions
//=============================================================================

// Receive mining result from server
void RecvGemMiningResult(BYTE* Data);

// Receive pickaxe information from server
void RecvPickaxeInfo(BYTE* Data);

// Send mining request to server
void SendGemMiningRequest(BYTE npcType = 0, BYTE npcMap = 0, BYTE npcX = 0, BYTE npcY = 0);

// Send pickaxe position update (for animation sync)
void SendPickaxePositionUpdate(BYTE action, WORD posX, WORD posY);

// Protocol handler for mining packets
void OnPacketGemMining(BYTE* Data, int Length);

//=============================================================================
// Effect Functions
//=============================================================================

// Create mining start effect
void CreateMiningStartEffect(lpViewObj lpObj);

// Create mining success effect with jewel type
void CreateMiningSuccessEffect(lpViewObj lpObj, BYTE jewelType);

// Create mining fail effect
void CreateMiningFailEffect(lpViewObj lpObj);

// Create pickaxe break effect
void CreatePickaxeBreakEffect(lpViewObj lpObj);

// Create pickaxe swing animation effect
void CreatePickaxeSwingEffect(lpViewObj lpObj);

// Create rare jewel special effect
void CreateRareJewelEffect(lpViewObj lpObj, BYTE jewelType);

// Create floating text for mining result
void CreateMiningFloatingText(const char* text, lpViewObj lpObj, DWORD color = 0xFFFFFF00);

// Create particle effects for mining
void CreateMiningParticleEffects(lpViewObj lpObj, int count = 10, float size = 0.5f);

//=============================================================================
// Display Functions
//=============================================================================

// Display mining result message
void DisplayGemMiningResult(BYTE result, BYTE jewelType, BYTE jewelCount);

// Get jewel name from type
void GetJewelName(BYTE jewelType, char* buffer, int bufferSize = 50);

// Get jewel color from type
DWORD GetJewelColor(BYTE jewelType);

// Update mining window with result
void UpdateMiningWindow(BYTE result);

// Update mining statistics display
void UpdateMiningStatistics();

// Show pickaxe durability warning
void ShowPickaxeWarning(BYTE durability);

//=============================================================================
// Utility Functions
//=============================================================================

// Calculate distance between two points
float CalculateDistance(int x1, int y1, int x2, int y2);

// Check if position is valid for mining
bool IsValidMiningPosition(int x, int y, BYTE mapNumber = 0);

// Get mining cooldown remaining in seconds
int GetMiningCooldownRemaining();

// Can player mine at this moment
bool CanPlayerMineNow(bool showMessage = true);

// Get mining bonus from VIP status
int GetMiningVIPBonus();

// Get mining bonus from luck
int GetMiningLuckBonus();

// Calculate total mining success rate
int CalculateTotalMiningRate();

//=============================================================================
// Configuration Functions
//=============================================================================

// Load gem mining configuration
void LoadGemMiningConfig();

// Save gem mining configuration
void SaveGemMiningConfig();

// Set mining feature enabled/disabled
void SetGemMiningEnabled(bool enabled);

// Set mining cooldown delay
void SetMiningDelay(int seconds);

// Set visual effects enabled
void SetMiningEffectsEnabled(bool enabled);

// Set sounds enabled
void SetMiningSoundsEnabled(bool enabled);

//=============================================================================
// Initialization and Cleanup
//=============================================================================

// Initialize gem mining system
void InitGemMining();

// Cleanup gem mining system
void CleanupGemMining();

// Toggle mining window visibility
void ToggleMiningWindow();

// Render mining interface
void RenderMiningInterface();

// Update mining system (called each frame)
void UpdateGemMining();

//=============================================================================
// Chat Command Handler
//=============================================================================

// Handle mining chat commands
void HandleMiningCommand(const char* command);

// Process mining command with parameters
void ProcessMiningCommand(const char* command, const char* params);

// Show mining help
void ShowMiningHelp();

// Show mining statistics
void ShowMiningStatistics();

// Start auto mining
void StartAutoMining(int attempts = 10);

// Stop auto mining
void StopAutoMining();

//=============================================================================
// Mining Window Class
//=============================================================================

class CMiningWindow
{
private:
	bool m_bVisible;				// Is window visible
	int m_iX, m_iY;				// Window position
	int m_iWidth, m_iHeight;		// Window size

	// Display state
	BYTE m_LastResult;				// Last mining result
	DWORD m_dwResultTime;			// Time of last result
	char m_szLastResult[128];		// Last result text

	// Pickaxe info
	bool m_bHasPickaxe;			// Has pickaxe
	BYTE m_PickaxeLevel;			// Pickaxe level
	BYTE m_PickaxeDurability;		// Pickaxe durability
	BYTE m_PickaxeExcellent;		// Excellent options
	BYTE m_PickaxeAncient;			// Ancient option

	// Statistics
	int m_iSessionAttempts;		// Attempts this session
	int m_iSessionSuccess;		// Success this session
	int m_iSessionJewels[JEWEL_COUNT]; // Jewels this session

	// UI State
	bool m_bAutoMining;			// Auto mining active
	int m_iAutoRemaining;			// Auto mining remaining attempts
	DWORD m_dwAutoNextTime;		// Next auto mining time

	// Colors
	DWORD m_dwNormalColor;		// Normal text color
	DWORD m_dwSuccessColor;		// Success text color
	DWORD m_dwFailColor;		// Fail text color
	DWORD m_dwWarningColor;		// Warning text color

public:
	// Constructor/Destructor
	CMiningWindow();
	~CMiningWindow();

	// Rendering
	void Render();
	void RenderBackground();
	void RenderTitleBar();
	void RenderPickaxeInfo();
	void RenderCooldownInfo();
	void RenderLastResult();
	void RenderStatistics();
	void RenderButtons();
	void RenderAutoMiningInfo();
	void RenderTooltip(int x, int y, const char* text);

	// Update methods
	void UpdateResult(BYTE result);
	void UpdatePickaxeInfo(bool hasPickaxe, BYTE level, BYTE durability,
		BYTE excellent = 0, BYTE ancient = 0);
	void UpdateStatistics(int attempts, int success, int jewels[JEWEL_COUNT]);
	void UpdateAutoMiningState(bool active, int remaining = 0);

	// Window control
	void Toggle();
	void SetVisible(bool visible);
	bool IsVisible() const;

	// Position and size
	void SetPosition(int x, int y);
	void GetPosition(int& x, int& y) const;
	void SetSize(int width, int height);
	void GetSize(int& width, int& height) const;
	void CenterWindow();

	// Mouse handling
	bool IsMouseInWindow(int x, int y) const;
	bool HandleMouseClick(int x, int y);
	bool HandleMouseMove(int x, int y);

	// State checking
	bool CanMineNow() const;
	bool HasPickaxe() const;
	bool IsPickaxeBroken() const;

	// Auto mining
	void StartAutoMining(int attempts);
	void StopAutoMining();
	bool IsAutoMining() const;
	int GetAutoRemaining() const;

	// Reset
	void ResetSessionStats();

private:
	// Internal helper methods
	void RenderButton(int x, int y, int width, int height,
		const char* text, bool enabled, DWORD color);
	void RenderProgressBar(int x, int y, int width, int height,
		int value, int max, DWORD color);
	void RenderIcon(int x, int y, int size, DWORD iconId);

	// Button positions (calculated)
	int m_btnMineX, m_btnMineY, m_btnMineW, m_btnMineH;
	int m_btnAutoX, m_btnAutoY, m_btnAutoW, m_btnAutoH;
	int m_btnCloseX, m_btnCloseY, m_btnCloseW, m_btnCloseH;
	int m_btnRefreshX, m_btnRefreshY, m_btnRefreshW, m_btnRefreshH;
	int m_btnHelpX, m_btnHelpY, m_btnHelpW, m_btnHelpH;

	// Tooltip
	char m_szTooltip[256];
	int m_iTooltipX, m_iTooltipY;
	bool m_bShowTooltip;
};

//=============================================================================
// Inline Helper Functions
//=============================================================================

// Check if mining is enabled
inline bool IsGemMiningEnabled()
{
	return g_bGemMiningEnabled;
}

// Check if cooldown is active
inline bool IsMiningCooldownActive()
{
	return (GetTickCount() - g_dwLastMiningTime) < (g_iMiningDelay * 1000);
}

// Get cooldown progress (0.0 to 1.0)
inline float GetMiningCooldownProgress()
{
	if (!IsMiningCooldownActive())
		return 1.0f;

	DWORD elapsed = GetTickCount() - g_dwLastMiningTime;
	return (float)elapsed / (g_iMiningDelay * 1000.0f);
}

// Check if player has valid pickaxe
inline bool HasValidPickaxe()
{
	return g_bHasPickaxe && g_PickaxeDurability > 0;
}

// Get pickaxe durability percentage
inline int GetPickaxeDurabilityPercent()
{
	return (g_PickaxeDurability * 100) / 255;
}

// Check if pickaxe is almost broken (less than 10%)
inline bool IsPickaxeAlmostBroken()
{
	return GetPickaxeDurabilityPercent() < 10;
}

// Get jewel type name (static version)
inline const char* GetJewelTypeName(BYTE jewelType)
{
	static const char* jewelNames[] = {
		"Jewel of Bless",
		"Jewel of Soul",
		"Jewel of Chaos",
		"Jewel of Life",
		"Jewel of Creation",
		"Jewel of Harmony",
		"Jewel of Guardian"
	};

	if (jewelType < JEWEL_COUNT)
		return jewelNames[jewelType];
	return "Unknown Jewel";
}

// Get jewel type from item ID
inline BYTE GetJewelTypeFromID(WORD itemID)
{
	switch (itemID)
	{
	case ITEM_JEWEL_BLESS:		return JEWEL_BLESS;
	case ITEM_JEWEL_SOUL:		return JEWEL_SOUL;
	case ITEM_JEWEL_CHAOS:		return JEWEL_CHAOS;
	case ITEM_JEWEL_LIFE:		return JEWEL_LIFE;
	case ITEM_JEWEL_CREATION:	return JEWEL_CREATION;
	case ITEM_JEWEL_HARMONY:	return JEWEL_HARMONY;
	case ITEM_JEWEL_GUARDIAN:	return JEWEL_GUARDIAN;
	default:					return JEWEL_COUNT;
	}
}

// Check if jewel is rare
inline bool IsJewelRare(BYTE jewelType)
{
	return (jewelType == JEWEL_CHAOS || jewelType == JEWEL_HARMONY || jewelType == JEWEL_GUARDIAN);
}

// Get mining sound ID for result
inline int GetMiningSoundID(BYTE result, BYTE jewelType = 0)
{
	switch (result)
	{
	case MINING_RESULT_SUCCESS:
		return IsJewelRare(jewelType) ? SOUND_RARE_ITEM : SOUND_GEM_MINING_SUCCESS;
	case MINING_RESULT_PICKAXE_BROKE:
		return SOUND_GEM_BREAK;
	default:
		return SOUND_GEM_MINING_FAIL;
	}
}

#endif // __GEM_MINING_H__