#include "stdafx.h"
#include "ItemDescription.h"
#include "Object.h"
#include "Util.h"
#include "Interface.h"

cDescriptionItem gDescriptionItem;

arraytooltip* textLine = (arraytooltip*)NewAddressData3;
int* textColor = (int*)NewAddressData1;
int* textBold = (int*)NewAddressData2;

#define IsRepairBan						((bool (__cdecl*)(ITEMz* pItem))0x005C9A00)

bool pIsRepairBan(ITEMz* pItem)
{
	if (pItem->Type == 14)
	{
		return true;
	}
	if (pItem->Type == 2572)
	{
		return false;
	}

	return IsRepairBan(pItem);
}

void InitDescription()
{
	//SetCompleteHook(0xE8,0x5C1A41,&pIsRepairBan);
	//SetCompleteHook(0xE8,0x5C3D7D,&pIsRepairBan); 
	//SetCompleteHook(0xE8,0x837FA2,&pIsRepairBan);
	//SetCompleteHook(0xE8,0x83B438,&pIsRepairBan);
	//SetCompleteHook(0xE8,0x95F725,&pIsRepairBan);
}


void cDescriptionItem::ShowItemDescriptions(int x, int y, int ItemIndex, int Level, int Op1, int Op2, int Op3, int Exc, int Ancient, int JoH, int Item380, int Socket, int Sock1, int Sock2, int Sock3, int Sock4, int Sock5, int Time)
{
	if (Socket == 255)
	{
		Socket = 0;
	}

	//Console.Write(1, "Joh: %d", JoH);

	EnableAlphaTest(1);

	static BYTE ItemBuffer[MAX_ITEM_INFO];
	std::memset(&ItemBuffer[0], 0, sizeof(ItemBuffer));

	this->ItemByteConvert(ItemBuffer, ItemIndex, Level, 255, Op1, Op2, Op3, Exc, Ancient, JoH, Socket, Sock1, Sock2, Sock3, Sock4, Sock5);

	//	- Socket
	//ItemBuffer[7] = 254;
	//ItemBuffer[8] = 254;
	//ItemBuffer[9] = 254;
	//ItemBuffer[10] = 254;
	//ItemBuffer[11] = 254;
	//
	auto m_Item = ((ITEMz * (__thiscall*)(LPVOID, BYTE*))0x7E1B10)(((LPVOID(__thiscall*)(LPVOID))0x861240)(pWindowThis()), ItemBuffer);

	if (Time > 0)
	{
		time_t t = time(0);
		m_Item->bPeriodItem = true;
		m_Item->bExpiredPeriod = false;
		m_Item->lExpireTime = (DWORD)t + Time;
	}

	m_Item->Level = Level * 8;

	if (Item380 != 0)
	{
		m_Item->option_380 = true;
	}
	else
	{
		m_Item->option_380 = false;
	}

	((void(__thiscall*)(LPVOID, int, int, ITEMz*, bool, int, bool))0x7E3E30)(((LPVOID(__thiscall*)(LPVOID This)) 0x861AA0)(pWindowThis()), x, y, m_Item, 0, 0, 0);

	DisableAlphaBlend();

	if (m_Item)
	{
		((void(__thiscall*)(LPVOID, ITEMz*))0x7E1ED0)(((LPVOID(__thiscall*)(LPVOID))0x861240)(pWindowThis()), m_Item);
		m_Item = nullptr;
	}
}

void cDescriptionItem::ShowViewItemDescriptions(int x, int y, int ItemIndex, int Level, int dur, int Op1, int Op2, int Op3, int Exc, int Ancient, int JoH, int Item380, int Socket, int Sock1, int Sock2, int Sock3, int Sock4, int Sock5, int Time)
{
	if (Socket == 255)
	{
		Socket = 0;
	}

	//Console.Write(1, "Joh: %d", JoH);

	EnableAlphaTest(1);

	static BYTE ItemBuffer[MAX_ITEM_INFO];
	std::memset(&ItemBuffer[0], 0, sizeof(ItemBuffer));

	this->ItemByteConvert(ItemBuffer, ItemIndex, Level, dur, Op1, Op2, Op3, Exc, Ancient, JoH, Socket, Sock1, Sock2, Sock3, Sock4, Sock5);

	//	- Socket
	//ItemBuffer[7] = 254;
	//ItemBuffer[8] = 254;
	//ItemBuffer[9] = 254;
	//ItemBuffer[10] = 254;
	//ItemBuffer[11] = 254;
	//
	auto m_Item = ((ITEMz * (__thiscall*)(LPVOID, BYTE*))0x7E1B10)(((LPVOID(__thiscall*)(LPVOID))0x861240)(pWindowThis()), ItemBuffer);

	if (Time > 0)
	{
		time_t t = time(0);
		m_Item->bPeriodItem = true;
		m_Item->bExpiredPeriod = false;
		m_Item->lExpireTime = (DWORD)t + Time;
	}

	if (Item380 != 0)
	{
		m_Item->option_380 = true;
	}
	else
	{
		m_Item->option_380 = false;
	}

	((void(__thiscall*)(LPVOID, int, int, ITEMz*, bool, int, bool))0x7E3E30)(((LPVOID(__thiscall*)(LPVOID This)) 0x861AA0)(pWindowThis()), x, y, m_Item, 0, 0, 0);

	DisableAlphaBlend();

	if (m_Item)
	{
		((void(__thiscall*)(LPVOID, ITEMz*))0x7E1ED0)(((LPVOID(__thiscall*)(LPVOID))0x861240)(pWindowThis()), m_Item);
		m_Item = nullptr;
	}
}

void cDescriptionItem::ItemByteConvert(BYTE* lpMsg, int ItemIndex, int Level, int dur, int Op1, int Op2, int Op3, int Exc, int Ancient, int JoH, int Socket, BYTE Sock1, BYTE Sock2, BYTE Sock3, BYTE Sock4, BYTE Sock5) // OK
{
	lpMsg[0] = ItemIndex & 0xFF;

	lpMsg[1] = 0;
	lpMsg[1] |= Level * 8;
	lpMsg[1] |= Op1 * 128;
	lpMsg[1] |= Op2 * 4;
	lpMsg[1] |= Op3 & 3;

	lpMsg[2] = (BYTE)dur;

	lpMsg[3] = 0;
	lpMsg[3] |= (ItemIndex & 256) >> 1;
	lpMsg[3] |= ((Op3 > 3) ? 64 : 0);
	lpMsg[3] |= Exc;

	lpMsg[4] = Ancient;

	lpMsg[5] = 0;
	lpMsg[5] |= (ItemIndex & GET_ITEM(15, 0)) >> 5;
	lpMsg[5] |= ((0 & 128) >> 4);
	lpMsg[5] |= ((0 & 1) << 1);
	lpMsg[5] |= ((0 & 1) << 2);

	if (JoH)
	{
		lpMsg[6] = JoH;
	}
	else
	{
		lpMsg[6] = Socket;
	}

	lpMsg[7] = Sock1;
	lpMsg[8] = Sock2;
	lpMsg[9] = Sock3;
	lpMsg[10] = Sock4;
	lpMsg[11] = Sock5;
}