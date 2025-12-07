#pragma once

#include "stdafx.h"
#include "import.h"
#include "Protect.h"
#include "Camera.h"

#include "Lua.h"
#include "LuaInterface.h"
#include "LuaGlobal.h"
#include "LuaCharacter.h"
#include "LuaUser.h"
#include "LuaLoadImage.h"


#define VK_0 	0x30 //	0 key
#define VK_1 	0x31 //	1 key
#define VK_2 	0x32 //	2 key
#define VK_3 	0x33 // 3 key
#define VK_4 	0x34 //	4 key
#define VK_5 	0x35 //	5 key
#define VK_6 	0x36 //	6 key
#define VK_7 	0x37 //	7 key
#define VK_8 	0x38 //	8 key
#define VK_9 	0x39 //	9 key 

#define KiemTraCacEvent_1 gInterface.CheckWindow(Character)	|| gInterface.CheckWindow(Warehouse)	|| gInterface.CheckWindow(ChaosBox)	|| gInterface.CheckWindow(Store)	|| gInterface.CheckWindow(OtherStore)	|| gInterface.CheckWindow(Inventory) || gInterface.CheckWindow(ExpandInventory)	|| gInterface.CheckWindow(Shop)	|| gInterface.CheckWindow(Trade)	|| gInterface.CheckWindow(LuckyCoin1)	|| gInterface.CheckWindow(NPC_ChaosMix) || gInterface.CheckWindow(MoveList)
#define KiemTraCacEvent_2 gInterface.CheckWindow(ObjWindow::CashShop) ||gInterface.CheckWindow(ObjWindow::FriendList)||gInterface.CheckWindow(ObjWindow::MoveList)|| gInterface.CheckWindow(ObjWindow::Party)|| gInterface.CheckWindow(ObjWindow::Quest)|| gInterface.CheckWindow(ObjWindow::NPC_Devin)|| gInterface.CheckWindow(ObjWindow::Guild)	|| gInterface.CheckWindow(ObjWindow::Trade)|| gInterface.CheckWindow(ObjWindow::Warehouse)|| gInterface.CheckWindow(ObjWindow::ChaosBox)|| gInterface.CheckWindow(ObjWindow::CommandWindow)|| gInterface.CheckWindow(ObjWindow::PetInfo)|| gInterface.CheckWindow(ObjWindow::Shop)|| gInterface.CheckWindow(ObjWindow::Inventory)|| gInterface.CheckWindow(ObjWindow::Store)|| gInterface.CheckWindow(ObjWindow::OtherStore)|| gInterface.CheckWindow(ObjWindow::Character)	|| gInterface.CheckWindow(ObjWindow::DevilSquare)|| gInterface.CheckWindow(ObjWindow::BloodCastle)|| gInterface.CheckWindow(ObjWindow::CreateGuild)|| gInterface.CheckWindow(ObjWindow::GuardNPC)|| gInterface.CheckWindow(ObjWindow::SeniorNPC)|| gInterface.CheckWindow(ObjWindow::GuardNPC2)|| gInterface.CheckWindow(ObjWindow::CastleGateSwitch)|| gInterface.CheckWindow(ObjWindow::CatapultNPC)|| gInterface.CheckWindow(ObjWindow::CrywolfGate)|| gInterface.CheckWindow(ObjWindow::IllusionTemple)|| gInterface.CheckWindow(ObjWindow::HeroList)   || gInterface.CheckWindow(ObjWindow::ChatWindow)|| gInterface.CheckWindow(ObjWindow::FastMenu)|| gInterface.CheckWindow(ObjWindow::Options)|| gInterface.CheckWindow(ObjWindow::Help)|| gInterface.CheckWindow(ObjWindow::FastDial)|| gInterface.CheckWindow(ObjWindow::SkillTree)|| gInterface.CheckWindow(ObjWindow::GoldenArcher1)|| gInterface.CheckWindow(ObjWindow::GoldenArcher2)|| gInterface.CheckWindow(ObjWindow::LuckyCoin1)|| gInterface.CheckWindow(ObjWindow::LuckyCoin2)|| gInterface.CheckWindow(ObjWindow::NPC_Duel)|| gInterface.CheckWindow(ObjWindow::NPC_Titus)|| gInterface.CheckWindow(ObjWindow::CashShop)|| gInterface.CheckWindow(ObjWindow::Lugard)|| gInterface.CheckWindow(ObjWindow::QuestList1)|| gInterface.CheckWindow(ObjWindow::QuestList2)|| gInterface.CheckWindow(ObjWindow::Jerint)|| gInterface.CheckWindow(ObjWindow::FullMap)|| gInterface.CheckWindow(ObjWindow::NPC_Dialog)|| gInterface.CheckWindow(ObjWindow::GensInfo)|| gInterface.CheckWindow(ObjWindow::NPC_Julia)|| gInterface.CheckWindow(ObjWindow::NPC_ChaosMix)|| gInterface.CheckWindow(ObjWindow::ExpandInventory)|| gInterface.CheckWindow(ObjWindow::ExpandWarehouse)|| gInterface.CheckWindow(ObjWindow::MuHelper)
//#define MAX_OBJECT 	500
#define MAX_OBJECT 	800 //tue fix
//#define MAX_OBJECT 	10000 //tue fix

