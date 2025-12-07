#include "stdafx.h"
#include "NewsSystem.h"
#include "Interface.h"
#include "Text.h"
#include "config.h"
#include "macros.h"
#include "Import.h"
#include "defines.h"
#include "Extras.h"
#include <sstream>
#include <string>
#include <codecvt>
#include <atlconv.h>

#include <fstream> // Để dùng std::wofstream

#include "CustomFont.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <fstream>
#include <vector>
#include <algorithm>

#include <GdiPlus.h>
#pragma comment(lib, "gdiplus.lib")

#include "CUIMng.h"
#include "SuperProtectedString.h"
#include <time.h>

using namespace Gdiplus;

#define SAFE_DELETE(p) { if(p) { delete (p); (p) = NULL; } }

#pragma optimize("g", on)


//void LogToFile(const wchar_t* message)
//{
//    std::wofstream logFile;
//    logFile.open("NewsSystemLog.txt", std::ios::app); // Mở file ở chế độ append
//    if (logFile.is_open()) {
//        logFile << message; // Ghi chuỗi Unicode
//        logFile.close();
//    }
//    else {
//        // Nếu không mở được file, vẫn xuất ra debug để kiểm tra
//        OutputDebugStringW(L"Failed to open log file\n");
//    }
//}
//// Hàm convert PNG sang TGA đơn giản (dùng GDI+ hoặc code tay)
//bool ConvertPngToTga(const char* pngPath, const char* tgaPath) {
//    // Để đơn giản, ta dùng tool bên ngoài như ImageMagick hoặc IrfanView.
//    // Nếu mày muốn code tay, cần GDI+ hoặc libpng + viết TGA header.
//    // Đây là cách dùng system call với IrfanView (nếu có):
//    char cmd[256];
//    sprintf_s(cmd, "i_view32.exe %s /convert=%s", pngPath, tgaPath);
//    int result = system(cmd);
//    if (result == 0) {
//        LogToFile(L"Converted PNG to TGA\n");
//        return true;
//    }
//    else {
//        LogToFile(L"Failed to convert PNG to TGA\n");
//        return false;
//    }
//}

bool LoadTGA(const char* filename, GLuint& textureID)
{
    FILE* file = fopen(filename, "rb");
    if (!file) {
        LogToFile(L"LoadTGA: File not found or cannot open\n");
        return false;
    }

    unsigned char header[18];
    fread(header, 1, 18, file);

    int width = header[12] + (header[13] << 8);
    int height = header[14] + (header[15] << 8);
    int bpp = header[16];

    wchar_t msg[256];
    swprintf(msg, 256, L"LoadTGA: Width=%d, Height=%d, BPP=%d\n", width, height, bpp);
    LogToFile(msg);

    if (bpp != 32) {
        LogToFile(L"LoadTGA: Only 32-bit TGA supported\n");
        fclose(file);
        return false;
    }

    std::vector<unsigned char> data(width * height * 4);
    fread(data.data(), 1, width * height * 4, file);
    fclose(file);

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, 0x1908, width, height, 0, 0x80E1, GL_UNSIGNED_BYTE, data.data());

    if (glGetError() != GL_NO_ERROR) {
        LogToFile(L"LoadTGA: OpenGL error during texture creation\n");
        return false;
    }

    return glIsTexture(textureID);
}




CNewsSystem * g_NewsSystem = new CNewsSystem;

void __fastcall CNewsSystem::LoadGraphics()
{
    /* //chưa cần dùng đến hệ FONT này ------------------------------------------
        const wchar_t* fontName = L"Microsoft Sans Serif"; //"Microsoft Sans Serif", "Tahoma"
        g_Font2[ARIAL_14] = new CGlFont(fontName, 12, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
        g_Font2[ARIAL_UNDERLINE_14] = new CGlFont(fontName, 12, FW_NORMAL, FALSE, TRUE, VIETNAMESE_CHARSET);
        g_Font2[ARIAL_12] = new CGlFont(fontName, 18, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);

        if (g_Font2[ARIAL_14] && g_Font2[ARIAL_14]->IsValid()) {
            LogToFile(L"Font ARIAL_14 created successfully\n");
        }
        else {
            LogToFile(L"Failed to create font ARIAL_14\n");
            SAFE_DELETE(g_Font2[ARIAL_14]);
            g_Font2[ARIAL_14] = new CGlFont(L"Arial", 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
        }

        if (!wglGetCurrentContext()) {
            LogToFile(L"No OpenGL context in LoadGraphics\n");
        }
    *///chưa cần dùng đến hệ FONT này ------------------------------------------

    ////BOOL loadResult = pLoadImage("IGC\\IGCUI\\Panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0);
    //BOOL loadResult = pLoadImage("IGC\\IGCUI\\panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0);
    //if (loadResult && glIsTexture(0x6000)) {
    //    LogToFile(L"Panel.tga loaded successfully\n");
    //}
    //else {
    //    LogToFile(L"Failed to load Panel.tga\n");
    //}

    pLoadImage("IGC\\IGCUI\\btn_up.tga", 0x6001, GL_LINEAR, GL_REPEAT, 1, 0);
    pLoadImage("IGC\\IGCUI\\btn_down.tga", 0x6002, GL_LINEAR, GL_REPEAT, 1, 0);

    //LoadWebpageTexture("http://example.com"); // Load 1 lần

    //SuperProtectedString protectedUrl;
    //std::string originalUrl = protectedUrl.decrypt(); // Trả về "https://mu-tue.com/mu-tue.ozt"
    
    //DownloadFile("https://mu-tue.com/mu-tue.ozt","Data\\mu-tue.ozt");
    //---------------------------------------------------------------------------------
    //// Sử dụng chuỗi chính
    //SuperProtectedString protector;
    //// Lấy chuỗi chính
    //std::string mainUrl = protector.decrypt(); // "https://mu-tue.com/mu-tue.ozt"
  
    //// Sử dụng:
    //std::wstring wideStr = Utf8ToWide(mainUrl);
    //LogToFile(L"URL là: ");
    //LogToFile(wideStr.c_str());

    ////DownloadFile(mainUrl.c_str(),"Data\\mu-tue.ozt");
    //FILE* tgaFile = fopen("Data\\mu-tue.ozt", "rb");
    //if (!tgaFile) {
    //    LogToFile(L"Data\\mu-tue.ozt, file not found\n");
    //    fclose(tgaFile);
    //}
    //else {
    //    pLoadImage("mu-tue.tga", 0x6004, GL_LINEAR, GL_CLAMP, 1, 0);
    //    fclose(tgaFile);
    //}
    //// Chuyển sang chuỗi backup
    //protector.setStringType(SuperProtectedString::URL_BACKUP);
    //std::string backupUrl = protector.decrypt(); // "https://mu-tue.com/qrcode.ozt"
	
    //std::wstring wideStr2 = Utf8ToWide(backupUrl);
    //LogToFile(wideStr2.c_str());
    // Sử dụng trong code của bạn
    LogToFile(L"Mu Tue Network\n");
    //LogToFileEx(L"Giải mã URL: mu-tue network haha");


    //SuperProtectedString protector;
    ////// Xử lý URL chính
    //std::string mainUrl = protector.decrypt();
    //std::wstring wideMainUrl = SafeUtf8ToWide(mainUrl);
    //SuperProtectedString protector;
    //protector.setStringType(SuperProtectedString::URL_MAIN);
    //std::string mainUrl = protector.decrypt(); // Phải trả về "https://mu-tue.com/mu-tue.ozt"
    //std::wstring wideMainUrl = SafeUtf8ToWide(mainUrl);
    ////LogToFileEx(L"Giải mã URL: %s", mainUrl.c_str());
    ////LogToFile(wideMainUrl.c_str());
    //DownloadFile(mainUrl.c_str(), "Data\\mu-tue.ozt");
    //DownloadFile(mainUrl.c_str(), "Data\\Object75\\Logo.ozt");
    SuperProtectedString mainUrl(SuperProtectedString::URL_MAIN);
    std::string decryptedMainUrl = mainUrl.decrypt(); // "https://mu-tue.com/mu-tue.ozt"
    std::wstring wideMainUrl = SafeUtf8ToWide(decryptedMainUrl);
    if (!wideMainUrl.empty()) {
        //LogToFileEx(L"URL chính: %s", wideMainUrl.c_str());
        // Xử lý file
        FILE* tgaFile = fopen("Data\\mu-tue.ozt", "rb");
        if (tgaFile) {
            pLoadImage("mu-tue.tga", 0x6004, GL_LINEAR, GL_CLAMP, 1, 0);
            fclose(tgaFile);
        }
        else {
            LogToFile(L"Không tìm thấy file: Data\\mu-tue.ozt");
        }
    }
    DownloadFile(decryptedMainUrl.c_str(), "Data\\mu-tue.ozt");
    DownloadFile(decryptedMainUrl.c_str(), "Data\\Object75\\Logo.ozt");

    SuperProtectedString bannerUrl(SuperProtectedString::URL_BANNER);
    std::string decryptedBannerUrl = bannerUrl.decrypt(); // "https://mu-tue.com/mu-tue_banner.ozt"
    DownloadFile(decryptedBannerUrl.c_str(), "Data\\Custom\\mu-tue_banner.ozt");
    SuperProtectedString adsUrl(SuperProtectedString::URL_ADS);
    std::string decryptedadsUrl = adsUrl.decrypt(); // "https://mu-tue.com/mu-tue_ads.ozt"
    DownloadFile(decryptedBannerUrl.c_str(), "Data\\Custom\\mu-tue_ads.ozt");
    // Xử lý URL backup
    /*protector.setStringType(SuperProtectedString::URL_BACKUP);
    std::string backupUrl = protector.decrypt();
    std::wstring wideBackupUrl = SafeUtf8ToWide(backupUrl);*/
    SuperProtectedString backupUrl(SuperProtectedString::URL_BACKUP);
    std::string decryptedbackupUrl = backupUrl.decrypt(); // "https://mu-tue.com/qrcode.ozt"
    std::wstring wideBackupUrl = SafeUtf8ToWide(decryptedbackupUrl);
    if (!wideBackupUrl.empty()) {
       // LogToFileEx(L"URL backup: %s", wideBackupUrl.c_str());
    }
    //LogToFile(wideBackupUrl.c_str());
    //DownloadFile(backupUrl.c_str(), "Data\\qrcode.ozt");
    DownloadFile(decryptedbackupUrl.c_str(), "Data\\qrcode.ozt");

    FILE* tgaFile2 = fopen("Data\\qrcode.ozt", "rb");
    if (!tgaFile2) {
        LogToFile(L"Data\\qrcode.ozt, file not found\n");
        fclose(tgaFile2);
    }
    else {
        pLoadImage("qrcode.tga", 0x6005, GL_LINEAR, GL_CLAMP, 1, 0);
        fclose(tgaFile2);
    }
    //---------------------------------------------------------------------------------
}

