#include "stdafx.h"
#include <Windows.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <string>
#include "SPK_ItemLocker.h"
#include "Common.h"
#include "CustomCommandInfo.h"
#include "SPK_DungLuyen.h"
#include "CustomEventTime.h"
#include "Interface.h"
#include "Import.h"
#include "SPK_DameRender.h"
#include "CSCharacterS13.h"
#include "TMemory.h"
#include "Defines.h"
#include "SPK_PKSystem.h"
#include "OffTrade.h"
#include "Protect.h"
#include "Protocol.h"
#include "PrintPlayer.h"
#include "User.h"
#include "SPK_Harmony.h"
#include "Util.h"
#include "Offset.h"
#include "CustomCloak.h"
#include "ChatExpanded.h"
#include "Camera.h"
#include "TrayModeNew.h"
#include "Controller.h"
#include "postInterface.h"
#include "InterEx.h"
#include "Central.h"
#include "CustomFont.h"
#include "CustomEventTime.h"
#include "WindowsStruct.h"
#include "CMacroUIEx.h"
#include "PartySearchSettings.h"
#include "PartySearch.h"
#include "Config.h"
#include "time.h"
#include "CustomLuckySpin.h"
#include "CustomJewelBank.h"
#include "Ranking.h"
#include "SPK_ResetChange.h"
#include "Bytes.h"
#include "MuHelper.h"
#include "MessHacking.h"
#include "GuildUpgrade.h"
#include "CustomRankUser.h"
#include "Item.h"
#include "CB_ArenaPvP.h"
#if CHAOS_RATE_FIX
#include "ChaosMachine.h"
#endif
#include "SPK_CharacterList.h"
#include "SPK_DrawBoxAtm.h"
#include "SPK_Invasions.h"
#include "ThueFlag.h"
#include "SPK_ToolKit.h"
#include "SPK_MobileAvt.h"
#include "SPK_CongHuongV2.h"
#include "SPK_ThanMa.h"
#include "SPK_CtcMini.h"
#include "SPK_CongPoint.h"
#include "SPK_ItemTrader.h"
#include "SPK_Relife.h"
#include "SPK_MocNapNew.H"
#include "SPK_DrawFPS.h"
#include "SPK_HonHoan.h"
#include "SPK_DanhHieu.h"
#include "SPK_QuanHam.h"
#include "SPK_TuChan.h"
#include "SPK_NewVip.h"
#include "SPK_ChangePass.h"
#include "SPK_DameBoss.h"
#if NEWXSHOP
#include "SPK_xShop.h"
#include "InterfaceElemental.h"
#endif
#include "SPK_FixSolution.h"
#include "SPK_InterSS2.h"
#include "NewsBoard.h"
#include "EmojiSystem.h"
//add Notice Select Server , Tue
#include "Notice.h"
//----------------------------------
//add Daily Reward , Tue
#include "DailyReward.h"
#include "WindowsQuest.h"
#include "LeoThap.h"
#include "PrintPlayer.h"
#include "Achievements.h"
#include "ChoTroi.h"
#include "NewsSystem.h"
#include "Extras.h"

#include "ViewCharItem.h"

using namespace std;
Interface gInterface;

void Interface::DrawAnimatedGUI(short ObjectID, float PosX, float PosY)
{
	this->Data[ObjectID].X = PosX;
	this->Data[ObjectID].Y = PosY;
	this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;
	this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	// ----
	pDrawGUI(this->Data[ObjectID].ModelID, PosX, PosY,
		this->Data[ObjectID].Width, this->Data[ObjectID].Height);
}
void Interface::RenderObjectSystem()
{	
	
#if WINDOWS_QUEST
	gWinQuestSystem.BindImages();
#endif
	gAchievements.BindImages();
	gRanking.BingImg();

	gFpsView.RenderObjectFps();
	#if RELIFE
	G_SpkRelife.BingRelife();
	#endif
	#if(HT_THUE_FLAG)
	ThueFlag.Bind();
#	endif	
	#if(NOTICE_PKSYSTEM)
	gPKSys.m_DataNoticePK.clear();
	#endif
	#if BXHDAME
	gDmgBoss.DAMECLEAR();
	#endif
	gTaiKhoan.BinObeject();
	gPartySearch.loadBind();
	InitEncDec();

	#if ADD_POINT
	gAddPoint.BingObjectRenderAddPoint();
	#endif
	//tue add Cho Troi//-------------
#if(DEV_PLAYERSHOP == 1)
	this->BindObject(CHOTROI_CHARACTER, 31461, 35, 14, -1, -1);  // 31461
#endif
	// //////////////////////////////
	// tue add Ranking New
	this->BindObject(SPK_Ranking_Main, 0x7A5A, 445, 364, 205, -1);
	this->BindObject(SPK_Ranking_BtnClose, 0x7EC5, 36, 29, -1, -1);
	//--------------------- 
	//tue add Leo Thap //------------------------------------------
		///leothap
#if(LEOTHAP == 1)
	// Leo thap
	this->BindObject(eLEOTHAP_MAIN, 0x7A5A, 222, 303, -1, -1);
	this->BindObject(eLEOTHAP_TITLE, 0x7A63, 230, 67, -1, -1);
	this->BindObject(eLEOTHAP_FRAME, 0x7A58, 230, 15, -1, -1);
	this->BindObject(eLEOTHAP_FOOTER, 0x7A59, 230, 50, -1, -1);
	this->BindObject(eLEOTHAP_DIV, 0x7A62, 223, 21, -1, -1);
	this->BindObject(eLEOTHAP_CLOSE, 0x7EC5, 36, 29, -1, -1);
	this->BindObject(eLEOTHAP_POINT, 0x7B68, 10, 10, -1, -1);
	this->BindObject(eLEOTHAP_BUTTON_GATE1, 0x7A5B, 54, 30, -1, -1);
	this->BindObject(eLEOTHAP_BUTTON_GATE2, 0x7A5B, 54, 30, -1, -1);
	this->BindObject(eLEOTHAP_BUTTON_GATE3, 0x7A5B, 54, 30, -1, -1);
	this->BindObject(eLEOTHAP_BUTTON_GATE4, 0x7A5B, 54, 30, -1, -1);
	this->BindObject(eLEOTHAP_BUTTON_GATE5, 0x7A5B, 54, 30, -1, -1);
#endif
	//-------------------------------------------------------------


	this->BindObject(FormPassLock, 0x7AA3, 170, 21, -1, -1);
	this->BindObject(CTCMINI_MAIN,		0x7A5A, 222, 260, 205, -1);
	this->BindObject(CTCMINI_TITLE,		0x7A63, 230, 67, -1, -1);
	this->BindObject(CTCMINI_FRAME,		0x7A58, 230, 15, -1, -1);
	this->BindObject(CTCMINI_FOOTER,	0x7A59, 230, 50, -1, -1);
	this->BindObject(CTCMINI_DIV,		0x7A62, 223, 21, -1, -1);
	this->BindObject(CTCMINI_CLOSE,		0x7EC5, 36, 29, -1, -1);

	this->BindObject(TMC_MAIN,			0x7A5A, 222, 230, 205, -1);
	this->BindObject(TMC_TITLE,			0x7A63, 230, 67, -1, -1);
	this->BindObject(TMC_FRAME,			0x7A58, 230, 15, -1, -1);
	this->BindObject(TMC_FOOTER,		0x7A59, 230, 50, -1, -1);

	#if (RESETCHANGE)
	this->BindObject(eRESETCHANGE, 0x7A5A, 222, 303, -1, -1);
	this->BindObject(eBOTON1, 0x7E54, 52, 25, -1, -1);
	this->BindObject(eBOTON2, 0x7E54, 52, 25, -1, -1);
	this->BindObject(eBOTON3, 0x7E54, 52, 25, -1, -1);
	this->BindObject(eBOTON4, 0x7E54, 52, 25, -1, -1);
	this->BindObject(eBOTON5, 0x7E54, 52, 25, -1, -1);
	#endif
	//Jewel Bank
	this->BindObject(eJewelBank_MAIN	, 0x7A5A, 222, 300, -1, -1);
	this->BindObject(eJewelBank_TITLE	, 0x7A63, 230, 67, -1, -1);
	this->BindObject(eJewelBank_FRAME	, 0x7A58, 230, 15, -1, -1);
	this->BindObject(eJewelBank_FOOTER	, 0x7A59, 230, 50, -1, -1);
	this->BindObject(eJewelBank_CLOSE	, 0x7EC5, 36, 29, -1, -1);
	this->BindObject(eJewelBank_NEXT	, BTN_PREV_NEW, 20, 22, -1, -1);
	this->BindObject(eJewelBank_PREV	, BTN_NEX_NEW, 20, 22, -1, -1);
	
	this->BindObject(RankingBtnNext, BTN_PREV_NEW, 20, 22, -1, -1);
	this->BindObject(RankingBtnPrev, BTN_NEX_NEW, 20, 22, -1, -1);

	this->BindObject(eWindowMocNapClose, 0x7EC5, 36, 29, -1, -1);

	for (int i = 0; i < 150; i++)
	{
		this->BindObject(eJewelBank_WITHDRAW + i, 31743, 16, 16, -1, -1);
	}
		
	this->BindObject(eJewelBank_Count, 0x17919, 32, 16, -1, -1);

	#if(VONGQUAY_NEW)
	this->BindObject(eLuckySpin, 31461, 640, 419, -1, -1);  // 31461
	this->BindObject(eLuckySpinRoll, 0x7E54, 52, 25, -1, -1);
	this->BindObject(eLuckySpinClose, 0x7EC5, 36, 29, -1, -1);
	#endif

	this->BindObject(eMenu_MAIN,    0x7A5A, 222, 377, 205, -1);
	this->BindObject(eMenu_TITLE,	0x7A63, 230, 67, -1, -1);
	this->BindObject(eMenu_FRAME,	0x7A58, 230, 15, -1, -1);
	this->BindObject(eMenu_FOOTER,	0x7A59, 230, 50, -1, -1);
	this->BindObject(eMenu_DIV,		0x7A62, 223, 21, -1, -1);
	this->BindObject(eMenu_CLOSE,   0x7EC5, 36,  29, -1, -1);
	this->BindObject(SPK_ITEM_BLOCK,  0xC942, 13, 13, -1, -1);
	this->BindObject(eCustomShop_CLOSE,   0x7EC5, 36,  29, -1, -1);
	//add News, Tue
	this->BindObject(eMenu_NEW_BOARD, 71545, 65, 26, -1, -1);
	this->BindObject(eNEWS_MAIN, 0x7A5A, 222, 303, -1, -1);
	this->BindObject(eNEWS_TITLE, 0x7A63, 230, 67, -1, -1);
	this->BindObject(eNEWS_FRAME, 0x7A58, 230, 15, -1, -1);
	this->BindObject(eNEWS_FOOTER, 0x7A59, 230, 50, -1, -1);
	this->BindObject(eNEWS_DIV, 0x7A62, 223, 21, -1, -1);
	this->BindObject(eNEWS_INFOBG, 0x787D, 170, 21, -1, -1);
	this->BindObject(eNEWS_CLOSE, 0x7EC5, 36, 29, -1, -1);
	this->BindObject(eNEWS_BACK, 0x7A5E, 128, 29, -1, -1);
	//================
	// add Gift Code, Tue
	//this->BindObject(eGiftCode_Main, 71545, 65, 26, -1, -1);
	//this->BindObject(eGiftCode_Main, 0x7A5A, 222, 303, -1, -1);
	this->BindObject(eGiftCode_Main, 71545, 65, 26, -1, -1);
	this->BindObject(eGiftCode_Main, 0x7906, 14, 13, -1, -1);
	// ////////////////////////////
	//add Notice Select Server, Tue
	//this->BindObject(eNotice_MAIN, 71545, 65, 26, -1, -1);
	this->BindObject(eNotice_MAIN, 0x7A5A, 222, 303, -1, -1);
	this->BindObject(eNotice_TITLE, 0x7A63, 230, 67, -1, -1);
	this->BindObject(eNotice_FRAME, 0x7A58, 230, 15, -1, -1);
	this->BindObject(eNotice_FOOTER, 0x7A59, 230, 50, -1, -1);
	this->BindObject(eNotice_DIV, 0x7A62, 223, 21, -1, -1);
	this->BindObject(eNotice_CLOSE, 0x7EC5, 36, 29, -1, -1);
	this->BindObject(ePrevNotice, BTN_PREV_NEW, 20, 22, -1, -1);
	this->BindObject(eNextNotice, BTN_NEX_NEW, 20, 22, -1, -1);
	//================
	for (int i = 0; i < ButtonMenuSpk; ++i) 
	{
		this->BindObject(eMenu_OPT1 + i, 0x7A5E, 108, 29.5f, -1, -1);
	}

	this->BindObject(SPK_MAIN_ATM	, 0xC942, 15, 15, -1, -1);
	this->BindObject(SPK_MAIN_ARESET, 0xC942, 15, 15, -1, -1);
	this->BindObject(SPK_MAIN_RSCAM,  0xC942, 15, 15, -1, -1);
	this->BindObject(SPK_MAIN_ZMCAM,  0xC942, 15, 15, -1, -1);
	this->BindObject(SPK_MAIN_BOXSK,  0xC942, 15, 13, -1, -1);
	this->BindObject(SPK_PK_LOCK, 0xC942, 13, 13, -1, -1);
	this->BindObject(SPK_AUTO_HP, 0xC942, 13, 13, -1, -1);
	this->BindObject(SPK_AUTO_BF, 0xC942, 13, 13, -1, -1);
	//tue add Button Event Click
	this->BindObject(MUTUE_ACHIEVEMENTS_CLICK, 0xC942, 13, 13, -1, -1);
	this->BindObject(MUTUE_CHOTROIBNT, 0xC942, 25, 25, -1, -1);
	//tue add Button Event Click///////////

	for (int i = 0; i < MAX_EVENTTIME; ++i) //Button Move EventTime
	{
		this->BindObject(SPK_MOVE_EVENT + i, 0x7906, 16, 12, -1, -1);
	}

	//this->BindObject(eTIME, 30847, 106, 22, -10, 359);
	this->BindObject(eTIME, 0x7903, 106, 22, -10, 359);

	//--
	this->BindObject(eMAIN_RANKING, 0x7A5A, 445, 364, 205, -1);
	this->BindObject(eSAMPLEBUTTON, 0x7903, 25, 40, -1, -1);
	this->BindObject(eSAMPLEBUTTON2, 0x7904, 25, 40, -1, -1);

	this->BindObject(eCommand_MAIN, 0x7A5A, 222, 300, 205, -1);
	this->BindObject(eCONFIRM_MAIN, 0x7A5A, 222, 120, 205, -1);
	this->BindObject(eCONFIRM_TITLE, 0x7A63, 230, 67, -1, -1);
	this->BindObject(eCONFIRM_FRAME, 0x7A58, 230, 15, -1, -1);
	this->BindObject(eCONFIRM_FOOTER, 0x7A59, 230, 50, -1, -1);
	this->BindObject(eCONFIRM_DIV, 0x7A62, 223, 21, -1, -1);
	this->BindObject(eCONFIRM_BTN_OK, 0x7A5B, 54, 30, -1, -1);
	this->BindObject(eCONFIRM_BTN_CANCEL, 0x7A5C, 54, 30, -1, -1);
	//Custom Store
	this->BindObject(eOFFTRADE_JoB, 0x7908, 40, 19, -1, -1);
	this->BindObject(eOFFTRADE_JoS, 0x7908, 40, 19, -1, -1);
	this->BindObject(eOFFTRADE_JoC, 0x7908, 40, 19, -1, -1);
	this->BindObject(eOFFTRADE_WCC, 0x7908, 40, 19, -1, -1);
	this->BindObject(eOFFTRADE_WCP, 0x7908, 40, 19, -1, -1);
	this->BindObject(eOFFTRADE_WCG, 0x7908, 40, 19, -1, -1);
	this->BindObject(eOFFTRADE_OPEN, 0x7BFD, 108, 30, -1, -1);
	this->BindObject(eSTORE_CLOSE, 0x7BFD, 108, 30, -1, -1);
	this->BindObject(ePLAYER_POINT, 31460, 3, 3, -1, -1);
	this->BindObject(eNULL_MAP, 31461, 128, 128, -1, -1);
	
	this->BindObject(eCamera3DInit, 31659, 17, 18, -1, -1);
	this->BindObject(eCamera3DSwitch, 31659, 17, 18, -1, -1);
	this->Data[eTIME].OnShow = true;
	if(gProtect.m_MainInfo.CustomInterfaceType == 4)
	{
		this->BindObject(ButtonSettings, 51522, 19, 19, -1, -1);
		this->BindObject(ButtonStart, 51522, 19, 19, -1, -1);
		this->BindObject(ButtonStop, 51522, 19, 19, -1, -1);
	}
	else
	{
		this->BindObject(ButtonSettings, 31461, 16, 13.3, -1, -1);
		this->BindObject(ButtonStart, 31461, 16, 13.3, -1, -1);
		this->BindObject(ButtonStop, 31461, 16, 13.3, -1, -1);
	}
	this->BindObject(ButtonStartAttack, 31593, 15, 15, -15, -15);
	switch(gProtect.m_MainInfo.CustomInterfaceType)
	{
		case 0: 
		this->BindObject(eMenu, 31461, 19, 19, -1, -1);
		break;
		case 2:
		this->BindObject(eMenu, 0x7906, 14, 13, -1, -1);
		this->BindObject(MINIMAP_FRAME, 31608, 154, 162, -10, 359);
		this->BindObject(MINIMAP_TIME_FRAME, 31609, 134.0, 37.0, -10, 359);
		this->BindObject(MINIMAP_BUTTOM, 31617, 38.0f, 24.0f, -10, 569);
		this->BindObject(eDragonLeft, 2337, 108.0, 45.0, 0.0, 385);
		this->BindObject(eDragonRight, 2336, 108.0, 45.0, 532.0, 385);
		this->BindObject(eParty, iNewParty, 25, 25, 348, 449);
		this->BindObject(eCharacter, iNewCharacter, 25, 25, 379, 449);
		this->BindObject(eInventory, iNewInventory, 25, 25, 409, 449);
		this->BindObject(eFriend, iNewWinpush, 52, 18, 581, 432);
		this->BindObject(eFastMenu, iNewFastMenu, 53, 19, 5, 432);
		this->BindObject(eGuild, iNewGuild, 52, 18, 581, 454);

		this->BindObject(eZen, 0x17915, 113, 19, -1, -1);
		this->BindObject(eMainMenuSet, 0x17916, 160, 19, -1, -1);
		break;
		case 4:
		this->BindObject(eMenu, 31461, 19, 19, -1, -1);
		//Ex700
		this->BindObject(chatbackground, 51545, 300.0f, 128.0f, -10, 569);
		this->BindObject(eShop, 51522, 19.5f, 19.5f, -1, -1);
		this->BindObject(eCharacter, 51522, 19.5f, 19.5f, -1, -1);
		this->BindObject(eInventory, 51522, 19.5f, 19.5f, -1, -1);
		break;
		default:
		//this->BindObject(eMenu, BTN_MENU_OFFSET, 16, 13, -1, -1);
		break;
	}

	this->ClickTime = 0;

	SetRange((LPVOID)0x00842086, 5, ASM::NOP);
	SetRange((LPVOID)0x0084234F, 5, ASM::NOP);
	SetRange((LPVOID)0x008423C3, 5, ASM::NOP);
	SetOp((LPVOID)oLoadSomeForm_Call, this->LoadImages, ASM::CALL);
	SetOp((LPVOID)oDrawInterface_Call, this->Work, ASM::CALL);
	//tue add //
	SetCompleteHook(0xFF, 0x00633FFB, &this->LoadModels);
	/////////////


	#if CMUI_RENDER_ZEN
	SetRange((LPVOID)0x00835116, 5, ASM::NOP);
	SetOp((LPVOID)0x00835116, this->DrawZenAndRud, ASM::CALL);
	#endif
#if(DEV_PLAYERSHOP == 1)
	g_ChoTroi.Bind();  // nguyen nhan diss main cua Cho Troi
#endif
}
void Interface::LoadModels()
{
	pLoadModel(406, "Data\\Custom\\Bmd\\VIP1\\", "musign", -1);
	pLoadTexture(406, "Custom\\Bmd\\VIP1\\", 0x2901, 0x2600, 1);
	pLoadModel(407, "Data\\Custom\\Bmd\\VIP2\\", "musign", -1);
	pLoadTexture(407, "Custom\\Bmd\\VIP2\\", 0x2901, 0x2600, 1);
	pLoadModel(408, "Data\\Custom\\Bmd\\VIP3\\", "musign", -1);
	pLoadTexture(408, "Custom\\Bmd\\VIP3\\", 0x2901, 0x2600, 1);
	////tue add
	/*pLoadModel(10001, "Data\\Object1\\", "FlagRong", -1);
	pLoadTexture(10001, "Object1\\", 0x2901, 0x2600, 1);*/
	/*pLoadModel(10002, "Data\\Object55\\", "FlagRong", -1);
	pLoadTexture(10002, "Object55\\", 0x2901, 0x2600, 1);
	pLoadModel(10003, "Data\\Object65\\", "FlagRong", -1);
	pLoadTexture(10003, "Object65\\", 0x2901, 0x2600, 1);
	pLoadModel(10004, "Data\\Object92\\", "FlagRong", -1);
	pLoadTexture(10004, "Object92\\", 0x2901, 0x2600, 1);*/
	//------------------------------
	//tue add
	/*LoadItemModel(7780, "Item\\", "Flag100", -1);
	LoadItemTexture(7780, "Item\\", "Flag100", -1);*/
	pLoadModel(8880, "Data\\Item\\", "Flag100", -1);
	pLoadTexture(8880, "Item\\", 0x2901, 0x2600, 1);
	///
	pInitModelData2();
}

int Interface::LoadImg(char * Folder, DWORD ID)
{
	return pLoadImage(Folder, ID, GL_LINEAR, GL_CLAMP, 1, 0);
}