#define MAX_WINDOW_EX 100
#define MUHELPER_STRUC		0x00E8CB7C
#define pDrawInterfaceNumBer   ((double(__stdcall*)(float X, float Y, int num, float size)) 0x854FE0)
#define pSetItemOption			    ((void(__cdecl*)(ObjectItem * lpItem, BYTE Option, BYTE Special, BYTE Value)) 0x58B910)
void testfunc();
#define GMT (24 + (gProtect.m_MainInfo.TIME_GMT))
#define ButtonMenuSpk 21
enum ObjectID
{

	eTIME = 1,
	eRankPANEL_MAIN,
	eRankPANEL_CLOSE,
	eSAMPLEBUTTON,
	eSAMPLEBUTTON2,
	OBJECT_WIN_QUEST_CLOSE,
	#if (RESETCHANGE ==1)
	eRESETCHANGE,
	eBOTON1,
	eBOTON2,
	eBOTON3,
	eBOTON4,
	eBOTON5,
	#endif
	
	//-------------------------
	eMAIN_ThueFlag,
	eMAIN_RANKING,
	
	eEventTimePANEL_MAIN,
	eMenu,
	eMenu_MAIN,
	eMenu_TITLE,
	eMenu_FRAME,
	eMenu_FOOTER,
	eMenu_DIV,
	eMenu_CLOSE,

	eMenu_OPT1,
	eMenu_OPT2,
	eMenu_OPT3,
	eMenu_OPT4,
	eMenu_OPT5,
	eMenu_OPT6,
	eMenu_OPT7,
	eMenu_OPT8,
	eMenu_OPT9,
	eMenu_OPT10,
	eMenu_OPT11,
	eMenu_OPT12,
	eMenu_OPT13,
	eMenu_OPT14,
	eMenu_OPT15,
	eMenu_OPT16,
	eMenu_OPT17,
	eMenu_OPT18,
	eMenu_OPT19,
	eMenu_OPT20,

	SPK_MAIN_ATM = 53,
	SPK_MAIN_ARESET,
	SPK_MAIN_RSCAM,
	SPK_MAIN_ZMCAM,
	SPK_MAIN_BOXSK,
	SPK_PK_LOCK,
	SPK_AUTO_HP,
	SPK_AUTO_BF,
	eInvasionInfo,
	SPK_CONFIG_BOX,
	//Tue add Event Button Click
	MUTUE_ACHIEVEMENTS_CLICK,
	MUTUE_CHOTROIBNT,
	//Tue add Event Button Click/////////////////

	//tue add Window Quest ---------------
	OBJECT_WIN_QUEST_MAIN,
	OPEN_QUEST,
	OBJECT_WIN_QUEST_FINISH,
	//OBJECT_WIN_QUEST_CLOSE,
	//------------------------------------

	SPK_MOVE_EVENT = 80, // +42
	



	eCommand_MAIN = 124,
	eOFFTRADE_JoB,
	eOFFTRADE_JoS,
	eOFFTRADE_JoC,
	eOFFTRADE_WCC,
	eOFFTRADE_WCP,
	eOFFTRADE_WCG,
	eOFFTRADE_OPEN,
#if(BOSS_GUILD == 1)
	eBossGuildWindow,
#endif
//tue add Leo Thap //--------------------------------
#if(LEOTHAP == 1)
// Leo thap
eLEOTHAP_MAIN,
eLEOTHAP_TITLE,
eLEOTHAP_FRAME,
eLEOTHAP_FOOTER,
eLEOTHAP_DIV,
eLEOTHAP_CLOSE,
eLEOTHAP_POINT,
eLEOTHAP_BUTTON_GATE1,
eLEOTHAP_BUTTON_GATE2,
eLEOTHAP_BUTTON_GATE3,
eLEOTHAP_BUTTON_GATE4,
eLEOTHAP_BUTTON_GATE5,
#endif
//---------------------------------------------------
//tue add Achievement Thanh tuu
OBJECT_ACHIEVEMENTS_MAIN,
OBJECT_ACHIEVEMENTS_PROGRESS_BG,
OBJECT_ACHIEVEMENTS_PANEL,
OBJECT_ACHIEVEMENTS_CLOSE,
OBJECT_ACHIEVEMENTS_MISSIONS,
OBJECT_ACHIEVEMENTS_DAMAGE,
OBJECT_ACHIEVEMENTS_DEFENSE,
OBJECT_ACHIEVEMENTS_LIFE,
OBJECT_ACHIEVEMENTS_EXCELLENT,
OBJECT_ACHIEVEMENTS_CRITICAL,
//---------------------------------------------------
   #if(CongHuongV2)
	eWindowDoiItem,
	eWindow_CongHuong,
	#endif
	ePLAYER_POINT,
	eNULL_MAP,
	//add News, Tue
	eMenu_NEW_BOARD,
	//===========
	eCONFIRM_MAIN,
	eCONFIRM_BTN_OK,
	eCONFIRM_BTN_CANCEL,
	eCONFIRM_TITLE,
	eCONFIRM_FRAME,
	eCONFIRM_FOOTER,
	eCONFIRM_DIV,

