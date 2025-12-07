#pragma once

void InitRenderDX();
void setFrameInfoDX();

typedef unsigned long dword;

enum ITEM_COLORSTATE
{
	ITEM_COLOR_NORMAL = 0,
	ITEM_COLOR_DURABILITY_50,
	ITEM_COLOR_DURABILITY_70,
	ITEM_COLOR_DURABILITY_80,
	ITEM_COLOR_DURABILITY_100,
	ITEM_COLOR_TRADE_WARNING,
};

#define SERVER_LIST_SCENE						0
#define	NON_SCENE								0
#define WEBZEN_SCENE							1
#define LOG_IN_SCENE							2
#define LOADING_SCENE							3
#define CHARACTER_SCENE							4
#define MAIN_SCENE								5
#define HEIGHT_STRENGTH							120
#define HEIGHT_DEXTERITY						175
#define HEIGHT_VITALITY							240
#define HEIGHT_ENERGY							295
#define HEIGHT_CHARISMA							350

#define oCam_Zoom								0x0D27BFC	//1037DB0
#define oCam_PosZDef							0x0D255AC	// Restore PosZ
#define oCam_PosZ								0x0D255A0	// PosZ
#define oCam_RotZ								0x87933D8	//8B4ACC8
#define oCam_RotZDef							0x0D27B78	//1033AB0
#define oCam_RotY								0x0D27B88	//1033AC0
#define oCam_ClipX								0x0D2C848	//1038D28
#define oCam_ClipGY								0x0D2C894	//1033A78
#define oCam_ClipZ								0x0D2C8B8	//1038D78
#define oCam_ClipXCS							0x0D2C898	//1038D58
#define oCam_ClipYCS							0x0D2C8A8	//1038D68
#define oCam_ClipX2								0x0D2C878	//1038D38
#define oCam_ClipY2								0x0D2C880	//1038D40
#define oCam_ClipZ2								0x0D2B94C	//1037DA4
#define oCam_ClipGL								0x0D2570C	//1031BCC
#define SceneFlag								*(int*)0x0E609E8
#define WindowWidth								*(GLsizei*)0x00E61E58
#define WindowHeight							*(GLsizei*)0x00E61E5C
#define g_WindowWidth							0xE61E58
#define g_WindowHeight							0xE61E5C
#define g_fScreenRate_x							*(float*)0x00E7C3D4
#define g_fScreenRate_y							*(float*)0x00E7C3D8
#define GetWindowsX								(WindowWidth  / g_fScreenRate_x)
#define GetWindowsY								(WindowHeight / g_fScreenRate_y)
#define GetCenterX(x)							((GetWindowsX - x) / 2.f)
#define GetCenterY(x)							(((GetWindowsY - x) /  2.f) - 51.f)
#define GetSubCenterY(x)						(((GetWindowsY - x) /  2.f) - 51.f)
#define setPosCenterX(x)						((GetWindowsX - x) / 2.f)
#define setPosCenterY(x)						(((GetWindowsY - x) /  2.f) - 51.f)
#define setPosRight(x)							(GetWindowsX - 640.f + x )
#define setPosDown(x)							(GetWindowsY - 480.f + x )
#define setPosMidRight(x)						((GetWindowsX - 640.f) / 2.f + x )
#define setPosMidDown(x)						((GetWindowsY - 480.f) / 2.f + x )
#define SubWindowsY(x)							(GetWindowsY - x )
#define SubWindowsX(x)							(GetWindowsX - x )
#define GetWindowsCX(x)							(float)((*(int*)0x00E61E58 / *(float*)0x00E7C3D4 /2.f) - (x / 2.f))
#define GetWindowsCY(x)							(float)(((*(int*)0x00E61E5C / *(float*)0x00E7C3D8 /2.f) - (x / 2.f))-51.f)
#define RenderImageB							((void(__cdecl*)(GLuint uiImageType, float x, float y, float width, float height)) 0x00790B50)
#define m_Resolution							*(int*)0xE8C240
#define CGetScreenWidth2						((int(*)()) 0x005C6E80)
//#define GetInstance2								((int(*)()) 0x00861110)
#define CRenderItem3D							((int(__cdecl*)(float sx,float sy,float Width,float Height,int Type,int Level,int Option1,int ExtOption,bool PickUp)) 0x005CF310)
#define RenderColor								((void(__cdecl*)(float x,float y,float Width,float Height, float Alpha, int Flag)) 0x006378A0)
#define pCheckInMouse							((bool(__cdecl*)(int x, int y, int w, int h)) 0x00790B10)
#define CRenderBitmaps							((void(__cdecl*)(int Texture,float x,float y,float Width,float Height,float u,float v,float uWidth,float vHeight,bool Scale,bool StartScale,float Alpha)) 0x00637C60)
#define getNewSkillList							((int(__thiscall*)(int This)) 0x00861200)
#define PlayBuffer								((signed int(__cdecl*)(int a1, int a2, int a3)) 0x006D6C20)
#define EnableAlphaTest							((void(__cdecl*)(BYTE Mode)) 0x00635FD0)
#define EnableAlphaBlend						((void(__cdecl*)()) 0x00635F50)
#define DisableAlphaBlend						((void(__cdecl*)()) 0x00635F50)
#define g_isCharacterBuff						((bool(__thiscall*)(DWORD * thisa, int bufftype)) 0x004C8640)
#define CGlobalBitmap							((void *(__thiscall*)(LPVOID Screen, int a1)) 0x0042CFE0)
#define cHero									*(DWORD*)0x007BC4F04
#define RenderNumber							((float(__cdecl*)(float x, float y, int iNum, float fScale)) 0x00791000)
#define iGlobalText								((char*(__thiscall*)(LPVOID thisa, int LineNumber)) 0x00402320)
#define GlobalLine								(LPVOID)0x008128ADC
#define RenderTipText							((void(__cdecl*)(int sx, int sy, LPCSTR Text)) 0x00597220)
#define RenderImageD							((void(__cdecl*)(int ModelID, float X, float Y, float W, float H, float CurrentX, float CurrentY)) 0x00790E40)
#define MsgBox_GetPos							((const POINT& (__thiscall*)(int This)) 0x00823DA0)
#define EndRenderColor							((void(__cdecl*)())0x00637A30)
#define sub_778FA0								((void(__thiscall*)(BYTE* This, int x, int y)) 0x00778FA0)
#define sub_778FD0								((void(__thiscall*)(BYTE* This, int sx, int sy)) 0x00778FD0)
#define GetBaseClass							((BYTE(__cdecl*)(BYTE iClass)) 0x00405230)
#define MouseLButton							*(bool*)0x8793386
#define getCharacterInfo						((int(__thiscall*)(int This))0x00861440)
#define pWindowThis								((LPVOID(*)()) 0x861110)
#define RenderImageE							((void(__cdecl*)(GLuint uiImageType, float x, float y, float width, float height, float su, float sv, DWORD color)) 0x00790F20)
#define pChangeButtonInfo						((void(__thiscall*)(BYTE *This, int X, int Y, int Width, int Height)) 0x00779410)
#define MainFrame_SetBtnState					((void(__thiscall*)(int This, int iBtnType, bool bStateDown)) 0x00815130)