#pragma once

#include "stdafx.h"
#include "ScriptItem.h"
#include "ItemDescription.h"
#include "Object.h"

#define KIND_PLAYER  1
#define KIND_MONSTER 2
#define KIND_NPC     4
#define KIND_TRAP    8
#define KIND_OPERATE 16     //  
#define KIND_EDIT    32
#define KIND_PET     64
#define KIND_TMP     128

#define MAIN_RESOLUTION							0x00E8C240
#define MAIN_RESOLUTION_X						0x00E61E58
#define MAIN_RESOLUTION_Y						0x00E61E5C
#define MAIN_LANGUAGE							0x00E8C5C4
#define MAIN_FONT_SIZE							0x081C0380
#define MAIN_PARTY_MEMBER_COUNT					0x081F6B6C
#define pGetItemAttr(index)						(ITEM_ATTRIBUTE*)(*(DWORD*)0x8128AC0 + sizeof(ITEM_ATTRIBUTE) * index)
#define pTextSetFont							((void(__thiscall*)(LPVOID This, HFONT font)) 0x00420120)
#define pTextThis								((LPVOID(*)()) 0x0041FE10)
#define pFontBold								*(HGDIOBJ*)0x00E8C58C
#define pSetFont								((int(__thiscall*)(LPVOID This, int a2)) 0x420120)
#define g_hFont									*(HFONT*)0xE8C588
#define g_hFontBold								*(HFONT*)0xE8C58C
#define g_hFontBig								*(HFONT*)0xE8C590
#define g_hFontFix								*(HFONT*)0xE8C594
#define oUserPreviewStruct						*(int*)0x7BC4F04
#define pCursorX								*(int*)0x879340C
#define pCursorY								*(int*)0x8793410
#define pSetBlend								((void(__cdecl*)(BYTE Mode)) 0x635FD0)
#define EnableAlphaBlend						((void(__cdecl*)()) 0x00635F50)
#define GetBaseClass							((BYTE(*)(BYTE))0x405230)
#define CheckMouseIn							((bool(*)(int, int, int, int))0x790B10)
#define pSetTextBgColor2						((void(__thiscall*)(LPVOID This, DWORD color)) 0x004200F0)
#define pSetTextBgColor							((void(__thiscall*)(LPVOID This, BYTE r, BYTE g, BYTE b, BYTE h)) 0x004200B0)
#define pSetTextColor							((void(__thiscall*)(LPVOID This, BYTE r, BYTE g, BYTE b, BYTE h)) 0x00420040)
#define p_DrawText								((int(__thiscall*)(LPVOID This, int PosX, int PosY, LPCTSTR Text, int nCount, int nTabPositions, int lpnTabStopPositions, SIZE* nTabOrigin)) 0x00420150)
#define IsRepeatKey(key)						((int(*)(int))0x791090)(key)
#define pInventoryThis							((LPVOID(__thiscall*)(LPVOID This)) 0x861260)
//#define RenderImage2							((void(__cdecl*)(int Texture, float x, float y, float Width, float Height, float u, float v, float uWidth, float vHeight, bool Scale, bool StartScale, float Alpha)) 0x00637C60)
#define IsPressKey(key)							((int(*)(int))0x791070)(key)
#define ResetMouseL								((void(*)())0x83C080)
#define pDrawBarForm							((void(__cdecl*)(float PosX, float PosY, float Width, float Height, float Arg5, int Arg6)) 0x6378A0)
#define GetPickedItem							((DWORD(*)())0x7DD0F0)
#define ResetMouseR								((void(*)())0x83C0A0)
#define ResetMouseL								((void(*)())0x83C080)
#define pMapNumber								*(int*)0x0E61E18
#define CheckWindowOpen(window)					((bool(__thiscall*)(LPVOID This, int Code)) 0x0085EC20)(((LPVOID(*)()) 0x861110)(), window)
#define pInventoryThis							((LPVOID(__thiscall*)(LPVOID This)) 0x861260)
#define pInventoryGetPointedItemIndex			((int(__thiscall*)(LPVOID This)) 0x0083BF60)
#define pInventoryGetMyInventoryCtrl			((LPVOID(__thiscall*)(LPVOID This, DWORD type)) 0x00835720)
#define pInventoryFindItem						((ITEMz*(__thiscall*)(LPVOID This, DWORD, DWORD)) 0x00835750)
#define pInventoryUnequipItem					((ITEMz*(__thiscall*)(LPVOID This, DWORD)) 0x00833B20)
#define pInventoryCtrlFindItem					((ITEMz*(__thiscall*)(LPVOID This, DWORD, DWORD)) 0x007DAC10)
#define pInventoryIsInvenctrlSame				((DWORD(__thiscall*)(LPVOID This, DWORD)) 0x83C710)
#define pInventorySlotCntSendSrcInvenIndex		((DWORD(__thiscall*)(LPVOID This, DWORD, DWORD)) 0x83C480)
#define pMyShopInventoryThis					((LPVOID(__thiscall*)(LPVOID This)) 0x861400)
#define pMyShopInventoryFindItemThis			((ITEMz*(__thiscall*)(LPVOID This, DWORD)) 0x840F40)
#define pMyShopInventorySetInputValueTextBox	((void(__thiscall*)(LPVOID This, bool)) 0x842590)
#define pMyShopInventoryIsEnablePersonalShop	((bool(__thiscall*)(LPVOID This)) 0x841350)
#define pMyShopInventoryGetTargetIndex			((int(__thiscall*)(LPVOID This)) 0x668A00)
#define pMyShopInventoryGetMyInventoryCtrl		((DWORD(__thiscall*)(LPVOID This)) 0x668850)
#define pMyShopInventoryTargetThis				((LPVOID(__thiscall*)(LPVOID This)) 0x861420)
#define pMyStorageThis							((LPVOID(__thiscall*)(LPVOID This)) 0x861360)
#define pMyStorageGetPointedItemIndex			((int(__thiscall*)(LPVOID This)) 0x8591C0)
#define pInventoryCtrlFindItemptIndex			((int(__thiscall*)(LPVOID This, DWORD, DWORD)) 0x007DAC40)
#define pInventoryCtrlFindItemAtPt				((ITEMz*(__thiscall*)(LPVOID This, DWORD, DWORD, DWORD*)) 0x0083CAB0)
#define pInventoryCtrlGetNumberOfColumn			((int(__thiscall*)(LPVOID This))0x7DC280)
#define pInventoryCtrlDeleteItem				((void(__thiscall*)(LPVOID This, ITEMz*)) 0x007DA480)
#define pInventoryFindEmptySlot					((int(__thiscall*)(LPVOID This, DWORD, DWORD)) 0x00835940)
#define pInventoryCtrlFindEmptySlot				((int(__thiscall*)(LPVOID This, DWORD, DWORD)) 0x007DACA0)
#define pMixInventoryThis						((LPVOID(__thiscall*)(LPVOID This)) 0x8612C0)
#define pMixGetMyInventoryCtrl					((LPVOID(__thiscall*)(LPVOID Thise)) 0x0082C780)
#define pTradeInventoryThis						((LPVOID(__thiscall*)(LPVOID This)) 0x861540)
#define pTradeGetMyInventoryCtrl				((LPVOID(__thiscall*)(LPVOID Thise)) 0x007D9130)
#define pTradeGetPointedMyInvItemIndex			((int(__thiscall*)(LPVOID This)) 0x866980)
#define pTradeGetPointedYourItemIndex			((int(__thiscall*)(LPVOID This)) 0x8669A0)
#define Hero22									&*(zObjectPreview*)oUserPreviewStruct
#define g_isCharacterBuff						((bool(__thiscall*)(LPVOID, BYTE))0x4C8640)
#define CreateAngle								((float(*)(float, float, float, float))0x540C30)
#define TurnAngle2								((float(*)(float, float, float))0x540EA0)
#define PositionMap								((int(*)(int, int)) 0x5D6700)
#define SetCurrentAction						((void(*)(zObjectModel *, int, int))0x542310)
#define	RenderHPSpiritUI						((int(__stdcall*)(int PosX, int PosY, char* name, int currentLife, int MaxLife, bool a6)) 0x007DFA60)
#define cGlobalText								((char*(__thiscall*)(LPVOID thisa, int LineNumber)) 0x00402320)
#define GlobalLine								(LPVOID)0x008128ADC
#define RenderNumArrow							((bool(__thiscall*)(int thisa, int iX, int iY)) 0x007E02B0)
#define RenderEquipedHelperLif					((bool(__thiscall*)(int thisa, int iX, int iY)) 0x007DFDB0)
#define RenderSummonMonsterLife					((bool(__thiscall*)(int thisa, int iX, int iY)) 0x007E0220)
#define sub_9CFA0D								((int(*)()) 0x9CFA0D)
#define sub_5DBA10								((char(__cdecl*)(float a1, float a2, float a3)) 0x5DBA10)
#define pObjectMaxBug							((int(__cdecl*)(int a1, unsigned __int8 a2, int a3, int a4)) 0x5EBBB0)
#define sub_9CFB8D								((int(*)()) 0x009CFB8D)
#define IsRelease								((bool  (__cdecl*)(int iVirtKey))0x00791050)
#define sub_8615E0								((int(__thiscall*)(int This))0x008615E0)
#define CommandTrade							((bool(__cdecl*)(int This)) 0x0078EEA0)
#define CloseQuickCommand						((void(__cdecl*)(int This)) 0x00853DE0)
#define CommandFollow							((bool(__stdcall*)(int This)) 0x00790500)
#define CommandDuel								((int(__stdcall*)(int This))0x00790530)
#define RenderImage								((void(__cdecl*)(DWORD, float, float, float, float)) 0x00790B50)
#define pGetTextLine							((char*(__thiscall*)(LPVOID This, int LineNumber)) 0x00402320)
#define pTextLineThis							((LPVOID(*)()) 0x008128ADC)
#define GlobalText(x)							((LPSTR(__thiscall*)(DWORD, int))0x402320)(*(DWORD*)0x8128ADC, x)
#define pGetMapName								((char*(__cdecl*)(int MapNumber)) 0x005D2C10)
#define ChatLog_AddText							((void(__thiscall*)(int thisa, void *strID, void *strText, int MsgType, int ErrMsgType))0x007894E0)
#define CharToString							((void*(__thiscall*)(void *thisa, char *a4))0x00409A50)
#define StrCopy									((void*(__thiscall*)(void *thisa, void *a4))0x00409AF0)
#define SellingBan								((bool(__thiscall*)(ITEMz* pItem)) 0x005C9680)
#define pGetPosFromAngle2						((void(__cdecl*)(vec3_t * Angle, int * PosX, int * PosY)) 0x635B00)
#define oUserObjectStruct						*(int*)0x8128AC8
#define pUserObjectStruct						&*(ObjectCharacter*)oUserObjectStruct
#define pDrawText22								((int(__thiscall*)(LPVOID This, int PosX, int PosY, LPCTSTR Text, int nCount, int nTabPositions, int lpnTabStopPositions, SIZE* nTabOrigin)) 0x00420150)
#define pGLSwitchBlend							((void(__cdecl*)()) 0x636070)