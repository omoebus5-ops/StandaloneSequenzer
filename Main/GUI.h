#pragma once

#include <stdio.h>
#include <windows.h>

#include <map>
#include <string>
#include <format>
#include <iomanip> // für Formatierung
#include <sstream>

#include <objidl.h>
#include <gdiplus.h>
#include <gdiplustypes.h>
using namespace Gdiplus;

#define maximum(X,Y) ((X) > (Y) ? (X) : (Y))
#define minimum(X,Y) ((X) < (Y) ? (X) : (Y))
#define maxmin(X,Y,Z) (maximum((X), minimum((Y), (Z))))

#include "GUI-Namen.h"

#define NORMALER_FONT 15
#define SEHR_KLEINER_FONT 9

using CCoord = double;

struct Punkt
{
	constexpr Punkt() = default;
	constexpr Punkt(CCoord x, CCoord y) : x(x), y(y) {}
	Punkt& operator() (CCoord _x, CCoord _y) { x = _x; y = _y; return *this; }

	constexpr bool operator!= (const Punkt& other) const { return (x != other.x || y != other.y); }
	constexpr bool operator== (const Punkt& other) const { return (x == other.x && y == other.y); }

	Punkt& operator+= (const Punkt& other) { x += other.x; y += other.y; return *this; }
	Punkt& operator-= (const Punkt& other) { x -= other.x; y -= other.y; return *this; }
	Punkt& operator*= (double factor) { x *= factor; y *= factor; return *this; }
	Punkt& operator/= (double factor) { x /= factor; y /= factor; return *this; }
	constexpr Punkt operator+ (const Punkt& other) const { return Punkt(x + other.x, y + other.y); }
	constexpr Punkt operator- (const Punkt& other) const { return Punkt(x - other.x, y - other.y); }
	constexpr Punkt operator* (double factor) const { return Punkt(x * factor, y * factor); }
	constexpr Punkt operator/ (double factor) const { return Punkt(x / factor, y / factor); }
	constexpr Punkt operator- () const { return Punkt(-x, -y); }

	Punkt& offset(const CCoord c) { *this += Punkt(c, c); return *this; }
	Punkt& offset(const CCoord _x, const CCoord _y) { *this += Punkt(_x, _y); return *this; }
	Punkt& offset(const Punkt& other) { *this += other; return *this; }
	Punkt& offsetInverse(const Punkt& other) { *this -= other; return *this; }

	// inline Punkt& makeIntegral();

	CCoord x{ 0.0f };
	CCoord y{ 0.0f };
};

class Viereck
{
public:
	Viereck();
	virtual ~Viereck();
	void EraseRect() { r.X = r.Y = r.Width = r.Height = 0.0f;  }
	RectF* GetRect() { return &r; }
	void SetRect(float x1, float y1, float x2, float y2)
	{
		r.X = x1; r.Y = y1; r.Width = x2 - x1; r.Height = y2 - y1;
	}
	void SetRect(int x1, int y1, int x2, int y2)
	{
		r.X = (float) x1; r.Y = (float) y1; r.Width = (float) x2 - (float) x1; r.Height = (float) y2 - (float) y1;
	}
	void SetRect(RectF* r0)
	{
		r.X = r0->X;
		r.Y = r0->Y;
		r.Width = r0->Width;
		r.Height = r0->Height;
	}
	void SetRect(RECT* r0)
	{
		r.X = (float) r0->left;
		r.Y = (float) r0->top;
		r.Width = (float) r0->right - (float) r0->left;
		r.Height = (float) r0->bottom - (float) r0->top;
	}
	float Left() { return r.X; }
	float Top() { return r.Y; }
	float Right() { return r.X + r.Width; }
	float Bottom() { return r.Y + r.Height; }
	float Width() { return r.Width; };
	float Height() { return r.Height; };
	BOOL innerhalb(int x, int y) { return ((x >= r.X) && (x <= Right()) && (y >= r.Y) && (y <= Bottom())); }

	void obenLinks(PointF& p) { p.X = r.X; p.Y = r.Y; }

	void reduzieren_um(int x);
	// void SetRectRelativ(Viereck* v, int x1, int y1, int x2, int y2);
	// void ausdrucken();

private:
	RectF r;
};
/*
BOOL Viereck::innerhalb(int x, int y)
{
}
void Viereck::ausdrucken()
{
	printf("%d %d %d %d \n", (int)r.left, (int)r.top, (int)r.right, (int)r.bottom);
}
void Viereck::reduzieren_um(int x)
{
	r.left += x;
	r.top += x;
	r.right -= x;
	r.bottom -= x;
	//[self ausdrucken];
	assert(r.left < r.right && r.top < r.bottom);
}
void Viereck::SetRectRelativ(Viereck* v, int x1, int y1, int x2, int y2)
{
	r.left = v->Left() + x1; r.top = v->Top() + y1; r.right = v->Left() + x2; r.bottom = v->Top() + y2;
}
*/

