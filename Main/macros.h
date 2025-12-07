#pragma once
#ifndef RGBA
#define RGBA(r,g,b,a)        ((COLORREF)( (((DWORD)(BYTE)(a))<<24) |     RGB(r,g,b) ))
#define AddAValue(rgb, a)	 ((COLORREF)( (((DWORD)(BYTE)(a))<<24) | RGB(GetRValue(rgb), GetGValue(rgb), GetBValue(rgb))))
#define GetAValue(rgb)   ((BYTE) ((rgb) >> 24)) 
#endif
#define tvsprintf vsprintf_s