	eSTORE_CLOSE,
	MINIMAP_FRAME,
	MINIMAP_TIME_FRAME,
	MINIMAP_BUTTOM,
	eDragonLeft,
	eDragonRight,
	eCharacter,
	eInventory,
	eParty,
	eFriend,
	eFastMenu,
	eShop,
	eGuild,
	eZen,
	eMainMenuSet,
	chatbackground,
	ButtonSettings,
	ButtonStart,
	ButtonStop,
	ButtonStartAttack,
	eCamera3DInit,
	eCamera3DSwitch,
	#if(VONGQUAY_NEW)
	eLuckySpin,
	eLuckySpinRoll,
	eLuckySpinClose,
	#endif
	RankingBtnNext,
	RankingBtnPrev,

	#if(PARTYSEARCH==1)
	ePARTYSETTINGS_MAIN,
	ePARTYSETTINGS_TITLE,
	ePARTYSETTINGS_FRAME,
	ePARTYSETTINGS_FOOTER,
	ePARTYSETTINGS_DIV,
	ePARTYSETTINGS_CLOSE,
	ePARTYSETTINGS_SYSTEM_ACTIVE,
	ePARTYSETTINGS_ONLY_GUILD,
	ePARTYSETTINGS_ONE_CLASS,
	ePARTYSETTINGS_DARK_WIZARD,
	ePARTYSETTINGS_DARK_KNIGHT,
	ePARTYSETTINGS_ELF,
	ePARTYSETTINGS_MAGIC_GLADIATOR,
	ePARTYSETTINGS_DARK_LORD,
	ePARTYSETTINGS_SUMMONER,
	ePARTYSETTINGS_RAGE_FIGHTER,
	ePARTYSETTINGS_LEVEL_MINUS,
	ePARTYSETTINGS_LEVEL_PLUS,
	ePARTYSETTINGS_OK,
	ePARTYSEARCH_LEFT,
	ePARTYSEARCH_RIGHT,
	ePARTYSEARCH_MAIN,
	ePARTYSEARCH_TITLE,
	ePARTYSEARCH_FRAME,
	ePARTYSEARCH_FOOTER,
	ePARTYSEARCH_DIV,
	ePARTYSEARCH_CLOSE,
	#endif	

	eWindow_NangCapHonHoan = 225,
	eWindow_NangCapDanhHieu,
	eWindow_NangCapQuanHam,
	eWindow_NangCapTuChan,
	eWindow_NangCapNewVip = 229,

#if(CTCMINI)
	eCTCMiniWindow,
	eTimeCTC,
	CTCMINI_MAIN,
	CTCMINI_TITLE,
	CTCMINI_FRAME,
	CTCMINI_FOOTER,
	CTCMINI_DIV,
	CTCMINI_CLOSE,
#endif
	
	eJewelBank_MAIN,
	eJewelBank_TITLE,
	eJewelBank_FRAME,
	eJewelBank_FOOTER,
	eJewelBank_CLOSE,
	eJewelBank_NEXT,
	eJewelBank_PREV,
	//tue add Cho Troi /////////////////////
#if(DEV_PLAYERSHOP == 1)
	CHOTROI_CHARACTER,
#endif
	OBJECT_PARTYSETTINGS_MAIN,
	OBJECT_PARTYSETTINGS_TITLE,
	OBJECT_PARTYSETTINGS_FRAME,
	OBJECT_PARTYSETTINGS_FOOTER,
	OBJECT_PARTYSETTINGS_DIV,
	OBJECT_PARTYSETTINGS_CLOSE,
	OBJECT_PARTYSETTINGS_SYSTEM_ACTIVE,
	OBJECT_PARTYSETTINGS_ONLY_GUILD,
	OBJECT_PARTYSETTINGS_ONLY_ALLIANCE,
	OBJECT_PARTYSETTINGS_ONE_CLASS,
	OBJECT_PARTYSETTINGS_DARK_WIZARD,
	OBJECT_PARTYSETTINGS_DARK_KNIGHT,
	OBJECT_PARTYSETTINGS_ELF,
	OBJECT_PARTYSETTINGS_MAGIC_GLADIATOR,
	OBJECT_PARTYSETTINGS_DARK_LORD,
	OBJECT_PARTYSETTINGS_SUMMONER,
	OBJECT_PARTYSETTINGS_RAGE_FIGHTER,
	OBJECT_PARTYSETTINGS_LEVEL_MINUS,
	OBJECT_PARTYSETTINGS_LEVEL_PLUS,
	OBJECT_PARTYSETTINGS_PASSWORD,
	OBJECT_PARTYSETTINGS_OK,
	OBJECT_PARTYSEARCH_LEFT,
	OBJECT_PARTYSEARCH_RIGHT,
	OBJECT_PARTYSEARCH_IMAGE1,
	OBJECT_PARTYSEARCH_IMAGE2,

	OBJECT_PARTYSEARCH_MAIN,
	OBJECT_PARTYSEARCH_TITLE,
	OBJECT_PARTYSEARCH_FRAME,
	OBJECT_PARTYSEARCH_FOOTER,
	OBJECT_PARTYSEARCH_DIV,
	OBJECT_PARTYSEARCH_CLOSE,