void LoadMapRender()
{
	//gCharList.ImgLoad(); // Tam OFF
	LoadBitmapA("WZEN\\MainBoard.tga", 0x1791E, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\MinRanking.tga", 0x1791F, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\Text_RankingBoard.tga", 0x17920, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\Text_EventBoard.tga", 0x17921, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\Status.tga", 0x17922, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\Text_DungLuyen.tga", 0x17923, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\SPK_Porcento.tga", 531126, 0x2601, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\Page_Porcento.tga", 0x1791A, 0x2601, 0x2901, 1, 0);
	LoadBitmapA("WZEN\\SPK_NumberWhite.tga", 31337, 9729, 10496, 1, 0);
	LoadBitmapA("WZEN\\SPK_NumberYello.tga",	BG_IMG_NUM2, GL_LINEAR, GL_CLAMP, 1, 0);
	//tueadd
	//pLoadImage("Local\\mutue-mini-season19.tga", 12359, 0x2601, 0x2901, 1, 0);
	pLoadImage("mu-tue.tga", 12359, 0x2601, 0x2901, 1, 0);
	//endadd

	pLoadImage("IGC\\IGCUI\\panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0);

}


void Interface::LoadImages()
{
	//tue add NewsSytem ///--------------------
	g_NewsSystem->LoadGraphics();
	///----------------------------------------
	// ////////////////////////
	//tue add Achievement Thanh tuu
	gAchievements.LoadImages();
	//------------------------------
	//tue add Rank User ------------------------
	pLoadImage("Custom\\Interface\\Rank01.tga", 0x7880, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank02.tga", 0x7881, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank03.tga", 0x7882, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank04.tga", 0x7883, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank05.tga", 0x7884, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank06.tga", 0x7885, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank07.tga", 0x7886, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank08.tga", 0x7887, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank09.tga", 0x7888, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank10.tga", 0x7889, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank11.tga", 0x7890, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank12.tga", 0x7891, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank13.tga", 0x7892, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank14.tga", 0x7893, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank15.tga", 0x7894, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank16.tga", 0x7895, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank17.tga", 0x7896, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank18.tga", 0x7897, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank19.tga", 0x7898, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank20.tga", 0x7899, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank21.tga", 0x7900, 0x2601, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Rank22.tga", 0x7901, 0x2601, GL_CLAMP, 1, 0);
	// //---------------------------------------
	//tue add Cho Troi
#if(DEV_PLAYERSHOP)
	g_ChoTroi.LoadIMG();
#endif
	//------------------------------
	LoadMapRender();
	gRanking.LoadImg();
	g_DamageRender.Load();
	#if(SPK_HONHOAN)
	gHonHoan.LoadImageHonHoan();
	#endif
	#if SPK_DANHHIEU
	gDanhHieu.LoadImageDanhHieu();
	#endif
	#if SPK_QUANHAM
	gQuanHam.LoadImageQuanHam();
	#endif
	#if SPK_TUCHAN
	gTuLuyen.LoadImageTuLuyen();
	#endif
	#if SPK_NEWVIP 
	gNewVip.LoadImageNewVip();
	#endif
	#if(SPK_STYLE == 1)
	mSpk.LoadImg();
	#endif
	LoadBitmapA("WZEN\\CheckBox.tga", 0x17919, GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\character_ex.tga", 0x1791C, 0x2601, 0x2901, 1, 0);
	//tue add Leo Thap //--------------------------------------
	pLoadImage("Custom\\Interface\\TimeLeoThap.tga", 81528, 0x2601, 0x2900, 1, 0); //leothap
	//---------------------------------------------------------
	//Tue add Icon Button Event Click
	pLoadImage("Custom\\MuTue\\ChoTroi.tga", 81529, 0x2601, 0x2900, 1, 0); //leothap
	//
	//add Zalo facebook
	pLoadImage("Custom\\Interface\\FaceBook.tga", 0x4043, GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\Zalo.tga", 0x4044, GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\timerserver-bar.tga", 0x4045, GL_LINEAR, GL_CLAMP, 1, 0);

	//Tue add Icon Button Event Click
	if(gProtect.m_MainInfo.CustomInterfaceType == 2)
	{
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\Item_Money.jpg", 0x17915, GL_LINEAR, GL_CLAMP, 1, 0);			//Zen
	}
	else
	{
		pLoadImage("WZEN\\iMoney.tga", 0x17915, GL_LINEAR, GL_REPEAT, 1, 0);
	}


    pLoadImage("WZEN\\Other\\SPK-logo.tga", 0x17905, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("WZEN\\Other\\ButtonA.tga", 0x17908, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("WZEN\\Other\\ButtonB.tga", 0x17909, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("WZEN\\Other\\CTC.tga", 0x17912, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("WZEN\\Other\\ATM.tga", 0x17918, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("WZEN\\Other\\MessSPK.tga", 0x1791B, GL_LINEAR, GL_REPEAT, 1, 0);
	LoadBitmapA("WZEN\\Text_CuongHoa.tga", 0x1792D, GL_LINEAR, 0x2901, 1, 0);
	pLoadImage("WZEN\\CTCMini\\CharPoint.tga"						, 32506  , GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\CTCMini\\OtherCharPoint.tga"				, 32507  , GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\CTCMini\\CTCMiniMap.tga"					, 32583  , GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\CTCMini\\UiCtc.tga"							, 32584  , GL_LINEAR, GL_CLAMP, 1, 0);	
	pLoadImage("WZEN\\CTCMini\\StartCTC.tga"						, 32585  , GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\CTCMini\\WinCTC.tga"						, 32586  , GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\CTCMini\\LoseCTC.tga"						, 32589  , GL_LINEAR, GL_CLAMP, 1, 0); 
	pLoadImage("WZEN\\CTCMini\\DialogCTC.tga"						, 32588  , GL_LINEAR, GL_CLAMP, 1, 0);
//	LoadBitmapA("WZEN\\MacroUI\\MacroUI_BBlock.tga",		151560, GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("WZEN\\Next.tga"	, 0x7903, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Previous.tga", 0x7904, 0x2601, 0x2901, 1, 0);
	
	//tue add //////////////////////////////////////////////////
	LoadBitmapA("WZen\\MacroUI\\MacroUI_Main.tga", 51550, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BSetup.tga", 51546, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BStart.tga", 51547, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_Stop.tga", 51548, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_Bar.jpg", 51549, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_Menu.tga", 51553, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BResetAuto.tga", 151554, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BDanhHieu.tga", 151555, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BReset.tga", 151556, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BCamera.tga", 151557, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BAtm.tga", 151558, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BInfo.tga", 151559, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\MacroUI_BBlock.tga", 151560, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\Btn_B_PkCount.tga", 0x1792E, GL_LINEAR, 0x2901, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\Btn_A_AutoHP.tga", 151561, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\MacroUI\\Btn_A_Buff.tga", 151562, GL_LINEAR, GL_CLAMP, 1, 0);

	//LoadBitmapA("WZen\\Nop\\none.tga", 31303, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31304, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31305, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31306, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31307, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZen\\Nop\\none.tga", 51522, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31294, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31295, GL_LINEAR, GL_CLAMP, 1, 0);
	//LoadBitmapA("WZen\\Nop\\none.tga", 31292, GL_LINEAR, GL_CLAMP, 1, 0);
	//tue add //////////////////////////////////////////////////

	//tue add Daily Gift System
	pLoadImage("Custom\\Desig\\dong.tga", 531020, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("Custom\\Desig\\mo.tga", 531021, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("Custom\\Desig\\giftboxnotice.tga", 531026, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("Custom\\Desig\\giftboxnoticefree.tga", 531027, GL_LINEAR, GL_REPEAT, 1, 0);
	////////////////////////////////
	//tue add Window Quest System
	//tue add Windows Quest =================
#if WINDOWS_QUEST
	gWinQuestSystem.ImageLoad();
#endif
	//--------------------------------
	//tue add Cho Troi
#if(DEV_PLAYERSHOP == 1)
	pLoadImage("Custom\\Interface\\itembackpanel.tga", ex_SMITHY_ITEM, 0x2601, 0x2900, 1, 0);
	pLoadImage("Custom\\Interface\\newui_cha_textbox03.tga", ex_TEXT_BOX3, 0x2601, 0x2900, 1, 0);
#endif
	#if(PARTYSEARCH==1)
	gInterface.LoadImg("WZEN\\PartySearch_Title.tga", 0x7E98);
	gInterface.LoadImg("WZEN\\Info_Block.tga", 0x7E99);
	#endif
	pLoadImage("WZEN\\mini_map_ui_party.tga", 61520, 0x2601, 0x2901, 1, 0); //esquina abajo derecha
	pLoadImage("WZEN\\Nop\\none.tga", 31461, 0x2601, 0x2900, 1, 0);
	//pLoadImage("WZen\\Nop\\none.tga", 31461, 0x2601, 0x2900, 1, 0);
	pLoadImage("WZEN\\BtnMoveM.tga", 0x7906, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Button.tga", 0x7908, 0x2601, 0x2900,1,0);
	pLoadImage("WZEN\\Maps\\PlayerPoint.jpg", 31460, 0x2600, 0x2900, 1, 0);
	pLoadImage("WZEN\\Maps\\edBtUcx_1.tga", 31463, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\edBtUcx_2.tga", 31464, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\BackGrMaps.tga", 31465, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\mini_map_ui_blacksmith.tga", 31466, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\mini_map_ui_Potion.tga", 31467, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\mini_map_ui_baul.tga", 31468, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\mini_map_ui_Que.tga", 31469, 0x2601, 0x2900, 1, 0); //-- Dungeon
	pLoadImage("WZEN\\Maps\\mini_map_ui_monsterred.tga", 31471, 0x2601, 0x2900, 1, 0); //-- Dungeon Red
	pLoadImage("WZEN\\Maps\\mini_map_ui_monsterblue.tga", 31472, 0x2601, 0x2900, 1, 0); //-- Dungeon Blue
	pLoadImage("WZEN\\Maps\\Frame.tga" , 50000, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Maps\\map_radar.tga", 61519, 0x2601, 0x2901, 1, 0);

	pLoadImage("WZEN\\ToolTips\\tooltip_bg01.tga", 61511, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg02.tga", 61512, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg03.tga", 61513, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg04.tga", 61514, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg06.tga", 61515, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg07.tga", 61516, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg08.tga", 61517, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\ToolTips\\tooltip_bg09.tga", 61518, 0x2601, 0x2901, 1, 0);

	pLoadImage("WZEN\\PopUp\\popupbg01.tga", 71511, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg02.tga", 71512, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg03.tga", 71513, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg04.tga", 71514, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg06.tga", 71515, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg07.tga", 71516, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg08.tga", 71517, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\PopUp\\popupbg09.tga", 71518, 0x2601, 0x2901, 1, 0);

	pLoadImage("WZEN\\popup_line_m.tga", 71519, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\popup_line_s.tga", 71520, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Render_buttom_1.tga", 71521, 0x2601, 0x2901, 1, 0); 
	pLoadImage("WZEN\\Render_buttom_2.tga", 71522, 0x2601, 0x2901, 1, 0); 
	pLoadImage("WZEN\\Render_buttom_3.tga", 71524, 0x2601, 0x2901, 1, 0); 
	pLoadImage("WZEN\\RenderBits_Sound.tga", 71523, 0x2601, 0x2901, 1, 0); 
	pLoadImage("WZEN\\newui_option_volume01.tga", 31596, 0x2601, 0x2901, 1, 0); 
	pLoadImage("WZEN\\newui_option_volume02.tga", 31597, 0x2601, 0x2901, 1, 0); 

	pLoadImage("WZEN\\Party\\newui_Party_Back.tga", 81520, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Party\\newui_Party_flag.tga", 81521, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Party\\newui_Party_HpBar.jpg", 81522, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Party\\newui_Party_ManaBar.jpg", 81523, 0x2601, 0x2901, 1, 0);
	pLoadImage("WZEN\\Party\\newui_Party_X.tga", 81524, 0x2601, 0x2901, 1, 0);

	LoadBitmapA("WZEN\\newui_SW_Minimap_Frame.tga", 31608, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZEN\\newui_SW_Time_Frame.tga", 31609, GL_LINEAR, GL_CLAMP, 1, 0);
	LoadBitmapA("WZEN\\newui_SW_MiniMap_Bt_clearness.jpg", 31617, GL_LINEAR, GL_CLAMP, 1, 0);
	//
	//tue add Notices
	pLoadImage("Custom\\Interface\\Notice.jpg", 0x9969, 0x2601, 0x2900, 1, 0);
	//add News, Tue
	pLoadImage("Custom\\Interface\\ButtonCharacterInfo.tga", 71545, GL_LINEAR, GL_CLAMP, 1, 0);
	pLoadImage("Custom\\Interface\\NewsBoard_Title.tga", 0x787D, 0x2601, 0x2900, 1, 0);
	pLoadImage("Custom\\Interface\\Info.tga", 0x7915, 0x2601, 0x2900, 1, 0);
	pLoadImage("Custom\\Interface\\Info2.tga", 0x7916, 0x2601, 0x2900, 1, 0);
	//=====================================
	//add Emoji Chat, Tue
	//gEmojis.LoadImages(); //> Agregar esto
	//-----------------------------
	switch(gProtect.m_MainInfo.CustomInterfaceType) 
	{
		case 0:
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BSetup.tga",		51546, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BStart.tga",		51547, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_Stop.tga",		51548, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_Menu.tga",		51553, GL_LINEAR, GL_CLAMP, 1, 0);
		//LoadBitmapA("WZEN\\MacroUI\\MacroUI_MenuNew.tga", BTN_MENU_OFFSET, GL_LINEAR, GL_CLAMP, 1, 0);
		break;
		case 2:
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_weapon(L).tga", 0x7A82, GL_LINEAR, GL_CLAMP, 1, 0);	//VuKhi 1
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_weapon(R).tga", 0x7A83, GL_LINEAR, GL_CLAMP, 1, 0);	//VuKhi 2
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_cap.tga", 0x7A7F, GL_LINEAR, GL_CLAMP, 1, 0);			//Mu
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_upper.tga", 0x7A84, GL_LINEAR, GL_CLAMP, 1, 0);		//Au
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_lower.tga", 0x7A86, GL_LINEAR, GL_CLAMP, 1, 0);		//Quan
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_gloves.tga", 0x7A85, GL_LINEAR, GL_CLAMP, 1, 0);		//Gang
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_boots.tga", 0x7A7E, GL_LINEAR, GL_CLAMP, 1, 0);		//Giay
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_wing.tga", 0x7A81, GL_LINEAR, GL_CLAMP, 1, 0);			//Wing Slot 7
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_fairy.tga", 0x7A80, GL_LINEAR, GL_CLAMP, 1, 0);		//SlotPet
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_necklace.tga", 0x7A88, GL_LINEAR, GL_CLAMP, 1, 0);		//Pen
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\newui_item_ring.tga", 0x7A87, GL_LINEAR, GL_CLAMP, 1, 0);			//Ring
		LoadBitmapA("WZEN\\InterfaceS2\\Inventory\\setitem.jpg", 0x17916, GL_LINEAR, GL_CLAMP, 1, 0);				//TopLine


		LoadBitmapA("WZEN\\MacroUI\\MacroUI_MenuNew.tga", BTN_MENU_OFFSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Item_Back01.tga", 61522, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\DragonRight.tga", 2336, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\DragonLeft.tga", 2337, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_left.jpg", 31292, GL_LINEAR, GL_CLAMP, 1, 0); //replace
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_SD.jpg", 31300, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_right.jpg", 31294, GL_LINEAR, GL_CLAMP, 1, 0); //replace
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_middle.jpg", 31293, GL_LINEAR, GL_CLAMP, 1, 0); //replace
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_Red.jpg", 0x7A42, GL_LINEAR, GL_CLAMP, 1, 0);//replace
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_Green.jpg", 0x7A41, GL_LINEAR, GL_CLAMP, 1, 0);//replace
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_Blue.jpg", 0x7A40, GL_LINEAR, GL_CLAMP, 1, 0);//replace
		LoadBitmapA("WZEN\\InterfaceS2\\Menu_AG.jpg", 31299, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Boton\\Menu_fastmenu.jpg", iNewFastMenu, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Boton\\Menu_Inventory.jpg", iNewInventory, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Boton\\Menu_Character.jpg", iNewCharacter, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Boton\\Menu_Party.jpg", iNewParty, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Boton\\Menu_friend.jpg", iNewWinpush, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Boton\\Menu_guild.jpg", iNewGuild, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\skillboxR.jpg", 0x700003, 0x2601, 0x2901, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_skill.jpg", 31308, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_skill2.jpg", 31309, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_skill3.jpg", 31311, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_command.jpg", 31310, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_non_skill.jpg", 31314, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_non_skill2.jpg", 31315, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_non_skill3.jpg", 31317, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_skillbox.jpg", 31312, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\newui_skillbox2.jpg", 31313, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu\\Stats.jpg", 31352, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu\\StatsDL.jpg", 51291, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu\\Stats2.jpg", 51292, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu\\Level_box.jpg", 35353, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Menu\\Level_button.jpg", 51290, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\chat\\nis_vframe.jpg", 51551, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\chat\\nis_rsframe.tga", 51552, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\chat\\nis_rsframe_up.jpg", 51553, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\chat\\nis_rsframe_m.jpg", 51554, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\chat\\nis_rsframe_down.jpg", 51555, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\chat\\nis_hframe.jpg", 31275, 9729, 10496, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Chat\\dialogue1.tga", 51530, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Chat\\dialogue2.tga", 51531, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterfaceS2\\Chat\\dialogue2_1.jpg", 51532, GL_LINEAR, GL_CLAMP, 1, 0);
		break;
		case 4:
		LoadBitmapA("WZEN\\InterSPK\\BACKGROUND.tga", BG_IMG_OFFSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\BLUE_MP_128.tga", MP_IMG_OFFSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\BLACK_MP_128.tga", MP_IMG_ENDSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\GREEN_HP_128.tga", HP_IMG_GRESET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\RED_HP_128.tga", HP_IMG_REDSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\BLACK_HP_128.tga", HP_IMG_ENDSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\HEADER_DRA_L.tga", BG_IMG_HDLSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\HEADER_DRA_R.tga", BG_IMG_HDRSET, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\Main_I5.jpg", 31299, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\Main_I4.jpg", 31300, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\newui_skillbox2.tga", 31313, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\newui_skillbox1.tga", 31312, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\Main_Skillbox.tga", 51500, GL_LINEAR, GL_CLAMP, 1, 0);

		LoadBitmapA("WZEN\\InterSPK\\Buttom_empty_small.tga", 61525, GL_LINEAR, GL_CLAMP, 1, 0);
		//LoadBitmapA("WZEN\\InterSPK\\newui_number1.tga", 6829, GL_LINEAR, GL_CLAMP, 1, 0); Number Slot Skill 1 2  34
		LoadBitmapA("WZEN\\InterSPK\\chat_bg01.tga", 61550, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\chat_bg02.tga", 61551, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\chat_bg03.tga", 61534, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\Chat_I5.tga", 61548, GL_LINEAR, GL_CLAMP, 1, 0);

		LoadBitmapA("WZEN\\InterSPK\\newui_chat_back.tga", 61549, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\Main_IE_Buttons.tga", 0x901, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\skill_render.tga", 61546, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\winPet_I1.tga", 61545, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\InterSPK\\item_pbtnbg.tga", 61547, GL_LINEAR, GL_CLAMP, 1, 0);

		LoadBitmapA("WZEN\\MacroUI\\MacroUI_Main.tga",		51550, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BSetup.tga",		51546, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BStart.tga",		51547, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_Stop.tga",		51548, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_Bar.jpg",		51549, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_Menu.tga",		51553, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BResetAuto.tga",	151554, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BDanhHieu.tga",	151555, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BReset.tga",		151556, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BCamera.tga",		151557, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BAtm.tga",		151558, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\MacroUI\\MacroUI_BInfo.tga",		151559, GL_LINEAR, GL_CLAMP, 1, 0);

		LoadBitmapA("WZEN\\Nop\\none.tga", 31303, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31304, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31305, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31306, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31307, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 51522, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31294, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31295, GL_LINEAR, GL_CLAMP, 1, 0);
		LoadBitmapA("WZEN\\Nop\\none.tga", 31292, GL_LINEAR, GL_CLAMP, 1, 0);
		break;
	}
	if( gProtect.m_MainInfo.DisableEffectRemake == 0 )
	{
		pLoadImage("Effect\\flare01.jpg", 52002, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\flareRed.jpg", 52230, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\JointLaser01.jpg", 52224, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\hikorora.jpg", 52379, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\flareBlue.jpg", 52229, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\bostar3_R.jpg", 32614, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\line_of_big_R.jpg", 32772, GL_LINEAR, GL_REPEAT, 1, 0);
		pLoadImage("Effect\\flare01.jpg", 42134, GL_LINEAR, GL_REPEAT, 1, 0);
	}
	//--
	if(gProtect.m_MainInfo.DisableCustomCloack == 0)
	{
		gCloak.LoadTexture();
	}
	
	//--
	#if(NOTICE_MES==1)
	pDrawMessage ( Notice_1, 0 );
	pDrawMessage ( Notice_2, 1 );
	#endif
	pLoadSomeForm();
}

void Interface::WindowsKG()
{	
	char interaltas[500];
	if (gInterface.validar == 0)
	{
		sprintf_s(interaltas, sizeof(interaltas), "%s - $%s", gProtect.m_MainInfo.WindowName, gToolKit.QNumberFormat(CoinAtm));
		SetWindowText(pGameWindow, interaltas);
	}
}

void Interface::BindObject(short MonsterID, DWORD ModelID, float Width, float Height, float X, float Y)
{
	this->Data[MonsterID].EventTick	= 0;
	this->Data[MonsterID].OnClick	= false;
	this->Data[MonsterID].OnShow	= false;
	this->Data[MonsterID].ModelID	= ModelID;
	this->Data[MonsterID].Width		= Width;
	this->Data[MonsterID].Height	= Height;
	this->Data[MonsterID].X			= X;
	this->Data[MonsterID].Y			= Y;
	this->Data[MonsterID].MaxX		= X + Width;
	this->Data[MonsterID].MaxY		= Y + Height;
	this->Data[MonsterID].Attribute	= 0;
}

void Interface::DrawGUI(short ObjectID, float PosX, float PosY)
{
	if( this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1 )
	{
		this->Data[ObjectID].X		= PosX;
		this->Data[ObjectID].Y		= PosY;
		this->Data[ObjectID].MaxX	= PosX + this->Data[ObjectID].Width;
		this->Data[ObjectID].MaxY	= PosY + this->Data[ObjectID].Height;
	}

	pDrawGUI(this->Data[ObjectID].ModelID, PosX, PosY,this->Data[ObjectID].Width, this->Data[ObjectID].Height);
}

void Interface::DrawGUI2(short ObjectID, float PosX, float PosY)
{
	this->Data[ObjectID].X		= PosX;
	this->Data[ObjectID].Y		= PosY;
	this->Data[ObjectID].MaxX	= PosX + this->Data[ObjectID].Width;
	this->Data[ObjectID].MaxY	= PosY + this->Data[ObjectID].Height;

	pDrawGUI(this->Data[ObjectID].ModelID, PosX, PosY,this->Data[ObjectID].Width, this->Data[ObjectID].Height);
}

void Interface::DrawGUI3(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY)
{
	this->Data[ObjectID].X		= PosX;
	this->Data[ObjectID].Y		= PosY;
	this->Data[ObjectID].MaxX	= PosX + this->Data[ObjectID].Width;
	this->Data[ObjectID].MaxY	= PosY + this->Data[ObjectID].Height;

	RenderBitmap(this->Data[ObjectID].ModelID, PosX, PosY,this->Data[ObjectID].Width, this->Data[ObjectID].Height,0,0,ScaleX,ScaleY,1,1,0);
}

void Interface::DrawIMG(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY)
{
	if( this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1 )
	{
		this->Data[ObjectID].X		= PosX;
		this->Data[ObjectID].Y		= PosY;
		this->Data[ObjectID].MaxX	= PosX + this->Data[ObjectID].Width;
		this->Data[ObjectID].MaxY	= PosY + this->Data[ObjectID].Height;
	}

	RenderBitmap(this->Data[ObjectID].ModelID, PosX, PosY,this->Data[ObjectID].Width, this->Data[ObjectID].Height,0,0,ScaleX,ScaleY,1,1,0);
}
void Interface::ResetDrawIMG(short ObjectID)
{
	if( this->Data[ObjectID].X != -1 || this->Data[ObjectID].Y != -1 )
	{
		this->Data[ObjectID].X		= -1;
		this->Data[ObjectID].Y		= -1;
		this->Data[ObjectID].MaxX	= -1;
		this->Data[ObjectID].MaxY	= -1;
	}
}
#include "MsgBox.h"
void Interface::Work()
{
	
	if ( pMapNumber == 0x49 || pMapNumber == 0x4B || pMapNumber == 79
		/*|| pMapNumber == 72 || pMapNumber == 0x4A
		|| pMapNumber == 0x00 || pMapNumber == 74 || pMapNumber == 73 || pMapNumber == 75  
		|| pMapNumber ==  68 || pMapNumber == 69 || pMapNumber == 70 || pMapNumber == 71
		|| pMapNumber == 76 || pMapNumber == 77 || pMapNumber == 78 || pMapNumber == 79
		|| pMapNumber == 80 || pMapNumber == 81 || pMapNumber == 82 || pMapNumber == 83
		|| pMapNumber == 84 || pMapNumber == 85 || pMapNumber == 86 || pMapNumber == 87
		|| pMapNumber == 88 || pMapNumber == 89 || pMapNumber == 90 || pMapNumber == 91
		|| pMapNumber == 92 || pMapNumber == 93 || pMapNumber == 94 || pMapNumber == 95
		|| pMapNumber == 96 || pMapNumber == 97 || pMapNumber == 98 || pMapNumber == 99
		|| pMapNumber == 100 || pMapNumber == 101 || pMapNumber == 102 || pMapNumber == 103
		|| pMapNumber == 67 || pMapNumber == 66 || pMapNumber == 65 || pMapNumber == 64*/

		)
	{
		pDrawGUI(0x9969, (float)455, (float)70 - 47, 173, 407);
		glColor4f(1.0f, 1.0f, 1.0f, g_NewsSystem->scrollUpHovered ? 1.0f : 0.8f);
		pDrawGUI(0x6001, (float)455 + 173 - 35, (float)70 - 47 + 407 - 50, 15, 25);
		glColor4f(1.0f, 1.0f, 1.0f, g_NewsSystem->scrollDownHovered ? 1.0f : 0.8f);
		pDrawGUI(0x6002, (float)455 + 173 - 35, (float)70 - 47 + 50, 15, 25);

		g_NewsSystem->DrawNews();
	}

	ViewCharItems.DrawCharInfo();


	//show time && facebook & Zalo 
	//tue add facebook Zalo button
	gInterface.DrawShowIcon();
	//timer server 
	gInterface.DrawTimeUI();
	//
	// ///////////////////////////////////
	//tue add Achievement Thanh tuu
	gAchievements.Draw();
	//-----------------------------
	//tue add Chien Truong Co
	//tue add
#if(CHIEN_TRUONG_CO)
	gInterface.DrawChienTruongCo();
	gInterface.DrawTimeCTC();
#endif
	//end
	//-----------------------------

	//gInterface.DrawFormat(eGold, 5.0f , 320.0f, 25.0f, 0, "* Phát hiện hack, Zalo Admin nhận thưởng.");
	//gInterface.DrawFormat(eGold150, 5.0f , 310.0f, 25.0f, 0, "* Các Lệnh thường dùng: /reset, /taydiem ...");

//tue add Leo Thap
#if(LEOTHAP == 1)
	gInterface.DrawLeoThap();
	gLeoThap.LeoThapCountdown();
	gLeoThap.LeoThapDelayTime();
#endif
//=========================================
#if(GIFTCODE_NEW)
	nInterface.RenderGiftCode();
#endif
	//Daily Reward System
#if(DAILY)
	//if (gProtect.m_MainInfo.DailyReward == 1)
	{
		DailyReward.Draw();
	}
	//DailyReward.DrawIcon();
#endif
	//tue ad Boss Guild
#if(BOSS_GUILD == 1)
	gInterface.DrawBossGuildWindow();
	gInterface.DrawBossGuildMap(); // Time
#endif
	//--------------------------
	//---------
	//tue add Window Quest ============
#if WINDOWS_QUEST
	//if (gProtect.m_MainInfo.WinQuestSystem == 1)
	{
		gWinQuestSystem.DrawMiniInfo();
		gWinQuestSystem.Draw();
		gWinQuestSystem.DrawOpenWQ();
	}
#endif
	//=================================

	nInterface.RenderWindow();
	gCustomHarmony.DrawHarmony();
	gMixDL.DrawWindows();
	gFixSolution.StartLoadZoomPos();
	#if(B_MOCNAP)
	gNewMocNap.DrawWindowMocNap();
	#endif	
	#if NEWXSHOP
	gNewCashShop.DrawShop();
	gElemental.DrawMessageBox();
	#endif
	#if RELIFE
	G_SpkRelife.CallWindows();
	#endif
	#if(SPK_ITEMTRADE)
	gItemTrade.DrawDoiItem();
	#endif
	#if ADD_POINT
	gAddPoint.DrawStatsAddWindow();
	#endif
	#if(HT_THUE_FLAG)
	ThueFlag.Draw();
	#endif
	#if CHAOS_RATE_FIX
	ChaosBoxMainProc();
	#endif
	#if(NOTICE_PKSYSTEM)
	gPKSys.DrawNoticePKSystem();
	#endif
	#if BXHDAME
	gDmgBoss.DAMEDRAW();
	#endif
	#if(CB_EventArenaPvP)
	gCBArenaPvP.Draw();
	#endif	
	gTaiKhoan.DrawVoidDoiPass();
	#if (CongHuongV2)
	gCongHuong2.DrawWindowCongHuong();	
	#endif
	gObjUser.Refresh();
	#if (RESETCHANGE==1)
	gResetChange.DrawResetChange();
	#endif
	gBoxAtm.DrawAtmWork();
	#if(THANMA)
	gThanMa.DrawTMAllWindows();
	#endif
	gToolKit.RunAntiHack();
	//add News, Tue
	//gInterface.DrawNewsWindow();
	gNewsBoard.DrawNewsWindow();
	//--------------------
	//add Notice Select Server , Tue
	gCustomNoticeInfo.DrawNoticeWindow();
	//-------------------------------

	if(gObjUser.lpViewPlayer->WeaponFirstSlot >= ITEM2(4,0) && gObjUser.lpViewPlayer->WeaponFirstSlot <= ITEM2(4,255)||gObjUser.lpViewPlayer->WeaponSecondSlot >= ITEM2(4,0) && gObjUser.lpViewPlayer->WeaponSecondSlot <= ITEM2(4,255))
	{
		gInterface.PetY = 38.0f;		
	}
	else
	{
		gInterface.PetY = 26.0f;
	}

	if(gObjUser.lpViewPlayer->PetSlot!= -1)
	{
		gInterface.PetX = 61.0f;
	}
	else
	{
		gInterface.PetX = 0;
	}
	if (gProtect.m_MainInfo.CustomInterfaceType == 2)
	{
		gInterface.DrawInterfaceDragonLS3();
		gInterface.DrawInterfaceDragonRS3();
	}
	#if(VONGQUAY_NEW)
	gLuckySpin.Draw();
	#endif
	#if(SPK_STYLE == 1)
	mSpk.HienThiKhuonNhanVat();
	#endif

#if(CTCMINI)
	gCtcMini.DrawCTCMiNiMap();	
	gCtcMini.DrawCTCMiniWindow();	
#endif
	gRanking.Draw();
	gCETime.DrawEventTimePanelWindow();
	gInterface.DrawMenu();
	gInterface.DrawMenuOpen();
	gCustomCommandInfo.DrawCommandWindow();
	gInterface.DrawConfirmOpen();
	gCustomJewelBank.DrawJewelBankWindow();

	#if(CUSTOM_GUILD_UPGRADE)
	GuildUpgrade.Draw();
	#endif

	#if(SPK_STYLE == 1)
	gInterface.WindowsKG();
	#endif

	#if SO_LUONG_BOSS
	gActiveInvasions.render();
	#endif

	#if(PARTYSEARCH==1)
	gPartySearch.DrawPartySearchWindow();
	gPartySearch.DrawPartySettingsWindow();
	#endif

	#if(SPK_HONHOAN)
	gHonHoan.DrawWindowNangCapHonHoan();
	#endif
	#if SPK_DANHHIEU
	gDanhHieu.DrawWindowNangCapDanhHieu();
	#endif
	#if SPK_QUANHAM
	gQuanHam.DrawWindowNangCapQuanHam();
	#endif
	#if SPK_TUCHAN
	gTuLuyen.DrawWindowNangCapTuLuyen();
	#endif
	#if SPK_NEWVIP
	gNewVip.DrawWindowNangCapNewVip();
	#endif

	if(gProtect.m_MainInfo.CustomInterfaceType == 4)
	{
		gInterface.DrawInterfaceCustom();
	}
	else
	{
		pDrawInterface();
	}

	if  (gProtect.m_MainInfo.CustomInterfaceType == 2)
	{
		gInterface.DrawInterfaceS2Menu();
	}
	if( GetForegroundWindow() == pGameWindow )
	{	
		//tue add Daily Reward System
		//if (GetKeyState('Y') & 0x4000 && GetTickCount() >= gCustomRanking.OpenTestDelay + 250)
		if (GetKeyState('Y') & 0x4000 && GetTickCount() >= gRanking.OpenTestDelay + 250)
		{
			if (GetForegroundWindow() == pGameWindow && !gInterface.CheckWindow(ObjWindow::ChatWindow))
			{
				DailyReward.ToggleWindow(true);
				gRanking.OpenTestDelay = GetTickCount();
			}
		}
		//---------------------------------
		
		if (GetKeyState('H') & 0x4000) 
		{
			if (gInterface.Data[eChangePass_Main].OnShow)
			{
				return;
			}
			else
			{
				gCETime.OpenWindow();
			}
		}
		if (GetKeyState('O') & 0x4000) 
		{
			if (gInterface.Data[eChangePass_Main].OnShow)
			{
				return;
			}
			else
			{
				gInterface.OpenConfig(0);
			}
		}

		if (GetKeyState('J') & 0x4000)
		{
			if (gInterface.Data[eChangePass_Main].OnShow)
			{
				return;
			}
			else
			{		
				gCustomJewelBank.OpenWindow();
			}
		}

		if (GetKeyState(VK_UP) & 0x4000) 
		{
			gInterface.OpenConfig(1);
		}
		else if (GetKeyState(VK_DOWN) & 0x4000) 
		{
			gInterface.OpenConfig(1);
		}
		
		if (GetKeyState(VK_F6) & 0x4000) 
		{
			gInterface.SwitchChatExpand();
		}

		if (GetKeyState(VK_F5) & 0x4000)
		{
			gInterface.SwitchHideDanhHieu();
		}
		if (GetKeyState(VK_F7) & 0x4000) 
		{
			gInterface.SwitchAntiLag2();
			gInterface.SwitchAntiLag1();
		}
		
		if (GetKeyState(VK_F8) & 0x4000) 
		{
			if((GetTickCount()-gInterface.Data[eMenu_MAIN].EventTick) > 300)
			{
				if (gInterface.CheckMenuWindow())
				{
					gInterface.Data[eMenu_MAIN].EventTick = GetTickCount();
					gInterface.CloseMenuWindow();
				}
				else
				{
					gInterface.Data[eMenu_MAIN].EventTick = GetTickCount();
					gInterface.CloseMenuWindow();
					gInterface.CloseEventTimeWindow(); //event time
					gInterface.Data[ePARTYSEARCH_MAIN].OnShow == false;//setting searchparty
					gInterface.Data[ePARTYSETTINGS_MAIN].OnShow == false;//searchpeary
					gInterface.Data[eJewelBank_MAIN].OnShow == false;//searchpeary
					gInterface.Data[eMAIN_RANKING].OnShow == false;//searchpeary
					gInterface.OpenMenuWindow();
				
				}
			}
		}
		
		if (GetKeyState(VK_END) <0 ) 
		{
			{		
				gObjUser.ToggleAuto();
			}

		}

		if (GetKeyState(VK_INSERT) <0 ) 
		{
			{		
				gObjUser.ToggleAutoTron();
			}

		}
		if (GetKeyState(VK_F10) & 0x4000) 
		{
			gInterface.SwitchCamera();
		}
		if (GetKeyState(VK_F11) & 0x4000) 
		{
			gInterface.CameraInit();
		}

		if (GetKeyState(VK_F12) & 0x4000)
		{
			if (gTrayMode.TempWindowProc == NULL)
			{
				gTrayMode.TempWindowProc = SetWindowLong(pGameWindow, GWL_WNDPROC, (long)gController.Window);
			}
			// ----
			gTrayMode.SwitchState();
		}

		if (GetKeyState(VK_ESCAPE) < 0) 
		{
			if (gInterface.Data[eWindowHarmony].OnShow == true)
			{
				gInterface.Data[eWindowHarmony].OnShow = false;

				pCloseWindow(pWindowThis(), Inventory);
			}
			if (gInterface.Data[eWindowDungLuyenItem].OnShow == true)
			{
				gInterface.Data[eWindowDungLuyenItem].Close();
				pCloseWindow(pWindowThis(), Inventory);
			}
			if (gInterface.Data[ePARTYSEARCH_MAIN].OnShow == true)
			{
				gInterface.Data[ePARTYSEARCH_MAIN].OnShow = false;
				
				if(gProtect.m_MainInfo.CustomInterfaceType != 4)
				{
					pSetCursorFocus = false;
				}
			}
			#if CongHuongV2
			if(gInterface.Data[eWindow_CongHuong].OnShow == true)
			{
				gInterface.Data[eWindow_CongHuong].Close();
				pCloseWindow(pWindowThis(), Inventory);
				
			}
			#endif
			if (gInterface.Data[ePARTYSETTINGS_MAIN].OnShow == true)
			{
					gInterface.Data[ePARTYSETTINGS_MAIN].OnShow == false;
				
				if(gProtect.m_MainInfo.CustomInterfaceType != 4)
				{
					pSetCursorFocus = false;
				}
			}

			if (gInterface.Data[eCommand_MAIN].OnShow == true)
			{
				gInterface.Data[eCommand_MAIN].OnShow = false;
				
				if(gProtect.m_MainInfo.CustomInterfaceType != 4)
				{
					pSetCursorFocus = false;
				}
			}

			if (gInterface.CheckMenuWindow())
			{
				gInterface.CloseMenuWindow();
			}
			if (gInterface.Data[eEventTimePANEL_MAIN].OnShow == true)
			{
				gInterface.Data[eEventTimePANEL_MAIN].OnShow = false;
				
				if(gProtect.m_MainInfo.CustomInterfaceType != 4)
				{
					pSetCursorFocus = false;
				}
			}
			//tue add Cho Troi ////
#if(DEV_PLAYERSHOP == 1)
			if (gInterface.CheckWindowEx(ObjWindowsEx::exWinItemMarket))
			{
				gInterface.CloseWindowEx(ObjWindowsEx::exWinItemMarket);
			}
#endif
			//////////////////////////////
		}
	}
	char ClassName[11] = { 0 };
	memcpy(ClassName, gObjUser.lpPlayer->Name, sizeof(gObjUser.lpPlayer->Name));
	float PosMainX = 15;
	float PosMainY = 280;
	int gZoomCurrent = (*(float*)(0x00D27BFC));
	if (strcmp(ClassName, "Samset") == 0)
	{
					gCentral.gInfoBox(PosMainX - 5, PosMainY - 10 , 30, 46, 200, 0, 0);
		gInterface.DrawFormat(eWhite, PosMainX - 25, PosMainY + -8, 50, 4, "%d - Z", gZoomCurrent);;
		gInterface.DrawFormat(eWhite, PosMainX - 25, PosMainY + 2, 50, 4, "%d - X", pCursorX);;
		gInterface.DrawFormat(eWhite, PosMainX - 25, PosMainY + 12, 50, 4, "%d - Y", pCursorY);;
		gInterface.DrawFormat(eWhite, PosMainX - 25, PosMainY + 22, 50, 4, "%d - M", *(WORD*)0x00E61E18);
					 gFpsView.MainFps(PosMainX - 25, PosMainY + 32, 50, 4);
	}
	//tue add ////////
	gInterface.SetCursorFocus();
	///////////////////
	//tue add Item Maket Cho Troi
#if(DEV_PLAYERSHOP)
	g_ChoTroi.DrawMain();
#endif
	//-----------------------------
	// Tue add init font Unicode -------
	//CustomFont.load();
	//CustomFont.FontSize18 = CreateFontA(18, 0, 0, 0, 400, 1, 0, 0, 0x1, 0, 0, 2, 0, "Arial");
	//CustomFont.FontSize30 = CreateFontA(30, 0, 0, 0, 700, 1, 0, 0, 0x1, 0, 0, 2, 0, "Arial");
	//const wchar_t* fontName = L"Microsoft Sans Serif"; //"Microsoft Sans Serif", "Tahoma"
	//g_Font2[ARIAL_14] = new CGlFont(fontName, 12, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
	//g_Font2[ARIAL_UNDERLINE_14] = new CGlFont(fontName, 12, FW_NORMAL, FALSE, TRUE, VIETNAMESE_CHARSET);
	//g_Font2[ARIAL_12] = new CGlFont(fontName, 18, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
	// ---------------------------------
	//tue add draw Logo Mu Tue
	if (gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::FriendList)
		|| gInterface.CheckWindow(ObjWindow::MoveList)
		|| gInterface.CheckWindow(ObjWindow::Party)
		|| gInterface.CheckWindow(ObjWindow::Quest)
		|| gInterface.CheckWindow(ObjWindow::NPC_Devin)
		|| gInterface.CheckWindow(ObjWindow::Guild)
		|| gInterface.CheckWindow(ObjWindow::Trade)
		|| gInterface.CheckWindow(ObjWindow::Warehouse)
		|| gInterface.CheckWindow(ObjWindow::ChaosBox)
		|| gInterface.CheckWindow(ObjWindow::CommandWindow)
		|| gInterface.CheckWindow(ObjWindow::PetInfo)
		|| gInterface.CheckWindow(ObjWindow::Shop)
		|| gInterface.CheckWindow(ObjWindow::Inventory)
		|| gInterface.CheckWindow(ObjWindow::Store)
		|| gInterface.CheckWindow(ObjWindow::OtherStore)
		|| gInterface.CheckWindow(ObjWindow::Character)
		|| gInterface.CheckWindow(ObjWindow::DevilSquare)
		|| gInterface.CheckWindow(ObjWindow::BloodCastle)
		|| gInterface.CheckWindow(ObjWindow::CreateGuild)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC)
		|| gInterface.CheckWindow(ObjWindow::SeniorNPC)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC2)
		|| gInterface.CheckWindow(ObjWindow::CastleGateSwitch)
		|| gInterface.CheckWindow(ObjWindow::CatapultNPC)
		|| gInterface.CheckWindow(ObjWindow::CrywolfGate)
		|| gInterface.CheckWindow(ObjWindow::IllusionTemple)
		|| gInterface.CheckWindow(ObjWindow::HeroList)
		|| gInterface.CheckWindow(ObjWindow::ChatWindow)
		|| gInterface.CheckWindow(ObjWindow::FastMenu)
		|| gInterface.CheckWindow(ObjWindow::Options)
		|| gInterface.CheckWindow(ObjWindow::Help)
		|| gInterface.CheckWindow(ObjWindow::FastDial)
		|| gInterface.CheckWindow(ObjWindow::SkillTree)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher1)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher2)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin1)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin2)
		|| gInterface.CheckWindow(ObjWindow::NPC_Duel)
		|| gInterface.CheckWindow(ObjWindow::NPC_Titus)
		|| gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::Lugard)
		|| gInterface.CheckWindow(ObjWindow::QuestList1)
		|| gInterface.CheckWindow(ObjWindow::QuestList2)
		|| gInterface.CheckWindow(ObjWindow::Jerint)
		|| gInterface.CheckWindow(ObjWindow::FullMap)
		|| gInterface.CheckWindow(ObjWindow::NPC_Dialog)
		|| gInterface.CheckWindow(ObjWindow::GensInfo)
		|| gInterface.CheckWindow(ObjWindow::NPC_Julia)
		|| gInterface.CheckWindow(ObjWindow::NPC_ChaosMix)
		|| gInterface.CheckWindow(ObjWindow::ExpandInventory)
		|| gInterface.CheckWindow(ObjWindow::ExpandWarehouse)
		|| gInterface.CheckWindow(ObjWindow::MuHelper))
	{
		
	} else {
		*(float*)0xE8CB18 = *(float*)0xE8CB18 + 0.01999999955296516;
		if (*(float*)0xE8CB18 > 10.0)
			*(float*)0xE8CB18 = 10.0;
		EnableAlphaBlend();
		/*float v25 = *(float*)0xE8CB18 - 0.300000011920929;
		float v24 = *(float*)0xE8CB18 - 0.300000011920929;
		float v23 = *(float*)0xE8CB18 - 0.300000011920929;
		float v22 = *(float*)0xE8CB18 - 0.300000011920929;
		glColor4f(v22, v23, v24, v25);
		EnableAlphaTest(1);
		glColor4f(*(float*)0xE8CB18, *(float*)0xE8CB18, *(float*)0xE8CB18, *(float*)0xE8CB18);*/
		//pDrawGUI(0x6004, (float)217.60001, (float)340.0f - 30, 204.8, 142.4);
		//RenderBitmap(0x6004, 217.60001, 340.0f - 30, 204.8, 142.4, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
		glColor4f(1.0, 1.0, 1.0, 1.0);
		glEnable(GL_TEXTURE_2D);
		//tue add draw Logo Mu Tue
	}

	//tue add MSBOX -----------------------------------------------------------
	g_MsgBox.Render();
	//g_MsgBox.Update();
	//-------------------------------------------------------------------------
	
}

void Interface::SwitchMiniMap()
{
	if((GetTickCount() - gInterface.Data[eNULL_MAP].EventTick) < 1000 ||this->CheckWindow(ChatWindow))
	{
		return;
	}

	gInterface.Data[eNULL_MAP].EventTick = GetTickCount();

	if (MiniMap != 0)
	{
		gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[0]);
		MiniMap = 0;
		WritePrivateProfileStringA("Graphics","MiniMap","0","./Settings.ini");
	}
	else 
	{
		gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[1]);
		MiniMap = 1;
		WritePrivateProfileStringA("Graphics","MiniMap","1","./Settings.ini");
	}
}

DWORD	SetInvisibleEffect_PointerYYYYY;
DWORD	SetInvisibleEffect_BuffYYYYY;
DWORD	SetInvisibleEffect_PointerYYYY;
DWORD	SetInvisibleEffect_BuffYYYY;

__declspec(naked) void ItemInvisible11(){
	static DWORD m_aaaaab = 0x0060B37A;
	_asm{
		mov SetInvisibleEffect_BuffYYYYY, esi
			mov ecx, dword ptr ss : [ebp + 8]
			mov esi, dword ptr ds : [ecx + 0x30]
			mov SetInvisibleEffect_PointerYYYYY, esi
			mov esi, SetInvisibleEffect_BuffYYYYY
	}
	if (SetInvisibleEffect_PointerYYYYY != 0x1EA5
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 15)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 30)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 31)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 136)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 137)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 138)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 139)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 140)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 141)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 142)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(12, 143)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 13)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 14)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 16)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 31)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 42)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 13)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 41)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 43)
		|| SetInvisibleEffect_PointerYYYYY != ITEM2(14, 44))
	{
		_asm{
			jmp[m_aaaaab]
		}
	}
}
__declspec(naked) void ItemInvisible22(){
	static DWORD m_aaaaaa = 0x0060B41D;
	_asm{
		mov SetInvisibleEffect_BuffYYYY, esi
			mov ecx, dword ptr ss : [ebp + 8]
			mov esi, dword ptr ds : [ecx + 0x30]
			jmp[m_aaaaaa]
	}
}
DWORD	SetInvisibleEffect_PointerXXX;
DWORD	SetInvisibleEffect_BuffXXX;

