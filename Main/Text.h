#ifndef TEXT_H
#define TEXT_H

#define TEXT_GET_CONTEXT 0x0041FE10
#define TEXT_PRINT 0x00420150
#define TEXT_SET_FONT 0x00420120
#define TEXT_SET_COLOR 0x00420080
#define TEXT_SET_BK_COLOR 0x004200B0

#include "Interface.h"
#include <windows.h>
#include <gl/GL.h>

class CMuText {
public:
	void SetFont(HFONT hFont);
	void SetColor(COLORREF color);
	void SetBack(COLORREF color);
	void Out(char* text, int x, int y);
};

//void __fastcall muSetText(char* text, int x, int y);
//void __fastcall muSetTextColor(char* text, int x, int y, COLORREF color);
//void __fastcall muSetTextFontColor(char* text, int x, int y, HFONT hFont, COLORREF color);
//int __fastcall muGetTextSize(char* text, HFONT hFont);
// Thêm hàm mới vào header file
void pDrawMessageW(const wchar_t* msg, int level);
extern CMuText* g_Text;

enum PAINT_RESULT
{
	PAINT_MORE_DATA,
	PAINT_FAIL,
	PAINT_SUCCESS,
};

class CGlFont {
public:

	/*bool IsValid() const {
		return (this != nullptr) &&
			(m_Font != nullptr) &&
			(texture_ != 0) &&
			(width_ > 0 && width_ < 4096) &&
			(height_ > 0 && height_ < 4096) &&
			(spacing_ > 0) &&
			(fontSize_ > 0) &&
			!IsBadReadPtr(texCoords_, sizeof(texCoords_));
       
	}*/
	bool CGlFont::IsValid() const;
	bool SafeGetWindowSize(int(&windowSize)[2]) {
		if ((DWORD)&gInterface > 0x10000 && !IsBadReadPtr(&gInterface, sizeof(gInterface))) {
			__try {
				gInterface.muGetWindowSize(windowSize);
				if (windowSize[0] > 0 && windowSize[1] > 0) {
					return true;
				}
			}
			__except (EXCEPTION_EXECUTE_HANDLER) {
				// Log error if needed
			}
		}
		windowSize[0] = 640;
		windowSize[1] = 480;
		return false;
	}
	
	// ...
	//bool IsValid() const { return m_Font != NULL; }
	// ...

	HFONT m_Font;
	GLuint m_List;
	float texCoords_[255-32][4];
	unsigned int width_;
	unsigned int height_;
	unsigned int spacing_;
	unsigned int texture_;
	unsigned int fontSize_;

	std::string name_;
	bool bold_;
	bool italic_;
	PAINT_RESULT PaintAlphabet(HDC hDC, bool bMeasureOnly);
	float RenderChar (BYTE ch, float x, float y) const;
	void GetTextSize(const char* pstr, float &xOut, float &yOut) const;
	void Print(int x, int y, TCHAR* text);
	void PrintNewui(int x, int y, TCHAR* text);
public:
	HFONT GetFont() const { return m_Font; }; // Thêm dòng này
	void CGlFont::DrawTextGL(int x, int y, const char* text);
	//CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline);
	//CGlFont::CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET);
	// Thêm constructor với tham số charset
	//CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET);
	//CGlFont(const wchar_t* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET);
	// Thêm constructor với tham số charset
	//CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET);

	// Existing constructor
	// Constructor declaration
	CGlFont(const char* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset);
	CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET);
	// Chỉ định giá trị mặc định ở đây (trong file header)
	CGlFont(const wchar_t* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET);
	

	CGlFont(const char* fontName, int size, int weight = FW_NORMAL, bool italic = false);

	HFONT GetHFONT() const { return m_Font; }; // Thêm dòng này
	// Other existing methods and properties...
	//tue add
	// Giữ nguyên signature ANSI
	// Thêm hàm mới
	void DrawColorA(int x, int y, COLORREF color, const char* text); // ANSI
	//void DrawColorW(int x, int y, COLORREF color, const wchar_t* text); // Unicode
	//-------------------


	~CGlFont();
	

	void Draw(int x, int y, TCHAR* text);
	void DrawColor(int x, int y, COLORREF color, TCHAR* text);
	void DrawFormat(int x, int y, TCHAR* format, ...);
	void DrawColorFormat(int x, int y, COLORREF color, TCHAR* format, ...);

	void GetTextSize(TCHAR* text, SIZE& size);
	int GetTextWidth(TCHAR* text);

	/*void DrawNewui(int x, int y, TCHAR* text);
	void DrawNewuiColor(int x, int y, COLORREF color, TCHAR* text);
	void DrawNewuiFormat(int x, int y, TCHAR* format, ...);
	void DrawNewuiColorFormat(int x, int y, COLORREF color, TCHAR* format, ...);

	void GetNewuiTextSize(TCHAR* text, SIZE& size);
	int GetNewuiTextWidth(TCHAR* text);*/

	int GetTextWidthW(const wchar_t* text);
	/*void DrawColorW(int x, int y, COLORREF color, const wchar_t* text);*/
	// Thêm hàm mới để vẽ Unicode
	void DrawUnicode(int x, int y, COLORREF color, const wchar_t* text);

	/*void CGlFont::DrawUnicodeText(int x, int y, COLORREF color, const wchar_t* text);
	void CGlFont::DrawUnicodeGL(int x, int y, COLORREF color, const wchar_t* text);
	void CGlFont::DrawUnicodeTexture(int x, int y, COLORREF color, const wchar_t* text);*/

	//tue add 
	GLuint CreateUnicodeTexture(const wchar_t* text);
	void RenderCachedTexture(GLuint texture, int x, int y);

	private:
		std::map<std::wstring, GLuint> m_textureCache; // Chuyển từ static sang thành viên class

};

enum FONT_TYPE
{
	ARIAL_8,
	ARIAL_10,
	ARIAL_12,
	ARIAL_14,
	ARIAL_15,
	ARIAL_16,

	ARIAL_BLACK_10,
	ARIAL_BLACK_12,
	ARIAL_BLACK_14,
	ARIAL_BLACK_15,
	ARIAL_BLACK_16,

	ARIAL_UNDERLINE_10,
	ARIAL_UNDERLINE_12,
	ARIAL_UNDERLINE_14,
	ARIAL_UNDERLINE_15,
	ARIAL_UNDERLINE_16,

	ARIAL_ITALIC_10,
	ARIAL_ITALIC_12,
	ARIAL_ITALIC_14,
	ARIAL_ITALIC_15,
	ARIAL_ITALIC_16,
};

extern CGlFont* g_Font2[100];

void CleanOldTextCache();

#endif