// Hàm chuyển đổi an toàn thay thế std::wstring_convert
std::wstring SafeUtf8ToWide(const std::string& utf8) {
    if (utf8.empty()) return L"";

    // Kiểm tra tính hợp lệ của UTF-8 trước
    if (!IsValidUTF8(utf8)) {
        LogToFileEx(L"Chuỗi UTF-8 không hợp lệ: %hs", utf8.c_str());
        return L"";
    }

    // Dùng Windows API thay vì std::wstring_convert
    int wideSize = MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, nullptr, 0);
    if (wideSize <= 0) {
        LogToFileEx(L"Lỗi MultiByteToWideChar (1), mã lỗi: %d", GetLastError());
        return L"";
    }

    std::wstring wideStr;
    wideStr.resize(wideSize);

    if (MultiByteToWideChar(CP_UTF8, 0, utf8.c_str(), -1, &wideStr[0], wideSize) == 0) {
        LogToFileEx(L"Lỗi MultiByteToWideChar (2), mã lỗi: %d", GetLastError());
        return L"";
    }

    // Xóa ký tự null cuối nếu có
    if (!wideStr.empty() && wideStr.back() == L'\0') {
        wideStr.pop_back();
    }

    return wideStr;
}

bool IsValidUTF8(const std::string& str) {
    int n = 0;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if ((c & 0xC0) == 0x80) {
            if (n == 0) return false;
            --n;
        }
        else {
            if (n != 0) return false;
            if ((c & 0xE0) == 0xC0) n = 1;
            else if ((c & 0xF0) == 0xE0) n = 2;
            else if ((c & 0xF8) == 0xF0) n = 3;
            else if (c >= 0x80) return false;
        }
    }
    return n == 0;
}

//CNewsSystem::CNewsSystem()
//{
//    panelX = 448.0f + 10;
//    panelY = 40.0f;
//    panelW = 181.0f;
//    panelH = 311.0f;
//
//    scroll = 0.0f;
//    tolerance = 20;
//
//    startX = (int)(panelX)+17;
//    startY = (int)(panelY)+42;
//    endX = (int)(panelX)+(int)(panelW)-27;
//    endY = (int)(panelY)+(int)(panelH)-37;
//
//    siteUrl = "www.igcn.mu";
//    signature = "Server Powered by IGC-Network";
//    newsTitle.clear();
//}

#include <cstdlib>
#include <cwchar>
#include <string>
//std::wstring ConvertToWString(const char* str) {
//    if (str == nullptr) return L"";
//
//    size_t len = std::mbstowcs(nullptr, str, 0) + 1; // Tính độ dài cần thiết
//    wchar_t* wstr = new wchar_t[len];
//    std::mbstowcs(wstr, str, len);
//
//    std::wstring result(wstr);
//    delete[] wstr;
//    return result;
//}
std::wstring ConvertToWString(const char* str) {
    if (str == nullptr) return L"";

    int len = MultiByteToWideChar(CP_UTF8, 0, str, -1, nullptr, 0);
    wchar_t* wstr = new wchar_t[len];
    MultiByteToWideChar(CP_UTF8, 0, str, -1, wstr, len);

    std::wstring result(wstr);
    delete[] wstr;
    return result;
}

void __fastcall CNewsSystem::Reset(char* Notice)
{
    //
    /*newsTitle = std::string(Notice);
    for (int i = 0; i < vNews.size(); i++)
    {
        vNews[i].title.clear();
        vNews[i].text.clear();
    }
    vNews.clear();
    scroll = 0.0f;*/
    vNews[0].title = L"Thông tin update mới nhất";
    vNews[0].text = ConvertToWString(Notice);
    // Khởi tạo vNews như bạn đã làm
    NEWS news1;
    news1.date.day = 00;
    news1.date.month = 4;
    news1.date.year = 2025;
    news1.title = L"Thông tin update 2025";
    news1.text = ConvertToWString(Notice);
    news1.dateColor = RGB(128, 128, 128);
    news1.titleColor = RGB(0, 0, 255);
    news1.textColor = RGB(255, 255, 255);
    vNews.push_back(news1);

}

void __fastcall CNewsSystem::AddNews(NEWS* pNews)
{
    vNews.push_back(*pNews);
}

void __fastcall CNewsSystem::ParseText(std::wstring in, std::wstring* out)
{
    std::wstringstream ss(in);
    std::wstring line;

    while (std::getline(ss, line)) {
        if (g_Font2[ARIAL_14]->GetTextWidthW(line.c_str()) < (endX - startX)) {
            *out += line + L'\n';
        }
        else {
            std::wstring currentLine;
            std::wstring word;
            std::wstringstream lineStream(line);

            while (lineStream >> word) {
                if (g_Font2[ARIAL_14]->GetTextWidthW((currentLine + word).c_str()) < (endX - startX)) {
                    currentLine += word + L' ';
                }
                else {
                    *out += currentLine + L'\n';
                    currentLine = word + L' ';
                }
            }
            if (!currentLine.empty()) {
                *out += currentLine + L'\n';
            }
        }
    }
}

void __fastcall CNewsSystem::ParseNews(int day, int month, int year, std::wstring title, std::wstring text,
    COLORREF dateColor, COLORREF titleColor, COLORREF textColor)
{
    NEWS tempNews;
    tempNews.date.day = day;
    tempNews.date.month = month;
    tempNews.date.year = year;
    tempNews.title = title;
    ParseText(text, &tempNews.text);
    tempNews.dateColor = dateColor;
    tempNews.titleColor = titleColor;
    tempNews.textColor = textColor;
    vNews.push_back(tempNews);
}