/*
@interface Leinwand : Colorierer
{
	WinDC * MeinDC;
	Viereck* MeineGrenzen;
	///HGDIOBJ vga_bitmap;
}
- (id)init: (HDC)dc;
-(HDC)MeinDC;
-(void)neue_Grenzen: (RECT*)r0;
-(WinDC*)DerDC;
-(RECT*)ermittle_Grenzen;
-(BOOL)innerhalb: (int)x : (int)y;
@end

#include "Child-Window.h"

@interface Zeichenfenster : Child_Window
{
	WinDC * MeinDC;
	HGDIOBJ vga_bitmap;
}
- (id)init;
-(HDC)MeinDC;
-(void)Maus_fangen;
-(void)Maus_loslassen;
-(void)On_Init;
-(void)On_Done;
-(void)On_Paint;
-(int)wm_create: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)Y_Offset;
@end
*/

/*
@implementation Rahmenfenster : Zeichenfenster
- (id)init
{
	if (!(self = [super init])) return nil;

	Class class;

	class = (Class)objc_getClass("VertikalerScroller");
	assert(class);
	DerVScroller = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("HorizontalerScroller");
	assert(class);
	DerHScroller = (id)class_createInstance(class, 0);

	self->Werkzeuge_Hoehe = 44;
	sichtbar = NO;

	return self;
};
-(int)Werkzeuge_Hoehe { return Werkzeuge_Hoehe; };
-(void)Fensterbalken_einstellen
{
	[DerVScroller Fensterbalken_einstellen : hWnd] ;
	[DerHScroller Fensterbalken_einstellen : hWnd] ;
};
-(void)On_Init { [super On_Init] ; SetTimer(hWnd, 4, 50, 0); }; // init timer to a 50 ms rate
-(void)On_Done { KillTimer(hWnd, 4); [super On_Done] ; };
-(HICON)DefaultIcon
{
	return LoadIcon(GetModuleHandle("Leinwand"), "A");
};
-(int)WindowStyle
{
	return WS_OVERLAPPED | WS_CAPTION | WS_THICKFRAME | WS_CLIPCHILDREN | WS_SYSMENU | WS_HSCROLL | WS_VSCROLL;
};
//- (int) am_Anfang_sichtbar { return SW_HIDE; };
-(void)RefreshAll {};
-(void)setze_Startspalte: (int)x
{
	[DerHScroller HPosition : x] ;
};
-(void)setze_Startzeile: (int)y
{
	[DerVScroller VPosition : y] ;
};
-(int)wm_hscroll: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	[self SetFocus] ;
	[DerHScroller Botschaft_lesen : w] ;
	int neue_Spalte = [DerHScroller ermittle_Position];
#ifdef RAHMENFENSTERLOG
	printf("RAHMENFENSTER: neue Startspalte auf %d...\n", neue_Spalte);
#endif
	[self setze_Startspalte : neue_Spalte];
	[self RefreshAll] ;
	return 0;
};
-(int)wm_vscroll: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	[self SetFocus] ;
	[DerVScroller Botschaft_lesen : w] ;
	int neue_Zeile = [DerVScroller ermittle_Position];
#ifdef RAHMENFENSTERLOG
	printf("RAHMENFENSTER: neue Startzeile auf %d...\n", neue_Zeile);
#endif
	[self setze_Startzeile : neue_Zeile];
	[self RefreshAll] ;
	return 0;
};
-(BOOL)ist_sichtbar { return sichtbar; };
-(void)zeigen { sichtbar = YES; [self Show : SW_SHOWNORMAL] ; };
-(void)verstecken { sichtbar = NO; [self Show : SW_HIDE] ; };
-(void)On_Close { [self verstecken] ; };
-(int)wm_close: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l { [self On_Close] ; return 0; };
-(int)wm_mouseactivate: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l { return MA_NOACTIVATE; };
-(int)On_EraseBackground: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l { return 0; };
-(int)OnKeyDown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	if (Parent) return[Parent OnKeyDown : h: m: w: l]; else return 0;
};
-(int)OnKeyUp: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	if (Parent) return[Parent OnKeyUp : h: m: w: l]; else return 0;
};
-(int)wm_keydown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	if (Parent) return[Parent OnKeyDown : h: m: w: l]; else return 0;
};
-(int)wm_keyup: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	if (Parent) return[Parent OnKeyUp : h: m: w: l]; else return 0;
};
@end

/*

#ifndef MENUEKNOPF_H
#define MENUEKNOPF_H

#include "../Grafik/Displayfenster.h"
#include "../Grafik/Colors.h"

*/
