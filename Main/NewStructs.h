#pragma once

#include "ItemDescription.h"
#include "zzzmathlib.h"

#define BODYPART_HEAD   0
#define BODYPART_HELM   1
#define BODYPART_ARMOR  2
#define BODYPART_PANTS  3
#define BODYPART_GLOVES 4
#define BODYPART_BOOTS  5
#define MAX_BODYPART    6

namespace MovePosition
{
	enum T
	{
		Inventory = 0,
		Trade = 1,
		Warehouse = 2,
		ChaosMachine = 3,
		TradeX = 38,
		ElementSlot = 39,
		ChaosBoxGenesis = 40,
	};
};

#pragma pack(push, 1)
struct zObjectModel	//648? 848!!
{
	BYTE gap00[4];
	/*+4*/	bool	Live;
	BYTE gap01[4];
	/*+9*/	bool	LightEnable;
	bool		  m_bActionStart;
	bool		  m_bRenderAfterCharacter;
	/*+12*/	bool	Visible;
	bool	      AlphaEnable;
	bool          EnableBoneMatrix;
	/*+15*/	bool	ContrastEnable;
	BYTE gap03[2];
	/*+18*/	WORD	CurrentAction;
	/*+20*/	WORD	PriorAction;
	/*+22*/	BYTE	ExtState;
	/*+23*/	BYTE	Teleport;
	/*+24*/	BYTE	Kind;
	BYTE gap04[13];
	/*+38*/	WORD	Unknown38;
	BYTE gap05[8];
	/*+48*/	DWORD	Type;
	DWORD   SubType;
	int			  m_iAnimation;
	int           HiddenMesh;
	int           LifeTime;
	int           BlendMesh;
	BYTE gap06[24];
	/*+96*/	float	Scale;
	float         BlendMeshLight;
	float         BlendMeshTexCoordU;
	float         BlendMeshTexCoordV;
	float         Time;
	/*+116*/	float	Unknown116;
	float         Velocity;
	BYTE gap08[16];
	/*+140*/	float	AnimationFrame;
	/*+144*/	float	PriorAnimationFrame;
	float	      AlphaTarget;
	float         Alpha;
	vec3_t        Light;
	vec3_t        Direction;
	vec3_t		  m_vPosSword;
	vec3_t		  StartPosition;
	/*+204*/	vec3_t	BoundingBoxMin;
	/*+216*/	vec3_t	BoundingBoxMax;
	BYTE gap10[24];
	/*+252*/    vec3_t  Position;
	/*+264*/	vec3_t	Angle;
	vec3_t	 	  HeadAngle;
	vec3_t	   	  HeadTargetAngle;
	vec3_t  	  EyeLeft;
	vec3_t  	  EyeRight;
	vec3_t		  EyeLeft2;
	vec3_t		  EyeRight2;
	vec3_t		  EyeLeft3;
	vec3_t		  EyeRight3;
	vec34_t	 	  Matrix;
	vec34_t* BoneTransform2;
	/*+424*/	OBB_t OBB;
	zObjectModel* Owner;
	zObjectModel* Prior;
	zObjectModel* Next;
	LPVOID m_BuffMap;
	BYTE gap12[160];
	/*+484*/
};
#pragma pack(pop)

typedef struct
{
	short Type;
	BYTE  Level;
	BYTE  Option1;
	BYTE  ExtOption;
	BYTE  LinkBone;
	BYTE  CurrentAction;
	unsigned short  PriorAction;
	float AnimationFrame;
	float PriorAnimationFrame;
	float PlaySpeed;
	BYTE m_byNumCloth;
	void* m_pCloth[2];	// 아이템에 천붙이기
} PART_t;