//void CNewsSystem::DrawPanel()
//{
//    if (!wglGetCurrentContext()) {
//        LogToFile(L"No OpenGL context in DrawPanel\n");
//        return;
//    }
//
//    while (glGetError() != GL_NO_ERROR) {}
//
//    glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
//    gInterface.muDrawImage(0x6000, panelX - 300, panelY + 50, panelW, panelH, 0, 0, 0.52f, 0.53f, 1, 1, 0);
//    //gInterface.muDrawImage(0x6000, 100, 200, 256, 512, 0, 0, 0.52f, 0.53f, 1, 1, 0);
//
//    GLenum err = glGetError();
//    if (err != GL_NO_ERROR) {
//        wchar_t msg[256];
//        swprintf(msg, 256, L"OpenGL error in DrawPanel: 0x%X\n", err);
//        LogToFile(msg);
//    }
//}
void CNewsSystem::DrawPanel()
{
    if (!wglGetCurrentContext()) {
        LogToFile(L"No OpenGL context in DrawPanel\n");
        return;
    }

    while (glGetError() != GL_NO_ERROR) {}

    int wsize[2];
    gInterface.muGetWindowSize(wsize);
    int yPos = 0x1E0 - (0xD * 0x280 / wsize[1]);
    int xPos = 0x280 - (0xD * 0x1E0 / wsize[0]);
    char logMsg[256];
    _snprintf(logMsg, sizeof(logMsg), "panelX: %d", xPos);
    pDrawMessage(logMsg, 1);
    _snprintf(logMsg, sizeof(logMsg), "panelY: %d", yPos);
    pDrawMessage(logMsg, 1);
   
    glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
    //gInterface.muDrawImage(0x6000, panelX + 150, panelY + 90, panelW, panelH, -panelH, 0, 0.52f, 0.53f, 1, 1, 0);
    //gInterface.muDrawImage(0x6000, (panelX + 150)*(wsize[0])/800, (panelY + 90)* wsize[1]/600, panelW, panelH, -panelH, 0, 0.52f, 0.53f, 1, 1, 0);
    //gInterface.muDrawImage(0x6000, wsize[0]*3*1/0xD, (panelY + 90)* wsize[1]/600, panelW, panelH, -panelH, 0, 0.52f, 0.53f, 1, 1, 0);
    gInterface.muDrawImage(0x6000, wsize[0]*2/0xD, wsize[1]*1/0xD, panelW, panelH, -panelH, 0, 0.52f, 0.53f, 1, 1, 0); //800x600
    //gInterface.muDrawImage(0x6000, (wsize[0]*2/0xD)* wsize[0]/800, (wsize[1]*1/0xD)* wsize[1]/600, panelW, panelH, -panelH, 0, 0.52f, 0.53f, 1, 1, 0);// WxH
   

    // Vẽ tin tức
    DrawNews();

    // Vẽ nút scroll (giả sử btn_up/down là 20x20)
    //float btnX = panelX + 150 + panelW - 25; // Cách viền phải 5px
    float btnX = (wsize[0] * 4 / 0xD - panelW + 45); // Cách viền phải 5px
  
    float btnUpY = (250 - 25) ;         // Cách viền trên 5px
    //float btnDownY = panelY + 90 + panelH - 25; // Cách viền dưới 5px
    float btnDownY = (110 + btnUpY); // Cách viền dưới 5px

    glColor4f(1.0f, 1.0f, 1.0f, scrollUpHovered ? 1.0f : 0.8f);
    //gInterface.muDrawImage(0x6001, btnX, btnUpY, 20, 20, 0, 0, 1.0f, 1.0f, 1, 1, 0);
    gInterface.muDrawImage(0x6001, btnX, btnUpY, 15, 15, 0, 0, 1.0f, 1.0f, 1, 1, 0);

    glColor4f(1.0f, 1.0f, 1.0f, scrollDownHovered ? 1.0f : 0.8f);
    gInterface.muDrawImage(0x6002, btnX, btnDownY, 15, 15, 0, 0, 1.0f, 1.0f, 1, 1, 0);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        wchar_t msg[256];
        swprintf(msg, 256, L"OpenGL error in DrawPanel: 0x%X\n", err);
        LogToFile(msg);
    }
}

