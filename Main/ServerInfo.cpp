#include "stdafx.h"
#include "ServerInfo.h"
#include <fstream>
#include <WS2tcpip.h>
CServerInfo* g_ServerInfo = new CServerInfo;

BYTE xorKey[4] = { 0xFF, 0xFA, 0x5, 0x88 };

int inet_ptonXP(int af, const char *src, void *dst)
{
  struct sockaddr_storage ss;
  int size = sizeof(ss);
  char src_copy[INET6_ADDRSTRLEN+1];

  ZeroMemory(&ss, sizeof(ss));
  /* stupid non-const API */
  strncpy (src_copy, src, INET6_ADDRSTRLEN+1);
  src_copy[INET6_ADDRSTRLEN] = 0;

  if (WSAStringToAddress(src_copy, af, NULL, (struct sockaddr *)&ss, &size) == 0) {
	switch(af) {
      case AF_INET:
    *(struct in_addr *)dst = ((struct sockaddr_in *)&ss)->sin_addr;
    return 1;
      case AF_INET6:
    *(struct in6_addr *)dst = ((struct sockaddr_in6 *)&ss)->sin6_addr;
    return 1;
    }
  }
  return 0;
}

char * inet_ntoaXP(struct in_addr ina)
{
        static char buf[4*sizeof "123"];
        unsigned char *ucp = (unsigned char *)&ina;

        sprintf(buf, "%d.%d.%d.%d",
                ucp[0] & 0xff,
                ucp[1] & 0xff,
                ucp[2] & 0xff,
                ucp[3] & 0xff);
        return buf;
}

void CServerInfo::Load(std::string file)
{
	char ver[5];
	char szTemp[250];
	LPSTR filedec = "/ServerInfo.bmb";

	FILE* hFile = fopen(file.c_str(), "rb");
	if (!hFile)
	{
		MessageBoxA(0, "ServerInfo.bmd is missing", "ERROR", 0);
		ExitProcess(0);
	}

	fseek(hFile, 0, SEEK_END);
	int size = ftell(hFile);
	fseek(hFile, 0, SEEK_SET);
	
	BYTE* buf = new BYTE[size];
	fread(buf, 1, size, hFile);

	fclose(hFile);


	for (int i = 0; i < size; i++)
	{
		buf[i] ^= xorKey[i % 4];
	}

	std::ofstream decFile;
	decFile.open(filedec);
	decFile << buf;
	decFile.close();

	GetPrivateProfileStringA("Connection", "IP", 0, szTemp, 250, filedec);
	m_Ip = std::string(szTemp);
	m_Port = GetPrivateProfileInt("Connection", "Port", 44405, filedec);
	m_ChatServerPort = GetPrivateProfileIntA("Connection","ChatPort", 56960,filedec);

	GetPrivateProfileStringA("Main", "Version", "1.05.13", szTemp, 8, filedec);
	sscanf(szTemp, "%c.%c%c.%c%c", &ver[0], &ver[1], &ver[2], &ver[3], &ver[4]);
	for (int i = 0; i < 5; i++)
	{
		ver[i] = ver[i] + (i + 1);
	}
	memcpy(m_Version, ver, 5);

	m_AllowMulti = GetPrivateProfileIntA("Main", "SingleInstance", 0, filedec);
	GetPrivateProfileStringA("Main", "Serial", "PowerIGCNetwork1", szTemp, 17, filedec);
	memcpy(m_Serial, szTemp, 16);

	m_UseLauncher = GetPrivateProfileIntA("Launcher", "Enabled", 0, filedec);
	GetPrivateProfileStringA("Launcher", "ExeName", "mu-tue.exe", szTemp, 255, filedec);
	m_LauncherFile = std::string(szTemp);

	m_AllowXShop = GetPrivateProfileIntA("Gameplay", "SellXShopQuestItems", 0, filedec);
	m_Charset = GetPrivateProfileIntA("Gameplay", "CodePage", 0x4E4, filedec);

	m_BlockVirtualMachine = GetPrivateProfileInt("Gameplay", "BlockVirtualMachine", 0, filedec);
	m_UsePatcher = GetPrivateProfileIntA("Patcher", "Enabled", 0, filedec);
	GetPrivateProfileStringA("Patcher", "ExeName", "mu-tue.exe", szTemp, 255, filedec);
	m_PathcherFile = std::string(szTemp);

	DeleteFileA(filedec);
}


char* CServerInfo::GetIp()
{
	return (char*)m_Ip.data();
}

WORD CServerInfo::GetPort()
{
	return m_Port;
}

char* CServerInfo::GetSerial()
{
	return m_Serial;
}

BYTE* CServerInfo::GetVersion()
{
	return m_Version;
}

bool CServerInfo::GetMulti()
{
	return m_AllowMulti;
}

bool CServerInfo::GetXShop()
{
	return m_AllowXShop;
}

bool CServerInfo::GetLauncher()
{
	return m_UseLauncher;
}

std::string CServerInfo::GetLauncherFile()
{
	return m_LauncherFile;
}

DWORD CServerInfo::GetCharset()
{
	return m_Charset;
}

bool CServerInfo::GetPatcher()
{
	return m_UsePatcher;
}

std::string CServerInfo::GetPatcherFile()
{
	return m_PathcherFile;
}

bool CServerInfo::GetBlockVM()
{
	return m_BlockVirtualMachine;
}

WORD CServerInfo::GetChatServerPort()
{
	return m_ChatServerPort;
}