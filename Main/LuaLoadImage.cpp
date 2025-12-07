#include "stdafx.h"
#include "LuaLoadImage.h"
#include "LuaStack.hpp"

using namespace luaaa;

int m_LuaStartImage = 200000;

LuaLoadImage::LuaLoadImage()
{
	
}

LuaLoadImage::~LuaLoadImage()
{
}

void LuaImages(char* string, int textureID) {
	((int(__cdecl*)(char * Folder, int Code, int Arg3, int Arg4, int Arg5, int Arg6)) 0x00772330)(string, textureID, 0x2601, 0x2901, 1, 0);
}

int LoadImageByDir(char* string) {
	((int(__cdecl*)(char * Folder, int Code, int Arg3, int Arg4, int Arg5, int Arg6)) 0x00772330)(string, m_LuaStartImage, 0x2601, 0x2901, 1, 0);
	return m_LuaStartImage++;
}

void LuaLoadImage::SetFunctions(lua_State * lua)
{
	LuaModule(lua).fun("LoadImage", &LuaImages);

	LuaModule(lua).fun("LoadImageByDir", &LoadImageByDir);
}