Naked(InvisibleEffectXX){
	_asm{
		mov SetInvisibleEffect_BuffXXX, esi
			mov ecx, dword ptr ss : [ebp + 8]
			mov esi, dword ptr ds : [ecx + 0x30]
			mov SetInvisibleEffect_PointerXXX, esi
			mov esi, SetInvisibleEffect_BuffXXX
	}
	if (SetInvisibleEffect_PointerXXX == 0x1EA5 || SetInvisibleEffect_PointerXXX == ITEM2(13, 18)){
		_asm{
			mov SetInvisibleEffect_BuffXXX, 0x0060B37A
				jmp SetInvisibleEffect_BuffXXX
		}
	}
	else{
		_asm{
			mov SetInvisibleEffect_BuffXXX, 0x0060B41D
				jmp SetInvisibleEffect_BuffXXX
		}
	}
}

void InvisibleItem11(){
	SetCompleteHook(0xE9, 0x0060B36A, &ItemInvisible11);
}
void InvisibleItem22(){
	SetCompleteHook(0xE9, 0x0060B36A, &ItemInvisible22);
}
void InvisibleItemXX(){
	SetRange((LPVOID)0x0060B36A, 10, ASM::NOP); //12
	SetCompleteHook(0xE9, 0x0060B36A, &InvisibleEffectXX);
}


void Interface::SwitchAntiLag1()
{
	if ((GetTickCount() - gInterface.Data[ePLAYER_POINT].EventTick) < 1000 || this->CheckWindow(ChatWindow))
	{
		return;
	}

	gInterface.Data[ePLAYER_POINT].EventTick = GetTickCount();

	if (GetForegroundWindow() == pGameWindow && !gInterface.CheckWindow(ObjWindow::ChatWindow))
	{
		if (AntiLag1 != 0)
		{
			gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[2]);
			AntiLag1 = 0;
			SetByte(0x0074CD30, 0x55); //Enable Dynamic Effects
			SetByte(0x00771310, 0x55); //Enable Static Effects
			SetByte(0x00608200, 0x55); //Enable Glow Effects
			SetByte(0x00608FB0, 0x55); //Enable Skills Effects
			SetByte(0x005EDFE0, 0x55); //Enable Objects
			SetByte(0x0054A270, 0x55); //Shadows

		}
		else
		{
			gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[3]);
			AntiLag1 = 1;
			SetByte(0x0074CD30, 0xC3); //Disable Dynamic Effects
			SetByte(0x00771310, 0xC3); //Disable Static Effects
			SetByte(0x00608200, 0xC3); //Disable Glow Effects
			SetByte(0x00608FB0, 0xC3); //Disable Skills Effects
			SetByte(0x0054A270, 0xC3); //Disable Shadows
			
		}
	}
}
void Interface::SwitchAntiLag2()
{
	if (pPlayerState < GameProcess)
	{
		return;
	}
	if (gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::FriendList)
		|| gInterface.CheckWindow(ObjWindow::MoveList)
		|| gInterface.CheckWindow(ObjWindow::Party)
		|| gInterface.CheckWindow(ObjWindow::Quest)
		|| gInterface.CheckWindow(ObjWindow::NPC_Devin)
		|| gInterface.CheckWindow(ObjWindow::Guild)
		|| gInterface.CheckWindow(ObjWindow::Trade)
		|| gInterface.CheckWindow(ObjWindow::Warehouse)
		|| gInterface.CheckWindow(ObjWindow::ChaosBox)
		|| gInterface.CheckWindow(ObjWindow::CommandWindow)
		|| gInterface.CheckWindow(ObjWindow::PetInfo)
		|| gInterface.CheckWindow(ObjWindow::Shop)
		|| gInterface.CheckWindow(ObjWindow::Inventory)
		|| gInterface.CheckWindow(ObjWindow::Store)
		|| gInterface.CheckWindow(ObjWindow::OtherStore)
		|| gInterface.CheckWindow(ObjWindow::Character)
		|| gInterface.CheckWindow(ObjWindow::DevilSquare)
		|| gInterface.CheckWindow(ObjWindow::BloodCastle)
		|| gInterface.CheckWindow(ObjWindow::CreateGuild)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC)
		|| gInterface.CheckWindow(ObjWindow::SeniorNPC)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC2)
		|| gInterface.CheckWindow(ObjWindow::CastleGateSwitch)
		|| gInterface.CheckWindow(ObjWindow::CatapultNPC)
		|| gInterface.CheckWindow(ObjWindow::CrywolfGate)
		|| gInterface.CheckWindow(ObjWindow::IllusionTemple)
		|| gInterface.CheckWindow(ObjWindow::HeroList)
		|| gInterface.CheckWindow(ObjWindow::ChatWindow)
		|| gInterface.CheckWindow(ObjWindow::FastMenu)
		|| gInterface.CheckWindow(ObjWindow::Options)
		|| gInterface.CheckWindow(ObjWindow::Help)
		|| gInterface.CheckWindow(ObjWindow::FastDial)
		|| gInterface.CheckWindow(ObjWindow::SkillTree)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher1)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher2)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin1)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin2)
		|| gInterface.CheckWindow(ObjWindow::NPC_Duel)
		|| gInterface.CheckWindow(ObjWindow::NPC_Titus)
		|| gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::Lugard)
		|| gInterface.CheckWindow(ObjWindow::QuestList1)
		|| gInterface.CheckWindow(ObjWindow::QuestList2)
		|| gInterface.CheckWindow(ObjWindow::Jerint)
		|| gInterface.CheckWindow(ObjWindow::FullMap)
		|| gInterface.CheckWindow(ObjWindow::NPC_Dialog)
		|| gInterface.CheckWindow(ObjWindow::GensInfo)
		|| gInterface.CheckWindow(ObjWindow::NPC_Julia)
		|| gInterface.CheckWindow(ObjWindow::NPC_ChaosMix)
		|| gInterface.CheckWindow(ObjWindow::ExpandInventory)
		|| gInterface.CheckWindow(ObjWindow::ExpandWarehouse)
		|| gInterface.CheckWindow(ObjWindow::MuHelper))
	{
		return;
	}
	if ((GetTickCount() - gInterface.Data[ePLAYER_POINT].EventTick) < 1000 || this->CheckWindow(ChatWindow))
	{
		return;
	}

	gInterface.Data[ePLAYER_POINT].EventTick = GetTickCount();

	if (GetForegroundWindow() == pGameWindow && !gInterface.CheckWindow(ObjWindow::ChatWindow))
	{
		if (AntiLag2 != 0)
		{
			gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[4]);

			AntiLag2 = 0;
			InvisibleItem22();
			InvisibleItemXX();

			SetByte((0x0074CD80 + 2), (this->AntiLag2 == 0) ? 1 : 0); // DisableDynamicEffect
			SetByte((0x00771359 + 3), (this->AntiLag2 == 0) ? 1 : 0); // DisableStaticEffect
			DisableGlowEffect == this->AntiLag2 == 1;
			DisableShadow = this->AntiLag2 == 1;
			SetCompleteHook(0xE8, 0x00588661, 0x005655C0); // Dis Wings
			SetCompleteHook(0xE8, 0x00576DDB, 0x005655C0); //Enable Weapons
			SetCompleteHook(0xE8, 0x005883F4, 0x005655C0); //Enable Weapons
			SetByte(0x0051EE20, 0x55); //Enable Cloaks
		}
		else
		{
			gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[5]);
			InvisibleItem11();

			SetByte((0x0074CD80 + 2), (this->AntiLag2 == 1) ? 1 : 0); // DisableDynamicEffect
			SetByte((0x00771359 + 3), (this->AntiLag2 == 1) ? 1 : 0); // DisableStaticEffect

			DisableGlowEffect == this->AntiLag2 == 0;
			DisableShadow = this->AntiLag2 == 0;

			MemorySet(0x00588661, 0x90, 0x05); // On Wing
			MemorySet(0x00576DDB, 0x90, 0x05); //Disable Weapons
			MemorySet(0x005883F4, 0x90, 0x05); //Disable Weapons
			SetByte(0x0051EE20, 0xC3); //Disable Cloaks

			AntiLag2 = 1;
		}
	}
}
void Interface::SwitchHideDanhHieu()
{
	if ((GetTickCount() - gInterface.Data[ePLAYER_POINT].EventTick) < 1000 || this->CheckWindow(ChatWindow))
	{
		return;
	}

	gInterface.Data[ePLAYER_POINT].EventTick = GetTickCount();

	if (MinimizarOfRank == 0)
	{
		MinimizarOfRank = 1;
	}
	else
	{
		MinimizarOfRank = 0;
	}
}
//Timer server
int Thongbao = 100;
int a = 10;