	OBJECT_PARTYPASSWORD_MAIN,
	OBJECT_PARTYPASSWORD_TITLE,
	OBJECT_PARTYPASSWORD_FRAME,
	OBJECT_PARTYPASSWORD_FOOTER,
	OBJECT_PARTYPASSWORD_CLOSE,
	OBJECT_PARTYPASSWORD_TEXTBOX,
	OBJECT_PARTYPASSWORD_OK,
	//tue add Cho Troi end //============================	
	////////////////////////////////////////
		FormPassLock,
		ChonTopRs,
		ChonTopNap,
		ChonTopGuild,
		ChonTopPK,
		ChonTopEvent,
		eWindowHarmony,

	eChangePass_Main ,
    eChangePass_OLD,
    eChangePass_OLD_HIDE,
    eChangePass_NEW_HIDE,
    eChangePass_NEW_HIDE1,
    eChangePass_NEW,
    eChangePass_NEW1,
    eChangePass_BTOK,
    eChangePass_BTCLOSE,

	 #if(CB_EventArenaPvP)
	eWindowBXHGuildPvP,
	eWindowNPCArenaPvP,
	eWindowBXHArenaPvP,
	#endif
	eTopDame,
	ATM_BOX_MAIN,
	eJewelBank_Count,
	eJewelBank_WITHDRAW ,	//+150

	#if RELIFE
	SpkRelife_MainBox,
	SpkRelife_CloseBox,
	SpkRelifeButton, // 425 -> 434
	#endif
	
	
	eWindowMocNap,
	eWindowMocNapList,
	eWindowMocNapClose,

	eWindowDungLuyenItem,
	SPK_ITEM_BLOCK,
	ChonTopDW,
	ChonTopDK,
	ChonTopEF,
	ChonTopMG,

#if NEWXSHOP
	eCustomShop = 435,
	eWindowMessageBox,
	eCustomShop_CLOSE,
#endif

	ChonTopDL,
	ChonTopSM,
	ChonTopRF,
		// SERVER NEWS
		eNextNotice,
		ePrevNotice,
		eNotice_MAIN,
		eNotice_TITLE,
		eNotice_FRAME,
		eNotice_FOOTER,
		eNotice_CLOSE,
		eNotice_DIV,
		//eNotice_TEXT,
		//eNotice_TEXT2,
		//eNotice_TEXT3,
		
//tue add News
eNEWS_MAIN,
eNEWS_TITLE,
eNEWS_FRAME,
eNEWS_FOOTER,
eNEWS_DIV,
eNEWS_INFOBG,
eNEWS_CLOSE,
eNEWS_BACK,
//tue add chien truong co
eCuaSoCTC,
//------------------
//===============
//tue add new gift code
eGiftCode_Main,
//////////////////////////
//tue add Cho Troi 
//----------------------
eMARKET_FILTER_MAIN,
eMARKET_FILTER_TITLE,
eMARKET_FILTER_FRAME,
eMARKET_FILTER_FOOTER,
eMARKET_FILTER_POINT,
eMARKET_FILTER_PAGEUP,
eMARKET_FILTER_PAGEDN,
eMARKET_FILTER_LINE,
eMARKET_FILTER_CHECK1,
eMARKET_FILTER_CHECK2,
eMARKET_FILTER_CHECK3,
eMARKET_FILTER_CHECK4,
eMARKET_FILTER_CHECK5,
eMARKET_FILTER_CHECK6,
eMARKET_FILTER_NAME,
eMARKET_FILTER_CAATEGORY,
eMARKET_FILTER_DIV,
eMARKET_ITEM_MAIN,
eMARKET_ITEM_TITLE,
eMARKET_ITEM_FRAME,
eMARKET_ITEM_FOOTER,
eMARKET_ITEM_BG,
eMARKET_ITEM_OK,
eMARKET_ITEM_CLOSE,
eMARKET_L,
eMARKET_R,
// ================================================
#if(THANMA)
eWindowNPC_ThanMaChien,
eWindowBXH_ThanMaChien,
TMC_MAIN,
TMC_TITLE,
TMC_FRAME,
TMC_FOOTER,
#endif
#if ADD_POINT
//eSTATSADD_MAIN = 400,
eSTATSADD_MAIN = 492,
eSTATSADD_TITLE,
eSTATSADD_FRAME,
eSTATSADD_FOOTER,
eSTATSADD_CLOSE,
eSTATSADD_TEXTBOX01,
eSTATSADD_STATBOX01,
eSTATSADD_STATBOX02,
eSTATSADD_STATBOX03,
eSTATSADD_STATBOX04,
eSTATSADD_STATBOX05,
eSTATSADD_BTN_OK,
eRESETSTATS_MAIN,
eRESETSTATS_TITLE,
eRESETSTATS_FRAME,
eRESETSTATS_FOOTER,
eRESETSTATS_CLOSE,
eRESETSTATS_POINT,
eRESETSTATS_BTN_OK,
eCHARINFO_BTN_STAT,
eCHARINFO_BTN_RESSTAT,
eCHARINFO_BTN_FAKE,
#endif