#pragma pack(push, 1)
typedef struct    //-> InDev (size: 1432)
{
	BYTE gap01[14];
	/*+14*/        bool    InSafeZone;
	/*+15*/        BYTE    Change;
	/*+16*/        BYTE    HideShadow;
	/*+17*/        BYTE    IsLiveObject;
	/*+18*/        BYTE    Unknown18;
	/*+19*/        BYTE    Class;
	/*+20*/        BYTE    Skin;
	/*+21*/        BYTE    CtlCode;    //Bit decomposit (0x10)
	/*+22*/        BYTE    ExtState;
	/*+23*/        BYTE    EtcPart;
	/*+24*/        BYTE    GuildStatus;
	/*+25*/        BYTE    GuildType;
	/*+26*/        BYTE    GuildRelationShip;
	/*+27*/        BYTE    Unknown27;
	/*+28*/        BYTE    Unknown28;
	/*+29*/        BYTE    Unknown29;
	/*+30*/        BYTE    Unknown30;
	/*+31*/        BYTE    GensInfluence;    //0 - None, 1 - D, 2 - V
	/*+32*/        BYTE    PKLevel;
	/*+33*/        BYTE    Unknown33;
	/*+34*/        BYTE    AttackTime;
	/*+35*/        BYTE    Unknown35;
	/*+36*/        BYTE    Unknown36;    //Personal Shop
	/*+37*/        BYTE    Unknown37;
	/*+38*/        WORD    Skill;
	/*+40*/        BYTE    Unknown40;
	/*+41*/        BYTE    Unknown41;
	/*+42*/        BYTE    Unknown42;
	BYTE gap03[2];
	/*+45*/        BYTE    RespawnPosX;
	/*+46*/        BYTE    RespawnPosY;
	BYTE gap04[3];
	/*+50*/        BYTE    ActiveMagic;
	BYTE gap05[5];
	/*+56*/        char    Name[25];    //need check size
	BYTE gap06[39];
	/*+120*/    BYTE    Movement;
	/*+121*/    BYTE    MovementType;
	BYTE gap07[2];
	/*+124*/    WORD    GuildMarkIndex;
	/*+126*/    WORD    aIndex;
	/*+128*/    WORD    TargetCharacter;
	/*+130*/    WORD    Level;
	/*+132*/    WORD    MonsterIndex;
	/*+134*/    WORD    Unknown134;
	/*+136*/    //maybe word
	BYTE gap09[36];
	/*+172*/    DWORD    MapPosX;
	/*+176*/    DWORD    MapPosY;
	int         m_iDeleteTime;
	int			m_iFenrirSkillTarget;
	/*+188*/    float    ProtectGuildMarkWorldTime;
	float		AttackRange;
	float       Freeze;
	float       Duplication;
	float		Rot;
	vec3_t		TargetPosition;
	vec3_t      Light;
	PART_t    	BodyPart[MAX_BODYPART];
	/*+448*/    short    WeaponFirstSlot;
	/*+450*/    BYTE    WeaponFirstLevel;
	/*+451*/    BYTE    WeaponFirstExcellent;
	/*+452*/    BYTE    WeaponFirstAncient;
	BYTE gap17[31];
	/*+484*/    short    WeaponSecondSlot;
	/*+486*/    BYTE    WeaponSecondLevel;
	/*+487*/    BYTE    WeaponSecondExcellent;
	/*+488*/    BYTE    WeaponSecondAncient;
	BYTE gap18[31];
	/*+520*/    short    WingsSlot;
	/*+522*/    BYTE    WingsLevel;
	/*+523*/    BYTE    WingsExcellent;
	/*+524*/    BYTE    WingsAncient;
	BYTE gap19[31];
	/*+556*/    short    PetSlot;
	/*+558*/    BYTE    PetLevel;
	/*+559*/    BYTE    PetExcellent;
	/*+560*/    BYTE    PetAncient;
	BYTE gap20[111];
	/*+672*/    LPVOID    m_pParts;
	/*+676*/    DWORD    m_pPet;
	BYTE gap21[84];
	/*+764*/    DWORD    Unknown764;
	BYTE gap22[8];
	/*+776*/    zObjectModel    Object;
	/*+1424*/    BYTE    Unknown1424;    //maybe gens rank
	BYTE gap23[3];
	/*+1428*/    DWORD    Unknown1428;    //-> end
} zObjectPreview, * zlpViewObj;
#pragma pack(pop)