void Interface::DrawTimeUI()
{
	if (TimerBar == 0 || (this->CheckWindow(ObjWindow::CashShop) || this->CheckWindow(ObjWindow::FullMap) || this->CheckWindow(ObjWindow::ChatWindow) || this->CheckWindow(ObjWindow::SkillTree)|| this->CheckWindow(ObjWindow::MoveList) || pMapNumber == 34 || pMapNumber == 30))
	{
		return;
	}
	//tue add
	//--
	//	this->DrawGUI(eTIME, this->Data[eTIME].X, this->Data[eTIME].Y + 10);
	//if (gProtect.m_MainInfo.CustomInterfaceType == 3 || gProtect.m_MainInfo.CustomInterfaceType == 4)
	//{
	//	//this->DrawGUI(eTIME, this->Data[eTIME].X, this->Data[eTIME].Y + 10); //27
	//}

	//if (gProtect.m_MainInfo.CustomInterfaceType == 0 || gProtect.m_MainInfo.CustomInterfaceType == 1 || gProtect.m_MainInfo.CustomInterfaceType == 2)
	//{
	//	//this->DrawGUI(eTIME, this->Data[eTIME].X + 360, this->Data[eTIME].Y + 12);
	//}
	// -----
	time_t TimeServer, TimeLocal;
	struct tm* ServerT, * LocalT;
	time(&TimeServer);
	time(&TimeLocal);
	// ----
	ServerT = gmtime(&TimeServer);
	// ----
	char ServerTimeName[25] = "Giờ Server:";
	char ServerTime[30];

	sprintf(ServerTime, "%2d:%02d:%02d", (ServerT->tm_hour + GMT) % 24, ServerT->tm_min, ServerT->tm_sec);

	// -----
	LocalT = localtime(&TimeLocal);
	// -----
	char LocalTimeName[25] = "Giờ PC:";
	char LocalTime[30];
	sprintf(LocalTime, "%2d:%02d:%02d", LocalT->tm_hour, LocalT->tm_min, LocalT->tm_sec);

	if (gProtect.m_MainInfo.CustomInterfaceType == 0 || gProtect.m_MainInfo.CustomInterfaceType == 1 || gProtect.m_MainInfo.CustomInterfaceType == 2)
	{
		this->DrawFormat(eShinyGreen, 536, 419, 50, 1, ServerTimeName);
		this->DrawFormat(eGold, 596, 419, 100, 1, ServerTime);
		// ----
		//this->DrawFormat(eShinyGreen, this->Data[eTIME].X + 510, this->Data[eTIME].Y + 35, 50, 1, LocalTimeName);
		//this->DrawFormat(eGold, this->Data[eTIME].X + 575, this->Data[eTIME].Y + 35, 100, 1, LocalTime);

		//this->DrawFormat(eOrange, 110, 380, 300, 1, gCustomMessage.GetMessage(97));
		//this->DrawFormat(eExcellent, 110, 390, 300, 1, gCustomMessage.GetMessage(98));
		//this->DrawFormat(eBlue250, 110, 401, 300, 1, gCustomMessage.GetMessage(99));
		//this->DrawFormat(eYellow, 110, 415, 300, 1, gCustomMessage.GetMessage(100))

	}
	/////////
	
}

int Interface::DrawFormat(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...)
{
	char Buff[2048];
	int BuffLen	= sizeof(Buff)-1;
	ZeroMemory(Buff, BuffLen);
	
	va_list args;
	va_start(args, Text);
	int Len	= vsprintf_s(Buff, BuffLen, Text, args);
	va_end(args);
	
	int LineCount = 0;
	
	char * Line = strtok(Buff, "\n");
	
	while( Line != NULL )
	{
		pDrawColorText(Line, PosX, PosY, Width, 0, Color, 0, Align);
		PosY += 10;
		Line = strtok(NULL, "\n");
	}
	
	return PosY;
}
int Interface::SPKText(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...)
{
    char Buff[2048];
    int BuffLen = sizeof(Buff) - 1;
    ZeroMemory(Buff, BuffLen);

    va_list args;
    va_start(args, Text);
    int Len = vsprintf_s(Buff, BuffLen, Text, args);
    va_end(args);

    int LineCount = 0;

    char* Line = strtok(Buff, "\n");

    while (Line != NULL)
    {
        std::string str = Line;
        std::stringstream ss(str);
        std::string token;
        std::vector<std::string> tokens;
        while (getline(ss, token, ' ')) {
            tokens.push_back(token);
        }
        std::string num_str = tokens.back();
        int num = atoi(num_str.c_str());
        tokens.pop_back();
        std::string new_str = "";
        if (num < 1000) {
            new_str = num_str;
        }
        else {
            int num_digit = num_str.size();
            int num_commas = (num_digit - 1) / 3;
            int start = 0;
            for (int i = 0; i < num_commas; i++) {
                int end = num_digit - 3 * (i + 1);
                new_str = "," + num_str.substr(end, 3) + new_str;
                start = end;
            }
            new_str = num_str.substr(0, start) + new_str;
        }
        tokens.push_back(new_str);
        std::string new_line = "";
        for (int i = 0; i < tokens.size(); i++) {
            if (i != 0) new_line += " ";
            new_line += tokens[i];
        }
        pDrawColorText(new_line.c_str(), PosX, PosY, Width, 0, Color, 0, Align);
		PosY += 10;
        Line = strtok(NULL, "\n");
    }

    return PosY;
}
bool Interface::CheckWindow(int WindowID)
{
	return pCheckWindow(pWindowThis(), WindowID);
}
int Interface::CloseWindow(int WindowID)
{
	return pCloseWindow(pWindowThis(), WindowID);
}
int Interface::OpenWindow(int WindowID)
{
	return pOpenWindow(pWindowThis(), WindowID);
}

bool Interface::IsWorkZone2(float X, float Y, float MaxX, float MaxY)
{
	if ((gObjUser.m_CursorX < X || gObjUser.m_CursorX > MaxX)
		|| (gObjUser.m_CursorY < Y || gObjUser.m_CursorY > MaxY))
	{
		return false;
	}
	// ----
	return true;
}

bool Interface::IsWorkZone(short ObjectID)
{
	if( (pCursorX < this->Data[ObjectID].X || pCursorX > this->Data[ObjectID].MaxX) 
		|| (pCursorY < this->Data[ObjectID].Y || pCursorY > this->Data[ObjectID].MaxY) )
		return false;

	return true;
}

bool Interface::IsWorkZone(float X, float Y, float MaxX, float MaxY)
{
	if ((gObjUser.m_CursorX < X || gObjUser.m_CursorX > MaxX)
		|| (gObjUser.m_CursorY < Y || gObjUser.m_CursorY > MaxY))
	{
		return false;
	}
	// ----
	return true;
}
int Interface::DrawToolTip(int X, int Y, LPCSTR Text, ...)
{
	char Buff[2048];
	int BuffLen	= sizeof(Buff);
	ZeroMemory(Buff, BuffLen);
	
	va_list args;
	va_start(args, Text);
	int Len	= vsprintf_s(Buff, BuffLen, Text, args);
	va_end(args);
	
	return pDrawToolTip(X, Y, Buff);
}

int Interface::DrawMessage(int Mode, LPCSTR Text, ...)
{
	char Buff[2048];
	int BuffLen	= sizeof(Buff);
	ZeroMemory(Buff, BuffLen);
	// ----
	va_list args;
	va_start(args, Text);
	int Len	= vsprintf_s(Buff, BuffLen, Text, args);
	va_end(args);
	// ----
	return pDrawMessage(Buff, Mode);
}
float Interface::DrawRepeatGUI(short MonsterID, float X, float Y, int Count)
{
	float StartY = Y;
	// ----
	for (int i = 0; i < Count; i++)
	{
		pDrawGUI(this->Data[MonsterID].ModelID, X, StartY,
			this->Data[MonsterID].Width, this->Data[MonsterID].Height);
		// ----
		StartY += this->Data[MonsterID].Height;
	}
	// ----
	return StartY;
}

float Interface::DrawRepeatGUIScale(short MonsterID, float X, float Y, float ScaleX, float ScaleY, int Count)
{
	float StartY = Y;
	// ----
	for (int i = 0; i < Count; i++)
	{
		this->DrawIMG(this->Data[MonsterID].ModelID, X, StartY, ScaleX, ScaleY);
		// ----
		StartY += this->Data[MonsterID].Height;
	}
	// ----
	return StartY;
}

void Interface::DrawButton(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY)
{
	if( this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1 )
	{
		this->Data[ObjectID].X = PosX;
		this->Data[ObjectID].Y = PosY;
		this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;
		this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	}
	// ----
	pDrawButton(this->Data[ObjectID].ModelID, PosX, PosY,
		this->Data[ObjectID].Width, this->Data[ObjectID].Height, ScaleX, ScaleY);
}

void Interface::DrawButtonRender(short ObjectID, float PosX, float PosY, float ScaleX, float ScaleY)
{
	this->Data[ObjectID].X = PosX;
	this->Data[ObjectID].Y = PosY;
	this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;
	this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	// ----
	pDrawButton(this->Data[ObjectID].ModelID, PosX, PosY,
		this->Data[ObjectID].Width, this->Data[ObjectID].Height, ScaleX, ScaleY);
}
//tue add Cho Troi 
#if(TINHNANG_NEW == 1)
void Interface::BUY_TINH_NANG_GAME(int Number)
{
	BUY_TINH_NANG_REQ pMsg;
	pMsg.h.set(0xFC, 0x01, sizeof(pMsg)); // Gửi Xuống Server Protocol.cpp
	pMsg.Number = Number;
	DataSend((BYTE*)&pMsg, pMsg.h.size);
}

void Interface::GetInfoTinhNang(PMSG_TINHNANG_UPD* aRecv)
{
	this->m_CommandResetPoint_WCoinC = aRecv->CommandResetPoint_WCoinC;
	this->m_CommandResetMaster_WCoinC = aRecv->CommandResetMaster_WCoinC;
}
#endif
#if(DEV_PLAYERSHOP)
bool Interface::EventCharacterWindow_ChoTroi(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[CHOTROI_CHARACTER].EventTick);
	if (!this->CheckWindow(ObjWindow::Inventory) || !IsWorkZone(CHOTROI_CHARACTER))
	{
		return false;
	}
	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[CHOTROI_CHARACTER].OnClick = true;
		pSetCursorFocus = true;
		return true;
	}
	this->Data[CHOTROI_CHARACTER].OnClick = false;
	pSetCursorFocus = false;
	// ----
	if (Delay < 500)
	{
		return false;
	}
	this->Data[CHOTROI_CHARACTER].EventTick = GetTickCount();

	//if (gObjUser.ChoTroi == 1)
	{
		//gInterface.OpenWindowEx(ObjWindowsEx::exWinItemMarket);
		// fix ?
		//g_ChoTroi.CGReqItemList();
	}

	//if (gObjUser.ChoTroi == 0)
	if (0)
	{
		gInterface.DrawMessage(1, "Chức năng [Chợ Trời] đang bảo trì !");
	}

	return true;
}
#endif
//Thêm vào cuối hoặc đâu thích hợp
//Thêm vào cuối hoặc đâu thích hợp
#if(DEV_PLAYERSHOP)
void Interface::DrawColorGUI(int MainID, int X, int Y, int Width, int Height, DWORD Color)
{
	pDrawColorButton(MainID, X, Y, Width, Height, 0, 0, Color);
}

void Interface::DrawButtonBig(int ObjID, bool bActive, float fX, float fY, char* Text)
{
	this->DrawGUI(ObjID, fX, fY);
	this->DrawFormat(eWhite, fX + 4, fY + 10, 100, 3, Text);
	if (bActive)
	{
		this->Data[ObjID].Attribute = true;
		if (this->IsWorkZone(ObjID))
		{
			DWORD Color = eGray100;
			if (this->Data[ObjID].OnClick)
			{
				Color = eGray150;
			}
			this->DrawColoredGUI(ObjID, this->Data[ObjID].X, this->Data[ObjID].Y, Color);
		}
	}
	else
	{
		this->Data[ObjID].Attribute = false;
		this->DrawColoredGUI(ObjID, this->Data[ObjID].X, this->Data[ObjID].Y, eGray150);
	}
}

void Interface::DrawButtonMini(int id, int X, int Y, int res, char* Text)
{
	int StartX = X;
	int StartY = Y;

	this->DrawGUI(id, StartX, StartY);
	this->DrawFormat(eWhite, StartX + 5, StartY + 10, 50, 3, Text);

	if (!res)
	{
		this->Data[id].Attribute = false;
		this->DrawColoredGUI(id, this->Data[id].X, this->Data[id].Y, eGray150);
	}
	else
	{
		this->Data[id].Attribute = true;
		if (this->IsWorkZone(id))
		{
			DWORD Color = eGray100;
			// ----
			if (this->Data[id].OnClick)
			{
				Color = eGray150;
			}
			// ----
			this->DrawColoredGUI(id, this->Data[id].X, this->Data[id].Y, Color);
		}
	}
}

void Interface::DrawCheckLineEx(bool Switch, int Point, int Check, int Line, float X, float Y, int Color, char* Text)
{
	this->DrawGUI(Point, X + 20, Y);	//233
	this->DrawFormat(Color, X + 40, Y + 2, 150, 1, Text);
	if (Switch == true)
	{
		this->DrawGUIY(Check, X + 190, Y - 2, 0);
	}
	else
	{
		this->DrawGUIY(Check, X + 190, Y - 2, 1);
	}
	if (Line)
	{
		this->DrawGUI(Line, X + 35, Y + 12);
	}
}

void Interface::PartUPandDNEx(int Point, int PageUp, int PageDn, int Line, float X, float Y, int Color, int Number, char* Text)
{
	// --
	this->DrawGUI(Point, X + 20, Y);	//293
	this->DrawFormat(Color, X + 40, Y + 2, 150, 1, Text);

	int iPlusX = 15;

	if (this->Data[PageDn].OnClick)
	{
		this->DrawGUIY(PageDn, X + 130 + iPlusX, Y - 2, 1);
	}
	else
	{
		this->DrawGUIY(PageDn, X + 130 + iPlusX, Y - 2, 0);
	}

	pDrawColorButton(0x7880, X + 150 + iPlusX, Y, 20, 13, 0, 0, Color4f(0, 0, 0, 255));

	this->DrawFormat(eWhite, X + 125 + iPlusX, Y + 2, 70, 3, "%d", Number);

	if (this->Data[PageUp].OnClick)
	{
		this->DrawGUIY(PageUp, X + 175 + iPlusX, Y - 2, 1);
	}
	else
	{
		this->DrawGUIY(PageUp, X + 175 + iPlusX, Y - 2, 0);
	}

	this->DrawGUI(Line, X + 35, Y + 12);
	// --
}

bool Interface::ButtonExR(DWORD Event, int ButtonID, bool Type)
{
	if (!this->IsWorkZone(ButtonID))
	{
		return false;
	}

	if (Type == true)
	{
		if (!this->Data[ButtonID].Attribute)
		{
			return false;
		}
	}

	// ----
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[ButtonID].EventTick);
	// ----

	if (Event == WM_RBUTTONDOWN && this->Data[ButtonID].OnClick == false)
	{
		this->Data[ButtonID].OnClick = true;
		//return false;
	}

	if (Event == WM_RBUTTONUP && this->Data[ButtonID].OnClick == true)
	{
		this->Data[ButtonID].OnClick = false;
		return true;
	}
	// ----
	if (Delay < 500)
	{
		return false;
	}
	// ----
	this->Data[ButtonID].OnClick = false;
	// ----
	this->Data[ButtonID].EventTick = GetTickCount();
	// ----
	return false;
}

void Interface::DrawItem1(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse)
{
	glMatrixMode(0x1701);
	glPushMatrix();
	glLoadIdentity();

	sub_6363D0_Addr(0, 0, *(GLsizei*)MAIN_RESOLUTION_X, *(GLsizei*)MAIN_RESOLUTION_Y);

	float v2 = *(float*)MAIN_RESOLUTION_X / *(float*)MAIN_RESOLUTION_Y;
	sub_6358A0_Addr(1.0, v2, *(float*)0xE61E38, *(float*)0xE61E3C);
	glMatrixMode(0x1700);
	glPushMatrix();
	glLoadIdentity();

	sub_635830_Addr((LPVOID)0x87933A0);
	sub_635DE0_Addr();
	sub_635E40_Addr();

	pDrawItemModel(PosX, PosY, Width, Height, ItemID, Level, Excl, Anc, OnMouse);

	glMatrixMode(0x1700u);
	glPopMatrix();
	glMatrixMode(0x1701u);
	glPopMatrix();

	glColor3f(1, 1, 1);
	pSetBlend(false);
}

void Interface::DrawItemToolTipText(void* item, int x, int y)
{
	static DWORD mem = 0;
	_asm
	{
		PUSH 0
		PUSH 0
		PUSH 0
		PUSH item
		PUSH y
		PUSH x
		MOV mem, 0x00861110
		CALL mem
		MOV ECX, EAX
		MOV mem, 0x00861AA0
		CALL mem
		MOV ECX, EAX
		MOV mem, 0x007E3E30
		CALL mem
	}
}

void Interface::KeyBoxEvent(DWORD Event, char* kText, int MaxText)
{
	int Len = strlen(kText);

	if (kText[0] == '0')
	{
		kText[0] = 0;
	}

	switch (Event)
	{
	case VK_0:
	case VK_NUMPAD0:
	{
		if (Len < MaxText)
		{
			strcat(kText, "0");
		}
	}
	break;
	case VK_1:
	case VK_NUMPAD1:
	{
		if (Len < MaxText)
			strcat(kText, "1");
	}
	break;
	case VK_2:
	case VK_NUMPAD2:
	{
		if (Len < MaxText)
			strcat(kText, "2");
	}
	break;
	case VK_3:
	case VK_NUMPAD3:
	{
		if (Len < MaxText)
			strcat(kText, "3");
	}
	break;
	case VK_4:
	case VK_NUMPAD4:
	{
		if (Len < MaxText)
			strcat(kText, "4");
	}
	break;
	case VK_5:
	case VK_NUMPAD5:
	{
		if (Len < MaxText)
			strcat(kText, "5");
	}
	break;
	case VK_6:
	case VK_NUMPAD6:
	{
		if (Len < MaxText)
			strcat(kText, "6");
	}
	break;
	case VK_7:
	case VK_NUMPAD7:
	{
		strcat(kText, "7");
	}
	break;
	case VK_8:
	case VK_NUMPAD8:
	{
		if (Len < MaxText)
			strcat(kText, "8");
	}
	break;
	case VK_9:
	case VK_NUMPAD9:
	{
		if (Len < MaxText)
			strcat(kText, "9");
	}
	break;
	case VK_BACK:
	{
		if (Len > 0)
			kText[Len - 1] = 0;
	}
	break;
	}

	if (kText[0] == 0)
	{
		strcpy(kText, "0");
	}
}

void Interface::OpenWindowEx(int WindowID)
{
	if (WindowID < 0 || WindowID > MAX_WINDOW_EX)
	{
		return;
	}

	this->WindowEx[WindowID] = 1;

	pSetCursorFocus = true;
}
// ----------------------------------------------------------------------------------------------

void Interface::CloseWindowEx(int WindowID)
{
	if (WindowID < 0 || WindowID > MAX_WINDOW_EX)
	{
		return;
	}

	this->WindowEx[WindowID] = 0;
}
// ----------------------------------------------------------------------------------------------
//void Interface::DrawWindow(int ObjMain, int ObjTitle, int ObjFrame, int ObjFooter, int Repeat, float X, float Y, char* Text)
//{
//	float StartY = Y;
//	float StartX = X;
//
//	gInterface.DrawGUI(ObjMain, StartX, StartY + 2);
//	gInterface.DrawGUI(ObjTitle, StartX, StartY);
//	StartY = gInterface.DrawRepeatGUI(ObjFrame, StartX, StartY + 67.0, Repeat);
//	gInterface.DrawGUI(ObjFooter, StartX, StartY);
//
//	gInterface.DrawFormat(eGold, StartX + 10, Y + 10, 210, 3, Text);
//}

void Interface::DrawGUIY(short ObjectID, float PosX, float PosY, int Type)
{
	//if( this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1 )
	{
		this->Data[ObjectID].X = PosX;
		this->Data[ObjectID].Y = PosY;
		this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;
		this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	}
	// ----

	pDrawButton(this->Data[ObjectID].ModelID, PosX, PosY, this->Data[ObjectID].Width, this->Data[ObjectID].Height, 0.0, (Type * this->Data[ObjectID].Height));
	/*
	pDrawGUI(this->Data[ObjectID].ModelID, PosX, PosY,
	this->Data[ObjectID].Width, this->Data[ObjectID].Height);*/
}

#endif
void Interface::DrawColoredGUI(short ObjectID, float X, float Y, DWORD Color)
{
	if( this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1 )
	{
		this->Data[ObjectID].X		= X;
		this->Data[ObjectID].Y		= Y;
		this->Data[ObjectID].MaxX	= X + this->Data[ObjectID].Width;
		this->Data[ObjectID].MaxY	= Y + this->Data[ObjectID].Height;
	}
	// ----
	pDrawColorButton(this->Data[ObjectID].ModelID, X, Y, 
		this->Data[ObjectID].Width, this->Data[ObjectID].Height, 0, 0, Color);
}

void Interface::DrawMenu()
{
	if (gProtect.m_MainInfo.CustomMenuSwitch != 1)
	{
		return;
	}

	if (this->Data[eMenu].OnShow)
	{
		this->Data[eMenu].OnShow = false;
	}

	if (this->CheckWindow(ObjWindow::MoveList) || this->CheckWindow(ObjWindow::CashShop) || this->CheckWindow(ObjWindow::SkillTree) || this->CheckWindow(ObjWindow::FullMap)
		||  (this->CheckWindow(Inventory) 
		&& this->CheckWindow(ExpandInventory) 
		&& this->CheckWindow(Store))
		||  (this->CheckWindow(Inventory) 
		&& this->CheckWindow(ExpandInventory) 
		&& this->CheckWindow(Character))
		||  (this->CheckWindow(Inventory) 
		&& this->CheckWindow(Warehouse) 
		&& this->CheckWindow(ExpandWarehouse)) )
	{
		CloseMenuWindow();
		return;
	}
	
	this->Data[eMenu].OnShow = true;
}

bool Interface::EventDrawMenu_Open(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eMenu].EventTick);
	if (!this->Data[eMenu].OnShow || !IsWorkZone(eMenu))
	{
		return false;
	}
	if (Event == WM_LBUTTONDOWN)
	{
		
	if(gProtect.m_MainInfo.CustomInterfaceType != 3 || gProtect.m_MainInfo.CustomInterfaceType != 4)
	{
		pSetCursorFocus = false;
	}
		this->Data[eMenu].OnClick = true;
		return true;
	}
	this->Data[eMenu].OnClick = false;
	if (Delay < 500)
	{
		return false;
	}
	this->Data[eMenu].EventTick = GetTickCount();
	if (CheckMenuWindow())
	{
		CloseMenuWindow();
	}
	else
	{
		CloseCustomWindow();
		OpenMenuWindow();
	}
	return false;
}

void Interface::DrawMenuOpen()
{
	if (gInterface.CheckWindow(Character)
	|| gInterface.CheckWindow(Warehouse)
	|| gInterface.CheckWindow(ChaosBox)
	|| gInterface.CheckWindow(Store)
	|| gInterface.CheckWindow(OtherStore)
	|| gInterface.CheckWindow(ExpandInventory)
	|| gInterface.CheckWindow(Shop)
	|| gInterface.CheckWindow(Trade)
	|| gInterface.CheckWindow(LuckyCoin1)
	|| gInterface.CheckWindow(NPC_ChaosMix))
	{
		return;
	}
	//--
	if (gProtect.m_MainInfo.CustomMenuSwitch != 1 || !this->Data[eMenu_MAIN].OnShow || pCheckWindow(pWindowThis(), 35))
	{
		return;
	}
	pSetCursorFocus = true;
	float MainWidth = 230.0;
	float StartY = 25;
	float StartX = (MAX_WIN_WIDTH / 2) - (MainWidth / 2);
	float MainCenter = StartX + (MainWidth / 3);
	float ButtonX = MainCenter - (29.0 / 2);

	this->DrawAnimatedGUI(eMenu_MAIN, StartX, StartY + 2);
	this->DrawAnimatedGUI(eMenu_TITLE, StartX, StartY);
	StartY = this->DrawRepeatGUI(eMenu_FRAME, StartX, StartY + 67.0, 18);
	this->DrawAnimatedGUI(eMenu_FOOTER, StartX, StartY);
	this->DrawAnimatedGUI(eMenu_CLOSE, StartX + MainWidth - this->Data[eMenu_CLOSE].Width, this->Data[eMenu_MAIN].Y - 2);

	if (this->IsWorkZone(eMenu_CLOSE))
	{
		DWORD Color = eGray100;
		if (this->Data[eMenu_CLOSE].OnClick)
		{
			Color = eGray150;
		}
		this->DrawColoredGUI(eMenu_CLOSE, this->Data[eMenu_CLOSE].X, this->Data[eMenu_CLOSE].Y, Color);
		this->DrawToolTip(this->Data[eMenu_CLOSE].X + 5, this->Data[eMenu_CLOSE].Y + 25, gConfig.TSPK_TEXT_ENGINE[26]);
	}

	this->DrawFormat(eGold, StartX + 10, this->Data[eMenu_MAIN].Y + 8, 210, 3, gConfig.TSPK_TEXT_ENGINE[39]);
	this->DrawFormat(eBlue, StartX + 10, this->Data[eMenu_MAIN].Y + 30, 210, 3, gConfig.TSPK_TEXT_ENGINE[106], gObjUser.lpPlayer->Name);
	this->DrawAnimatedGUI(eMenu_DIV, StartX, this->Data[eMenu_MAIN].Y + 33);
	float CurrentMove;
	int BtCount = -1;
	int BtStart = StartY + 48;

	int ObjectIDs[ButtonMenuSpk];
	for (int i = 0; i < ButtonMenuSpk; ++i) 
	{
		ObjectIDs[i] = eMenu_OPT1 + i;
	}
	for(int n = 0; n < ButtonMenuSpk; n++)
	{
		if(gProtect.m_MainInfo.MenuButtons[n] == 1)
		{
			BtCount++;
		}
		else
		{
			continue;
		}

		CurrentMove = 0.0;
		if (IsWorkZone(ObjectIDs[n]))
		{
			if (this->Data[ObjectIDs[n]].OnClick)
			{
				if( gProtect.m_MainInfo.CustomInterfaceType == 3 || gProtect.m_MainInfo.CustomInterfaceType == 4 )
				{	
					PlayBuffer(25, 0, 0);
					CurrentMove = 29;
				}
			}
		}
		
		int SoButton = ButtonMenuSpk;
		float CurY = 310.0f;
		COLORREF gColorString = RGB(255, 255, 255);
		HFONT MenuSample;
		if (BtCount %2 == 0)
		{
			this->DrawButton(ObjectIDs[n], StartX	+ 6,	BtStart + (27 * (BtCount/2))		- CurY, 0, CurrentMove);
			gToolKit.CreateFontNew(StartX + 6, BtStart + (27 * (BtCount / 2)) + 9 - CurY, 108, 3,13,700, gConfig.MenuGame_TextVN[((n == SoButton) ? 40 : 1 + n)], gColorString,MenuSample);
			//this->DrawFormat(eWhite								, StartX	+ 6,	BtStart + (30 * (BtCount/2)) + 9	- CurY, 108, 3,gConfig.MenuGame_TextVN[(( n == SoButton) ? 40 : 1 + n)]);	
		}
		else
		{
			this->DrawButton(ObjectIDs[n], StartX + (MainWidth) - (108 )	- 9,	BtStart + (27 * (BtCount/2))		- CurY, 0, CurrentMove);
			gToolKit.CreateFontNew(StartX + (MainWidth)-(108) - 9, BtStart + (27 * (BtCount / 2)) + 9 - CurY, 108, 3, 13, 700, gConfig.MenuGame_TextVN[((n == SoButton) ? 40 : 1 + n)], gColorString, MenuSample);
			//this->DrawFormat(eWhite, StartX + (MainWidth) - (108 )			- 9,	BtStart + (30 * (BtCount/2)) + 9	- CurY, 108, 3,gConfig.MenuGame_TextVN[(( n == SoButton) ? 40 : 1 + n)]);
		}
	}
}