	//tue add Windows Quest ------------------------------
#if(WINDOWS_QUEST == 1)
		//OBJECT_WIN_QUEST_MAIN,
		OBJECT_WIN_QUEST_COUNT2 = 504, // = 503 là dis main
		OBJECT_WIN_QUEST_COUNT3,
		OBJECT_WIN_QUEST_INFOBG,
		OBJECT_WIN_QUEST_INFOBG2,
		OBJECT_WIN_QUEST_LINE1,
		OBJECT_WIN_QUEST_POINT1,
		OBJECT_WIN_QUEST_INFO,
		OBJECT_WIN_QUEST_INFOBG3,
		OBJECT_WIN_QUEST_TITLE,
		OBJECT_WIN_QUEST_FRAME,
		OBJECT_WIN_QUEST_FOOTER,
		OBJECT_WIN_QUEST_DIV,
		//OBJECT_WIN_QUEST_CLOSE,
		OBJECT_WIN_QUEST_TAB,
		OBJECT_WIN_QUEST_TAB1,
		OBJECT_WIN_QUEST_TAB2,
		OBJECT_WIN_QUEST_TAB3,
		//OBJECT_WIN_QUEST_FINISH,
		OBJECT_WIN_QUEST_COUNT1,
		
		//OPEN_QUEST,
#endif
		// -- tue add Item Market Cho Troi
		eMARKET_MAIN = 523,
		eMARKET_TITLE,
		eMARKET_FRAME,
		eMARKET_FOOTER,
		eMARKET_DIV,
		eMARKET_OK,
		eMARKET_CLOSE,
		eMARKET_INFOBG,
		eMARKET_INFOBG2,
		eMARKET_INFOBG3,
		eMARKET_SCROLL,
		eMARKET_BUY,
		eMARKET_PRICE_MAIN,
		eMARKET_PRICE_TITLE,
		eMARKET_PRICE_FRAME,
		eMARKET_PRICE_FOOTER,
		eMARKET_PRICE_OK,
		eMARKET_PRICE_CLOSE,
		
		//eMARKET_PRICE_CHECK1 = 530,
		eMARKET_PRICE_CHECK1 = 542,
		eMARKET_PRICE_CHECK2,
		eMARKET_PRICE_CHECK3,
		eMARKET_PRICE_POINT,
		eMARKET_PRICE_LINE,
		eMARKET_PRICE_INFOBG,
		//------------------------
		
		//	ex_ITEM_MARKET_BG,
		//	ex_ITEM_MARKET_BUY0,
		//	ex_ITEM_MARKET_BUY1,
		//	ex_ITEM_MARKET_BUY2,
		//	ex_ITEM_MARKET_PAGE0,
		//	ex_ITEM_MARKET_PAGE1,
		//	ex_ITEM_MARKET_PAGE2,
		//	ex_ITEM_MARKET_PAGE3,
		//	ex_ITEM_MARKET_PAGE4,
		//	ex_ITEM_MARKET_PAGE5,
		////-------------------------
		//	eITEM_MARKET_BG,
		//	eITEM_MARKET_BUY0,
		//	eITEM_MARKET_BUY1,
		//	eITEM_MARKET_BUY2,
		//	eITEM_MARKET_CHECK,
		//	eITEM_MARKET_L,
		//	eITEM_MARKET_R,
		//	eITEM_MARKET_PAGE0,
		//	eITEM_MARKET_PAGE1,
		//	eITEM_MARKET_PAGE2,
		//	eITEM_MARKET_PAGE3,
		//	eITEM_MARKET_PAGE4,
		//	eITEM_MARKET_PAGE5,
			
		////////////////////////
	//Ranking new
	SPK_Ranking_Main = 549,
	ChonTopAll,
	ChonTopWC,
	ChonTopMT,
	SPK_Ranking_BtnClose,
	//--------------------------------------
	eMAX_VALUE, // để tính toán ra số ID Oject	
	//--------------------------------------
};
//========================================================================================================================================
// Advanced Stats
//========================================================================================================================================


#if(DEV_PLAYERSHOP == 1)
enum MaiObjID
{
	ex_SMITHY_ITEM,
};
#endif
struct InterfaceElement
{
	DWORD	ModelID;
	float	Width;
	float	Height;
	float	X;
	float	Y;
	float	MaxX;
	float	MaxY;
	DWORD	EventTick;
	bool	OnClick;
	bool	OnShow;
	BYTE	Attribute;
	long	OpenedValue;
	BYTE	Speed;
	char	StatValue[20];
	bool	ByClose;
	bool	FirstLoad;
	//int		Type;
	float  curX;
	float	curY;
	bool	Hover;
	void Open()
	{
		this->OnShow = true; pSetCursorFocus = true;
		this->ByClose = false;
	};

	void Open(int Value, int Speed)
	{
		this->OnShow = true; pSetCursorFocus = true;
		this->OpenedValue = Value;
		this->Speed = Speed;
		this->ByClose = false;
		this->FirstLoad = true;
	};

	void Close()
	{
		this->OnShow = false;
		pSetCursorFocus = false;
		this->ByClose = false;
	};

