#ifndef NEWS_SYSTEM_H
#define NEWS_SYSTEM_H

#include "Text.h"

#include <windows.h>
#include <winhttp.h>
#include <vector>
#include <string>
#include <gl/gl.h>

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "opengl32.lib") // Link OpenGL


#include <sstream>
#include <string>
#include <codecvt>
#include <atlconv.h>

#include <fstream> // Để dùng std::wofstream

//#define __LZOCONF_H_INCLUDED
//#define __LZODEFS_H_INCLUDED
//#include "minilzo.h"
//#include "lzoconf.h"
//#include "lzodefs.h"
#define LZO_CFG_NO_CONFIG_HEADER

struct NEWS_DATE {
	int day;
	int month;
	int year;
};

//struct NEWS {
//	NEWS_DATE date;
//	std::string title;
//	std::string text;
//
//	COLORREF dateColor;
//	COLORREF titleColor;
//	COLORREF textColor;
//
//};
#pragma pack(push, 1)
struct OZJ_HEADER {
	char magic[4];      // "OZJG"
	DWORD width;
	DWORD height;
	DWORD dataSize;
	WORD bpp;           // 32
	BYTE reserved[40];  // Phần quan trọng
	BYTE extra[8];      // Phần mở rộng

	// Constructor để khởi tạo giá trị
	OZJ_HEADER() {
		// Khởi tạo magic number
		magic[0] = 'O';
		magic[1] = 'Z';
		magic[2] = 'J';
		magic[3] = 'G';

		// Khởi tạo các giá trị mặc định
		width = 0;
		height = 0;
		dataSize = 0;
		bpp = 32;

		// Khởi tạo reserved bytes theo chuẩn MU 1.04E
		BYTE init_reserved[40] = {
			0x01, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
			0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
		};
		memcpy(reserved, init_reserved, sizeof(reserved));

		// Khởi tạo extra bytes
		memset(extra, 0, sizeof(extra));
	}
};
#pragma pack(pop)

extern void LogToFile(const wchar_t* msg); // Khai báo extern
//extern bool DownloadFile(const char* url, const char* outputFile); // Khai báo extern
extern bool ConvertPngToTga(const char* pngPath, const char* tgaPath); // Khai báo extern
std::wstring Utf8ToWide(const std::string& utf8);

struct NEWS {
	NEWS_DATE date;
	std::wstring title;  // Đổi từ string sang wstring
	std::wstring text;   // Đổi từ string sang wstring
	COLORREF dateColor;
	COLORREF titleColor;
	COLORREF textColor;
};

void LogToFile(const wchar_t* message);
void LogToFileEx(const wchar_t* format, ...);
bool LoadTGA(const char* filename, GLuint& textureID);
std::wstring SafeUtf8ToWide(const std::string& utf8);
bool IsValidUTF8(const std::string& str);
class CNewsSystem {
	std::vector<NEWS> vNews;

	std::string newsTitle;
	std::string siteUrl;
	std::string signature;

	HFONT hPanelFont;
	HFONT hDateFont;
	HFONT hTitleFont;
	HFONT hTextFont;

	float panelX;
	float panelY;
	float panelW;
	float panelH;

	float scroll;

	int tolerance;

	int startX;
	int startY;
	int endX;
	int endY;
//tue add from g
// Hàm từ Grok
    // Webpage view
// Webpage view
    int viewX;
    int viewY;
    int viewW;
    int viewH;
    GLuint webTexture;
    bool webLoaded;

    
//-----------------------

public:
	//tue add grok
	int scrollOffset;                  // Vị trí scroll (index của tin tức đầu tiên hiển thị)
	int maxVisibleNews;                // Số tin tức hiển thị tối đa (10)
	bool scrollUpHovered, scrollDownHovered; // Trạng thái hover của nút scroll
	//---------------
public:

