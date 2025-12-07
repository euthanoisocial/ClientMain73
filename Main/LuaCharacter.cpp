#include "stdafx.h"
#include "LuaCharacter.h"
#include "LuaStack.hpp"
#include "NewStructs.h"

using namespace luaaa;

CLuaCharacter::CLuaCharacter()
{

}

CLuaCharacter::~CLuaCharacter()
{

}

char * GetClassCharacterName(int Class) {
	return ((char*(__cdecl*)(BYTE)) 0x00587620)(Class);
}

int CharacterGetGuildStatus(int arrayIndex) {
	if (arrayIndex >= 0 && arrayIndex < MAX_MAIN_VIEWPORT) {
		zlpViewObj lpObj = &*(zObjectPreview*)((DWORD(__thiscall*)(void*, DWORD))0x0096A4C0)(((void* (*)())0x00402BC0)(), arrayIndex);
		return lpObj->GuildStatus;
	}

	return 255;
}

int CharacterGetVisible(int arrayIndex) {
	if (arrayIndex >= 0 && arrayIndex < MAX_MAIN_VIEWPORT) {
		zlpViewObj lpObj = &*(zObjectPreview*)((DWORD(__thiscall*)(void*, DWORD))0x0096A4C0)(((void* (*)())0x00402BC0)(), arrayIndex);
		return lpObj->Object.Visible;
	}

	return 0;
}

void SetCharacterAction(int arrayIndex, int animation) {
	if (arrayIndex >= 0 && arrayIndex < MAX_MAIN_VIEWPORT) {
		zlpViewObj lpObj = &*(zObjectPreview*)((DWORD(__thiscall*)(void*, DWORD))0x0096A4C0)(((void* (*)())0x00402BC0)(), arrayIndex);
		
		SetCurrentAction(&lpObj->Object, animation, 1);
	}
}

int CharacterGetFullClass(int arrayIndex) {
	if (arrayIndex >= 0 && arrayIndex < MAX_MAIN_VIEWPORT) {
		zlpViewObj lpObj = &*(zObjectPreview*)((DWORD(__thiscall*)(void*, DWORD))0x0096A4C0)(((void* (*)())0x00402BC0)(), arrayIndex);
		return lpObj->Class;
	}

	return 0;
}

void CLuaCharacter::RegisterLuaCharacter(lua_State* lua)
{
	lua_register(lua, "CharacterGetName", LuaCharacterGetName);
	lua_register(lua, "CharacterGetIndex", LuaCharacterGetKey);
	lua_register(lua, "CharacterGetIsLive", LuaCharacterGetIsLive);
	lua_register(lua, "CharacterGetType", LuaCharacterGetType);
	lua_register(lua, "CharacterGetX", LuaCharacterX);
	lua_register(lua, "CharacterGetY", LuaCharacterY);
	lua_register(lua, "CharacterGetPositionX", LuaCharacterPositionX);
	lua_register(lua, "CharacterGetPositionY", LuaCharacterPositionY);
	lua_register(lua, "CharacterGetPositionZ", LuaCharacterPositionZ);
	lua_register(lua, "CharacterGetHelper", LuaCharacterGetHelper);
	lua_register(lua, "CharacterGetWing", LuaCharacterGetWing);
	lua_register(lua, "CharacterGetSword", LuaCharacterGetSword);
	lua_register(lua, "CharacterGetShield", LuaCharacterGetShield);
	lua_register(lua, "CharacterGetHelm", LuaCharacterGetHelm);
	lua_register(lua, "CharacterGetArmor", LuaCharacterGetArmor);
	lua_register(lua, "CharacterGetPants", LuaCharacterGetPants);
	lua_register(lua, "CharacterGetGloves", LuaCharacterGetGloves);
	lua_register(lua, "CharacterGetBoots", LuaCharacterGetBoots);
	lua_register(lua, "CharacterGetLevel", LuaCharacterGetLevel);
	lua_register(lua, "CharacterGetClass", LuaCharacterGetClass);
	lua_register(lua, "CharacterGetGuild", LuaCharacterGetGuild);
	lua_register(lua, "CharacterGuildGetName", LuaCharacterGuildGetName);
	lua_register(lua, "GetPosFromPlayer", LuaGetPosFromPlayer);
	lua_register(lua, "SendPlayerChat", LuaSendPlayerChat);
	lua_register(lua, "FindCharacterStack", LuaGetFindCharacterIndex);
	lua_register(lua, "GetTargetCharacter", LuaGetTargetCharacter);

	lua_register(lua, "SendTradePlayer", LuaSendTradePlayer);
	lua_register(lua, "SendPartyPlayer", LuaSendPartyPlayer);
	lua_register(lua, "SendGuildPlayer", LuaSendGuildPlayer);
	lua_register(lua, "SendShopPlayer", LuaSendLojaPlayer);

	LuaModule(lua).fun("CharacterGetFullClass", &CharacterGetFullClass);

	LuaModule(lua).fun("CharacterGetVisible", &CharacterGetVisible);

	LuaModule(lua).fun("GetClassName", &GetClassCharacterName);

	LuaModule(lua).fun("CharacterGetGuildStatus", &CharacterGetGuildStatus);

	LuaModule(lua).fun("SetCharacterAction", &SetCharacterAction);
}