	void Close(int Value, int Speed)
	{
		this->OnShow = false; pSetCursorFocus = false;
		this->OpenedValue = Value;
		this->Speed = Speed;
		this->ByClose = false;
	}

	void CloseAnimated(int Speed)
	{
		pSetCursorFocus = false;
		this->Speed = Speed;
		this->ByClose = true;
	}

	bool Check()
	{
		return this->OnShow;
	}
};
struct InterfaceObject
{
	DWORD	ModelID;
	float	Width;
	float	Height;
	float	X;
	float	Y;
	float	MaxX;
	float	MaxY;
	DWORD	EventTick;
	bool	OnClick;
	bool	OnShow;
	DWORD	Attribute;
	long	OpenedValue;
	BYTE	Speed;
	char	StatValue[20];
	bool	ByClose;
	bool	FirstLoad;
	//int		Type;

	void Open()
	{
		this->OnShow = true; pSetCursorFocus = true;
		this->ByClose = false;
	};

	void Open(int Value, int Speed)
	{
		this->OnShow = true; pSetCursorFocus = true;
		this->OpenedValue = Value;
		this->Speed = Speed;
		this->ByClose = false;
		this->FirstLoad = true;
	};

	void Close()
	{
		this->OnShow = false;
		pSetCursorFocus = false;
		this->ByClose = false;
	};

	void Close(int Value, int Speed)
	{
		this->OnShow = false; pSetCursorFocus = false;
		this->OpenedValue = Value;
		this->Speed = Speed;
		this->ByClose = false;
	}

	void CloseAnimated(int Speed)
	{
		pSetCursorFocus = false;
		this->Speed = Speed;
		this->ByClose = true;
	}

	bool Check()
	{
		return this->OnShow;
	}
};

enum ObjWindowsEx
{
	exWinNews = 1,
	exWinReset = 2,
	exWinGrandReset = 3,
	exWinRanking = 4,
	exWinDonate = 5,
	exWinPremium = 6,
	exWinMiniMenu = 7,
	exWinSettings = 8,
	exWinPTSearchMaster = 9,
	exWinPTSearchUser = 10,
	exWinPersonalSearch = 12,
	exWinPersonalPrice = 13,
	exWinNPCBuffer,
	exWinSmithy,
	exWinSmithyCheck,
	exWinCheckOffAfk,
	exWinMarriage,
	exWinAddPoints,
	exWinAddResetPoint,
	exWinCustomMenu,
	exWinCustomMenuChangeClass,
	exWinDungeonSiege,
	exWinTeamVsTeam,
	exWinTeamVsTeamStatistic,
	exWinAchievements,
	exWinAchievementsPower,
	exWinTeleport,
	exWinTeleportEvo,
	exWinResetRage,
	exWinDonateCheck,
	exWinPKClear,
	exWinAccWarning,
	exWinAccMenu,
	exWinAccOption,
	exWinAccPC,
	exWinAccMessage,
	exWinAccNumber,
	exWinReferralMenu,
	exWinReferralSystem,
	exWinReferralSystem2,
	exWinQuest,
	exWinLottery,
	exWinItemMarket,
	exWinItemMarket2,
	exWinMenuV3,
	exWinStatsAdvance,

	exWinItemMarketPrice,

};
enum ObjWindowsEx_2
{
	/*exWinItemMarket,
	exWinItemMarketPrice,*/
};
// ----------------------------------------------------------------------------------------------

//tue add Windows Quest
void NewModelRender3D(float x, float y, float Width, float Height, int ItemID, int Level = 0, int Excl = 0, int Anc = 0, bool OnMouse = 0);
//=========================================
#if(TINHNANG_NEW == 1)
struct BUY_TINH_NANG_REQ
{
	PSBMSG_HEAD h;
	int			Number;
};

struct PMSG_TINHNANG_UPD
{
	PSBMSG_HEAD	h;
	int CommandResetPoint_WCoinC;
	int CommandResetMaster_WCoinC;
};
#endif

#if(TINHNANG_NEW == 11)
struct BUY_TINH_NANG_REQ
{
	PSBMSG_HEAD h;
	int			Number;
};

struct PMSG_TINHNANG_UPD
{
	PSBMSG_HEAD	h;
	int CommandResetPoint_WCoinC;
	int CommandResetMaster_WCoinC;
};
#endif

class Interface
{
	public:
		//tue add Chien Truong Co
#if(CHIEN_TRUONG_CO)
		void		DrawChienTruongCo();
		void		DrawTimeCTC();
#endif
		// //--------------------------------------------
		//tue add Leo Thap //----------------------------
#if(LEOTHAP == 1)
// Leo thap
		void		DrawLeoThap();
		bool		EventLeoThap_Main(DWORD Event);
		bool		EventLeoThap_Close(DWORD Event);
		bool		EventLeoThap_All(DWORD Event);
#endif
		// ----------------------------------------------
		//tue NewsSystem //======================
		static void __fastcall muGetWindowSize(int* vec);
		static void __fastcall muSetWindowSize(int w, int h);
		static void muDrawImage(int Id, float x, float y, float w, float h, DWORD unk1, DWORD unk2, float unk3, float unk4, DWORD unk5, DWORD unk6, DWORD unk7);
		static void __fastcall muGetMousePos(int* vec);
		//=======================================

#if(BOSS_GUILD == 1)
		void		DrawBossGuildWindow();
		void		DrawBossGuildMap();
#endif
#if WINDOWS_QUEST
		void        DrawText603(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...);
#endif