void CNewsSystem::DrawButtons()
{
    int mouse[2];
    gInterface.muGetMousePos(mouse);
    if (mouse[0] > 612 && mouse[0] < 624 && mouse[1] > 85 && mouse[1] < 104) {
        if (GetAsyncKeyState(VK_LBUTTON)) {
            glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
            gInterface.muDrawImage(0x6001, 610.0f, 83.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
            if (scroll < 0) scroll += 2.0f;
        }
        else {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            gInterface.muDrawImage(0x6001, 610.0f, 83.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
        }
    }
    else {
        glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
        gInterface.muDrawImage(0x6001, 610.0f, 83.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
    }

    if (mouse[0] > 612 && mouse[0] < 624 && mouse[1] > 300 && mouse[1] < 320) {
        if (GetAsyncKeyState(VK_LBUTTON)) {
            glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
            gInterface.muDrawImage(0x6002, 610.0f, 300.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
            scroll -= 2.0f;
        }
        else {
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            gInterface.muDrawImage(0x6002, 610.0f, 300.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
        }
    }
    else {
        glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
        gInterface.muDrawImage(0x6002, 610.0f, 300.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
    }
}

void __fastcall CNewsSystem::OutLine(wchar_t* text, int line, CGlFont* hFont, COLORREF color)
{
    if (!hFont || !hFont->IsValid() || !text) return;

    int posX = startX;
    int posY = startY + (line * 9) + (int)(scroll);

    if (posY < startY - tolerance || posY > endY + tolerance) return;

    hFont->DrawUnicode(posX, posY, color, text);
}

int __fastcall CNewsSystem::OutMultiline(wchar_t* text, int line, CGlFont* hFont, COLORREF color)
{
    int lines = 0;
    std::wstring buff;
    int len = wcslen(text);

    for (int i = 0; i < len; i++) {
        if (text[i] != L'\n') {
            buff += text[i];
        }
        else {
            OutLine((wchar_t*)buff.c_str(), line + lines, hFont, color);
            lines++;
            buff.clear();
        }
    }

    if (!buff.empty()) {
        OutLine((wchar_t*)buff.c_str(), line + lines, hFont, color);
        lines++;
    }

    return lines;
}


//void CNewsSystem::Render()
//{
// //   // Thêm tin tức Unicode ví dụ
//	//NEWS news1;
//	//news1.date.day = 15;
//	//news1.date.month = 4;
//	//news1.date.year = 2023;
//	//news1.title = L"Công nghệ AI đạt bước tiến mới";
//	//news1.text = L"Trí tuệ nhân tạo đang phát triển với tốc độ chóng mặt...";
//	//news1.dateColor = RGB(128, 128, 128);
//	//news1.titleColor = RGB(0, 0, 255);
//	//news1.textColor = RGB(0, 0, 0);
//	//vNews.push_back(news1);
//	//vNews.push_back(news1);
//
// //   if (!wglGetCurrentContext()) {
// //       LogToFile(L"No OpenGL context\n");
// //       return;
// //   }
//
// //   if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
// //       LogToFile(L"Font ARIAL_14 invalid\n");
// //       return;
// //   }
//
// //   glPushAttrib(GL_ALL_ATTRIB_BITS);
// //   glMatrixMode(GL_PROJECTION);
// //   glPushMatrix();
// //   glLoadIdentity();
// //   glOrtho(0, 800, 600, 0, -1, 1);
// //   glMatrixMode(GL_MODELVIEW);
// //   glPushMatrix();
// //   glLoadIdentity();
//
// //   glDisable(GL_DEPTH_TEST);
// //   glEnable(GL_BLEND);
// //   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
// //   glEnable(GL_TEXTURE_2D);
// //   
// //   // ///////////////////////
// //   // Vẽ panel
// //   DrawPanel();
// //   //////////////////////////
// //   // Vẽ text test
// //   g_Font2[ARIAL_14]->DrawUnicode(50, 50, RGB(255, 255, 255), L"TEST Unicode Tiếng Việt");
//
// //   // Chuyển đổi siteUrl và signature từ std::string sang std::wstring
// //   std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
// //   std::wstring wSiteUrl = converter.from_bytes(siteUrl);
// //   std::wstring wSignature = converter.from_bytes(signature);
//
// //   // Vẽ siteUrl và signature
// //   g_Font2[ARIAL_14]->DrawUnicode(458, 340, RGB(0, 255, 255), wSiteUrl.c_str()); // Cyan, dưới panel
// //   g_Font2[ARIAL_14]->DrawUnicode(458, 360, RGB(255, 255, 0), wSignature.c_str()); // Vàng, dưới siteUrl
//
// //   // Vẽ tin tức
// //   int line = 0;
// //   for (size_t i = 0; i < vNews.size(); i++) {
// //       wchar_t date[32];
// //       swprintf(date, 32, L"%02d-%02d-%04d", vNews[i].date.day, vNews[i].date.month, vNews[i].date.year);
// //       OutLine(date, line, g_Font2[ARIAL_14], vNews[i].dateColor);
// //       line++;
//
// //       OutLine((wchar_t*)vNews[i].title.c_str(), line, g_Font2[ARIAL_14], vNews[i].titleColor);
// //       line += 2;
//
// //       line += OutMultiline((wchar_t*)vNews[i].text.c_str(), line, g_Font2[ARIAL_14], vNews[i].textColor);
// //       line += 2;
// //   }
//
// //   DrawLink();
//
// //   // Khôi phục trạng thái OpenGL
// //   glMatrixMode(GL_PROJECTION);
// //   glPopMatrix();
// //   glMatrixMode(GL_MODELVIEW);
// //   glPopMatrix();
// //   glPopAttrib();
//
// //   GLenum err = glGetError();
// //   if (err != GL_NO_ERROR) {
// //       char msg[256];
// //       sprintf_s(msg, "OpenGL error: 0x%X", err);
// //       OutputDebugStringA(msg);
// //   }
//
//}
void CNewsSystem::Render()
{
    if (!wglGetCurrentContext()) {
        LogToFile(L"No OpenGL context\n");
        return;
    }

    if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
        LogToFile(L"Font ARIAL_14 invalid\n");
        return;
    }

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    int wsize[2];
    gInterface.muGetWindowSize(wsize);

    //tue add for debug
    int yPos = 0x1E0 - (0xD * 0x280 / wsize[1]);
    int xPos = 0x280 - (0xD * 0x1E0 / wsize[0]);

    /*char logMsg[256];
    _snprintf(logMsg, sizeof(logMsg), "panelX: %d", xPos);
    pDrawMessage(logMsg, 1);
    _snprintf(logMsg, sizeof(logMsg), "panelY: %d", yPos);
    pDrawMessage(logMsg, 1);*/
    //------------


    glOrtho(0, 800, 600, 0, -1, 1);
    //glOrtho(0, wsize[0], wsize[1], 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    //vẽ Panel
    DrawPanel();

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glPopAttrib();
    //vẽ link
    DrawLink();
}

void __fastcall CNewsSystem::ProcessMouseWheel(int delta)
{
    int mouse[2];
    gInterface.muGetMousePos(mouse);

    if (mouse[0] > panelX && mouse[0] < (panelX + panelW) &&
        mouse[1] > panelY && mouse[1] < (panelY + panelH)) {
        if (delta > 0 && scroll >= 0) return;
        scroll += delta;
        if (scroll > 0) scroll = 0;
    }
}

void CNewsSystem::DrawLink()
{
    int wsize[2];
    gInterface.muGetWindowSize(wsize);
    int yPos = 0x1E0 - (0xD * 0x280 / wsize[1]);
    //tue add for debug
    //int yPos = 0x1E0 - (0xD * 0x280 / wsize[1]);
    int xPos = 0x280 - (0xD * 0x1E0 / wsize[0]);

    ////const char* copyrightText = "2025 MU-Tue-Network & Webzen.";
    ////if (g_Font2[ARIAL_12] && g_Font2[ARIAL_12]->IsValid()) {
    ////    SIZE textSize;
    ////    g_Font2[ARIAL_12]->GetTextSize((char*)copyrightText, textSize);
    ////    // Đảm bảo tọa độ nằm trong vùng hiển thị (0, 800, 600, 0)
    ////    g_Font2[ARIAL_12]->DrawColor(512, 483, RGBA(255, 255, 0, 255), (char*)copyrightText);
    ////    g_Font2[ARIAL_12]->DrawColor(512, yPos, RGBA(255, 255, 0, 255), (char*)copyrightText);
    ////}

    SIZE size;
    
    g_Font2[ARIAL_12]->GetTextSize((char*)siteUrl.c_str(), size);

    int mouse[2];
    gInterface.muGetMousePos(mouse);

    if (mouse[0] > 0x108 && mouse[0] < (0x108 + size.cx) && mouse[1] > (yPos - 10) && mouse[1] < ((yPos - 10) + size.cy))
    {
        
        //g_Font2[ARIAL_UNDERLINE_14]->DrawColor(0x108 + 25, yPos + 400, RGBA(0, 0, 255, 255), (char*)siteUrl.c_str());
        g_Font2[ARIAL_UNDERLINE_14]->DrawColor(xPos + 25, yPos + 400, RGBA(0, 0, 255, 255), (char*)siteUrl.c_str());
    }
    else {
        
        //g_Font2[ARIAL_12]->DrawColor(0x108 + 25, yPos + 400, RGBA(0, 0, 255, 255), (char*)siteUrl.c_str());
        g_Font2[ARIAL_12]->DrawColor(xPos + 25, yPos + 400, RGBA(0, 0, 255, 255), (char*)siteUrl.c_str());
    }
    //g_Font2[ARIAL_12]->DrawColor(0x100, yPos + 450, RGBA(255, 255, 255, 255), (char*)signature.c_str());
    g_Font2[ARIAL_12]->DrawColor(xPos, yPos + 450, RGBA(255, 255, 255, 255), (char*)signature.c_str());
 
    //g_Font2[ARIAL_12]->DrawColor(0x500 - 50, yPos - 215, RGBA(255, 255, 255, 255), "© 2025 MU-Tue-Network & Webzen.");
    g_Font2[ARIAL_12]->DrawColor(xPos - 50, yPos - 215, RGBA(255, 255, 255, 255), "© 2025 MU-Tue-Network & Webzen.");


}

void CNewsSystem::CheckLinkClick()
{
    if (pMapNumber != 0x49) return;

    int wsize[2];
    gInterface.muGetWindowSize(wsize);
    int yPos = (0x1E0 - (0xD * 0x280 / wsize[1])) - 10;

    SIZE size;
    g_Font2[ARIAL_14]->GetTextSize((char*)siteUrl.c_str(), size);

    int mouse[2];
    gInterface.muGetMousePos(mouse);

    if (mouse[0] > 0x108 + 5 && mouse[0] < (0x108 + size.cx) &&
        mouse[1] > yPos && mouse[1] < (yPos + size.cy)) {
        ShellExecute(NULL, "open", (char*)siteUrl.c_str(), NULL, NULL, SW_SHOWNORMAL);
    }
}
//tue add from Grok ------------------------------------------------------
void CNewsSystem::DrawNews()
{
    if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) return;
   
    //float contentX = panelX + 150 + 10 + 270; // Padding 10px từ trái
    //float contentY = panelY + 90 + 10 + 100; // Padding 10px từ trên 
    int wsize[2];
    gInterface.muGetWindowSize(wsize);
    //tue add for debug
    int yPos = 0x1E0 - (0xD * 0x280 / wsize[1]);
    int xPos = 0x280 - (0xD * 0x1E0 / wsize[0]);

    float contentX = xPos - panelW - 90; // Padding 10px từ trái
    float contentY = panelY + 90 + 10 + 100; // Padding 10px từ trên
    int lineHeight = 20;               // Khoảng cách giữa các dòng

    for (int i = scrollOffset; i < scrollOffset + maxVisibleNews && i < vNews.size(); i++) {
        //const NEWS& news = vNews[i];
        const NEWS& news = vNews[vNews.size() - i - 1];
        float yOffset = (i - scrollOffset) * 3 * lineHeight; // 3 dòng mỗi tin tức

        // Vẽ ngày
        wchar_t dateStr[32];
        swprintf(dateStr, 32, L"%02d/%02d/%04d", news.date.day, news.date.month, news.date.year);
        //g_Font2[ARIAL_14]->DrawUnicode(contentX, contentY + yOffset, news.dateColor, dateStr);
        //g_Font2[ARIAL_14]->DrawUnicode((wsize[0] * 4 / 0xD + 30), (contentY + yOffset), news.dateColor, dateStr); //wsize[0]*2/0xD, wsize[1]*1/0xD
        CustomFont.DrawUnicode(CustomFont.FontSize20, 477, 79 + yOffset, 0xDAA520FF, 0x0, 0, 0, 0, dateStr);
        // Vẽ tiêu đề
        //g_Font2[ARIAL_14]->DrawUnicode(contentX, contentY + yOffset + lineHeight, news.titleColor, news.title.c_str());
        //g_Font2[ARIAL_14]->DrawUnicode((wsize[0] * 4 / 0xD + 30) , (contentY + yOffset + lineHeight) , news.titleColor, news.title.c_str());
        CustomFont.DrawUnicode(CustomFont.FontSize20, 477, 79 + yOffset + lineHeight, 0xDAA520FF, 0x0, 0, 0, 0, news.title.c_str());
        // Vẽ nội dung
        //g_Font2[ARIAL_14]->DrawUnicode(contentX, contentY + yOffset + 2 * lineHeight, news.textColor, news.text.c_str());
        //g_Font2[ARIAL_14]->DrawUnicode((wsize[0] * 4 / 0xD + 30) , (contentY + yOffset + 2 * lineHeight), news.textColor, news.text.c_str());
       
        /*USES_CONVERSION;
        LPCTSTR lpText = W2CT(news.text.c_str());
        CustomFont.Draw(CustomFont.FontSize20, 380, 50 + yOffset + 2 * lineHeight, 0xDAA520FF, 0x0, 0, 0, 0, lpText);*/

        //std::wstring text = L"Công nghệ AI đạt bước tiến mới";
        //CustomFont.DrawUnicode(CustomFont.FontSize20, 380, 50 + yOffset + 2 * lineHeight, 0xDAA520FF, 0x0, 0, 0, 0, text.c_str());
        CustomFont.DrawUnicode(CustomFont.FontSize20, 477, 79 + yOffset + 2 * lineHeight, 0xDAA520FF, 0x0, 0, 0, 0, news.text.c_str());
    }
    CustomFont.DrawUnicode(CustomFont.FontSize30, 256, 377, 0xFFFFFFFF, 0x0, 0, 0, 0, L"© 2025 MU-Tue-Network & Webzen.");
    CustomFont.DrawUnicode(CustomFont.FontSize30, 270, 395, 0xFFFFFFFF, 0x0, 0, 0, 0, L".::Nơi Huyền Thoại Trờ Về::.");
    CustomFont.DrawUnicode(CustomFont.FontSize30, 516, 41, 0xFFFFFFFF, 0x0, 0, 0, 0, L"Lục Địa Mu Tuệ");
    //CustomFont.DrawUnicode(CustomFont.FontSize30, 41, 133, 0xFF00008B, 0x0, 0, 0, 0, L"https://mu-tue.com");

    //LoadWebpageTexture("https://mu-tue.com");
    //DrawWebView(); // Vẽ texture đã load

 //   FILE* tgaFile = fopen("Data\\mu-tue.ozt", "rb");
 //   if (!tgaFile) {
 //       LogToFile(L"Data\\mu-tue.ozj, file not found\n");
 //       fclose(tgaFile);
	//}
	//else {
 //       pLoadImage("mu-tue.tga", 0x6004, GL_LINEAR, GL_CLAMP, 1, 0);
 //       *(float*)0xE8CB18 = *(float*)0xE8CB18 + 0.01999999955296516;
 //       if (*(float*)0xE8CB18 > 10.0)
 //           *(float*)0xE8CB18 = 10.0;
 //       EnableAlphaBlend();
 //       float v25 = *(float*)0xE8CB18 - 0.300000011920929;
 //       float v24 = *(float*)0xE8CB18 - 0.300000011920929;
 //       float v23 = *(float*)0xE8CB18 - 0.300000011920929;
 //       float v22 = *(float*)0xE8CB18 - 0.300000011920929;
 //       glColor4f(v22, v23, v24, v25);
 //       EnableAlphaTest(1);
 //       glColor4f(*(float*)0xE8CB18, *(float*)0xE8CB18, *(float*)0xE8CB18, *(float*)0xE8CB18);
 //       //pDrawGUI(0x6004, (float)170, (float)200, 256, 256);
 //       RenderBitmap(0x6004, 217.60001, 340.0f - 80, 204.8, 142.4, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
 //       glColor4f(1.0, 1.0, 1.0, 1.0);
 //       glEnable(GL_TEXTURE_2D);
 //       //gCGlobalBitmapWide.cRenderBitmap(0x6004, (float)200, (float)220, 256, 145, 0, 0, 1.0, 1.0, 1, 1, 0.0);//Back
	//	fclose(tgaFile);
	//}
   

    *(float*)0xE8CB18 = *(float*)0xE8CB18 + 0.01999999955296516;
    if (*(float*)0xE8CB18 > 10.0)
        *(float*)0xE8CB18 = 10.0;
    EnableAlphaBlend();
    /*float v25 = *(float*)0xE8CB18 - 0.300000011920929;
    float v24 = *(float*)0xE8CB18 - 0.300000011920929;
    float v23 = *(float*)0xE8CB18 - 0.300000011920929;
    float v22 = *(float*)0xE8CB18 - 0.300000011920929;
    glColor4f(v22, v23, v24, v25);
    EnableAlphaTest(1);
    glColor4f(*(float*)0xE8CB18, *(float*)0xE8CB18, *(float*)0xE8CB18, *(float*)0xE8CB18);*/
    //pDrawGUI(0x6004, (float)170, (float)200, 256, 256);
    //RenderBitmap(0x6004, 217.60001, 340.0f - 80, 204.8, 142.4, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
    //RenderBitmap(0x6005, 217.60001 + 10, 150.0f, 120, 120, 0.0, 0.0, 1.0, 1.0, 1, 1, 0.0);
    glColor4f(1.0, 1.0, 1.0, 1.0);
    glEnable(GL_TEXTURE_2D);
    //gCGlobalBitmapWide.cRenderBitmap(0x6004, (float)200, (float)220, 256, 145, 0, 0, 1.0, 1.0, 1, 1, 0.0);//Back
  
    
}
//void CNewsSystem::HandleMouse(int x, int y, bool leftClick)
void CNewsSystem::HandleMouse(DWORD Event)
{
    /*float btnX = panelX - 300 + panelW - 25;
    float btnUpY = panelY + 300 + 5;
    float btnDownY = panelY + 300 + panelH - 25;*/
    float btnX = 594; // Cách viền phải 5px
    float btnUpY = 382;         // Cách viền trên 5px
    float btnDownY = 75; // Cách viền dưới 5px
	bool clickLink = false;
    int mouse[2];
    gInterface.muGetMousePos(mouse);

    // Kiểm tra hover
   /* scrollUpHovered = (x >= btnX && x <= btnX + 20 && y >= btnUpY && y <= btnUpY + 20);
    scrollDownHovered = (x >= btnX && x <= btnX + 20 && y >= btnDownY && y <= btnDownY + 20); */
    
    scrollUpHovered = (mouse[0] >= btnX && mouse[0] <= btnX + 20 && mouse[1] >= btnUpY && mouse[1] <= btnUpY + 20);
    scrollDownHovered = (mouse[0] >= btnX && mouse[0] <= btnX + 20 && mouse[1] >= btnDownY && mouse[1] <= btnDownY + 20);

    clickLink = (mouse[0] >= 43 && mouse[0] <= 95 && mouse[1] >= 134 && mouse[1] <= 141);

    // Xử lý click
    // if (leftClick) {
    if (Event == WM_LBUTTONDOWN) {
       /* char logMsg[256];
        _snprintf(logMsg, sizeof(logMsg), "Click Mouse X/Y: %d/%d", mouse[0], mouse[1]);
        pDrawMessage(logMsg, 1);*/
        if (scrollUpHovered && scrollOffset > 0) {
            scrollOffset--;
        }
        if (scrollDownHovered && scrollOffset < vNews.size() - maxVisibleNews) {
            scrollOffset++;
        }
        /*if (clickLink) {
            ShellExecute(NULL, "open", (char*)siteUrl.c_str(), NULL, NULL, SW_SHOWNORMAL);
            return;
        }*/
    }
}
//tue add from deepseek ------------------------------------------------------
void ProcessImageData(BYTE* pixels, int width, int height) {
    // Convert RGBA to BGRA
    for (int i = 0; i < width * height; i++) {
        std::swap(pixels[i * 4], pixels[i * 4 + 2]); // Swap R và B
        pixels[i * 4 + 3] = 0xFF; // Alpha channel
    }

    // Tính pitch với padding (align 4 bytes)
    int pitch = ((width * 4) + 3) & ~3;
    if (pitch != width * 4) {
        std::vector<BYTE> padded(pitch * height);
        for (int y = 0; y < height; y++) {
            memcpy(&padded[y * pitch], &pixels[y * width * 4], width * 4);
        }
        memcpy(pixels, padded.data(), padded.size());
    }
}

void ConvertToBGRAWithPadding(BYTE* pixels, int width, int height, std::vector<BYTE>& output) {
    int pitch = ((width * 4) + 3) & ~3; // 4-byte aligned
    output.resize(pitch * height);

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            // Get source pixel (RGBA)
            BYTE r = pixels[(y * width + x) * 4 + 0];
            BYTE g = pixels[(y * width + x) * 4 + 1];
            BYTE b = pixels[(y * width + x) * 4 + 2];
            BYTE a = pixels[(y * width + x) * 4 + 3];

            // Convert to BGRA with full alpha
            output[y * pitch + x * 4 + 0] = b;
            output[y * pitch + x * 4 + 1] = g;
            output[y * pitch + x * 4 + 2] = r;
            output[y * pitch + x * 4 + 3] = 0xFF; // Force full alpha
        }
    }
}

bool SaveAsOZJ(const wchar_t* inputPath, const wchar_t* outputPath) {
    // Khởi tạo GDI+
    GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    // Load ảnh gốc
    Bitmap* srcImage = Bitmap::FromFile(inputPath);
    if (srcImage->GetLastStatus() != Ok) {
        GdiplusShutdown(gdiplusToken);
        return false;
    }

    // Lấy thông tin ảnh
    UINT width = srcImage->GetWidth();
    UINT height = srcImage->GetHeight();
    UINT pitch = ((width * 4 + 3) / 4) * 4; // Align 4 bytes

    // Lấy dữ liệu pixel
    std::vector<BYTE> pixels(pitch * height);
    BitmapData bitmapData;
    Rect rect(0, 0, width, height);

    srcImage->LockBits(&rect, ImageLockModeRead, PixelFormat32bppARGB, &bitmapData);
    for (UINT y = 0; y < height; y++) {
        BYTE* srcRow = (BYTE*)bitmapData.Scan0 + y * bitmapData.Stride;
        BYTE* dstRow = &pixels[y * pitch];

        for (UINT x = 0; x < width; x++) {
            // Convert RGBA to BGRA
            dstRow[x * 4 + 0] = srcRow[x * 4 + 2]; // B
            dstRow[x * 4 + 1] = srcRow[x * 4 + 1]; // G
            dstRow[x * 4 + 2] = srcRow[x * 4 + 0]; // R
            dstRow[x * 4 + 3] = 0xFF;              // A (full opaque)
        }
    }
    srcImage->UnlockBits(&bitmapData);

    // Tạo header
    OZJ_HEADER header;
    header.width = width;
    header.height = height;
    header.dataSize = pitch * height;

    // Ghi file
    std::ofstream outFile(outputPath, std::ios::binary);
    if (!outFile) {
        delete srcImage;
        GdiplusShutdown(gdiplusToken);
        return false;
    }

    outFile.write((char*)&header, sizeof(header));
    outFile.write((char*)pixels.data(), header.dataSize);
    outFile.close();

    delete srcImage;
    GdiplusShutdown(gdiplusToken);
    return true;
}

bool ConvertJpgToBmp(const std::string& jpgPath, const std::string& bmpPath) {
    // Sử dụng GDI+ để convert JPG -> BMP
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, NULL);

    CLSID bmpClsid;
    CLSIDFromString(L"{557CF400-1A04-11D3-9A73-0000F81EF32E}", &bmpClsid);

    Gdiplus::Bitmap* bitmap = Gdiplus::Bitmap::FromFile(std::wstring(jpgPath.begin(), jpgPath.end()).c_str());
    if (bitmap->GetLastStatus() != Gdiplus::Ok) {
        Gdiplus::GdiplusShutdown(gdiplusToken);
        return false;
    }

    bitmap->Save(std::wstring(bmpPath.begin(), bmpPath.end()).c_str(), &bmpClsid, NULL);
    delete bitmap;
    Gdiplus::GdiplusShutdown(gdiplusToken);
    return true;
}



void swap_channels(unsigned char* data, int pixel_count, int channels)
{
    for (int i = 0; i < pixel_count; ++i) {
        std::swap(data[i * channels], data[i * channels + 2]);
    }
}

//----------------------------------------------------------------------------


//tue add from Grok //------------------------------------------------------

#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "opengl32.lib")

// Hàm nén DXT1 đơn giản (tạm thời, không tối ưu)
// Giả lập DXT1 chính xác hơn (tạm thời, nên dùng libsquish)
void CompressDXT1(unsigned char* rgba, int width, int height, unsigned char* output, long* outSize) {
    long numBlocks = (width / 4) * (height / 4);
    *outSize = numBlocks * 8;
    long outPos = 0;

    for (int y = 0; y < height; y += 4) {
        for (int x = 0; x < width; x += 4) {
            unsigned char minR = 255, minG = 255, minB = 255;
            unsigned char maxR = 0, maxG = 0, maxB = 0;
            for (int dy = 0; dy < 4 && (y + dy) < height; dy++) {
                for (int dx = 0; dx < 4 && (x + dx) < width; dx++) {
                    int idx = ((y + dy) * width + (x + dx)) * 4;
                    unsigned char r = rgba[idx];
                    unsigned char g = rgba[idx + 1];
                    unsigned char b = rgba[idx + 2];
                    if (r < minR) minR = r;
                    if (g < minG) minG = g;
                    if (b < minB) minB = b;
                    if (r > maxR) maxR = r;
                    if (g > maxG) maxG = g;
                    if (b > maxB) maxB = b;
                }
            }

            unsigned short color0 = ((maxR >> 3) << 11) | ((maxG >> 2) << 5) | (maxB >> 3);
            unsigned short color1 = ((minR >> 3) << 11) | ((minG >> 2) << 5) | (minB >> 3);
            if (color0 < color1) {
                unsigned short temp = color0;
                color0 = color1;
                color1 = temp;
            }

            output[outPos++] = color0 & 0xFF;
            output[outPos++] = (color0 >> 8) & 0xFF;
            output[outPos++] = color1 & 0xFF;
            output[outPos++] = (color1 >> 8) & 0xFF;

            unsigned int indices = 0;
            for (int dy = 0; dy < 4 && (y + dy) < height; dy++) {
                for (int dx = 0; dx < 4 && (x + dx) < width; dx++) {
                    int idx = ((y + dy) * width + (x + dx)) * 4;
                    unsigned char r = rgba[idx];
                    int shift = (dy * 4 + dx) * 2;
                    indices |= (r > (maxR + minR) / 2 ? 0 : 1) << shift;
                }
            }
            output[outPos++] = indices & 0xFF;
            output[outPos++] = (indices >> 8) & 0xFF;
            output[outPos++] = (indices >> 16) & 0xFF;
            output[outPos++] = (indices >> 24) & 0xFF;
        }
    }
}

bool ConvertJpgToOzj(const char* jpgFile, const char* ozjFile) {
    FILE* in = fopen(jpgFile, "rb");
    FILE* out = fopen(ozjFile, "wb");
    if (!in || !out) {
        printf("Loi mo file\n");
        return false;
    }

    fseek(in, 0, SEEK_END);
    long jpgSize = ftell(in);
    fseek(in, 0, SEEK_SET);
    unsigned char* jpgData = (unsigned char*)malloc(jpgSize);
    fread(jpgData, 1, jpgSize, in);

    unsigned char ozjHeader[36] = { 0x4F, 0x5A, 0x4A, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                   0xFF, 0xC0, 0x00, 0x11, 0x08, 0x00, 0x40, 0x00, 0x40, 0x03, 0x01, 0x21, 0x00, 0x02, 0x11, 0x01,
                                   0x03, 0x11, 0x01, 0xFF };
    fwrite(ozjHeader, 1, 36, out);

    long dataOffset = 0;
    for (int i = 0; i < jpgSize - 1; i++) {
        if (jpgData[i] == 0xFF && jpgData[i + 1] == 0xC0) {
            dataOffset = i;
            break;
        }
    }
    fwrite(jpgData + dataOffset + 20, 1, jpgSize - dataOffset - 20, out);

    free(jpgData);
    fclose(in);
    fclose(out);
    return true;
}

//void LogToFile(const wchar_t* msg) {
//    // Nếu đã có định nghĩa ở file khác, bỏ phần này và dùng extern
//    FILE* fp = _wfopen(L"Logs\\NewsSystemLog.txt", L"a");
//    if (fp) {
//        fwprintf(fp, L"%s", msg);
//        fclose(fp);
//    }
//}
// Phiên bản gốc giữ nguyên để tương thích
void LogToFile(const wchar_t* msg)
{
    // Tạo thư mục Logs nếu chưa tồn tại
    CreateDirectoryW(L"Logs", NULL);

    FILE* fp = _wfopen(L"Logs\\NewsSystemLog.txt", L"a, ccs=UNICODE");
    if (!fp) {
        fp = _wfopen(L"Logs\\NewsSystemLog.txt", L"a");
        if (!fp) return;
    }

    // Lấy thời gian hiện tại
    time_t now = time(NULL);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    wchar_t timestamp[64];
    wcsftime(timestamp, 64, L"[%Y-%m-%d %H:%M:%S] ", &timeinfo);

    fwprintf(fp, L"%s%s\n", timestamp, msg);
    fclose(fp);
}

// Phiên bản mới hỗ trợ format string
void LogToFileEx(const wchar_t* format, ...)
{
    // Tạo thư mục Logs nếu chưa tồn tại
    CreateDirectoryW(L"Logs", NULL);

    FILE* fp = _wfopen(L"Logs\\NewsSystemLog.txt", L"a, ccs=UNICODE");
    if (!fp) {
        fp = _wfopen(L"Logs\\NewsSystemLog.txt", L"a");
        if (!fp) return;
    }

    // Lấy thời gian hiện tại
    time_t now = time(NULL);
    struct tm timeinfo;
    localtime_s(&timeinfo, &now);
    wchar_t timestamp[64];
    wcsftime(timestamp, 64, L"[%Y-%m-%d %H:%M:%S] ", &timeinfo);
    fwprintf(fp, L"%s", timestamp);

    // Xử lý format string
    va_list args;
    va_start(args, format);
    vfwprintf(fp, format, args);
    va_end(args);

    fwprintf(fp, L"\n");
    fclose(fp);
}


bool ConvertPngToTga(const char* pngPath, const char* tgaPath) {
    char cmd[256];
    sprintf_s(cmd, "i_view32.exe %s /convert=%s", pngPath, tgaPath);
    int result = system(cmd);
    if (result != 0) {
        wchar_t msg[256];
        swprintf_s(msg, L"Failed to convert PNG to TGA with code %d\n", result);
       // LogToFile(msg);
        return false;
    }
    Sleep(500);
    FILE* tgaFile = fopen(tgaPath, "rb");
    if (!tgaFile) {
       // LogToFile(L"Conversion to TGA failed, file not found\n");
        return false;
    }
    fclose(tgaFile);
    //LogToFile(L"Converted PNG to TGA\n");
    return true;
}

bool ConvertTgaToOzt(const char* tgaPath, const char* oztPath) {
    FILE* tgaFile = fopen(tgaPath, "rb");
    if (!tgaFile) {
        //LogToFile(L"Failed to open TGA for conversion\n");
        return false;
    }

    FILE* oztFile = fopen(oztPath, "wb");
    if (!oztFile) {
        fclose(tgaFile);
        //LogToFile(L"Failed to create OZT file\n");
        return false;
    }

    fseek(tgaFile, 0, SEEK_END);
    long tgaSize = ftell(tgaFile);
    fseek(tgaFile, 0, SEEK_SET);
    std::vector<BYTE> tgaData(tgaSize);
    fread(tgaData.data(), 1, tgaSize, tgaFile);
    fclose(tgaFile);

//    BYTE oztHeader[18] = { 0x5A, 0x4F, 0x00, 0x00, 0x00, 0x00 };
//    memcpy(oztHeader + 6, tgaData.data(), 12);
//    fwrite(oztHeader, 1, 18, oztFile);
//
//    const BYTE* inData = tgaData.data() + 18;
//    lzo_uint inLen = tgaSize - 18;
//    std::vector<BYTE> outData(inLen + inLen / 16 + 64 + 3);
//    lzo_uint outLen = 0;
//
//    // Sửa lzo_init thành lzo_init_v2 nếu cần
//#ifdef LZO_HAVE_LZO_INIT_V2
//    if (lzo_init_v2(1, sizeof(lzo_align_t)) != LZO_E_OK) {
//        LogToFile(L"LZO init v2 failed\n");
//        fclose(oztFile);
//        return false;
//    }
//#else
//    if (lzo_init() != LZO_E_OK) {
//        LogToFile(L"LZO init failed\n");
//        fclose(oztFile);
//        return false;
//    }
//#endif
//
//    int r = lzo1x_1_compress(inData, inLen, outData.data(), &outLen, wrkmem);
//    if (r != LZO_E_OK) {
//        wchar_t msg[256];
//        swprintf_s(msg, L"LZO compression failed with code %d\n", r);
//        LogToFile(msg);
//        fclose(oztFile);
//        return false;
//    }
//
//    fwrite(outData.data(), 1, outLen, oztFile);
//    fclose(oztFile);

    //LogToFile(L"Converted TGA to OZT with LZO compression\n");
    return true;
}

bool ConvertJpgToOzj22(const char* jpgFile, const char* ozjFile) {
    // Đọc file JPG bằng stb_image
    int width, height, channels;
    unsigned char* imgData = stbi_load(jpgFile, &width, &height, &channels, 3); // Ép 3 kênh RGB
    if (!imgData) {
        printf("Lỗi đọc file JPG\n");
        return true;
    }

    // Chuyển RGB sang BGR
    long dataSize = width * height * 3;
    unsigned char* bgrData = (unsigned char*)malloc(dataSize);
    for (long i = 0; i < dataSize; i += 3) {
        bgrData[i] = imgData[i + 2];     // Blue
        bgrData[i + 1] = imgData[i + 1]; // Green
        bgrData[i + 2] = imgData[i];     // Red
    }

    // Ghi file OZJ
    FILE* out = fopen(ozjFile, "wb");
    if (!out) {
        printf("Lỗi mở file OZJ\n");
        free(imgData);
        free(bgrData);
        return false;
    }

    // Header 58 byte
    unsigned char header[58] = { 0 };
    header[0] = 'O'; // 0x4F
    header[1] = 'Z'; // 0x5A
    header[2] = 'J'; // 0x4A
    header[3] = 'G'; // 0x47
    *(unsigned int*)(header + 4) = width;      // Width
    *(unsigned int*)(header + 8) = height;     // Height
    *(unsigned int*)(header + 12) = dataSize;  // Data size
    *(unsigned short*)(header + 16) = 24;      // Bits per pixel (24-bit BGR)
    // 40 byte reserved để 0x00

    fwrite(header, 1, 58, out);
    fwrite(bgrData, 1, dataSize, out);

    // Giải phóng và đóng file
    free(imgData);
    free(bgrData);
    fclose(out);
    return true;
}
void CNewsSystem::LoadWebpageTexture(const char* url) {
    HINTERNET hSession = WinHttpOpen(L"MU Web Loader", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        LogToFile(L"Failed to init WinHttp session\n");
        return;
    }

    std::wstring wUrl(url, url + strlen(url));
    URL_COMPONENTS urlComp = { sizeof(URL_COMPONENTS) };
    urlComp.dwHostNameLength = (DWORD)-1;
    urlComp.dwUrlPathLength = (DWORD)-1;
    if (!WinHttpCrackUrl(wUrl.c_str(), 0, 0, &urlComp)) {
        LogToFile(L"Failed to crack URL\n");
        WinHttpCloseHandle(hSession);
        return;
    }

    std::wstring hostName(urlComp.lpszHostName, urlComp.dwHostNameLength);
    std::wstring urlPath(urlComp.lpszUrlPath, urlComp.dwUrlPathLength);

    HINTERNET hConnect = WinHttpConnect(hSession, hostName.c_str(), urlComp.nPort, 0);
    if (!hConnect) {
        LogToFile(L"Failed to connect\n");
        WinHttpCloseHandle(hSession);
        return;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", urlPath.c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, (strcmp(url, "https://mu-tue.com") == 0) ? WINHTTP_FLAG_SECURE : 0);
    if (!hRequest) {
        LogToFile(L"Failed to open request\n");
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return;
    }

    const wchar_t* userAgent = L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36";
    WinHttpSetOption(hRequest, WINHTTP_OPTION_USER_AGENT, (LPVOID)userAgent, (DWORD)wcslen(userAgent) * sizeof(wchar_t));

    if (!WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
        LogToFile(L"Failed to send request\n");
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return;
    }

    if (!WinHttpReceiveResponse(hRequest, NULL)) {
        LogToFile(L"Failed to receive response\n");
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return;
    }

    std::vector<BYTE> htmlData;
    DWORD bytesRead;
    BYTE buffer[4096];
    while (WinHttpReadData(hRequest, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0) {
        htmlData.insert(htmlData.end(), buffer, buffer + bytesRead);
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    if (!htmlData.empty()) {
        LogToFile(L"Webpage loaded successfully with WinHttp\n");
        RenderHtmlToTexture(htmlData);
    }
    else {
        LogToFile(L"Failed to load webpage data\n");
    }
}

// Hàm tải file từ URL và lưu vào đĩa
bool __fastcall CNewsSystem::DownloadFile(const char* url, const char* outputFile) {
    HINTERNET hSession = WinHttpOpen(L"MU Texture Loader", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSession) {
        LogToFile(L"Failed to init WinHttp session\n");
        return false;
    }

    std::wstring wUrl(url, url + strlen(url));
    URL_COMPONENTS urlComp = { sizeof(URL_COMPONENTS) };
    urlComp.dwHostNameLength = (DWORD)-1;
    urlComp.dwUrlPathLength = (DWORD)-1;
    if (!WinHttpCrackUrl(wUrl.c_str(), 0, 0, &urlComp)) {
        LogToFile(L"Failed to crack URL\n");
        WinHttpCloseHandle(hSession);
        return false;
    }

    std::wstring hostName(urlComp.lpszHostName, urlComp.dwHostNameLength);
    std::wstring urlPath(urlComp.lpszUrlPath, urlComp.dwUrlPathLength);

    HINTERNET hConnect = WinHttpConnect(hSession, hostName.c_str(), urlComp.nPort, 0);
    if (!hConnect) {
        LogToFile(L"Failed to connect\n");
        WinHttpCloseHandle(hSession);
        return false;
    }

    HINTERNET hRequest = WinHttpOpenRequest(hConnect, L"GET", urlPath.c_str(), NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!hRequest) {
        LogToFile(L"Failed to open request\n");
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }

    const wchar_t* userAgent = L"Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/91.0.4472.124 Safari/537.36";
    WinHttpSetOption(hRequest, WINHTTP_OPTION_USER_AGENT, (LPVOID)userAgent, (DWORD)wcslen(userAgent) * sizeof(wchar_t));

    if (!WinHttpSendRequest(hRequest, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
        LogToFile(L"Failed to send request\n");
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }

    if (!WinHttpReceiveResponse(hRequest, NULL)) {
        LogToFile(L"Failed to receive response\n");
        WinHttpCloseHandle(hRequest);
        WinHttpCloseHandle(hConnect);
        WinHttpCloseHandle(hSession);
        return false;
    }

    std::vector<BYTE> fileData;
    DWORD bytesRead;
    BYTE buffer[4096];
    while (WinHttpReadData(hRequest, buffer, sizeof(buffer), &bytesRead) && bytesRead > 0) {
        fileData.insert(fileData.end(), buffer, buffer + bytesRead);
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);

    if (fileData.empty()) {
        LogToFile(L"Failed to load file data\n");
        return false;
    }

    // Lưu dữ liệu vào file
    FILE* fp = fopen(outputFile, "wb");
    if (!fp) {
        LogToFile(L"Failed to open output file\n");
        return false;
    }
    fwrite(fileData.data(), 1, fileData.size(), fp);
    fclose(fp);

    LogToFile(L"File downloaded successfully\n");
    return true;
}


/*
void CNewsSystem::RenderHtmlToTexture(const std::vector<BYTE>& htmlData) {
    FILE* fp = fopen("temp.html", "wb");
    if (!fp) {
        LogToFile(L"Failed to write temp.html\n");
        return;
    }
    fwrite(htmlData.data(), 1, htmlData.size(), fp);
    fclose(fp);
    std::wstring htmlLog = L"temp.html written, size: " + std::to_wstring((unsigned long long)htmlData.size()) + L" bytes\n";
    LogToFile(htmlLog.c_str());

    int result = system("\"wkhtmltoimage.exe\" --enable-javascript --javascript-delay 5000 --user-agent \"Mozilla/5.0\" temp.html temp.png");
    if (result != 0) {
        wchar_t msg[256];
        swprintf_s(msg, L"wkhtmltoimage failed with code %d\n", result);
        LogToFile(msg);
        remove("temp.html");
        return;
    }
    LogToFile(L"wkhtmltoimage ran successfully\n");

    FILE* pngFile = fopen("temp.png", "rb");
    if (!pngFile) {
        LogToFile(L"Failed to open temp.png\n");
        remove("temp.html");
        return;
    }
    fseek(pngFile, 0, SEEK_END);
    long pngSize = ftell(pngFile);
    fclose(pngFile);
    std::wstring pngLog = L"temp.png exists, size: " + std::to_wstring(static_cast<unsigned long long>(pngSize)) + L" bytes\n";
    LogToFile(pngLog.c_str());

    if (!ConvertPngToTga("temp.png", "temp.tga")) {
        LogToFile(L"Conversion to TGA failed\n");
        remove("temp.html");
        remove("temp.png");
        return;
    }

    if (!ConvertTgaToOzt("temp.tga", "temp.ozt")) {
        LogToFile(L"Conversion to OZT failed\n");
        remove("temp.html");
        remove("temp.png");
        remove("temp.tga");
        return;
    }

    FILE* oztFile = fopen("temp.ozt", "rb");
    if (!oztFile) {
        LogToFile(L"Failed to open temp.ozt\n");
        remove("temp.html");
        remove("temp.png");
        remove("temp.tga");
        return;
    }
    fclose(oztFile);
    LogToFile(L"temp.ozt exists\n");

    pLoadImage("temp.ozt", 0x6003, GL_LINEAR, GL_CLAMP, 1, 0);
    webTexture = 0x6003;
    webLoaded = true;
    LogToFile(L"Texture loaded to 0x6003\n");

    remove("temp.html");
    remove("temp.png");
    remove("temp.tga");
    remove("temp.ozt");
}*/
void CNewsSystem::RenderHtmlToTexture(const std::vector<BYTE>& htmlData) {
    FILE* fp = fopen("temp.html", "wb");
    if (!fp) {
        LogToFile(L"Failed to write temp.html\n");
        return;
    }
    fwrite(htmlData.data(), 1, htmlData.size(), fp);
    fclose(fp);
    std::wstring htmlLog = L"temp.html written, size: " + std::to_wstring((unsigned long long)htmlData.size()) + L" bytes\n";
    LogToFile(htmlLog.c_str());

    char cmd[512];
    sprintf_s(cmd, "\"wkhtmltoimage.exe\" --enable-javascript --javascript-delay 5000 --width 512 --height 512 temp.html temp.jpg");
    LogToFile(L"Running wkhtmltoimage command: ");
    LogToFile(std::wstring(cmd, cmd + strlen(cmd)).c_str());
    int result = system(cmd);
    if (result != 0) {
        wchar_t msg[256];
        swprintf_s(msg, L"wkhtmltoimage failed with code %d (temp.html kept for debugging)\n", result);
        LogToFile(msg);
        return;
    }
    LogToFile(L"wkhtmltoimage ran successfully\n");

    FILE* pngFile = fopen("temp.jpg", "rb");
    if (!pngFile) {
        LogToFile(L"Failed to open temp.jpg\n");
        remove("temp.html");
        return;
    }
    fseek(pngFile, 0, SEEK_END);
    long pngSize = ftell(pngFile);
    fclose(pngFile);
//    std::wstring pngLog = L"temp.png exists, size: " + std::to_wstring((long)pngSize) + L" bytes\n";
    std::wstring pngLog = L"temp.jpg exists, size: " + std::to_wstring(static_cast<unsigned long long>(pngSize)) + L" bytes\n";
    LogToFile(pngLog.c_str());

    /*if (!ConvertPngToTga("temp.png", "temp.tga")) {
        LogToFile(L"Conversion to TGA failed\n");
        remove("temp.html");
        remove("temp.png");
        return;
    }*/

    /*if (!ConvertTgaToOzt("temp.jpg", "Data\\temp.")) {
        LogToFile(L"Conversion to OZT failed\n");
        remove("temp.html");
        remove("temp.png");
        remove("temp.tga");
        return;
    }*/

    if (!ConvertJpgToBmp("temp.jpg", "temp.bmp")) {
        MessageBoxA(NULL, "Lỗi convert JPG sang BMP!", "Error", MB_ICONERROR);
        return;
    }

    //if (!ConvertJpgToOzj("temp.jpg", "Data\\temp.ozj")) {
    if (!ConvertJpgToOzj("temp.jpg", "Data\\temp.ozj")) {
        LogToFile(L"Conversion to OZT failed\n");
        remove("temp.html");
        //remove("temp.jpg");
        remove("temp.tga");
        MessageBoxA(NULL, "Chuyển đổi thất bại!", "Lỗi", MB_ICONERROR);
        return;
    }

    FILE* oztFile = fopen("Data\\temp.ozj", "rb");
    if (!oztFile) {
        LogToFile(L"Failed to open Data\\temp.ozj\n");
        remove("temp.html");
        //remove("temp.jpg");
        remove("temp.tga");
        return;
    }
    fclose(oztFile);
    LogToFile(L"Data\\temp.ozj exists\n");

    //pLoadImage("Data\\temp.ozt", 0x6003, GL_LINEAR, GL_CLAMP, 1, 0);
    pLoadImage("temp.jpg", 0x6003, GL_LINEAR, GL_CLAMP, 1, 0);
    webTexture = 0x6003;
    webLoaded = true;
    LogToFile(L"Texture loaded to 0x6003 from Data\\temp.ozj\n");

    remove("temp.html");
    //remove("temp.jpg");
    remove("temp.tga");
    //remove("Data\\temp.ozj");
}
//pDrawGUI(0x6003, (float)100, (float)80, viewW, viewH);
void CNewsSystem::DrawWebView() {
    if (!webLoaded) return;

    //pDrawGUI(0x6003, (float)100, (float)80, viewW, viewH);

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, webTexture);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex2i(viewX, viewY);
    glTexCoord2f(1, 1); glVertex2i(viewX + viewW, viewY);
    glTexCoord2f(1, 0); glVertex2i(viewX + viewW, viewY + viewH);
    glTexCoord2f(0, 0); glVertex2i(viewX, viewY + viewH);
    glEnd();
    glDisable(GL_TEXTURE_2D);

    glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2i(viewX, viewY);
    glVertex2i(viewX + viewW, viewY);
    glVertex2i(viewX + viewW, viewY + viewH);
    glVertex2i(viewX, viewY + viewH);
    glEnd();
}

//tue add from Grok //------------------------------------------------------


#pragma optimize("g", off)