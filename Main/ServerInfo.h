#ifndef SERVER_INFO_H
#define SERVER_INFO_H

#define VERSION_HOOK1 0x0040BA1E+3
#define SERIAL_HOOK1 0x0040BA68+3
#define VERSION_HOOK2 0x004EF707+3
#define SERIAL_HOOK2 0x0043EA2C+3
#define VERSION_HOOK3 0x0063BAF3+3

//#define CHARSET_ADDRESS 0xE5F144
#define CODEPAGE_ADDRESS1 0x9575EF
#define CODEPAGE_ADDRESS2 0x957628
#define CODEPAGE_ADDRESS3 0x95765E
#define CODEPAGE_ADDRESS4 0x95767A
#define CODEPAGE_ADDRESS5 0xC3C76E

#define XSHOP_FIX 0x005C95E8

#pragma pack(push, 1)
// OLD!!!!!

struct SERVER_BMD_FIELDS {
	WORD m_Port;
	char m_Serial[16];
	BYTE m_Version[5];
	bool m_AllowMulti;
	bool m_AllowXShop;
	bool m_UseLauncher;
	char m_LauncherFile[17];
	DWORD m_Charset;
	WORD m_Hostlen;
};
#pragma pack(pop)

class CServerInfo  {
	std::string m_Ip;
	char m_Serial[16];
	BYTE m_Version[5];
	WORD m_Port;
	WORD m_ChatServerPort;
	int m_PasswordSize;
	BYTE* m_Password;
	DWORD m_PasswordCrc;
	bool m_AllowMulti;
	bool m_AllowXShop;
	bool m_UseLauncher;
	bool m_BlockVirtualMachine;
	std::string m_LauncherFile;
	DWORD m_Charset;
	bool m_UsePatcher;
	std::string m_PathcherFile;
public:
	void Load(std::string file);
	std::string Type(){	return "ServerInfo"; }
	char* GetIp();
	WORD GetPort();
	WORD GetChatServerPort();
	char* GetSerial();
	BYTE* GetVersion();
	bool GetMulti();
	bool GetXShop();
	bool GetLauncher();
	bool GetBlockVM();
	bool GetPatcher();
	std::string GetPatcherFile();
	std::string GetLauncherFile();
	DWORD GetCharset();
};

extern CServerInfo* g_ServerInfo;

int inet_ptonXP(int af, const char *src, void *dst);
char * inet_ntoaXP(struct in_addr ina);

#endif