	//tue add from grok
    void LoadWebpageTexture(const char* url);
    void RenderHtmlToTexture(const std::vector<BYTE>& htmlData);
    void DrawWebView();
	bool __fastcall DownloadFile(const char* url, const char* outputFile);
	/*CNewsSystem() : panelX(0), panelY(0), panelW(181), panelH(311),
		scrollOffset(0), maxVisibleNews(2),
		scrollUpHovered(false), scrollDownHovered(false), 
        tolerance(0) */
    CNewsSystem() :panelX(0), panelY(0), panelW(181), panelH(311), scroll(0), tolerance(0),
        scrollOffset(0), maxVisibleNews(5),
        scrollUpHovered(false), scrollDownHovered(false),
        startX(0), startY(0), endX(0), endY(0),
        hPanelFont(NULL), hDateFont(NULL), hTitleFont(NULL), hTextFont(NULL),
        viewX(189), viewY(71), viewW(200), viewH(100), // Khởi tạo trong constructor
        webTexture(0), webLoaded(false) {


		// Khởi tạo vNews như bạn đã làm
		NEWS news1;
		news1.date.day = 15;
		news1.date.month = 4;
		news1.date.year = 2023;
		news1.title = L"Mu Tuệ - Tiền thân là Mu Huyền Thoại";
		news1.text = L"Năm 2008 Mu Huyền Thoại bắt đầu khởi chạy.";
		news1.dateColor = RGB(128, 128, 128);
		news1.titleColor = RGB(0, 0, 255);
		news1.textColor = RGB(255, 255, 255);
		vNews.push_back(news1);

		NEWS news2 = news1; // Copy news1 cho news2
		news2.text = L"Từ 2008 đã để lại với nhiều ký ức đẹp.";
		NEWS news3 = news1; // Copy news1 cho news2
		news3.text = L"Cùng nhau khám phá Mu Tue Season 6/19/20.";
		NEWS news4 = news1; // Copy news1 cho news2
		news4.text = L"-= Nơi Huyền Thoại Trở Về =- ";
		vNews.push_back(news2);
		vNews.push_back(news3);
		vNews.push_back(news4);

		siteUrl = "https://mu-tue.com";
		signature = "Server Powered by Mu-Tue-Network";

		////curl_global_init(CURL_GLOBAL_ALL); // Khởi tạo libcurl
		//CURLcode res = curl_global_init(CURL_GLOBAL_DEFAULT); // Dùng DEFAULT thay vì ALL
		//if (res == CURLE_OK) {
		//	curlInitialized = true;
		//	LogToFile(L"curl initialized with DEFAULT\n");
		//}
		//else {
		//	LogToFile(L"Failed to init curl globally\n");
		//}

	}

	~CNewsSystem() {
		/*if (curlInitialized) {
			curl_global_cleanup();
			LogToFile(L"curl cleaned up\n");
		}*/
	}

	void DrawNews();
	//void HandleMouse(int x, int y, bool leftClick);
	void HandleMouse(DWORD Event);
	//-------------------

	void __fastcall LoadGraphics();

	void __fastcall Reset(char* ServerName);
	void __fastcall ParsePacket(int len, BYTE* aRecv);
	//void __fastcall ParseText(std::string in, std::string* out);
	//void __fastcall ParseNews(int day, int month, int year, std::string title, std::string text, COLORREF dateColor, COLORREF titleColor, COLORREF textColor);
	//void __fastcall OutLine(char* text, int line, CGlFont* hFont, COLORREF color);
	//int __fastcall OutMultiline(char* text, int line, CGlFont* hFont, COLORREF color);
	void __fastcall AddNews(NEWS* pNews);

	void __fastcall ParseText(std::wstring in, std::wstring* out);
	void __fastcall ParseNews(int day, int month, int year, std::wstring title, std::wstring text,
		COLORREF dateColor, COLORREF titleColor, COLORREF textColor);

	void __fastcall OutLine(wchar_t* text, int line, CGlFont* hFont, COLORREF color);
	int __fastcall OutMultiline(wchar_t* text, int line, CGlFont* hFont, COLORREF color);



	void Render();
	void DrawPanel();
	void DrawButtons();
	//void DrawTextElements();

	void __fastcall ProcessMouseWheel(int delta);
	//CNewsSystem();

///////////////////////////////////////////////////////////////////////
	void DrawLink();
	void CheckLinkClick();
};

extern CNewsSystem* g_NewsSystem;

//bool SafeGetWindowSize(int(&wsize)[2]);
//bool IsFontValid(int fontIndex);
//void muDrawImage(int Id, float x, float y, float w, float h, DWORD unk1, DWORD unk2, float unk3, float unk4, DWORD unk5, DWORD unk6, DWORD unk7);
//void TestBasicFontRendering();
//void DebugOpenGLState();
//void SafeDrawUnicodeText(int x, int y, const wchar_t* text);
#endif