bool Interface::SPKEventClick(DWORD Event)
{
	if (gInterface.Data[eMenu_MAIN].OnShow == false)
	{
		return false;
	}
	else
	{
		DWORD CurrentTick = GetTickCount();
		for (int i = 0; i < ButtonMenuSpk; i++)
		{
			DWORD Delay = (CurrentTick - this->Data[eMenu_OPT1 + i].EventTick);	
			if(gInterface.IsWorkZone(eMenu_OPT1 + i))
			{
				if(Event == WM_LBUTTONDOWN)
				{
					this->Data[eMenu_OPT1 + i].OnClick = true; return true;
				}
				this->Data[eMenu_OPT1 + i].OnClick = false;
				if(Delay < 500)
				{
					return false;
				}
				switch(eMenu_OPT1 + i)
				{
					case eMenu_OPT1: gCETime.OpenWindow();					break;
					case 
						eMenu_OPT2: gNewVip.SendMenuButton();					
						//
																					break;
					case eMenu_OPT3: gRanking.SendMenuButton();						break;
					case eMenu_OPT4: gCustomCommandInfo.OpenCommandWindow()	;		break;
					case eMenu_OPT5: gCustomJewelBank.OpenWindow();					break;
					//case eMenu_OPT6: gTuLuyen.SendMenuButton();						break;
					case eMenu_OPT7: gPartySearch.SwitchPartySettingsWindowState();	break;
					case eMenu_OPT8: gPartySearch.SendMenuButton();					break;
					case eMenu_OPT9: gQuanHam.SendMenuButton();						break;
					case eMenu_OPT10: gDanhHieu.SendMenuButton();					break;
					case eMenu_OPT11: ThueFlag.OpenFlag();							break;
					case eMenu_OPT12: G_SpkRelife.SendMenuButton();					break;
					case eMenu_OPT13: gLuckySpin.SwitchLuckySpinWindowState();		break;
					case eMenu_OPT14: gNewMocNap.OpenWindowMocNap();				break;
					case eMenu_OPT15: gNewCashShop.OpenCustomShop();				break;
					case eMenu_OPT16: break;
					case eMenu_OPT17: gTaiKhoan.OpenWindowsChangePass();			break;
					case eMenu_OPT18: break;
					case eMenu_OPT19: gResetChange.OpenResetChange();				break; 	
					case eMenu_OPT20: gHonHoan.SendMenuButton();					break; 					
					default:
					break;
				}
				this->CloseMenuWindow();			
				gInterface.Data[eMenu_OPT1 + i].EventTick = GetTickCount();
			}
		}
		return false;
	}	
}

bool Interface::MiniMapCheck()
{
	bool visual = false;

	if ( gInterface.CheckWindow(13) && gInterface.CheckWindow(Character)
    || gInterface.CheckWindow(8)
    || gInterface.CheckWindow(12)
    || gInterface.CheckWindow(9)
    || gInterface.CheckWindow(7)
    || gInterface.CheckWindow(14)
    || gInterface.CheckWindow(15)
    || gInterface.CheckWindow(60)
    || gInterface.CheckWindow(76) )
	{
		visual = true;
	}
	else
	{
		if ( gInterface.CheckWindow(16) && (gInterface.CheckWindow(4)||gInterface.CheckWindow(69)) )
		{
			visual = true;
		}
		else
		{
			if ( gInterface.CheckWindow(16) && gInterface.CheckWindow(11) )
			{
				visual = true;
			}
			else
			{
				if ( gInterface.CheckWindow(27) )
				{
					visual = true;
				}
				else
				{
					if ( gInterface.CheckWindow(13)
					|| gInterface.CheckWindow(16)
					|| gInterface.CheckWindow(3)
					|| gInterface.CheckWindow(21)
					|| gInterface.CheckWindow(6)
					|| gInterface.CheckWindow(22)
					|| gInterface.CheckWindow(23)
					|| gInterface.CheckWindow(24)
					|| gInterface.CheckWindow(4)
					|| gInterface.CheckWindow(18)
					|| gInterface.CheckWindow(10)
					|| gInterface.CheckWindow(5)
					|| gInterface.CheckWindow(25)
					|| gInterface.CheckWindow(26)
					|| gInterface.CheckWindow(19)
					|| gInterface.CheckWindow(20)
					|| gInterface.CheckWindow(58)
					|| gInterface.CheckWindow(59)
					|| gInterface.CheckWindow(62)
					|| gInterface.CheckWindow(73)
					|| gInterface.CheckWindow(68)
					|| gInterface.CheckWindow(69)
					|| gInterface.CheckWindow(70)
					|| gInterface.CheckWindow(66)
					|| gInterface.CheckWindow(75)
					|| gInterface.CheckWindow(74) )
					{
						visual = true;
					}
					else
					{
						if ( gInterface.CheckWindow(79) )
						{
							if ( gInterface.CheckWindow(80) )
							{
								visual = true;
							}
							else
							{
								visual = true;
							}	
						}
					}
				}
			}
		}
	}
  
	if ( gInterface.CheckWindow(77) )
	{
		if ( gInterface.CheckWindow(Warehouse) ||
			gInterface.CheckWindow(ChaosBox) ||
			gInterface.CheckWindow(Store) ||
			gInterface.CheckWindow(OtherStore) ||
			gInterface.CheckWindow(Character))
		{
			visual = true;
		}
		else
		{
			visual = true;
		}
	}
	else if ( gInterface.CheckWindow(78) )
	{
			visual = true;
	}
	return visual;
}

bool Interface::CheckMap()
{
	switch(gObjUser.m_MapNumber)
	{
		case eMapNumber::Lorencia:	return false;	break;
		case eMapNumber::Dungeon:	return false;	break;
		case eMapNumber::Devias:	return false;	break;
		case eMapNumber::Noria:		return false;	break;
		case eMapNumber::LostTower:	return false;	break;
		case eMapNumber::Stadium:	return false;	break;
		case eMapNumber::Atlans:	return false;	break;
		case eMapNumber::Tarkan:	return false;	break;
		case eMapNumber::Elbeland:	return false;	break;
		case eMapNumber::Icarus:	return false;	break;
		case eMapNumber::Trials:	return false;	break;
		case eMapNumber::Aida:		return false;	break;
		case eMapNumber::Crywolf:	return false;	break;
		case eMapNumber::Kanturu1:	return false;	break;
		case eMapNumber::Kanturu3:	return false;	break;
		case eMapNumber::Barracks:	return false;	break;
		case eMapNumber::Calmness:	return false;	break;
		case eMapNumber::Raklion:	return false;	break;
		case eMapNumber::Vulcanus:	return false;	break;
		case eMapNumber::Karutan1:	return false;	break;
		case eMapNumber::Karutan2:	return false;	break;
		default:
		return true;
		break;
	}
}

void Interface::CloseCustomWindow()
{
	this->CloseMenuWindow();
	this->Data[eRankPANEL_MAIN].OnShow		= false;
	this->Data[eEventTimePANEL_MAIN].OnShow = false;
	this->Data[eCommand_MAIN].OnShow		= false;

	this->Data[eWindow_NangCapHonHoan].OnShow	= false;
	this->Data[eWindow_NangCapDanhHieu].OnShow	= false;
	this->Data[eWindow_NangCapQuanHam].OnShow	= false;
	this->Data[eWindow_NangCapTuChan].OnShow	= false;
	this->Data[eChangePass_Main].OnShow			= false;

	if(gProtect.m_MainInfo.CustomInterfaceType != 3 || gProtect.m_MainInfo.CustomInterfaceType != 4)
	{
		pSetCursorFocus = false;
	}	
}

void Interface::DrawItem(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse)
{

	if (this->CheckWindow(ObjWindow::MoveList) || this->CheckWindow(ObjWindow::CashShop) || this->CheckWindow(ObjWindow::SkillTree) || this->CheckWindow(ObjWindow::FullMap)
		||  (this->CheckWindow(Inventory) 
		&& this->CheckWindow(ExpandInventory) 
		&& this->CheckWindow(Store)) 
		||  (this->CheckWindow(Inventory) 
		&& this->CheckWindow(Warehouse) 
		&& this->CheckWindow(ExpandWarehouse)) )
	{
		return;
	}

	pSetBlend(true);
	glMatrixMode(0x1701);
	glPushMatrix();
	glLoadIdentity();

	sub_6363D0_Addr(0, 0, *(GLsizei*)MAIN_RESOLUTION_X, *(GLsizei*)MAIN_RESOLUTION_Y);

	float v2 = *(float*)MAIN_RESOLUTION_X / *(float*)MAIN_RESOLUTION_Y;

	if (ItemID == 406)
	{
		sub_6358A0_Addr(0.4, v2, *(float*)0xE61E38, *(float*)0xE61E3C); //tamanho do bmd
	}
	else if (ItemID == 407)
	{
		sub_6358A0_Addr(0.5, v2, *(float*)0xE61E38, *(float*)0xE61E3C); //tamanho do bmd
	}
	else
	{
		sub_6358A0_Addr(0.7, v2, *(float*)0xE61E38, *(float*)0xE61E3C); //tamanho do bmd
	}

	glMatrixMode(0x1700);
	glPushMatrix();
	glLoadIdentity();

	sub_635830_Addr((LPVOID)0x87933A0); 
	sub_635DE0_Addr();
	sub_635E40_Addr();

	glClear(0x100);

	VAngle v45;

	unsigned __int8 v44 = 1; //0 = parado / 1 = girando

	sub_6359B0_Addr(PosX, PosY, (int)&v45, 0); //vi tri bmd
	sub_5CA0D0_Addr(ItemID, Level, Excl, Anc, (int)&v45, v44, 0); //chức năng hiển thị BMD
	
	sub_636720_Addr();

	glMatrixMode(0x1700);
	glPopMatrix();
	glMatrixMode(0x1701);
	glPopMatrix();

	sub_637770_Addr();

	glColor3f(1,1,1);
	pSetBlend(false);
}

void Interface::DrawConfirmOpen()
{
	if(!this->CheckWindow(Shop) && this->Data[eCONFIRM_MAIN].OnShow == true)
	{
		this->Data[eCONFIRM_MAIN].OnShow = false;
	}

	if ((GetTickCount() - this->Data[eCONFIRM_BTN_OK].EventTick) < 100)
	{
		this->Data[eCONFIRM_MAIN].OnShow = false;
	}

	if ((GetTickCount() - this->Data[eCONFIRM_BTN_CANCEL].EventTick) < 100)
	{
		this->Data[eCONFIRM_MAIN].OnShow = false;
	}

	if( !this->Data[eCONFIRM_MAIN].OnShow )
	{
		return;
	}

	float StartX;
	if( gProtect.m_MainInfo.CustomInterfaceType == 3 )
	{
		StartX = 205.0f;
	}
	else
	{
		StartX = 25.0f;
	}

	float MainWidth			= 230.0;
	float MainHeight		= 130.0;
	float StartBody			= 90.0;
	float StartY			= 90.0;
	
	float MainCenter		= StartX + (MainWidth / 3);
	float ButtonX			= MainCenter - (float)(29.0 / 2);

	gCentral.PrintDropBox(StartX, StartY, MainWidth, MainHeight, 0, 0);

	this->DrawFormat(eGold, (int)StartX + 10, (int)StartBody + 10, 210, 3, gCustomMessage.GetMessage(66));

	this->DrawFormat(eGold, (int)StartX + 10, (int)StartBody + 40, 210, 3, gCustomMessage.GetMessage(67));

	this->DrawButton(eCONFIRM_BTN_OK, (int)StartX+40, (int)StartBody + 70, 0, 0);

	if( this->IsWorkZone(eCONFIRM_BTN_OK) )
	{
		int ScaleY = 30;
		if( this->Data[eCONFIRM_BTN_OK].OnClick )
		{
			ScaleY = 60;
		}
		this->DrawButton(eCONFIRM_BTN_OK, (int)StartX+40, (int)StartBody + 70, 0, ScaleY);
	}

	this->DrawButton(eCONFIRM_BTN_CANCEL, (int)StartX+140, (int)StartBody + 70, 0, 0);

	if( this->IsWorkZone(eCONFIRM_BTN_CANCEL) )
	{
		int ScaleY = 30;
		if( this->Data[eCONFIRM_BTN_CANCEL].OnClick )
		{
			ScaleY = 60;
		}
		this->DrawButton(eCONFIRM_BTN_CANCEL, (int)StartX+140, (int)StartBody + 70, 0, ScaleY);
	}
}

bool Interface::EventConfirm_OK(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eCONFIRM_BTN_OK].EventTick);
	if (!this->Data[eCONFIRM_MAIN].OnShow || !IsWorkZone(eCONFIRM_BTN_OK))
	{
		return false;
	}
	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[eCONFIRM_BTN_OK].OnClick = true;
		return true;
	}
	this->Data[eCONFIRM_BTN_OK].OnClick = false;;
	if (Delay < 500)
	{
		return false;
	}
	this->Data[eCONFIRM_BTN_OK].EventTick = GetTickCount();
	PMSG_ITEM_BUY_RECV pMsg;
	pMsg.header.set(0xF3, 0xED,sizeof(pMsg));
	pMsg.slot = this->ConfirmSlot;
	DataSend((BYTE*)&pMsg,pMsg.header.size);
	this->Data[eCONFIRM_MAIN].OnShow = false;
	if(gProtect.m_MainInfo.CustomInterfaceType != 3 || gProtect.m_MainInfo.CustomInterfaceType != 4)
	{
		pSetCursorFocus = false;
	}
	return false;
}

bool Interface::EventConfirm_CANCEL(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eCONFIRM_BTN_CANCEL].EventTick);
	if (!this->Data[eCONFIRM_MAIN].OnShow || !IsWorkZone(eCONFIRM_BTN_CANCEL))
	{
		return false;
	}
	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[eCONFIRM_BTN_CANCEL].OnClick = true;
		return true;
	}
	this->Data[eCONFIRM_BTN_CANCEL].OnClick = false;;
	if (Delay < 500)
	{
		return false;
	}
	this->Data[eCONFIRM_BTN_CANCEL].EventTick = GetTickCount();
	this->Data[eCONFIRM_MAIN].OnShow = false;
	if(gProtect.m_MainInfo.CustomInterfaceType != 3 || gProtect.m_MainInfo.CustomInterfaceType != 4)
	{
		pSetCursorFocus = false;
	}
	return false;
}

void Interface::DrawBarForm(float PosX, float PosY, float Width, float Height, GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
{
	pSetBlend(true);
	glColor4f((GLfloat)0.0, (GLfloat)0.0, (GLfloat)0.0, (float)0.8);
	pDrawBarForm(PosX, PosY, Width, Height, 0.0f, 0);
	pGLSwitchBlend();
	pGLSwitch();
	glColor3f(1.0, 1.0, 1.0);
	pSetBlend(false);
}
// ----------------------------------------------------------------------------------------------
bool Interface::CheckWindowEx(int WindowID)
{
	if (WindowID < 0 || WindowID > MAX_WINDOW_EX)
	{
		return 0;
	}
	return this->WindowEx[WindowID];
}


void Interface::SwitchChatExpand()
{

	if((GetTickCount() - gInterface.Data[chatbackground].EventTick) < 1000 ||this->CheckWindow(ChatWindow))
	{
		return;
	}

	gInterface.Data[chatbackground].EventTick = GetTickCount();

	if (SeparateChat != 0)
	{
		gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[6]);
		SeparateChat = 0;
		WritePrivateProfileStringA("Setting","SeparateChat","0","./Settings.ini");
	}
	else 
	{
		gInterface.DrawMessage(1, gConfig.TSPK_TEXT_ENGINE[7]);
		SeparateChat = 1;
		WritePrivateProfileStringA("Setting","SeparateChat","1","./Settings.ini");
	}
		gChatExpanded.Switch();
}

void Interface::OpenConfig(int type)
{
	if(type == 0)
	{
		if( (GetTickCount() - gInterface.Data[ePLAYER_POINT].EventTick) < 400 
			|| this->CheckWindow(ChatWindow) 
			|| this->CheckWindow(MuHelper) 
			|| this->CheckWindow(Inventory) 
			|| this->CheckWindow(Store) 
			|| this->CheckWindow(Character) 
			|| this->CheckWindow(CreateGuild) )
		{
			return;
		}

		gInterface.Data[ePLAYER_POINT].EventTick = GetTickCount();

		if (pCheckWindow(pWindowThis(), 35))
		{
			pCloseWindow(pWindowThis(), 35);
		}
		else 
		{
			pOpenWindow(pWindowThis(), 35);
		}
	}
	else if(type == 1 )
	{
		if( (GetTickCount() - gInterface.Data[ePLAYER_POINT].EventTick) < 400 || OpenSwicthSkill == 0)
		{
			return;
		}

		gInterface.Data[ePLAYER_POINT].EventTick = GetTickCount();

		if (SkillPage == 1)
		{
			SkillPage = 2;
		}
		else
		{
			SkillPage = 1;
		}
	}

	PlayBuffer(25, 0, 0);
}
void Interface::SwitchCamera()
{

	if(gProtect.m_MainInfo.DisableHelper == 0)
	{
		if( (GetTickCount() - gInterface.Data[eCamera3DSwitch].EventTick) < 1000 )
		{
			return;
		}

		if( pMapNumber == 62 )
		{
			gInterface.DrawMessage(1, CameraNotAc);
			gCamera.Restore();
		}

		gInterface.Data[eCamera3DSwitch].EventTick = GetTickCount();

		gCamera.Toggle();

		if (gCamera.getEnabled())
		{
			gInterface.DrawMessage(1, CameraOn);
		}
		else
		{
			gInterface.DrawMessage(1, CameraOff);
		}
	}
}

void Interface::CameraInit(){

	if((GetTickCount() - gInterface.Data[eCamera3DInit].EventTick) < 1000 )
	{
		return;
	}

	gInterface.Data[eCamera3DInit].EventTick = GetTickCount();

	if (gCamera.getEnabled())
	{
		gInterface.DrawMessage(1, CameraDefault);
		gCamera.Restore();
	}
}

bool Interface::Button(DWORD Event, int WinID, int ButtonID, bool Type)
{
	if (!this->IsWorkZone(ButtonID))
	{
		return false;
	}

	if (Type == true)
	{
		if (!this->Data[ButtonID].Attribute)
		{
			return false;
		}
	}
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[ButtonID].EventTick);

	if (Event == WM_LBUTTONDOWN  && this->Data[ButtonID].OnClick == false)
	{
		this->Data[ButtonID].OnClick = true;
	}

	if (Event == WM_LBUTTONUP && this->Data[ButtonID].OnClick == true)
	{
		this->Data[ButtonID].OnClick = false;
		return true;
	}
	if (Delay < 500)
	{
		return false;
	}
	this->Data[ButtonID].OnClick = false;
	this->Data[ButtonID].EventTick = GetTickCount();
	return false;
}

void Interface::EventNewInterface_All(DWORD Event){
	DWORD CurrentTick = GetTickCount();
	if (this->CheckWindow(ChaosBox))
	{
		return;
	}
	
	if (IsWorkZone(eFastMenu))
	{
		DWORD Delay = (CurrentTick - this->Data[eFastMenu].EventTick);
		if (Event == WM_LBUTTONDOWN) {
			this->Data[eFastMenu].OnClick = true;
			return;
		}
		this->Data[eFastMenu].OnClick = false;
		if (Delay < 500) {
			return;
		}
		this->Data[eFastMenu].EventTick = GetTickCount();
		if (this->CheckWindow(FastMenu)) {
				this->CloseWindow(FastMenu);
		}
		else {
			this->OpenWindow(FastMenu);
		}
	}
	else if (IsWorkZone(eParty))
	{
		DWORD Delay = (CurrentTick - this->Data[eParty].EventTick);
		if (Event == WM_LBUTTONDOWN) {
			this->Data[eParty].OnClick = true;
			return;
		}
		this->Data[eParty].OnClick = false;
		if (Delay < 500) {
			return;
		}
		this->Data[eParty].EventTick = GetTickCount();
		if (this->CheckWindow(Party)) {
			this->CloseWindow(Party);
		}
		else {
			this->OpenWindow(Party);
		}
	}
	
	else if (IsWorkZone(eCharacter))
	{
		DWORD Delay = (CurrentTick - this->Data[eCharacter].EventTick);
		if (Event == WM_LBUTTONDOWN) {
			this->Data[eCharacter].OnClick = true;
			return;
		}
		this->Data[eCharacter].OnClick = false;
		if (Delay < 500) {
			return;
		}
		this->Data[eCharacter].EventTick = GetTickCount();
		if (this->CheckWindow(Character)) {
			this->CloseWindow(Character);
		}
		else {
			this->OpenWindow(Character);
		}
	}
	else if (IsWorkZone(eInventory))
	{
		DWORD Delay = (CurrentTick - this->Data[eInventory].EventTick);
		if (Event == WM_LBUTTONDOWN) {
			this->Data[eInventory].OnClick = true;
			return;
		}
		this->Data[eInventory].OnClick = false;
		if (Delay < 500) {
			return;
		}
		this->Data[eInventory].EventTick = GetTickCount();
		if (this->CheckWindow(Inventory)) {
			this->CloseWindow(Inventory);
		}
		else {
			this->OpenWindow(Inventory);
		}
	}
	else if (IsWorkZone(eFriend))
	{
		DWORD Delay = (CurrentTick - this->Data[eFriend].EventTick);
		if (Event == WM_LBUTTONDOWN) {
			this->Data[eFriend].OnClick = true;
			return;
		}
		this->Data[eFriend].OnClick = false;
		if (Delay < 500) {
			return;
		}
		this->Data[eFriend].EventTick = GetTickCount();
		if (this->CheckWindow(FriendList)) {
			this->CloseWindow(FriendList);
		}
		else {
			this->OpenWindow(FriendList);
		}
	}
	else if (IsWorkZone(eGuild))
	{
		DWORD Delay = (CurrentTick - this->Data[eGuild].EventTick);
		if (Event == WM_LBUTTONDOWN) {
			this->Data[eGuild].OnClick = true;
			return;
		}
		this->Data[eGuild].OnClick = false;
		if (Delay < 500) {
			return;
		}
		this->Data[eGuild].EventTick = GetTickCount();
		if (this->CheckWindow(Guild)) {
			this->CloseWindow(Guild);
		}
		else {
			this->OpenWindow(Guild);
		}
	}
}
void Interface::DrawCoord()
{
	gObjUser.Refresh();

	if (*(DWORD*)MAIN_SCREEN_STATE == 5)
	{
		glColor3f(1.0f, 1.0f, 1.0f);
		pDrawInterfaceNumBer(22, 461, gObjUser.lpViewPlayer->MapPosX, 1);
		pDrawInterfaceNumBer(46, 461, gObjUser.lpViewPlayer->MapPosY, 1);

	}
}

//bool Interface::ButtonEx(DWORD Event, int ButtonID, bool Type)
//{
//	if (!this->IsWorkZone(ButtonID))
//	{
//		return false;
//	}
//	if (Type == true)
//	{
//		if (!this->Data[ButtonID].Attribute)
//		{
//			return false;
//		}
//	}
//	DWORD CurrentTick = GetTickCount();
//	DWORD Delay = (CurrentTick - this->Data[ButtonID].EventTick);
//	if (Event == WM_LBUTTONDOWN && this->Data[ButtonID].OnClick == false)
//	{
//		this->Data[ButtonID].OnClick = true;
//	}
//	if (Event == WM_LBUTTONUP && this->Data[ButtonID].OnClick == true)
//	{
//		this->Data[ButtonID].OnClick = false;
//		return true;
//	}
//	if (Delay < 500)
//	{
//		return false;
//	}
//	this->Data[ButtonID].OnClick = false;
//	this->Data[ButtonID].EventTick = GetTickCount();
//	return false;
//}
bool Interface::ButtonEx(DWORD Event, int ButtonID, bool Type)
{
	if (!this->IsWorkZone3(ButtonID))
	{
		return false;
	}

	if (Type == true)
	{
		if (!this->Data[ButtonID].Attribute)
		{
			return false;
		}
	}

	// ----
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[ButtonID].EventTick);
	// ----

	if (Event == WM_LBUTTONDOWN && this->Data[ButtonID].OnClick == false)
	{
		this->Data[ButtonID].OnClick = true;
		//return false;
	}

	if (Event == WM_LBUTTONUP && this->Data[ButtonID].OnClick == true)
	{
		this->Data[ButtonID].OnClick = false;
		return true;
	}
	// ----
	if (Delay < 500)
	{
		return false;
	}
	// ----
	this->Data[ButtonID].OnClick = false;
	// ----
	this->Data[ButtonID].EventTick = GetTickCount();
	// ----
	return false;
}
//Tue add Function from FOX
bool Interface::IsWorkZone1_2(float X, float Y, float MaxX, float MaxY)
{
	if ((gObjUser.m_CursorX < X || gObjUser.m_CursorX > MaxX) || (gObjUser.m_CursorY < Y || gObjUser.m_CursorY > MaxY))
		return false;

	return true;
}


bool Interface::IsWorkZone2(float X, float Y, float MaxX, float MaxY, bool a5)
{
	if (a5)
	{
		if ((pCursorX < X || pCursorX > X + MaxX) || (pCursorY < Y || pCursorY > Y + MaxY))
			return false;
		return true;
	}
	if ((pCursorX < X || pCursorX > MaxX) || (pCursorY < Y || pCursorY > MaxY))
		return false;
	return true;
}

bool Interface::IsWorkZone3(short ObjectID)
{
	float PosX = this->Data[ObjectID].X;
	float MaxX = PosX + this->Data[ObjectID].Width;
	// ----
	if ((gObjUser.m_CursorX < PosX || gObjUser.m_CursorX > MaxX)
		|| (gObjUser.m_CursorY < this->Data[ObjectID].Y || gObjUser.m_CursorY > this->Data[ObjectID].MaxY))
	{
		return false;
	}
	// ----
	return true;
}

bool Interface::IsWorkZone5(float X, float Y, float MaxX, float MaxY)
{
	if ((gObjUser.m_CursorX < X || gObjUser.m_CursorX > MaxX) || (gObjUser.m_CursorY < Y || gObjUser.m_CursorY > MaxY))
	{
		return false;
	}
	// ---
	return true;
}

