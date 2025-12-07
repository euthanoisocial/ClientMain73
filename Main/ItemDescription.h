#pragma once

#define MAX_ITEM_INFO						12
#define MAX_ITEM_SPECIAL					8
#define MAX_SOCKETS							5
#define GET_ITEM(x,y) (((x)*512)+(y))
#define EnableAlphaTest						((void(__cdecl*)(BYTE Mode)) 0x635FD0)
#define DisableAlphaBlend					((void(__cdecl*)( )) 0x00635F50)
#define pWindowThis							((LPVOID(*)()) 0x861110)

#pragma pack(push, 1)
typedef struct tagITEMz	//-> Complete (size: 107)
{
	/*+0*/		WORD	Type;
	/*+2*/		int		Level;
	/*+6*/		BYTE	Part;
	/*+7*/		BYTE	Class;
	/*+8*/		bool	TwoHand;
	/*+9*/		WORD	DamageMin;
	/*+11*/		WORD	DamageMax;
	/*+13*/		BYTE	SuccessfulBlocking;
	/*+14*/		WORD	Defense;
	/*+16*/		WORD	MagicDefense;
	/*+18*/		BYTE	MagicPower;
	/*+19*/		BYTE	WeaponSpeed;
	/*+20*/		WORD	WalkSpeed;
	/*+22*/		BYTE	Durability;
	/*+23*/		BYTE	Option1;
	/*+24*/		BYTE	ExtOption;
	/*+25*/		WORD	RequireStrength;
	/*+27*/		WORD	RequireDexterity;
	/*+29*/		WORD	RequireEnergy;
	/*+31*/		WORD	RequireVitality;
	/*+33*/		WORD	RequireCharisma;
	/*+35*/		WORD	RequireLevel;
	/*+37*/		BYTE	SpecialNum;
	/*+38*/		WORD	Special[MAX_ITEM_SPECIAL];
	/*+54*/		BYTE	SpecialValue[MAX_ITEM_SPECIAL];
	/*+62*/		DWORD	Key;
	/*+66*/		BYTE	bySelectedSlotIndex;
	union
	{
		BYTE  x;
		BYTE  lineal_pos;
	};
	union
	{
		BYTE  y;
		BYTE  ex_src_type;
	};
	///*+67*/		BYTE	x;
	///*+68*/		BYTE	y;
	/*+69*/		WORD	Jewel_Of_Harmony_Option;
	/*+71*/		WORD	Jewel_Of_Harmony_OptionLevel;
	/*+73*/		bool	option_380;
	/*+74*/		BYTE	bySocketOption[MAX_SOCKETS];
	/*+79*/		BYTE	SocketCount;
	/*+80*/		BYTE	SocketSeedID[MAX_SOCKETS];
	/*+85*/		BYTE	SocketSphereLv[MAX_SOCKETS];
	/*+90*/		BYTE	SocketSeedSetOption;
	int		Number;
	BYTE	Color;
	/*+96*/		BYTE	byColorState;
	/*+97*/		bool	bPeriodItem;
	/*+98*/		bool	bExpiredPeriod;
	/*+99*/		int		lExpireTime;
	/*+103*/	int		RefCount;
} ITEMz;
#pragma pack(pop)

class cDescriptionItem
{
public:
	void ShowItemDescriptions(int x, int y, int ItemIndex, int Level, int Op1, int Op2, int Op3, int Exc, int Ancient, int JoH, int Item380, int Socket, int Sock1, int Sock2, int Sock3, int Sock4, int Sock5, int Time);
	void ShowViewItemDescriptions(int x, int y, int ItemIndex, int Level, int dur, int Op1, int Op2, int Op3, int Exc, int Ancient, int JoH, int Item380, int Socket, int Sock1, int Sock2, int Sock3, int Sock4, int Sock5, int Time);
	void ItemByteConvert(BYTE* lpMsg, int ItemIndex, int Level, int dur, int Op1, int Op2, int Op3, int Exc, int Ancient, int JoH, int Socket, BYTE Sock1, BYTE Sock2, BYTE Sock3, BYTE Sock4, BYTE Sock5);
};

extern cDescriptionItem gDescriptionItem;

typedef char arraytooltip[100];

extern arraytooltip* textLine;
extern int* textColor;
extern int* textBold;

void InitDescription();