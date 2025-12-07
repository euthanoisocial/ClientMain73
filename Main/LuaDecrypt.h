// FileProtect.h: interface for the CLuaDecrypt class.
//////////////////////////////////////////////////////////////////////
#ifndef MULUAFILEPROTECT_H_
#define MULUAFILEPROTECT_H_

static const BYTE gFileProtectLuaHeader[16] = { 0x4F, 0x7D, 0x39, 0x44, 0xE2, 0xA1, 0xC8, 0x5B, 0x1A, 0x92, 0x6F, 0x0D, 0xF2, 0xB6, 0x2C, 0x80 };
static const BYTE gFileProtectLuaXorTable[24] = { 0x3A, 0x7F, 0x54, 0x21, 0xF8, 0x0E, 0x9B, 0x46, 0x28, 0x9D, 0xE3, 0x1C, 0xAF, 0xC2, 0x6D, 0x8F, 0xD4, 0x70, 0x5B, 0x32, 0x87, 0x5E, 0xB3, 0x19 };


class CLuaDecrypt
{
public:
	CLuaDecrypt();
	virtual ~CLuaDecrypt();
	bool LoadFile(char* path);
	bool DecryptFile(char* path);
	bool CreateTemporaryFile();
	void DeleteTemporaryFile();
	bool ConvertMainFilePath(char* path);
private:
	char* m_buff;
	DWORD m_size;
	char m_path[256];
};

extern CLuaDecrypt gFileProtectLua;

#endif