//----------------------------------
void testfunc()
{
	glMatrixMode(0x1700u);
	glPopMatrix();
	glMatrixMode(0x1701u);
	glPopMatrix();
}

void Interface::DrawItem2(float PosX, float PosY, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse)
{
	glMatrixMode(0x1701);
	glPushMatrix();
	glLoadIdentity();
	sub_6363D0_Addr(0, 0, *(GLsizei*)MAIN_RESOLUTION_X, *(GLsizei*)MAIN_RESOLUTION_Y);
	float v2 = *(float*)MAIN_RESOLUTION_X / *(float*)MAIN_RESOLUTION_Y;
	sub_6358A0_Addr(1.0, v2, *(float*)0xE61E38, *(float*)0xE61E3C);
	glMatrixMode(0x1700);
	glPushMatrix();
	glLoadIdentity();
	sub_635830_Addr((LPVOID)0x87933A0);
	sub_635DE0_Addr();
	sub_635E40_Addr();
	pDrawItemModel(PosX, PosY, Width, Height, ItemID, Level, Excl, Anc, OnMouse);
	testfunc();
	glColor3f(1, 1, 1);
	pSetBlend(false);
}

void Interface::LoadImages2(char * Folder, int Code, int Arg3, int Arg4, int Arg5)
{
	pLoadImage(Folder, Code, Arg3, Arg4, Arg5,0);
}
void Interface::DrawWindow(int ObjMain, int ObjTitle, int ObjFrame, int ObjFooter, int Repeat, float X, float Y, char* Text)
{
	float StartY = Y;
	float StartX = X;

	gInterface.DrawGUI(ObjMain, StartX, StartY + 2);
	gInterface.DrawGUI(ObjTitle, StartX, StartY);
	StartY = gInterface.DrawRepeatGUI(ObjFrame, StartX, StartY + 67.0, Repeat);
	gInterface.DrawGUI(ObjFooter, StartX, StartY);

	gInterface.DrawFormat(eGold, StartX + 10, Y + 10, 210, 3, Text);
}

bool Interface::IsWorkZone1(float x, float y, float x2, float y2)
{
	return pCursorX >= x && pCursorX <= x + x2 && pCursorY >= y && pCursorY <= y + y2;
}
void Interface::DrawInterfaceDragonLS3()
{
	if (this->CheckWindow(ObjWindow::CashShop)
		|| this->CheckWindow(ObjWindow::FullMap)
		|| this->CheckWindow(ObjWindow::SkillTree)
		|| this->CheckWindow(ObjWindow::MoveList)
		)
	{
		return;
	}
	this->DrawGUI(eDragonLeft, this->Data[eDragonLeft].X, this->Data[eDragonLeft].Y);
}

void Interface::DrawInterfaceDragonRS3()
{
	if (this->MiniMapCheck() || (this->CheckWindow(SkillTree) || this->CheckWindow(CashShop) || this->CheckWindow(FullMap)
		|| this->CheckWindow(FastMenu) || this->CheckWindow(FriendList))
		|| pMapNumber == 39 //Kanturu
		|| pMapNumber == 58 //Selupam
		|| pMapNumber == 64 //Duel Arena
		|| pMapNumber == 65 //Doppelganger
		|| pMapNumber == 66 //Doppelganger
		|| pMapNumber == 67 //Doppelganger
		|| pMapNumber == 68 //Doppelganger
		|| pMapNumber == 69 //Imperial Guardian
		|| pMapNumber == 70 //Imperial Guardian
		|| pMapNumber == 71 //Imperial Guardian
		|| pMapNumber == 72 //Imperial Guardian
		|| pMapNumber == 11	//Blood Castle
		|| pMapNumber == 12	//Blood Castle
		|| pMapNumber == 13	//Blood Castle
		|| pMapNumber == 14	//Blood Castle
		|| pMapNumber == 15	//Blood Castle
		|| pMapNumber == 16	//Blood Castle
		|| pMapNumber == 17	//Blood Castle
		|| pMapNumber == 52	//Blood Castle
		|| pMapNumber == 9	//Devil Square
		|| pMapNumber == 32	//Devil Square
		|| pMapNumber == 18	//Chaos Castle
		|| pMapNumber == 19	//Chaos Castle
		|| pMapNumber == 20	//Chaos Castle
		|| pMapNumber == 21	//Chaos Castle
		|| pMapNumber == 22	//Chaos Castle
		|| pMapNumber == 23	//Chaos Castle
		|| pMapNumber == 53	//Chaos Castle
		|| pMapNumber == 45	//Illusion Temple
		|| pMapNumber == 46	//Illusion Temple
		|| pMapNumber == 47	//Illusion Temple
		|| pMapNumber == 48	//Illusion Temple
		|| pMapNumber == 49	//Illusion Temple
		|| pMapNumber == 50	//Illusion Temple
		|| pMapNumber == 18	//Chaos Castle
		|| pMapNumber == 19	//Chaos Castle
		|| pMapNumber == 20	//Chaos Castle
		|| pMapNumber == 21	//Chaos Castle
		|| pMapNumber == 22	//Chaos Castle
		|| pMapNumber == 23	//Chaos Castle
		|| pMapNumber == 53	//Chaos Castle
		|| pMapNumber == 34 //Crywolf
		|| pMapNumber == 30 //Valley/CastleSiege
		|| pMapNumber == 65 /*DuelArena*/)
	{
		return;
	}
	this->DrawGUI(eDragonRight, this->Data[eDragonRight].X, this->Data[eDragonRight].Y);
}

void Interface::DrawInterfaceS2Menu()
{
	if (IsWorkZone(eParty))
	{
		this->DrawToolTip(345, 420, "Party");
	}
	if (this->CheckWindow(Party))
	{
		gInterface.DrawButton(eParty, 348, 451, 0.0, 0.0);
	}
	if (IsWorkZone(eCharacter))
	{
		this->DrawToolTip(375, 420, "Character");
	}
	if (this->CheckWindow(Character))
	{
		gInterface.DrawButton(eCharacter, 378.5f, 451, 0.0, 0.0);
	}
	if (IsWorkZone(eInventory))
	{
		this->DrawToolTip(405, 420, "Inventory");
	}
	if (this->CheckWindow(Inventory))
	{
		gInterface.DrawButton(eInventory, 409, 451, 0.0, 0.0);
	}
	if (IsWorkZone(eShop))
	{
		this->DrawToolTip(430, 420, "CashShop");
	}
	if (this->CheckWindow(CashShop))
	{
		gInterface.DrawButton(eShop, 439.5f, 451, 0.0, 0.0);
	}
	if (IsWorkZone(eFriend))
	{
		this->DrawToolTip(580, 420, "Friends");
	}
	if (this->CheckWindow(FriendList))
	{
		gInterface.DrawButton(eFriend, 581, 433, 0.0, 0.0);
	}
	if (IsWorkZone(eGuild))
	{
		this->DrawToolTip(580, 444, "Guild");
	}
	if (this->CheckWindow(Guild))
	{
		gInterface.DrawButton(eGuild, 581, 457, 0.0, 0.0);
	}
	if (IsWorkZone(eFastMenu))
	{
		this->DrawToolTip(13, 420, "System");
	}
	if (this->CheckWindow(FastMenu))
	{
		gInterface.DrawButton(eFastMenu, 6, 433, 0.0, 0.0);
	}
}
//tue add Notice 
void Interface::DrawGU1(short ObjectID, float PosX, float PosY)
{
	if (this->Data[ObjectID].X == -1 || this->Data[ObjectID].Y == -1)
	{
		this->Data[ObjectID].X = PosX;
		this->Data[ObjectID].Y = PosY;
		this->Data[ObjectID].MaxX = PosX + this->Data[ObjectID].Width;
		this->Data[ObjectID].MaxY = PosY + this->Data[ObjectID].Height;
	}

	pDrawGUI(this->Data[ObjectID].ModelID, PosX, PosY, this->Data[ObjectID].Width, this->Data[ObjectID].Height);
}
//==========================================
//tue add News 
void Interface::DrawNewsWindow()
{
	if (gProtect.m_MainInfo.CustomInterfaceType == 3)
	{
		if (!this->Data[eNEWS_MAIN].OnShow)
		{
			return;
		}

		float MainWidth = 230.0;
		float MainHeight = 313.0;
		float StartY = 100.0;
		float StartX = (MAX_WIN_WIDTH / 2) - (MainWidth / 2);
		float MainCenter = StartX + (MainWidth / 3);
		float ButtonX = MainCenter - (29.0 / 2);

		this->DrawGUI(eNEWS_TITLE, StartX, StartY);
		this->DrawGUI(eNEWS_FOOTER, StartX, StartY);
		gCentral.PrintDropBox(StartX, StartY, MainWidth, MainHeight, 0, 0);
		this->DrawGUI(eNEWS_CLOSE, StartX + MainWidth - this->Data[eNEWS_CLOSE].Width, this->Data[eNEWS_TITLE].Height + this->Data[eNEWS_CLOSE].Height + 2);

		if (this->IsWorkZone1(eNEWS_CLOSE))
		{
			DWORD Color = eGray100;

			if (this->Data[eNEWS_CLOSE].OnClick)
			{
				Color = eGray150;
			}

			this->DrawColoredGUI(eNEWS_CLOSE, this->Data[eNEWS_CLOSE].X, this->Data[eNEWS_CLOSE].Y, Color);
			this->DrawToolTip(this->Data[eNEWS_CLOSE].X + 5, this->Data[eNEWS_CLOSE].Y + 25, "Close");
		}

		this->DrawFormat(eGold, StartX + 10, 110, 210, 3, "News Board");

		if (this->Data[eNEWS_MAIN].Attribute == 0)
		{
			for (int i = 0; i < gNewsBoard.m_LoadedCount; i++)
			{
				this->DrawGUI(eNEWS_INFOBG, StartX + 30, 140 + (i * 21));

				if (IsWorkZone1(StartX + 30, 140 + (i * 21), StartX + 200, 160 + (i * 21)))
				{
					this->DrawColoredGUI(eNEWS_INFOBG, StartX + 30, 140 + (i * 21), pMakeColor(255, 204, 20, 200));
				}

				this->DrawFormat(eGold, StartX + 18, 142 + (i * 21), 65, 3, gNewsBoard.m_Data[i].Title.Date);
				this->DrawFormat(eOrange, StartX + 18, 148 + (i * 21), 65, 3, gNewsBoard.m_Data[i].Title.Time);
				this->DrawFormat(eWhite, StartX + 80, 145 + (i * 21), 190, 1, gNewsBoard.m_Data[i].Title.Text);
			}

			this->DrawFormat(eBlue, StartX + 8, 130, 210, 3, "Last refresh: %d min. ago", gNewsBoard.m_LastRefreshMin);
		}
		else
		{
			BYTE ID = this->Data[eNEWS_MAIN].Attribute - 10;

			this->DrawGUI(eNEWS_INFOBG, StartX + 30, 140);
			this->DrawFormat(eGold, StartX + 18, 142, 65, 3, gNewsBoard.m_Data[ID].Title.Date);
			this->DrawFormat(eOrange, StartX + 18, 148, 65, 3, gNewsBoard.m_Data[ID].Title.Time);
			this->DrawFormat(eWhite, StartX + 80, 145, 190, 1, gNewsBoard.m_Data[ID].Title.Text);
			this->DrawFormat(eWhite, StartX + 15, 170, 200, 1, gNewsBoard.m_Data[ID].Text);

			this->DrawGUI(eNEWS_BACK, ButtonX, 341 + 10);
			this->DrawFormat(eWhite, StartX + 8, 341 + 20, 210, 3, "Back");
			this->DrawGUI(eNEWS_DIV, StartX, 341 - 10);


			if (IsWorkZone1(eNEWS_BACK))
			{
				DWORD Color = eGray100;

				if (this->Data[eNEWS_BACK].OnClick)
				{
					Color = eGray150;
				}

				this->DrawColoredGUI(eNEWS_BACK, this->Data[eNEWS_BACK].X, this->Data[eNEWS_BACK].Y, Color);
			}

			this->DrawFormat(eBlue, StartX + 8, 130, 210, 3, "Last page refresh: %d min. ago", gNewsBoard.m_Data[ID].LastRefreshMin);
		}
	}
	else
	{
		if (!this->Data[eNEWS_MAIN].OnShow)
		{
			return;
		}

		float MainWidth = 230.0;
		float MainHeight = 313.0;
		float StartY = 100.0;
		float StartX = (MAX_WIN_WIDTH / 2) - (MainWidth / 2);
		float MainCenter = StartX + (MainWidth / 3);
		float ButtonX = MainCenter - (29.0 / 2);

		this->DrawGUI(eNEWS_MAIN, StartX, StartY + 2);
		this->DrawGUI(eNEWS_TITLE, StartX, StartY);
		StartY = this->DrawRepeatGUI(eNEWS_FRAME, StartX, StartY + 67.0, 13);
		this->DrawGUI(eNEWS_FOOTER, StartX, StartY);
		this->DrawGUI(eNEWS_CLOSE, StartX + MainWidth - this->Data[eNEWS_CLOSE].Width, this->Data[eNEWS_TITLE].Height + this->Data[eNEWS_CLOSE].Height + 2);

		if (this->IsWorkZone1(eNEWS_CLOSE))
		{
			DWORD Color = eGray100;

			if (this->Data[eNEWS_CLOSE].OnClick)
			{
				Color = eGray150;
			}

			this->DrawColoredGUI(eNEWS_CLOSE, this->Data[eNEWS_CLOSE].X, this->Data[eNEWS_CLOSE].Y, Color);
			this->DrawToolTip(this->Data[eNEWS_CLOSE].X + 5, this->Data[eNEWS_CLOSE].Y + 25, "Close");
		}

		this->DrawFormat(eGold, StartX + 10, 110, 210, 3, "News Board");

		if (this->Data[eNEWS_MAIN].Attribute == 0)
		{
			for (int i = 0; i < gNewsBoard.m_LoadedCount; i++)
			{
				this->DrawGUI(eNEWS_INFOBG, StartX + 30, 140 + (i * 21));

				if (IsWorkZone1(StartX + 30, 140 + (i * 21), StartX + 200, 160 + (i * 21)))
				{
					this->DrawColoredGUI(eNEWS_INFOBG, StartX + 30, 140 + (i * 21), pMakeColor(255, 204, 20, 200));
				}

				this->DrawFormat(eGold, StartX + 18, 142 + (i * 21), 65, 3, gNewsBoard.m_Data[i].Title.Date);
				this->DrawFormat(eOrange, StartX + 18, 148 + (i * 21), 65, 3, gNewsBoard.m_Data[i].Title.Time);
				this->DrawFormat(eWhite, StartX + 80, 145 + (i * 21), 190, 1, gNewsBoard.m_Data[i].Title.Text);
			}

			this->DrawFormat(eBlue, StartX + 8, 130, 210, 3, "Last refresh: %d min. ago", gNewsBoard.m_LastRefreshMin);
		}
		else
		{
			BYTE ID = this->Data[eNEWS_MAIN].Attribute - 10;

			this->DrawGUI(eNEWS_INFOBG, StartX + 30, 140);
			this->DrawFormat(eGold, StartX + 18, 142, 65, 3, gNewsBoard.m_Data[ID].Title.Date);
			this->DrawFormat(eOrange, StartX + 18, 148, 65, 3, gNewsBoard.m_Data[ID].Title.Time);
			this->DrawFormat(eWhite, StartX + 80, 145, 190, 1, gNewsBoard.m_Data[ID].Title.Text);
			this->DrawFormat(eWhite, StartX + 15, 170, 200, 1, gNewsBoard.m_Data[ID].Text);

			this->DrawGUI(eNEWS_BACK, ButtonX, this->Data[eNEWS_FOOTER].Y + 10);
			this->DrawFormat(eWhite, StartX + 8, this->Data[eNEWS_FOOTER].Y + 20, 210, 3, "Back");
			this->DrawGUI(eNEWS_DIV, StartX, this->Data[eNEWS_FOOTER].Y - 10);

			if (IsWorkZone1(eNEWS_BACK))
			{
				DWORD Color = eGray100;

				if (this->Data[eNEWS_BACK].OnClick)
				{
					Color = eGray150;
				}

				this->DrawColoredGUI(eNEWS_BACK, this->Data[eNEWS_BACK].X, this->Data[eNEWS_BACK].Y, Color);
			}

			this->DrawFormat(eBlue, StartX + 8, 130, 210, 3, "Last page refresh: %d min. ago", gNewsBoard.m_Data[ID].LastRefreshMin);
		}
	}
}
bool Interface::EventNewsWindow_Main(DWORD Event)
{
	float MainWidth = 230.0;
	float MainHeight = 313.0;
	float StartY = 100.0;
	float StartX = (MAX_WIN_WIDTH / 2) - (MainWidth / 2);

	for (int i = 0; i < gNewsBoard.m_LoadedCount; i++)
	{
		if (this->IsWorkZone1(StartX + 30, 140 + (i * 21), StartX + 200, 161 + (i * 21)))
		{
			if (Event == WM_LBUTTONDOWN && this->Data[eNEWS_MAIN].Attribute == 0)
			{
				this->Data[eNEWS_MAIN].Attribute = i + 10;
				gNewsBoard.ReqOpenItem(i);
			}
		}
	}

	this->EventNewsWindow_Close(Event);
	this->EventNewsWindow_Back(Event);
	return true;
}
bool Interface::EventNewsWindow_Close(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eNEWS_CLOSE].EventTick);

	if (!this->Data[eNEWS_MAIN].OnShow || !IsWorkZone(eNEWS_CLOSE))
	{
		return false;
	}

	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[eNEWS_CLOSE].OnClick = true;
		return true;
	}

	this->Data[eNEWS_CLOSE].OnClick = false;

	if (Delay < 500)
	{
		return false;
	}

	this->Data[eNEWS_CLOSE].EventTick = GetTickCount();
	this->Data[eNEWS_MAIN].Attribute = 0;
	this->CloseNewsWindow();

	return false;
}
bool Interface::EventNewsWindow_Back(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eNEWS_BACK].EventTick);

	if (!this->Data[eNEWS_MAIN].OnShow || !IsWorkZone(eNEWS_BACK))
	{
		return false;
	}

	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[eNEWS_BACK].OnClick = true;
		return true;
	}

	this->Data[eNEWS_BACK].OnClick = false;;

	if (Delay < 500)
	{
		return false;
	}

	this->Data[eNEWS_BACK].EventTick = GetTickCount();
	this->Data[eNEWS_MAIN].Attribute = 0;

	return false;
}
bool Interface::EventDrawMenu_NEW_BOARD(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eMenu_NEW_BOARD].EventTick);
	// ----
	//if (!this->Data[eADDPOINT5_MAIN].OnShow || !IsWorkZone(eMenu_NEW_BOARD))
	if (!this->Data[eSTATSADD_MAIN].OnShow || !IsWorkZone(eMenu_NEW_BOARD))
	{
		return false;
	}
	// ----
	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[eMenu_NEW_BOARD].OnClick = true;
		return true;
	}
	// ----
	this->Data[eMenu_NEW_BOARD].OnClick = false;;
	// ----
	if (Delay < 500)
	{
		return false;
	}
	// ----
	this->Data[eMenu_NEW_BOARD].EventTick = GetTickCount();
	gInterface.CloseMenuWindow();
	gInterface.CloseEventTimeWindow(); //event time
	gInterface.Data[ePARTYSEARCH_MAIN].OnShow == false;//setting searchparty
	gInterface.Data[ePARTYSETTINGS_MAIN].OnShow == false;//searchpeary
	gInterface.Data[eJewelBank_MAIN].OnShow == false;//searchpeary
	gInterface.Data[eMAIN_RANKING].OnShow == false;//searchpeary
	//gCustomMenu.CloseTestWindow();

	if (gInterface.CheckNewsWindow())
	{
		gInterface.CloseNewsWindow();
	}
	else
	{
		gNewsBoard.ReqOpenMain();
	}

	// ----
	return false;
}
bool Interface::IsWorkZone1(short ObjectID)
{
	float PosX = this->Data[ObjectID].X;
	float MaxX = PosX + this->Data[ObjectID].Width;

	if (ObjectID == eSAMPLEBUTTON
		//|| ObjectID == eMenuBG
		|| ObjectID == eMenu
		)
	{
		PosX = this->GetResizeX(ObjectID);
		MaxX = PosX + this->Data[ObjectID].Width;
	}

	if ((gObjUser.m_CursorX < PosX || gObjUser.m_CursorX > MaxX) || (gObjUser.m_CursorY < this->Data[ObjectID].Y || gObjUser.m_CursorY > this->Data[ObjectID].MaxY))
		return false;

	return true;
}

float Interface::GetResizeX(short ObjectID)
{
	if (pWinWidth == 800)
	{
		return this->Data[ObjectID].X + 16.0;
	}
	else if (pWinWidth != 1024)
	{
		return this->Data[ObjectID].X - 16.0;
	}

	return this->Data[ObjectID].X;
}

//===========================================
//tue add ===================================
//void Interface::DrawItemToolTipText(void* item, int x, int y) {
//	static DWORD mem = 0;
//	//static DWORD ItemToolTipAdress1 = 0x00861110; //1.04D-> 0x00860FC0
//	//static DWORD ItemToolTipAdress2 = 0x00861AA0; //1.04D-> 0x00861950
//	//static DWORD ItemToolTipAdress3 = 0x007E3E30; //1.04D-> 0x007E3CE0
//	_asm {
//		PUSH 0
//		PUSH 0
//		PUSH 0
//		PUSH item
//		PUSH y
//		PUSH x
//		MOV mem, 0x00861110
//		CALL mem
//		MOV ECX, EAX
//		MOV mem, 0x00861AA0
//		CALL mem
//		MOV ECX, EAX
//		MOV mem, 0x007E3E30
//		CALL mem
//	}
//
//}
#if SKIN
void Interface::SetCursorFocus()
{
	bool focus = false;

	bool focus1 = false;
	bool focus2 = false;

	//focus = RentSkin.CheckRect();

	focus1 = DailyReward.CheckRect();

	focus2 = ThueFlag.CheckRect();

	if (focus)
	{
		if (!pSetCursorFocus)
		{
			pSetCursorFocus = true;
		}
	}

	if (focus1)
	{
		if (!pSetCursorFocus)
		{
			pSetCursorFocus = true;
		}
	}

	if (focus2)
	{
		if (!pSetCursorFocus)
		{
			pSetCursorFocus = true;
		}
	}
#if WINDOWS_QUEST
	if (gInterface.IsWorkZone(OPEN_QUEST))
	{
		if (pCheckMouseOver(610, 200, 25, 40))
		{
			pSetCursorFocus = true;
		}
	}
#endif
}
#endif
//tue add Achievement Thanh tuu
void Interface::DrawText(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...) // OK
{
	char Buff[2048];
	const int BuffLen = sizeof(Buff) - 1;
	ZeroMemory(Buff, BuffLen);

	va_list args;
	va_start(args, Text);
	vsprintf_s(Buff, BuffLen, Text, args);
	va_end(args);

	char* Line = strtok(Buff, "\n");

	while (Line != nullptr)
	{
		DrawInterfaceText(Line, PosX, PosY, Width, 0, Color, 0, Align);
		PosY += 10;
		Line = strtok(NULL, "\n");
	}
}
void Interface::TextDraw(int PosX, int PosY, int Width, int Arg5, int Color, int Arg7, int Align, HGDIOBJ Font, LPCTSTR Format, ...)
{
	char TextBuff[1024] = { 0 };
	va_list va;
	va_start(va, Format);
	vsprintf_s(TextBuff, Format, va);
	va_end(va);

	int v13; // ST1C_4@1
	int v15; // ST20_4@1
	pSetFont(pTextThis(), (int)Font);
	v13 = sub_41FFE0_Addr(pTextThis());
	v15 = sub_420010_Addr(pTextThis());
	SetTextColorByHDC(pTextThis(), Color);
	sub_4200F0_Addr(pTextThis(), Arg7);
	pSetBkColor(pTextThis(), 255, 255, 255, 0);
	pDrawText(pTextThis(), PosX, PosY, TextBuff, Width, Arg5, (int*)Align, 0);
	SetTextColorByHDC(pTextThis(), v13);
	sub_4200F0_Addr(pTextThis(), v15);
}

//------------------------------