	static void LoadImages();
	static int		LoadImg(char * Folder, DWORD ID);
	static void DrawItem2(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse);
	void		LoadImages2(char * Folder, int Code, int Arg3, int Arg4, int Arg5);
	static void LoadModels();
	static void Work();
	int ConfirmSlot;
	float PetY;
	float PetX;
	int validar;
	DWORD  ClickTime;
	InterfaceElement Data[MAX_OBJECT];
	void RenderObjectSystem();
	void DrawMenu();
	bool EventDrawMenu_Open(DWORD Event);
	void OpenMenuWindow() { this->Data[eMenu_MAIN].OnShow = true; };
	void CloseMenuWindow() {this->Data[eMenu_MAIN].OnShow = false; };
	bool CheckMenuWindow() { return this->Data[eMenu_MAIN].OnShow; };

	bool EventDrawCTCMINI_Close(DWORD Event);
	void DrawMenuOpen();

	bool SPKEventClick(DWORD Event);
	bool EventDrawMenu_Close(DWORD Event);


	void CloseEventTimeWindow() { this->Data[eEventTimePANEL_MAIN].OnShow = false; }
	void CloseERankWindow() { this->Data[eRankPANEL_MAIN].OnShow = false; }
	void CloseECommandWindow() { this->Data[eCommand_MAIN].OnShow = false; }
	
	void CloseJewelBankWindow() { this->Data[eJewelBank_MAIN].OnShow = false; };
	void CloseRankingWindow() { this->Data[eMAIN_RANKING].OnShow = false; };
	void DrawConfirmOpen();
	bool EventConfirm_OK(DWORD Event);
	bool EventConfirm_CANCEL(DWORD Event);
	bool SPK_ResetAuto(DWORD Event);
	bool SPK_Camera3D(DWORD Event);
	bool SPK_RsCamera3D(DWORD Event);
	bool SPK_OpenBoxAtm(DWORD Event);
	bool SPK_OpenBoxBSK(DWORD Event);
	bool SPK_OpenBoxCfg(DWORD Event);
	bool SPK_ItemBlock(DWORD Event);
	///////////////////////////tue add
	bool SPK_BuffAuto(DWORD Event);
	bool SPK_Pklock(DWORD Event);
	bool SPK_BomMauAuto(DWORD Event);
	bool MuTue_AchievementEvent(DWORD Event);
	bool MuTue_ChoTroiBnt(DWORD Event);
	//tue add close button ranking
	bool SPK_Ranking_Close(DWORD Event);
//-- Funtions
	void WindowsKG();
	void BindObject(short ObjectID, DWORD ModelID, float Width, float Height, float X, float Y);
	void DrawGUI(short ObjectID, float PosX, float PosY);
	void DrawGUI2(short ObjectID, float PosX, float PosY);
	void DrawGU1(short ObjectID, float PosX, float PosY);
	void DrawGUI3(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY);
	void DrawTimeUI();
	int DrawFormat(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...);
	int SPKText(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...);
	void DrawIMG(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY);
	void ResetDrawIMG(short ObjectID);
	int DrawMessage(int Mode, LPCSTR Text, ...);
	void DrawItem(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse);

	void DrawWindow(int ObjMain, int ObjTitle, int ObjFrame, int ObjFooter, int Repeat, float X, float Y, char* Text);
	bool CheckWindow(int WindowID);
	int CloseWindow(int WindowID);
	int OpenWindow(int WindowID);
	bool IsWorkZone2(float X, float Y, float MaxX, float MaxY);
	bool IsWorkZone(short ObjectID);
	bool IsWorkZone(float X, float Y, float MaxX, float MaxY);

	bool IsWorkZone1(float, float, float, float);
	//Tue add Function from Fox 13
	bool		IsWorkZone1_2(float X, float Y, float MaxX, float MaxY);
	bool		IsWorkZone3(short ObjectID);
	bool		IsWorkZone5(float X, float Y, float MaxX, float MaxY);
	bool		IsWorkZone2(float X, float Y, float MaxX, float MaxY, bool a5);
	//---------------------------
	int DrawToolTip(int X, int Y, LPCSTR Text, ...);
	float DrawRepeatGUI(short MonsterID, float X, float Y, int Count);
	float DrawRepeatGUIScale(short MonsterID, float X, float Y,float ScaleX, float ScaleY, int Count);
	void DrawColoredGUI(short ObjectID, float X, float Y, DWORD Color);
	void DrawButton(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY);
	void DrawButtonRender(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY);

