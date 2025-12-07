// FileProtect.cpp: implementation of the CLuaDecrypt class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "LuaDecrypt.h"
#include "Protect.h"
#include "Console.h"


namespace fs = std::filesystem;

CLuaDecrypt gFileProtectLua;

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLuaDecrypt::CLuaDecrypt() // OK
{
	this->m_buff = 0;
	this->m_size = 0;
	memset(this->m_path, 0, sizeof(this->m_path));
}

CLuaDecrypt::~CLuaDecrypt() // OK
{

}

bool CLuaDecrypt::LoadFile(char* path) // OK
{
	HANDLE file = CreateFile(path, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_ARCHIVE, 0);

	if (file == INVALID_HANDLE_VALUE)
	{
		return 0;
	}

	this->m_size = GetFileSize(file, 0);

	if (this->m_buff != 0)
	{
		delete[] this->m_buff;
		this->m_buff = 0;
	}

	this->m_buff = new char[this->m_size];

	if (this->m_buff == 0)
	{
		CloseHandle(file);
		return 0;
	}

	DWORD OutSize = 0;

	if (ReadFile(file, this->m_buff, this->m_size, &OutSize, 0) == 0)
	{
		CloseHandle(file);
		return 0;
	}

	CloseHandle(file);
	return 1;
}

bool CLuaDecrypt::DecryptFile(char* path) // OK
{
	if (this->LoadFile(path) == 0)
	{
		return 0;
	}

	if (this->m_size < sizeof(gFileProtectLuaHeader))
	{
		return 0;
	}

	if (memcmp(this->m_buff, gFileProtectLuaHeader, sizeof(gFileProtectLuaHeader)) != 0)
	{
		return 0;
	}

	for (int n = 0; n < ((int)(this->m_size - sizeof(gFileProtectLuaHeader))); n++)
	{
		this->m_buff[sizeof(gFileProtectLuaHeader) + n] -= gFileProtectLuaXorTable[gProtect.m_MainInfo.ClientSerial[n%strlen(gProtect.m_MainInfo.ClientSerial)] % sizeof(gFileProtectLuaXorTable)];
		this->m_buff[sizeof(gFileProtectLuaHeader) + n] ^= gFileProtectLuaXorTable[n % sizeof(gFileProtectLuaXorTable)];
	}

	return this->CreateTemporaryFile();
}

bool CLuaDecrypt::CreateTemporaryFile() // OK
{
	// Obter o caminho da pasta ProgramData
	char programDataPath[MAX_PATH];
	if (SHGetFolderPath(NULL, CSIDL_COMMON_APPDATA, NULL, 0, programDataPath) != S_OK)
	{
		// Falha ao obter o caminho da pasta ProgramData
		return 0;
	}

	// Criar a pasta ProgramData\ScriptsLua se não existir
	std::wstring programDataPathW = std::wstring(programDataPath, programDataPath + strlen(programDataPath));
	std::wstring clientSerialW(gProtect.m_MainInfo.ClientSerial, gProtect.m_MainInfo.ClientSerial + strlen(gProtect.m_MainInfo.ClientSerial));
	std::wstring scriptsLuaPathW = programDataPathW + L"\\" + clientSerialW;

	if (!CreateDirectoryW(scriptsLuaPathW.c_str(), NULL) && ERROR_ALREADY_EXISTS != GetLastError())
	{
		// Falha ao criar a pasta ScriptsLua
		return 0;
	}

	// Criar o caminho completo para ProgramData\ScriptsLua\vorks%d.lua
	wsprintf(this->m_path, ("%s\\%s\\s%d.lua"), programDataPath, gProtect.m_MainInfo.ClientSerial, rand() % 1000);

	HANDLE file = CreateFile(this->m_path, GENERIC_WRITE, FILE_SHARE_WRITE | FILE_SHARE_READ | FILE_SHARE_DELETE, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_TEMPORARY | FILE_ATTRIBUTE_VIRTUAL, 0);
	//HANDLE file = CreateFile(this->m_path, GENERIC_WRITE, FILE_SHARE_WRITE | FILE_SHARE_READ | FILE_SHARE_DELETE, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_TEMPORARY, 0);

	if (file == INVALID_HANDLE_VALUE)
	{
		return 0;
	}

	DWORD OutSize = 0;

	if (WriteFile(file, &this->m_buff[sizeof(gFileProtectLuaHeader)], (this->m_size - sizeof(gFileProtectLuaHeader)), &OutSize, 0) == 0)
	{
		CloseHandle(file);
		return 0;
	}

	CloseHandle(file);
	return 1;
}

void DeleteAllFilesInFolder(const std::string& folderPath)
{
	try
	{
		for (const auto& entry : fs::directory_iterator(folderPath))
		{
			// Obtém o caminho completo do arquivo
			std::string filePath = entry.path().string();

			// Tenta excluir o arquivo
			if (fs::remove(filePath))
			{
				std::cout << "" << filePath << std::endl;
			}
			else {
				std::cerr << "" << filePath << std::endl;
			}
		}
	}
	catch (const std::exception& e)
	{
		std::cerr << "" << e.what() << std::endl;
	}
}

void DeleteAllFilesInTemporaryFolder(const std::string& folderPath) {
	try {
		// Use a função DeleteAllFilesInFolder para excluir todos os arquivos na pasta
		DeleteAllFilesInFolder(folderPath);

		// Após excluir os arquivos, limpa a memória e o caminho (se necessário)
		// Coloque aqui o código adicional para limpar memória e caminho se necessário
	}
	catch (const std::exception& e)
	{
	}
}

void CLuaDecrypt::DeleteTemporaryFile() // OK
{
	if (strcmp(this->m_path, "") == 0)
	{
		return;
	}

	if (DeleteFile(this->m_path) == 0)
	{
		return;
	}

	// Obter o caminho da pasta ProgramData
	wchar_t programDataPath[MAX_PATH];
	if (SHGetFolderPathW(NULL, CSIDL_COMMON_APPDATA, NULL, 0, programDataPath) != S_OK)
	{
		// Falha ao obter o caminho da pasta ProgramData
		return;
	}
	
	// Construir o caminho completo para ScriptsLua
	std::wstring clientSerialW(gProtect.m_MainInfo.ClientSerial, gProtect.m_MainInfo.ClientSerial + strlen(gProtect.m_MainInfo.ClientSerial));
	std::wstring fullPath = std::wstring(programDataPath) + L"\\" + clientSerialW;
	
	// Converter de std::wstring para std::string
	std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
	std::string folderPathStr = converter.to_bytes(fullPath);
	
	DeleteAllFilesInTemporaryFolder(folderPathStr);

	delete[] this->m_buff;

	this->m_buff = 0;

	this->m_size = 0;

	memset(this->m_path, 0, sizeof(this->m_path));
}

bool CLuaDecrypt::ConvertMainFilePath(char* path) // OK
{
	if (this->DecryptFile(path) == 0)
	{
		return 0;
	}

	memset(path, 0, strlen(path));

	memcpy(path, this->m_path, strlen(this->m_path));

	return 1;
}