//================================================
//tue add Windows Quest =========================
#if WINDOWS_QUEST
void NewModelRender3D(float x, float y, float Width, float Height, int ItemID, int Level, int Excl, int Anc, bool OnMouse) // code hien thi item
{
	glMatrixMode(0x1701);
	glPushMatrix();
	glLoadIdentity();

	glViewport2(0, 0, *(GLsizei*)MAIN_RESOLUTION_X, *(GLsizei*)MAIN_RESOLUTION_Y);
	float v2 = *(float*)MAIN_RESOLUTION_X / *(float*)MAIN_RESOLUTION_Y;

	gluPerspective2(1.0, v2, *(float*)0xE61E38, *(float*)0xE61E3C);
	glMatrixMode(0x1700u);
	glPushMatrix();
	glLoadIdentity();
	GetOpenGLMatrix(0x87933A0);
	EnableDepthTest();
	EnableDepthMask();

	RenderItem3D(x, y, Width, Height, ItemID, Level, Excl, Anc, OnMouse);

	glMatrixMode(0x1700u);
	glPopMatrix();
	glMatrixMode(0x1701u);
	glPopMatrix();

	glColor4f((GLfloat)1.0, (GLfloat)1.0, (GLfloat)1.0, (GLfloat)1.0);
	pSetBlend(false);
}
#endif
//===============================================
//-------------------------------------------
#if WINDOWS_QUEST
void Interface::DrawText603(DWORD Color, int PosX, int PosY, int Width, int Align, LPCSTR Text, ...) // OK
{
	char Buff[2048];
	const int BuffLen = sizeof(Buff) - 1;
	ZeroMemory(Buff, BuffLen);

	va_list args;
	va_start(args, Text);
	vsprintf_s(Buff, BuffLen, Text, args);
	va_end(args);

	char* Line = strtok(Buff, "\n");

	while (Line != nullptr)
	{
		DrawInterfaceText(Line, PosX, PosY, Width, 0, Color, 0, Align);
		PosY += 10;
		Line = strtok(NULL, "\n");
	}
}
#endif
//-------------------------------------------////////////////////////////////////////////////////////////////
// add Leo Thap, Tue
// Leo thap
#if(LEOTHAP == 1)
void Interface::DrawLeoThap()
{
	if (!this->Data[eLEOTHAP_MAIN].OnShow)
	{
		//pDrawMessage("this->Data[eLEOTHAP_MAIN].OnShow = 0",1);
		return;
	}
	//pDrawMessage("this->Data[eLEOTHAP_MAIN].OnShow = 1", 1);
	// ----
	DWORD ItemNameColor = eWhite;
	float MainWidth = 230.0;
	float MainHeight = 313.0;
	float StartY = 100.0;
	float StartX = (MAX_WIN_WIDTH / 2) - (MainWidth / 2);
	float MainCenter = StartX + (MainWidth / 3);
	float ButtonX = MainCenter - (29.0 / 2);
	// ----
	this->DrawGUI(eLEOTHAP_MAIN, StartX - 170, StartY - 50);
	this->DrawGUI(eLEOTHAP_TITLE, StartX - 170, StartY - 50);
	StartY = this->DrawRepeatGUI(eLEOTHAP_FRAME, StartX - 170, StartY + 17.0, 13);
	this->DrawGUI(eLEOTHAP_FOOTER, StartX - 170, StartY);
	this->DrawGUI(eLEOTHAP_CLOSE, StartX + MainWidth - this->Data[eLEOTHAP_CLOSE].Width - 170, this->Data[eLEOTHAP_TITLE].Height + this->Data[eLEOTHAP_CLOSE].Height - 47);
	// ----
	if (IsWorkZone(eLEOTHAP_BUTTON_GATE1))
	{
		if (this->Data[eLEOTHAP_BUTTON_GATE1].OnClick)
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE1, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 28, 0, 30);
		}
		else
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE1, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 28, 0, 29);
		}
	}
	else
	{
		this->DrawButton(eLEOTHAP_BUTTON_GATE1, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 28, 0, 0);
	}

	if (IsWorkZone(eLEOTHAP_BUTTON_GATE2))
	{
		if (this->Data[eLEOTHAP_BUTTON_GATE2].OnClick)
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE2, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 63, 0, 30);
		}
		else
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE2, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 63, 0, 29);
		}
	}
	else
	{
		this->DrawButton(eLEOTHAP_BUTTON_GATE2, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 63, 0, 0);
	}

	if (IsWorkZone(eLEOTHAP_BUTTON_GATE3))
	{
		if (this->Data[eLEOTHAP_BUTTON_GATE3].OnClick)
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE3, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 98, 0, 30);
		}
		else
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE3, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 98, 0, 29);
		}
	}
	else
	{
		this->DrawButton(eLEOTHAP_BUTTON_GATE3, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 98, 0, 0);
	}

	if (IsWorkZone(eLEOTHAP_BUTTON_GATE4))
	{
		if (this->Data[eLEOTHAP_BUTTON_GATE4].OnClick)
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE4, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 133, 0, 30);
		}
		else
		{
			this->DrawButton(eLEOTHAP_BUTTON_GATE4, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 133, 0, 29);
		}
	}
	else
	{
		this->DrawButton(eLEOTHAP_BUTTON_GATE4, ButtonX - 80, this->Data[eLEOTHAP_MAIN].Y + 133, 0, 0);
	}

	if (this->IsWorkZone(eLEOTHAP_CLOSE))
	{
		DWORD Color = eGray100;
		// ----
		if (this->Data[eLEOTHAP_CLOSE].OnClick)
		{
			Color = eGray150;
		}
		// ----
		this->DrawColoredGUI(eLEOTHAP_CLOSE, this->Data[eLEOTHAP_CLOSE].X, this->Data[eLEOTHAP_CLOSE].Y, Color);
		this->DrawToolTip(this->Data[eLEOTHAP_CLOSE].X + 5, this->Data[eLEOTHAP_CLOSE].Y + 25, "Đóng");
	}
	// ----
	//this->DrawFormat(eGold, StartX - 160, 60, 210, 3, "Khiêu Chiến Boss");
	CustomFont.Draw(CustomFont.FontBold, 125, 60, 0xFFFF00FF, 0x0, 0, 0, 0, "VƯỢT THÁP");
	// ----
	this->DrawGUI(eLEOTHAP_POINT, StartX - 150, this->Data[eLEOTHAP_MAIN].Y + 42); //
	this->DrawFormat(eOrange, StartX - 135, this->Data[eLEOTHAP_MAIN].Y + 43, 200, 1, "Cổng vào số 1");
	//this->DrawToolTip(StartX - 80, this->Data[eLEOTHAP_MAIN].Y + 43, "1.000.000 Zen");
	pDrawGUI(0x7B5E, StartX - 60, this->Data[eLEOTHAP_MAIN].Y + 60, 82.0, 2.0); // gạch ngang
	pDrawGUI(0x7B5E, StartX - 60 - 82, this->Data[eLEOTHAP_MAIN].Y + 60, 82.0, 2.0); // gạch ngang
	// ----
	this->DrawGUI(eLEOTHAP_POINT, StartX - 150, this->Data[eLEOTHAP_MAIN].Y + 82 - 5); //
	this->DrawFormat(eOrange, StartX - 135, this->Data[eLEOTHAP_MAIN].Y + 83 - 5, 200, 1, "Cổng vào số 2");
	//this->DrawToolTip(StartX - 80, this->Data[eLEOTHAP_MAIN].Y + 83-5, "1.000.000 Zen");
	pDrawGUI(0x7B5E, StartX - 60, this->Data[eLEOTHAP_MAIN].Y + 100 - 5, 82.0, 2.0); // gạch ngang
	pDrawGUI(0x7B5E, StartX - 60 - 82, this->Data[eLEOTHAP_MAIN].Y + 100 - 5, 82.0, 2.0); // gạch ngang
	// ----
	this->DrawGUI(eLEOTHAP_POINT, StartX - 150, this->Data[eLEOTHAP_MAIN].Y + 122 - 10); //
	this->DrawFormat(eOrange, StartX - 135, this->Data[eLEOTHAP_MAIN].Y + 123 - 10, 200, 1, "Cổng vào số 3");
	//this->DrawToolTip(StartX - 80, this->Data[eLEOTHAP_MAIN].Y + 123-10, "1.000.000 Zen");
	pDrawGUI(0x7B5E, StartX - 60, this->Data[eLEOTHAP_MAIN].Y + 140 - 10, 82.0, 2.0); // gạch ngang
	pDrawGUI(0x7B5E, StartX - 60 - 82, this->Data[eLEOTHAP_MAIN].Y + 140 - 10, 82.0, 2.0); // gạch ngang
	// ----
	this->DrawGUI(eLEOTHAP_POINT, StartX - 150, this->Data[eLEOTHAP_MAIN].Y + 162 - 15); //
	this->DrawFormat(eOrange, StartX - 135, this->Data[eLEOTHAP_MAIN].Y + 163 - 15, 200, 1, "Cổng vào số 4");
	//this->DrawToolTip(StartX - 80, this->Data[eLEOTHAP_MAIN].Y + 163-15, "1.000.000 Zen");
	pDrawGUI(0x7B5E, StartX - 60, this->Data[eLEOTHAP_MAIN].Y + 180 - 15, 82.0, 2.0); // gạch ngang
	pDrawGUI(0x7B5E, StartX - 60 - 82, this->Data[eLEOTHAP_MAIN].Y + 180 - 15, 82.0, 2.0); // gạch ngang
	// ----
	this->DrawFormat(eWhite, StartX - 150, this->Data[eLEOTHAP_MAIN].Y + 233 - 10, 200, 1, "Sau khi lựa chọn cổng vào phù hợp,hãy di chuyển và chuẩn bị tiêu diệt Boss");
	this->DrawFormat(eExcellent, StartX - 125, this->Data[eLEOTHAP_MAIN].Y + 248 - 10, 200, 1, "- Cẩn thận với những người chơi khác");
	this->DrawFormat(eExcellent, StartX - 125, this->Data[eLEOTHAP_MAIN].Y + 248 + 5, 200, 1, "- Khi Event diễn ra, lối vào sẽ đóng lại");
	CustomFont.Draw(CustomFont.FontBold, 55, 288, 0xFF0000FF, 0x0, 0, 0, 0, "Lưu ý: ");

	pSetCursorFocus = true;
}
#endif
// ----------------------------------------------------------------------------------------------

#if(LEOTHAP == 1)
bool Interface::EventLeoThap_Main(DWORD Event)
{
	this->EventLeoThap_All(Event);
	this->EventLeoThap_Close(Event);
	return true;
}

#endif
// ----------------------------------------------------------------------------------------------

#if(LEOTHAP == 1)
bool Interface::EventLeoThap_All(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	//DWORD Delay			= (CurrentTick - this->Data[eDIABLO_CLOSE].EventTick);
	if (!this->Data[eLEOTHAP_MAIN].OnShow)
	{
		return false;
	}

	int ObjectIDs[4] =
	{
		eLEOTHAP_BUTTON_GATE1,
		eLEOTHAP_BUTTON_GATE2,
		eLEOTHAP_BUTTON_GATE3,
		eLEOTHAP_BUTTON_GATE4,
	};
	gLeoThap.ResetData();
	for (int i = 0; i < 4; i++)
	{
		if (IsWorkZone(ObjectIDs[i]))
		{
			DWORD Delay = (CurrentTick - this->Data[ObjectIDs[i]].EventTick);

			if (Event == WM_LBUTTONDOWN)
			{
				this->Data[ObjectIDs[i]].OnClick = true;
				return true;
			}
			// ----
			this->Data[ObjectIDs[i]].OnClick = false;
			// ----
			if (Delay < 500)
			{
				return false;
			}
			// ----
			this->Data[ObjectIDs[i]].EventTick = GetTickCount();;
			this->Data[eLEOTHAP_MAIN].Close();
			PMSG_LEOTHAP_SEND pRequest;
			pRequest.Number = i;
			pRequest.header.set(0xFF, 0x90, sizeof(pRequest));
			//pDrawMessage("pRequest.header.set(0xFF, 0x10, sizeof(pRequest))", 1);
			//pRequest.header.set(0xFF, 0x10, sizeof(pRequest));
			DataSend((BYTE*)&pRequest, pRequest.header.size);
		}
	}
	return false;
}
#endif
// ----------------------------------------------------------------------------------------------

#if(LEOTHAP == 1)
bool Interface::EventLeoThap_Close(DWORD Event)
{
	DWORD CurrentTick = GetTickCount();
	DWORD Delay = (CurrentTick - this->Data[eLEOTHAP_CLOSE].EventTick);
	// ----
	if (!this->Data[eLEOTHAP_MAIN].OnShow || !IsWorkZone(eLEOTHAP_CLOSE))
	{
		return false;
	}
	// ----
	if (Event == WM_LBUTTONDOWN)
	{
		this->Data[eLEOTHAP_CLOSE].OnClick = true;
		return true;
	}
	// ----
	this->Data[eLEOTHAP_CLOSE].OnClick = false;
	// ----
	if (Delay < 500)
	{
		return false;
	}
	// ----
	this->Data[eLEOTHAP_CLOSE].EventTick = GetTickCount();

	this->Data[eLEOTHAP_MAIN].Close();
	// ----
	return false;
}
#endif
// Leo thap End
// ----------------------------------------------------------------------------------------------
//tue add Boss Guild

#if(BOSS_GUILD == 1)
DWORD ClickTickCount3 = 0;

void CGMoveBossGuild(int Type)
{
	//pDrawMessage("call CGMoveBossGuild", 1);
	if (Type > 0)
	{
		BOSSGUILD_CGPACKET pMsg;
		pMsg.header.set(0xF3, 0x40, sizeof(pMsg));
		pMsg.CongVao = Type - 1;
		DataSend((LPBYTE)&pMsg, pMsg.header.size);
	}
}
/*
void Interface::DrawBossGuildWindow()
{

	if (!this->Data[eBossGuildWindow].OnShow)
	{
		return;
	}

	pSetCursorFocus = true;

	float CuaSoW = 200.0;
	float CuaSoH = 200.0;

	float StartX = (MAX_WIN_WIDTH / 2) - (CuaSoW / 2);
	float StartY = 95.0;

	gCentral.PrintDropBox(StartX, StartY, CuaSoW, CuaSoH, 0, 0);

	//======Close
	int CloseX = StartX + CuaSoW - 40;
	int CloseY = StartY;
	pDrawGUI(0x7EC5, CloseX, CloseY, 36.0f, 29.0f);
	if (pCheckMouseOver(CloseX, CloseY, 36, 36) == 1)
	{
		if (GetTickCount() - ClickTickCount3 > 300)
		{
			if (GetKeyState(1) & 0x8000)
			{
				glColor3f(1.0f, 0.0f, 0.0f);
				gInterface.Data[eBossGuildWindow].OnShow ^= 1;
				ClickTickCount3 = GetTickCount();
			}
		}
		pDrawColorButton(0x7EC5, CloseX, CloseY, 36, 29, 0, 0, pMakeColor(255, 204, 20, 130));
		gInterface.DrawFormat(eGold, CloseX + 15, CloseY + 30, 0, 1, "Close");
	}
	//================================================
	CustomFont.Draw(CustomFont.FontBold, StartX, StartY + 5, 0xB8E600FF, 0x0, CuaSoW, 0, 3, "Boss Guild"); // cái đó em sửa sau
	pDrawGUI(71520, StartX + (CuaSoW / 2) - (200 / 2), StartY + 30, 200, 1); //-- Divisor
	//====================================

	StartY = StartY + 45;
	CustomFont.Draw(CustomFont.FontNormal, StartX + (CuaSoW / 10), StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "Điều Kiện Tham Gia Boss Guild"); //
	StartY = StartY + 18;
	CustomFont.Draw(CustomFont.FontNormal, StartX + (CuaSoW / 10), StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "Guild Bắt Buộc Phải Có Trên 10 Người Mới Được Tham Gia "); //
	StartY = StartY + 15;
	CustomFont.Draw(CustomFont.FontNormal, StartX + (CuaSoW / 10), StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "Guild Kết Thúc Boss Nhận 30k Wcoin Cả Guild Và 100 Điểm Boss Guild"); //
	StartY = StartY + 12;
	//============Button
	StartY = StartY + 10;
	float SizeButtonW = 95.0;
	float SizeButtonH = 19.0;
	StartX = StartX + (CuaSoW / 2);
	int StartX1 = 50;
	int StartY1 = 10;
	//=====================Button 1
	if (pCheckMouseOver(StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eBossGuildWindow].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{

				glColor3f(0.72f, 0.438f, 0.0432f);
				CGMoveBossGuild(1);
				this->Data[eBossGuildWindow].OnShow = 0;
				gInterface.Data[eBossGuildWindow].EventTick = GetTickCount();
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);

	}
	RenderBitmap(31563, StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX - StartX1, StartY + (SizeButtonH / 4) + StartY1, 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Cổng 1"); //Buoc Vao
	//=====================================
	StartY = StartY + 22;
	//=====================Button 2
	if (pCheckMouseOver(StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eBossGuildWindow].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{

				glColor3f(0.72f, 0.438f, 0.0432f);


				CGMoveBossGuild(2);
				this->Data[eBossGuildWindow].OnShow = 0;
				gInterface.Data[eBossGuildWindow].EventTick = GetTickCount();
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);

	}
	RenderBitmap(31563, StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX - StartX1, StartY + (SizeButtonH / 4) + StartY1, 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Cổng 2"); //Buoc Vao
	//=====================================
	StartY = StartY + 22;
	//=====================Button 3
	if (pCheckMouseOver(StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eBossGuildWindow].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{

				glColor3f(0.72f, 0.438f, 0.0432f);


				CGMoveBossGuild(3);
				this->Data[eBossGuildWindow].OnShow = 0;
				gInterface.Data[eBossGuildWindow].EventTick = GetTickCount();
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);

	}
	RenderBitmap(31563, StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX - StartX1, StartY + (SizeButtonH / 4) + StartY1, 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Cổng 3"); //Buoc Vao
	//=====================================
	StartY = StartY + 22;
	//=====================Button 4
	if (pCheckMouseOver(StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eBossGuildWindow].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{

				glColor3f(0.72f, 0.438f, 0.0432f);


				CGMoveBossGuild(4);
				this->Data[eBossGuildWindow].OnShow = 0;
				gInterface.Data[eBossGuildWindow].EventTick = GetTickCount();
				//pDrawMessage ( "Button 2", 0 );
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);

	}
	RenderBitmap(31563, StartX - StartX1, StartY + StartY1, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX - StartX1, StartY + (SizeButtonH / 4) + StartY1, 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Cổng 4"); //Buoc Vao
	//=====================================
	glColor3f(1.0f, 1.0f, 1.0f); //Xoa mau
}
*/
void Interface::DrawBossGuildWindow()
{
	//pDrawMessage("DrawBossGuildWindow",1);
	if (!this->Data[eBossGuildWindow].OnShow)
	{
		//pDrawMessage("this->Data[eBossGuildWindow].OnShow = 0", 1);
		return;
	}

	pSetCursorFocus = true;

	float CuaSoW = 250.0;
	float CuaSoH = 250.0;

	float StartX = (MAX_WIN_WIDTH / 2) - (CuaSoW / 2);
	float StartY = 95.0;

	gCentral.PrintDropBox(StartX, StartY, CuaSoW, CuaSoH, 0, 0);

	//======Close
	int CloseX = StartX + CuaSoW - 40;
	int CloseY = StartY;
	pDrawGUI(0x7EC5, CloseX, CloseY, 36.0f, 29.0f);
	if (pCheckMouseOver(CloseX, CloseY, 36, 36) == 1)
	{
		if (GetTickCount() - ClickTickCount3 > 300)
		{
			if (GetKeyState(1) & 0x8000)
			{
				glColor3f(1.0f, 0.0f, 0.0f);
				gInterface.Data[eBossGuildWindow].OnShow ^= 1;
				ClickTickCount3 = GetTickCount();
			}
		}
		pDrawColorButton(0x7EC5, CloseX, CloseY, 36, 29, 0, 0, pMakeColor(255, 204, 20, 130));
		gInterface.DrawFormat(eGold, CloseX + 15, CloseY + 30, 0, 1, "Close");
	}
	//================================================
	CustomFont.Draw(CustomFont.FontBold, StartX, StartY + 5, 0xB8E600FF, 0x0, CuaSoW, 0, 3, "Boss Guild"); // cái đó em sửa sau 
	pDrawGUI(71520, StartX + (CuaSoW / 2) - (200 / 2), StartY + 30, 200, 1); //-- Divisor
	//====================================

	if (gObjUser.CheDo1 == 1)
	{
		StartY = StartY + 35;
		CustomFont.Draw(CustomFont.FontSize18, StartX + (CuaSoW / 10) - 20, StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "Tiêu diệt các Boss Phù Thủy, Chiến Binh, Tiên Nữ"); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontSize18, StartX + (CuaSoW / 10) - 20, StartY, 0xCC0033FF, 0x0, CuaSoW, 0, 1, "Mỗi thành viên sẽ đem lại %d điểm Guild chiến thắng", gObjUser.Score); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontSize18, StartX + (CuaSoW / 10) - 20, StartY, 0xB8E600FF, 0x0, CuaSoW, 0, 1, "Mỗi thành viên sẽ nhận được %d WCoinC khi Guild chiến thắng", gObjUser.WCoinC); //
		//---
		StartY = StartY + 23;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0x6699FFFF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Phù Thủy sẽ nhận được %d WCoinC", gObjUser.PhuThuyWCoinC); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0xFFFF66FF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Chiến Binh sẽ nhận được %d WCoinC", gObjUser.ChienBinhWCoinC); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0x99FFFFFF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Tiên Nữ sẽ nhận được %d WCoinC", gObjUser.TienNuWCoinC); //
	}

	if (gObjUser.CheDo2 == 1)
	{
		StartY = StartY + 35;
		CustomFont.Draw(CustomFont.FontSize18, StartX + (CuaSoW / 10) - 20, StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "Tiêu diệt các Boss Thuật Sĩ, Thiết Binh, Đấu Sĩ, Chúa Tể"); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontSize18, StartX + (CuaSoW / 10) - 20, StartY, 0xCC0033FF, 0x0, CuaSoW, 0, 1, "Mỗi thành viên sẽ đem lại %d điểm Guild chiến thắng", gObjUser.Score); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontSize18, StartX + (CuaSoW / 10) - 20, StartY, 0xB8E600FF, 0x0, CuaSoW, 0, 1, "Mỗi thành viên sẽ nhận được %d WCoinC khi Guild chiến thắng", gObjUser.WCoinC); //
		//---
		StartY = StartY + 23;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0x6699FFFF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Thuật Sĩ sẽ nhận được %d WCoinC", gObjUser.ThuatSiWCoinC); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0xFFFF66FF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Thiết Binh sẽ nhận được %d WCoinC", gObjUser.ThietBinhWCoinC); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0x99FFFFFF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Đấu Sĩ sẽ nhận được %d WCoinC", gObjUser.DauSiWCoinC); //
		StartY = StartY + 20;
		CustomFont.Draw(CustomFont.FontBold, StartX + (CuaSoW / 10) - 20, StartY, 0xFFCC33FF, 0x0, CuaSoW, 0, 1, "Nhân vật tiêu diệt Boss Chúa Tể sẽ nhận được %d WCoinC", gObjUser.ChuaTeWCoinC); //
	}

	//============Button
	StartY = StartY + 10;
	float SizeButtonW = 95.0;
	float SizeButtonH = 19.0;
	StartX = StartX + (CuaSoW / 2);
	int StartX1 = 50;
	int StartY1 = 10;
	//=====================Button 1
	if (pCheckMouseOver(StartX - StartX1, StartY + StartY1 + 20, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eBossGuildWindow].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{
				glColor3f(0.72f, 0.438f, 0.0432f);
				CGMoveBossGuild(1);
				this->Data[eBossGuildWindow].OnShow = 0;
				gInterface.Data[eBossGuildWindow].EventTick = GetTickCount();
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);
	}
	RenderBitmap(31563, StartX - StartX1, StartY + StartY1 + 20, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX - StartX1, StartY + (SizeButtonH / 4) + StartY1 + 20, 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Tham gia"); //Buoc Vao
	//-------
	glColor3f(1.0f, 1.0f, 1.0f); //Xoa mau
}

void Interface::DrawBossGuildMap()
{
	if (pPlayerState < GameProcess) {
		return;
	}
	if (gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::FriendList)
		|| gInterface.CheckWindow(ObjWindow::MoveList)
		|| gInterface.CheckWindow(ObjWindow::Party)
		|| gInterface.CheckWindow(ObjWindow::Quest)
		|| gInterface.CheckWindow(ObjWindow::NPC_Devin)
		|| gInterface.CheckWindow(ObjWindow::Guild)
		|| gInterface.CheckWindow(ObjWindow::Trade)
		|| gInterface.CheckWindow(ObjWindow::Warehouse)
		|| gInterface.CheckWindow(ObjWindow::ChaosBox)
		|| gInterface.CheckWindow(ObjWindow::CommandWindow)
		|| gInterface.CheckWindow(ObjWindow::PetInfo)
		|| gInterface.CheckWindow(ObjWindow::Shop)
		|| gInterface.CheckWindow(ObjWindow::Inventory)
		|| gInterface.CheckWindow(ObjWindow::Store)
		|| gInterface.CheckWindow(ObjWindow::OtherStore)
		|| gInterface.CheckWindow(ObjWindow::Character)
		|| gInterface.CheckWindow(ObjWindow::DevilSquare)
		|| gInterface.CheckWindow(ObjWindow::BloodCastle)
		|| gInterface.CheckWindow(ObjWindow::CreateGuild)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC)
		|| gInterface.CheckWindow(ObjWindow::SeniorNPC)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC2)
		|| gInterface.CheckWindow(ObjWindow::CastleGateSwitch)
		|| gInterface.CheckWindow(ObjWindow::CatapultNPC)
		|| gInterface.CheckWindow(ObjWindow::CrywolfGate)
		|| gInterface.CheckWindow(ObjWindow::IllusionTemple)
		|| gInterface.CheckWindow(ObjWindow::HeroList)
		|| gInterface.CheckWindow(ObjWindow::ChatWindow)
		|| gInterface.CheckWindow(ObjWindow::FastMenu)
		|| gInterface.CheckWindow(ObjWindow::Options)
		|| gInterface.CheckWindow(ObjWindow::Help)
		|| gInterface.CheckWindow(ObjWindow::FastDial)
		|| gInterface.CheckWindow(ObjWindow::SkillTree)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher1)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher2)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin1)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin2)
		|| gInterface.CheckWindow(ObjWindow::NPC_Duel)
		|| gInterface.CheckWindow(ObjWindow::NPC_Titus)
		|| gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::Lugard)
		|| gInterface.CheckWindow(ObjWindow::QuestList1)
		|| gInterface.CheckWindow(ObjWindow::QuestList2)
		|| gInterface.CheckWindow(ObjWindow::Jerint)
		|| gInterface.CheckWindow(ObjWindow::FullMap)
		|| gInterface.CheckWindow(ObjWindow::NPC_Dialog)
		|| gInterface.CheckWindow(ObjWindow::GensInfo)
		|| gInterface.CheckWindow(ObjWindow::NPC_Julia)
		|| gInterface.CheckWindow(ObjWindow::NPC_ChaosMix)
		|| gInterface.CheckWindow(ObjWindow::ExpandInventory)
		|| gInterface.CheckWindow(ObjWindow::ExpandWarehouse)
		|| gInterface.CheckWindow(ObjWindow::MuHelper))
	{
		return;
	}
	//if (gObjUser.m_MapNumber != 105)
	if (gObjUser.m_MapNumber != 83)
	{
		return;
	}
	float MainWidth = 138.0;
	float MainHeight = 265.0;
	float StartY = 264.0;
	float StartX = 512.0; //512

	pDrawGUI(31650, 412.0f, 362.0f, 227.0f, 87.0f);
	//================ Tinh Toan Time
	if ((GetTickCount() - gInterface.Data[eTimeCTC].EventTick) > 1000)
	{
		if (BossGuild_TimeConLai > 0)
		{
			BossGuild_TimeConLai = BossGuild_TimeConLai - 1;
		}
		gInterface.Data[eTimeCTC].EventTick = GetTickCount();
	}

	int hours = BossGuild_TimeConLai / 3600;
	int minutes = (BossGuild_TimeConLai / 60) % 60;
	int seconds = BossGuild_TimeConLai % 60;

	CustomFont.Draw(CustomFont.FontBold, StartX + 20, StartY + 110, eWhite, 0x0, 100, 0, 3, " Boss Guild"); //
	CustomFont.Draw(CustomFont.FontBold, StartX + 23, StartY + 135, eYellow, 0x0, 100, 0, 3, " Thời gian còn lại"); //
	CustomFont.Draw(CustomFont.FontBold, StartX + 20, StartY + 150, eWhite, 0x0, 100, 0, 3, " %02d:%02d:%02d", hours, minutes, seconds); //
	//=================================
}
#endif
// Boss Guild End
//tue add Cho Troi //===================
void Interface::DrawMiniBar(float X, float Y, int Count)
{
	pDrawGUI(0x7B72, X, Y, 20.0, 20.0); X += 20;

	for (int i = 0; i < Count; i++)
	{
		pDrawGUI(0x7B73, X, Y, 20.0, 20.0); X += 20;
	}

	pDrawGUI(0x7B74, X, Y, 20.0, 20.0);
}
void Interface::DrawSizeGUI(short ObjectID, float Width, float High, float PosX, float PosY, float SizeW, float SizeH)
{
	float flHigh = High;//100;//this->Data[ObjectID].Height;
	float flWidth = Width;//125;//this->Data[ObjectID].Width;
	float flCritX = 0.0;
	float flCritY = 0.0;
	//float flCritX = flWidth / 96;//(double)(v6 % 10) * Whith / 96;
	//float flCritY = flHigh / 96;//(double)(v6 / 10) * High / 96;
	float flSizeW = SizeW;
	float flSizeH = SizeH;

	this->Data[ObjectID].X = PosX;
	this->Data[ObjectID].Y = PosY;
	this->Data[ObjectID].MaxX = PosX + flWidth;//this->Data[ObjectID].Width;
	this->Data[ObjectID].MaxY = PosY + flHigh;

	pDrawGUFULL(this->Data[ObjectID].ModelID, PosX, PosY, flWidth, flHigh, flCritX, flCritY, flSizeW, flSizeH, 1, 1, 0.0);
}
//tue add Cho Troi //===================