	void CloseCustomWindow();
	//Mini Map
	//void DrawMiniMap();
	void DrawMiniMapTron();
	bool MiniMapCheck();
	bool CheckMap();
	void SwitchMiniMap();
	void SwitchHideDanhHieu();
	void SwitchAntiLag1();
	void SwitchAntiLag2();
	int  AntiLag1;
	int  AntiLag2;
	void DrawInterfaceCustom();
	void DrawInterfaceS2Menu();
	void DrawInterfaceDragonLS3();
	void DrawInterfaceDragonRS3();
	void EventNewInterface_All(DWORD Event);
	void DrawCoord();
	bool WindowEx[MAX_WINDOW_EX];
	bool CheckWindowEx(int WindowID);
	void DrawBarForm(float PosX,float PosY,float Width,float Height,GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha);
	//--
	void OpenConfig(int type);
	void SwitchCamera();
	void SwitchChatExpand();
	void CameraInit();
	bool Button(DWORD Event, int WinID, int ButtonID, bool Type);
	bool		ButtonEx(DWORD Event, int ButtonID, bool Type);
	static void DrawZenAndRud(int a1, int a2, int a3, int a4);
	BOOL        is_auto;
	BOOL        is_autotron;
	void Interface::DrawAnimatedGUI(short ObjectID, float PosX, float PosY);

	//tue add Cho Troi //----------------------------
#if(TINHNANG_NEW == 1)
	void BUY_TINH_NANG_GAME(int Number);
	void GetInfoTinhNang(PMSG_TINHNANG_UPD* aRecv);
	int m_CommandResetPoint_WCoinC;
	int m_CommandResetMaster_WCoinC;
#endif
	void		DrawCharacterWindow();
#if(DEV_PLAYERSHOP)
	void		DrawColorGUI(int MainID, int X, int Y, int Width, int Height, DWORD Color);
	void		DrawButtonBig(int ObjID, bool bActive, float fX, float fY, char* Text);
	void		DrawButtonMini(int id, int X, int Y, int res, char* Text);
	void		DrawCheckLineEx(bool Switch, int Point, int Check, int Line, float X, float Y, int Color, char* Text);
	void		PartUPandDNEx(int Point, int PageUp, int PageDn, int Line, float X, float Y, int Color, int Number, char* Text);
	bool		ButtonExR(DWORD Event, int ButtonID, bool Type);
	void		DrawItem1(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse);
	//static void DrawItemToolTipText(void* item, int x, int y);
	void		KeyBoxEvent(DWORD Event, char* kText, int MaxText);
	//void		DrawWindow(int ObjMain, int ObjTitle, int ObjFrame, int ObjFooter, int Repeat, float X, float Y, char* Text);
	void		DrawGUIY(short ObjectID, float PosX, float PosY, int Type);

	void		OpenWindowEx(int WindowID);
	void		CloseWindowEx(int WindowID);
#endif
	//tue add Cho Troi
#if(DEV_PLAYERSHOP)
	bool		EventCharacterWindow_ChoTroi(DWORD Event);
#endif
	void		DrawMiniBar(float X, float Y, int Count);
	void		DrawSizeGUI(short ObjectID, float Width, float High, float PosX, float PosY, float SizeW, float SizeH);
	///////////////////////////
	// //--------------------------------------------
	// 

	//tue add News
	void		OpenNewsWindow() { 
		//debug 
		pDrawMessage("OpenNewsWindow", 1);
		char IsValue[255];
		ZeroMemory(IsValue, sizeof(IsValue));
		wsprintf(IsValue, "gProtect.m_MainInfo.EnableNoticeSystem ==  %d", gProtect.m_MainInfo.EnableNoticeSystem);
		pDrawMessage(IsValue, 1);
		ZeroMemory(IsValue, sizeof(IsValue));
		wsprintf(IsValue, "gProtect.m_MainInfo.CustomNewsEnable ==  %d", gProtect.m_MainInfo.CustomNewsEnable);
		pDrawMessage(IsValue, 1);
		//-----------
		this->Data[eNEWS_MAIN].OnShow = true; pSetCursorFocus = true; 
	};
	void		CloseNewsWindow() { this->Data[eNEWS_MAIN].OnShow = false; pSetCursorFocus = false; };
	bool		CheckNewsWindow() { return this->Data[eNEWS_MAIN].OnShow; };
	void		DrawNewsWindow();
	bool		EventNewsWindow_Main(DWORD Event);
	bool		EventNewsWindow_Close(DWORD Event);
	bool		EventNewsWindow_Back(DWORD Event);
	bool		EventDrawMenu_NEW_BOARD(DWORD Event);
	bool		IsWorkZone1(short ObjectID);
	float		GetResizeX(short ObjectID);
	//================================================================================================
	//tue add //////////
	void		DrawItemToolTipText(void* item, int x, int y);
	void		DrawText(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...);
	void		TextDraw(int PosX, int PosY, int Width, int Arg5, int Color, int Arg7, int Align, HGDIOBJ Font, LPCTSTR Format, ...);
#if SKIN
	void		SetCursorFocus();
#endif

	//=========================
	//add facebook Zalo
	//tue add
	void DrawShowIcon();
	int TimeInterface;
	//---------------------------

	public:
		Lua m_Lua;
		bool interfaceLock;

private:
	LuaInterface m_LuaInterface;
	LuaGlobal m_LuaGlobal;
	CLuaCharacter m_LuaCharacter;
	CLuaUser m_LuaUser;
	LuaLoadImage m_LoadImage;

};
extern Interface gInterface;