#if(CHARACTER_NEW)
void Interface::DrawCharacterWindow()
{
	if (this->CheckWindow(ObjWindow::ExpandWarehouse)
		- CheckWindow(ObjWindow::SkillTree)
		- CheckWindow(ObjWindow::CashShop))
	{
		//Data[TINHNANG_CHARACTER].OnShow = false;
		return;
	}

	float MainWidth = 30.0;
	float MainHeight = 20.0;
	float StartY = 20.0;
	float StartX = (MAX_WIN_WIDTH / 2) - (MainWidth / 2);

	if (this->CheckWindow(ObjWindow::Inventory))
	{
		//--------------------------------------------------------------------------------------------
		//if (gObjUser.TinhNang == 1)
		if (0)
		{
			//this->DrawGUI(TINHNANG_CHARACTER, StartX + 281, StartY + 400);
			if (CheckButtonPressed(StartX + 281, StartY + 400, Return2X(TransForX(43)), ReturnY(TransForY(17))))
			{
				RenderBitmap(61535, StartX + 281, StartY + 400, Return2X(TransForX(43)), ReturnY(TransForY(17)), 0.0, 0.2235384732, 0.5035384717, 0.2215384692, 1, 1, 0);
			}
			else
			{
				RenderBitmap(61535, StartX + 281, StartY + 400, Return2X(TransForX(43)), ReturnY(TransForY(17)), 0.0, 0.0, 0.5035384717, 0.2215384692, 1, 1, 0);
			}
			//this->DrawFormat(eWhite, StartX + 284, StartY + 403, 210, 1, gOther.TextVN[140]); // Tính năng
		}
		//--------------------------------------------------------------------------------------------
		//--------------------------------------------------------------------------------------------
#if(DEV_PLAYERSHOP)
		//if (gObjUser.ChoTroi == 1)
		if (1)
		{
			this->DrawGUI(CHOTROI_CHARACTER, StartX + 199, StartY + 174);
			if (CheckButtonPressed(StartX + 199, StartY + 174, Return2X(TransForX(43)), ReturnY(TransForY(17))))
			{
				RenderBitmap(61535, StartX + 199, StartY + 174, Return2X(TransForX(43)), ReturnY(TransForY(17)), 0.0, 0.2235384732, 0.5035384717, 0.2215384692, 1, 1, 0);
			}
			else
			{
				RenderBitmap(61535, StartX + 199, StartY + 174, Return2X(TransForX(43)), ReturnY(TransForY(17)), 0.0, 0.0, 0.5035384717, 0.2215384692, 1, 1, 0);
			}
			this->DrawFormat(eWhite, StartX + 203, StartY + 177, 210, 1, "Chợ Trời"); // Trang sức
		}
#endif
		//--------------------------------------------------------------------------------------------
		//--------------------------------------------------------------------------------------------

#if(SHOPSEARCH==TRUE)
		if (gObjUser.TimShop == 1)
		{
			this->DrawGUI(STORE_CHARACTER, StartX + 243, StartY + 195);
			if (CheckButtonPressed(StartX + 243, StartY + 195, Return2X(TransForX(43)), ReturnY(TransForY(17))))
			{
				RenderBitmap(61535, StartX + 243, StartY + 195, Return2X(TransForX(43)), ReturnY(TransForY(17)), 0.0, 0.2235384732, 0.5035384717, 0.2215384692, 1, 1, 0);
			}
			else
			{
				RenderBitmap(61535, StartX + 243, StartY + 195, Return2X(TransForX(43)), ReturnY(TransForY(17)), 0.0, 0.0, 0.5035384717, 0.2215384692, 1, 1, 0);
			}
			//                              + 4             + 3
			this->DrawFormat(eWhite, StartX + 247, StartY + 198, 210, 1, "Tìm Store");
		}
#endif
		//--------------------------------------------------------------------------------------------
		//--------------------------------------------------------------------------------------------

		//--------------------------------------------------------------------------------------------
	}
}

#endif

////////////////////////////////////////
//tue add Chien Truong Co
#if(CHIEN_TRUONG_CO)
DWORD ClickTickCount2 = 0;
void Interface::DrawChienTruongCo()
{
	if (!this->Data[eCuaSoCTC].OnShow)
	{
		return;
	}

	float CuaSoW = 230.0;
	float CuaSoH = 200.0;

	float StartX = (MAX_WIN_WIDTH / 2) - (CuaSoW / 2);
	float StartY = 45.0;

	gCentral.PrintDropBox(StartX, StartY, CuaSoW, CuaSoH, 0, 0);

	if (gInterface.IsWorkZone(StartX, StartY, CuaSoW, CuaSoH)) // nếu chuột trong khu vực bảng shop thì ko click di chuyển nv
	{
		pSetCursorFocus = true;
	}
	else pSetCursorFocus = false;

	//======Close
	int CloseX = StartX + CuaSoW - 40;
	int CloseY = StartY;
	pDrawGUI(0x7EC5, CloseX, CloseY, 36.0f, 29.0f);
	if (pCheckMouseOver(CloseX, CloseY, 36, 36) == 1)
	{
		if (GetTickCount() - ClickTickCount2 > 300)
		{
			if (GetKeyState(1) & 0x8000)
			{
				glColor3f(1.0f, 0.0f, 0.0f);
				gInterface.Data[eCuaSoCTC].OnShow ^= 1;
				ClickTickCount2 = GetTickCount();
			}
		}
		pDrawColorButton(0x7EC5, CloseX, CloseY, 36, 29, 0, 0, pMakeColor(255, 204, 20, 130));
		gInterface.DrawFormat(eGold, CloseX + 15, CloseY + 30, 0, 1, "Đóng");
	}
	//================================================
	CustomFont.Draw(CustomFont.FontBold, StartX, StartY + 5, 0xB8E600FF, 0x0, CuaSoW, 0, 3, "Chiến Trường Cổ"); //
	pDrawGUI(71520, StartX + (CuaSoW / 2) - (200 / 2), StartY + 30, 200, 1); //-- Divisor
	StartX = StartX + (CuaSoW / 8);
	StartY = StartY + 45;
	//====================================
	int hours = CTC_TimeConLai / 3600;
	int minutes = (CTC_TimeConLai / 60) % 60;
	int seconds = CTC_TimeConLai % 60;
	CustomFont.Draw(CustomFont.FontNormal, StartX, StartY, 0xE6FCF7FF, 0x0, CuaSoW, 0, 1, "Thời gian còn lại:"); //
	CustomFont.Draw(CustomFont.FontBold, StartX + 70, StartY, 0x16FAC1FF, 0x0, CuaSoW, 0, 1, "%02d:%02d:%02d", hours, minutes, seconds); //
	//===================================
	StartY = StartY + 15;
	CustomFont.Draw(CustomFont.FontNormal, StartX, StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "- Tiêu Diệt Đủ %d Quái Nhận 1 Ngọc Ngẫu Nhiên", CTC_MonterYeuCau); //
	StartY = StartY + 15;
	CustomFont.Draw(CustomFont.FontNormal, StartX, StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "- Mỗi Ngày Miễn Phí 40 Phút", CTC_PartyKillPoint); //
	StartY = StartY + 15;
	CustomFont.Draw(CustomFont.FontNormal, StartX, StartY, 0xFFDE26FF, 0x0, CuaSoW, 0, 1, "- Mua Thêm 60 Phút Mất 50k Wcoin", CTC_PointKillQuai); //
	StartY = StartY + 15;
	CustomFont.Draw(CustomFont.FontNormal, StartX, StartY, 0x26FFD0FF, 0x0, CuaSoW, 0, 1, "- Có Khả Năng Rớt Lông Vũ, HHHT"); //
	StartY = StartY + 15;
	CustomFont.Draw(CustomFont.FontBold, StartX, StartY, 0xFF7226FF, 0x0, CuaSoW, 0, 1, "Lưu Ý : Khu vực PK Tự Do, Hãy Cẩn Thận"); //


	//============Button
	float SizeButtonW = 95.0;
	float SizeButtonH = 19.0;
	StartX = StartX - 10;
	//=====================Button 1
	if (pCheckMouseOver(StartX, StartY + 40, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eCuaSoCTC].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{

				glColor3f(0.72f, 0.438f, 0.0432f);


				XULY_CGPACKET pMsg;
				pMsg.header.set(0xF3, 0x38, sizeof(pMsg));
				pMsg.ThaoTac = 1;
				DataSend((LPBYTE)&pMsg, pMsg.header.size);
				this->Data[eCuaSoCTC].OnShow = 0;
				gInterface.Data[eCuaSoCTC].EventTick = GetTickCount();
				//pDrawMessage ( "Button 2", 0 );
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);

	}
	RenderBitmap(31563, StartX, StartY + 40, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX, StartY + 40 + (SizeButtonH / 4), 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Bước Vào"); //Buoc Vao

	//=====================================
	//=====================Button 2
	if (pCheckMouseOver(StartX + SizeButtonW + 5, StartY + 40, SizeButtonW, SizeButtonH) == 1)
	{
		glColor3f(1.0f, 0.6742f, 0.15f);
		if (GetTickCount() - gInterface.Data[eCuaSoCTC].EventTick > 300) //Click
		{
			if (GetKeyState(1) & 0x8000)
			{
				glColor3f(0.72f, 0.438f, 0.0432f);

				XULY_CGPACKET pMsg;
				pMsg.header.set(0xF3, 0x38, sizeof(pMsg));
				pMsg.ThaoTac = 2;
				DataSend((LPBYTE)&pMsg, pMsg.header.size);
				//pDrawMessage ( "Button 2", 0 );		  
				gInterface.Data[eCuaSoCTC].EventTick = GetTickCount();
			}
		}
	}
	else {
		glColor3f(1.0f, 1.0f, 1.0f);

	}
	RenderBitmap(31563, StartX + SizeButtonW + 5, StartY + 40, SizeButtonW, SizeButtonH, 0.0, 0.0, 0.64999998, 0.80000001, 1, 1, 0);
	CustomFont.Draw(CustomFont.FontNormal, StartX + SizeButtonW + 5, StartY + 40 + (SizeButtonH / 4), 0xE6FCF7FF, 0x0, SizeButtonW, 0, 3, "Thêm Thời Gian"); //
	//=====================================
	glColor3f(1.0f, 1.0f, 1.0f); //Xoa mau

}
void Interface::DrawTimeCTC()
{

	if (gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::FriendList)
		|| gInterface.CheckWindow(ObjWindow::MoveList)
		|| gInterface.CheckWindow(ObjWindow::Party)
		|| gInterface.CheckWindow(ObjWindow::Quest)
		|| gInterface.CheckWindow(ObjWindow::NPC_Devin)
		|| gInterface.CheckWindow(ObjWindow::Guild)
		|| gInterface.CheckWindow(ObjWindow::Trade)
		|| gInterface.CheckWindow(ObjWindow::Warehouse)
		|| gInterface.CheckWindow(ObjWindow::ChaosBox)
		|| gInterface.CheckWindow(ObjWindow::CommandWindow)
		|| gInterface.CheckWindow(ObjWindow::PetInfo)
		|| gInterface.CheckWindow(ObjWindow::Shop)
		|| gInterface.CheckWindow(ObjWindow::Inventory)
		|| gInterface.CheckWindow(ObjWindow::Store)
		|| gInterface.CheckWindow(ObjWindow::OtherStore)
		|| gInterface.CheckWindow(ObjWindow::Character)
		|| gInterface.CheckWindow(ObjWindow::DevilSquare)
		|| gInterface.CheckWindow(ObjWindow::BloodCastle)
		|| gInterface.CheckWindow(ObjWindow::CreateGuild)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC)
		|| gInterface.CheckWindow(ObjWindow::SeniorNPC)
		|| gInterface.CheckWindow(ObjWindow::GuardNPC2)
		|| gInterface.CheckWindow(ObjWindow::CastleGateSwitch)
		|| gInterface.CheckWindow(ObjWindow::CatapultNPC)
		|| gInterface.CheckWindow(ObjWindow::CrywolfGate)
		|| gInterface.CheckWindow(ObjWindow::IllusionTemple)
		|| gInterface.CheckWindow(ObjWindow::HeroList)
		|| gInterface.CheckWindow(ObjWindow::ChatWindow)
		|| gInterface.CheckWindow(ObjWindow::FastMenu)
		|| gInterface.CheckWindow(ObjWindow::Options)
		|| gInterface.CheckWindow(ObjWindow::Help)
		|| gInterface.CheckWindow(ObjWindow::FastDial)
		|| gInterface.CheckWindow(ObjWindow::SkillTree)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher1)
		|| gInterface.CheckWindow(ObjWindow::GoldenArcher2)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin1)
		|| gInterface.CheckWindow(ObjWindow::LuckyCoin2)
		|| gInterface.CheckWindow(ObjWindow::NPC_Duel)
		|| gInterface.CheckWindow(ObjWindow::NPC_Titus)
		|| gInterface.CheckWindow(ObjWindow::CashShop)
		|| gInterface.CheckWindow(ObjWindow::Lugard)
		|| gInterface.CheckWindow(ObjWindow::QuestList1)
		|| gInterface.CheckWindow(ObjWindow::QuestList2)
		|| gInterface.CheckWindow(ObjWindow::Jerint)
		|| gInterface.CheckWindow(ObjWindow::FullMap)
		|| gInterface.CheckWindow(ObjWindow::NPC_Dialog)
		|| gInterface.CheckWindow(ObjWindow::GensInfo)
		|| gInterface.CheckWindow(ObjWindow::NPC_Julia)
		|| gInterface.CheckWindow(ObjWindow::NPC_ChaosMix)
		|| gInterface.CheckWindow(ObjWindow::ExpandInventory)
		|| gInterface.CheckWindow(ObjWindow::ExpandWarehouse)
		|| gInterface.CheckWindow(ObjWindow::MuHelper))
	{
		return;
	}
	if (pMapNumber != 97) {
		return;
	}
	float CuaSoW = 130.0;
	float CuaSoH = 81.0;

	float StartX = 516.0;
	float StartY = 348.0;
	//RenderBitmap(31566, StartX, StartY, CuaSoW, CuaSoH, 0.0, 0.0, 1.0, 1.0, 1, 1, 0);
	pDrawGUI(31650, 412.0f, 342.0f, 227.0f, 87.0f);
	int PhanTramKill;
	if (CTC_MonterYeuCau > 0) {
		PhanTramKill = (CTC_QuaiVatDaKill * 100) / CTC_MonterYeuCau;
		if (PhanTramKill > 100) { PhanTramKill = 100; }
		CustomFont.Draw(CustomFont.FontNormal, StartX, StartY + 5, 0xFF7226FF, 0x0, CuaSoW, 0, 3, "Đã Tiêu Diệt: %d/%d Quái", CTC_QuaiVatDaKill, CTC_MonterYeuCau); //
	}
	//================ Tinh Toan Time
	if ((GetTickCount() - gInterface.Data[eTimeCTC].EventTick) > 1000)
	{
		if (CTC_TimeConLai > 0)
		{
			CTC_TimeConLai = CTC_TimeConLai - 1;
		}
		gInterface.Data[eTimeCTC].EventTick = GetTickCount();
	}

	int hours = CTC_TimeConLai / 3600;
	int minutes = (CTC_TimeConLai / 60) % 60;
	int seconds = CTC_TimeConLai % 60;
	CustomFont.Draw(CustomFont.FontBold, StartX, StartY + 35, 0x16FAC1FF, 0x0, CuaSoW, 0, 3, "Thời Gian Còn Lại : %02d:%02d:%02d", hours, minutes, seconds); //
	//=================================
	float TyLeTGA = (166.0 * PhanTramKill) / 100;
	if (TyLeTGA > 166.0) { TyLeTGA = 166.0; }
	pDrawGUI(31653, 471.5f, 421.0f, TyLeTGA, 7.0f);


}
#endif
//end 
//--------------------------------------
//tue add NewsSystem //===============================================
void __fastcall Interface::muGetWindowSize(int* vec)
{
	/*vec[0] = *(DWORD*)MU_WINDOW_SIZE_ADDRESS;
	vec[1] = *(DWORD*)(MU_WINDOW_SIZE_ADDRESS + 4);*/

	vec[0] = WindowWidth;
	vec[1] = WindowHeight;
}

void __fastcall Interface::muSetWindowSize(int w, int h)
{
	/**(DWORD*)pWinWidth = w;
	*(DWORD*)pWinHeight = h;*/
	*(DWORD*)WindowWidth = w;
	*(DWORD*)WindowHeight = h;

}

//void Interface::muDrawImage_ok(int Id, float x, float y, float w, float h, DWORD unk1, DWORD unk2, float unk3, float unk4, DWORD unk5, DWORD unk6, DWORD unk7)
//{
//	pDrawGUFULL(Id, x, y, w, h, 0, 0, 1, 1, 1, 1, 0.0);
//}

void Interface::muDrawImage(int Id, float x, float y, float w, float h, DWORD unk1, DWORD unk2, float unk3, float unk4, DWORD unk5, DWORD unk6, DWORD unk7)
{
	// Đảo ngược y: vẽ từ (x, y+h) đến (x+w, y)
	pDrawGUFULL(Id, x, y + h, w, -h, 0, 0, 1, 1, 1, 1, 0.0);
}

void __fastcall Interface::muGetMousePos(int* vec)
{
	//int* muVec = (int*)MU_CURSOR_POS;
	/*vec[0] = muVec[0];
	vec[1] = muVec[1];*/
	vec[0] = pCursorX;
	vec[1] = pCursorY;
}
//show Icon Facebook Zalo
//tue add
void Interface::DrawShowIcon()
{
	if (this->Data[eMenu_MAIN].OnShow == true)
	{
		return;
	}

	if (gProtect.m_MainInfo.CustomInterfaceType >= 0)
	{
		if (gInterface.CheckWindow(ObjWindow::CashShop)
			|| gInterface.CheckWindow(ObjWindow::FriendList)
			|| gInterface.CheckWindow(ObjWindow::MoveList)
			|| gInterface.CheckWindow(ObjWindow::Party)
			|| gInterface.CheckWindow(ObjWindow::Quest)
			|| gInterface.CheckWindow(ObjWindow::NPC_Devin)
			|| gInterface.CheckWindow(ObjWindow::Guild)
			|| gInterface.CheckWindow(ObjWindow::Trade)
			|| gInterface.CheckWindow(ObjWindow::Warehouse)
			|| gInterface.CheckWindow(ObjWindow::ChaosBox)
			|| gInterface.CheckWindow(ObjWindow::CommandWindow)
			|| gInterface.CheckWindow(ObjWindow::PetInfo)
			|| gInterface.CheckWindow(ObjWindow::Shop)
			|| gInterface.CheckWindow(ObjWindow::Inventory)
			|| gInterface.CheckWindow(ObjWindow::Store)
			|| gInterface.CheckWindow(ObjWindow::OtherStore)
			|| gInterface.CheckWindow(ObjWindow::Character)
			|| gInterface.CheckWindow(ObjWindow::DevilSquare)
			|| gInterface.CheckWindow(ObjWindow::BloodCastle)
			|| gInterface.CheckWindow(ObjWindow::CreateGuild)
			|| gInterface.CheckWindow(ObjWindow::GuardNPC)
			|| gInterface.CheckWindow(ObjWindow::SeniorNPC)
			|| gInterface.CheckWindow(ObjWindow::GuardNPC2)
			|| gInterface.CheckWindow(ObjWindow::CastleGateSwitch)
			|| gInterface.CheckWindow(ObjWindow::CatapultNPC)
			|| gInterface.CheckWindow(ObjWindow::CrywolfGate)
			|| gInterface.CheckWindow(ObjWindow::IllusionTemple)
			|| gInterface.CheckWindow(ObjWindow::HeroList)
			|| gInterface.CheckWindow(ObjWindow::ChatWindow)
			|| gInterface.CheckWindow(ObjWindow::FastMenu)
			|| gInterface.CheckWindow(ObjWindow::Options)
			|| gInterface.CheckWindow(ObjWindow::Help)
			|| gInterface.CheckWindow(ObjWindow::FastDial)
			|| gInterface.CheckWindow(ObjWindow::SkillTree)
			|| gInterface.CheckWindow(ObjWindow::GoldenArcher1)
			|| gInterface.CheckWindow(ObjWindow::GoldenArcher2)
			|| gInterface.CheckWindow(ObjWindow::LuckyCoin1)
			|| gInterface.CheckWindow(ObjWindow::LuckyCoin2)
			|| gInterface.CheckWindow(ObjWindow::NPC_Duel)
			|| gInterface.CheckWindow(ObjWindow::NPC_Titus)
			|| gInterface.CheckWindow(ObjWindow::CashShop)
			|| gInterface.CheckWindow(ObjWindow::Lugard)
			|| gInterface.CheckWindow(ObjWindow::QuestList1)
			|| gInterface.CheckWindow(ObjWindow::QuestList2)
			|| gInterface.CheckWindow(ObjWindow::Jerint)
			|| gInterface.CheckWindow(ObjWindow::NPC_Dialog)
			|| gInterface.CheckWindow(ObjWindow::GensInfo)
			|| gInterface.CheckWindow(ObjWindow::NPC_Julia)
			|| gInterface.CheckWindow(ObjWindow::NPC_ChaosMix)
			|| gInterface.CheckWindow(ObjWindow::ExpandInventory)
			|| gInterface.CheckWindow(ObjWindow::ExpandWarehouse)
			|| gInterface.CheckWindow(ObjWindow::MuHelper)
			|| pMapNumber == 34
			|| pMapNumber == 30)
		{
			return;
		}


		if (pCheckMouseOver(180, 20, 20, 20))
		//if (1)
		{
			if (*(BYTE*)0x8793386)
			{
				RenderBitmap(0x4043, 180, 20, 30, 30, 0, 0, 1.0, 1.0, 1, 1, 0.0);
				PlayBuffer(25, 0, 0);

				if (GetTickCount() >= gInterface.TimeInterface + 150)
				{
					//ShellExecute(0, 0, gCustomMessage.GetMessage(85), 0, 0, SW_SHOW);
					//tue fixx
					//ShellExecute(NULL, "open", "https://www.facebook.com/profile.php?id=61565721511382", NULL, NULL, SW_SHOWNORMAL);
					ShellExecute(NULL, "open", "https://www.facebook.com/vusagaming/", NULL, NULL, SW_SHOWNORMAL);

					gInterface.TimeInterface = GetTickCount();
				}

			}
			else { RenderBitmap(0x4043, 180, 20, 31, 31, 0, 0, 1.0, 1.0, 1, 1, 0.0); }
		}
		else { 
			RenderBitmap(0x4043, 180, 20, 30, 30, 0, 0, 1.0, 1.0, 1, 1, 0.0); 
		}



		if (pCheckMouseOver(200, 20, 20, 20))
		//if (1)
		{
			if (*(BYTE*)0x8793386)
			{
				RenderBitmap(0x4044, 200, 20, 30, 30, 0, 0, 1.0, 1.0, 1, 1, 0.0);
				PlayBuffer(25, 0, 0);

				if (GetTickCount() >= gInterface.TimeInterface + 150)
				{
					//ShellExecute(0, 0, gCustomMessage.GetMessage(86), 0, 0, SW_SHOW);
					//tue fixx
					//ShellExecute(NULL, "open", "https://zalo.me/g/ggyzzf089", NULL, NULL, SW_SHOWNORMAL);
					ShellExecute(NULL, "open", "https://zalo.me/g/qhspai955", NULL, NULL, SW_SHOWNORMAL);

					gInterface.TimeInterface = GetTickCount();
				}

			}
			else { RenderBitmap(0x4044, 200, 20, 31, 31, 0, 0, 1.0, 1.0, 1, 1, 0.0); }
		}
		else { 
			RenderBitmap(0x4044, 200, 20, 30, 30, 0, 0, 1.0, 1.0, 1, 1, 0.0); 
		}

	}
	//if (gProtect.m_MainInfo.EnableNutThongTin == 1)
	if (1)
	{
		static float HieuX = 0.87;
		static float HieuY = 0.87;

		if (pCheckMouseOver(320, 2, 85, 15))
		{
			if (*(BYTE*)0x8793386)
			{
				//RenderBitmap(0x4045, 320, 2, 50, 15, 0, 0, HieuX, HieuY, 1, 1, 0.0);
				PlayBuffer(25, 0, 0);

				if (GetTickCount() >= gInterface.TimeInterface + 150)
				{
					//ShellExecute(0, 0, gCustomMessage.GetMessage(86), 0, 0, SW_SHOW);
					//tue fixx
					//ShellExecute(NULL, "open", "https://mu-tue.com/home/vi", NULL, NULL, SW_SHOWNORMAL);
					ShellExecute(NULL, "open", "https://vusagaming.com/", NULL, NULL, SW_SHOWNORMAL);
					//gNewsBoard.ReqOpenMain();

					gInterface.TimeInterface = GetTickCount();
				}

			}
			else {
				//RenderBitmap(0x4045, 320, 2, 101, 16, 0, 0, HieuX, HieuY, 1, 1, 0.0);
			}
		}
		else {
			//RenderBitmap(0x4045, 320, 2, 100, 15, 0, 0, HieuX, HieuY, 1, 1, 0.0);
		}

		CustomFont.Draw(CustomFont.FontNormal, 350, 5, eWhite, eRed, 0, 0, 3, "Thông Tin Server"); //Move Daily Reward - 70 lados - 60 arriba
	}
}
//----------------------------------------------