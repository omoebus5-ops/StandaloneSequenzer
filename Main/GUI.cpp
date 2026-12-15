// GUI.cpp

#include <cassert>
#include "windows.h"

#include "GUI.h" 

Viereck::Viereck()
{
	this->EraseRect();
}

Viereck::~Viereck()
{
}

void Viereck::reduzieren_um(int x)
{
	r.Inflate((float) - x, (float) -x);
}

/*

// DC.h

#ifndef DC_H
#define DC_H

#include <windows.h>

#include "Colors.h"
//
// typedef struct
// {
	// int w;
	// int h;
// } WINSIZE;

@interface gdiObject : STObject
	{
		HGDIOBJ hObject; // handle of the GDI object
	}
- (id) init;
- (HGDIOBJ) GetHandle;
	// Get the handle of the object.
- (void) SetHandle: (HGDIOBJ) h;
	// Set the handle of the object.
	// If the current handle of the object is valid it will be destroyed.
- (DWORD) GetType;
	// Get the type of the object.  \n
	// Possible return values are:
	// OBJ_BITMAP         | Bitmap |
	// OBJ_BRUSH          | Brush |
	// OBJ_COLORSPACE     | Color space |
	// OBJ_DC             | Device context |
	// OBJ_ENHMETADC      | Enhanced metafile DC |
	// OBJ_ENHMETAFILE    | Enhanced metafile |
	// OBJ_EXTPEN         | Extended pen |
	// OBJ_FONT           | Font |
	// OBJ_MEMDC          | Memory DC |
	// OBJ_METAFILE       | Metafile |
	// OBJ_METADC         | Metafile DC |
	// OBJ_PAL            | Palette |
	// OBJ_PEN            | Pen |
	// OBJ_REGION         | Region |
- (BOOL) destroyable;
	// check if it's save to destroy the object
- (void) Destroy;
	// Destroy the object.
@end

@interface gdiDC : gdiObject

- (HGDIOBJ) SelectObject: (HGDIOBJ) h;
	// The SelectObject method selects an object into the device context.
	// The new object replaces the previous object of the same type.
	// If the selected object is not a region and the method succeeds, the
	// return value is a handle to the object being replaced. If the selected
	// object is a region and the method succeeds, the return value is one
	// of the following values:
	// SIMPLEREGION  | Region consists of a single rectangle. |
	// COMPLEXREGION | Region consists of more than one rectangle. |
	// NULLREGION    | Region is empty. |
	// If an error occurs and the selected object is not a region, the return
	// value is NULL. Otherwise, it is GDI_ERROR.
	// Note: \i hGdiObject \d can be a valid GDI object handle or the address of a
	// GdiObject class !
- (HGDIOBJ) GetStockObject: (int) f;
	// The GetStockObject method retrieves a handle to one of the stock pens, brushes,
	// fonts, or palettes.
	// nObject \d Specifies the type of stock object. This parameter can be one of the following
	// values:
	// BLACK_BRUSH      | Black brush. |
	// DKGRAY_BRUSH     | Dark gray brush. |
	// DC_BRUSH         | Windows 98, Windows 2000: Solid color brush. The default color is white. The color can be changed by using the SetDCBrushColor method. |
	// GRAY_BRUSH       | Gray brush. |
	// HOLLOW_BRUSH     | Hollow brush (equivalent to NULL_BRUSH). |
	// LTGRAY_BRUSH     | Light gray brush. |
	// NULL_BRUSH       | Null brush (equivalent to HOLLOW_BRUSH). |
	// WHITE_BRUSH      | White brush. |
	// BLACK_PEN        | Black pen. |
	// DC_PEN           | Windows 98, Windows 2000: Solid pen color. The default color is white. The color can be changed by using the SetDCPenColor method. |
	// WHITE_PEN        | White pen. |
	// ANSI_FIXED_FONT  | Windows fixed-pitch (monospace) system font. |
	// ANSI_VAR_FONT    | Windows variable-pitch (proportional space) system font. |
	// DEVICE_DEFAULT_FONT | Windows NT/2000: Device-dependent font. |
	// DEFAULT_GUI_FONT | Default font for user interface objects such as menus and dialog boxes. This is MS Sans Serif. Compare this with SYSTEM_FONT. |
	// OEM_FIXED_FONT   | Original equipment manufacturer (OEM) dependent fixed-pitch (monospace) font. |
	// SYSTEM_FONT      | System font. By default, the system uses the system font to draw menus, dialog box controls, and text. Windows 95/98 and NT: The system font is MS Sans Serif. Windows 2000: The system font is Tahoma |
	// SYSTEM_FIXED_FONT | Fixed-pitch (monospace) system font. This stock object is provided only for compatibility with 16-bit Windows versions earlier than 3.0. |
	// DEFAULT_PALETTE  | Default palette. This palette consists of the static colors in the system palette. |
- (HGDIOBJ) SelectStockObject: (int) f;
	// The SelectStockObject method selects one of the stock pens, brushes, fonts, or
	// palettes into the the device context.
	// nObject \d Specifies the type of stock object. This parameter can be one of the following
	// values. (see GetStockObject:)
- (int) SetBackgroundMode: (int) m;
	// The SetBackgroundMode method sets the background mix mode of the specified
	// device context. The background mix mode is used with text, hatched brushes,
	// and pen styles that are not solid lines. Possible values for \i fMode \d are:
	// OPAQUE      | Background is filled with the current background color before the text, hatched brush, or pen is drawn. |
	// TRANSPARENT | Background remains untouched. |
- (COLORREF) SetTextColor: (COLORREF) c;
	// The SetTextColor method sets the text color for the specified device context
	// to the specified color.
	// Note: \i colorref \d can be a 'simple' colorref or the address of a pPen Object class !
- (COLORREF) SetBackgroundColor: (COLORREF) c;
	// The SetBackgroundColor method sets the current background color to the
	// specified color value, or to the nearest physical color if the device cannot
	// represent the specified color value.
	// Note: \i colorref \d can be a 'simple' colorref or the address of a pPen Object class !
- (int) SetROP: (int) m;
	// The SetROP method sets the current foreground mix mode. GDI uses the foreground
	// mix mode to combine pens and interiors of filled objects with the colors already
	// on the screen. The foreground mix mode defines how colors from the brush or pen
	// and the colors in the existing image are to be combined.
	// nDrawMode \d Specifies the mix mode. This parameter can be one of the following values. Mix mode Description
	// R2_BLACK       | Pixel is always 0. |
	// R2_COPYPEN     | Pixel is the pen color. |
	// R2_MASKNOTPEN  | Pixel is a combination of the colors common to both the screen and the inverse of the pen. |
	// R2_MASKPEN     | Pixel is a combination of the colors common to both the pen and the screen. |
	// R2_MASKPENNOT  | Pixel is a combination of the colors common to both the pen and the inverse of the screen. |
	// R2_MERGENOTPEN | Pixel is a combination of the screen color and the inverse of the pen color. |
	// R2_MERGEPEN    | Pixel is a combination of the pen color and the screen color. |
	// R2_MERGEPENNOT | Pixel is a combination of the pen color and the inverse of the screen color. |
	// R2_NOP         | Pixel remains unchanged. |
	// R2_NOT         | Pixel is the inverse of the screen color. |
	// R2_NOTCOPYPEN  | Pixel is the inverse of the pen color. |
	// R2_NOTMASKPEN  | Pixel is the inverse of the R2_MASKPEN color. |
	// R2_NOTMERGEPEN | Pixel is the inverse of the R2_MERGEPEN color. |
	// R2_NOTXORPEN   | Pixel is the inverse of the R2_XORPEN color. |
	// R2_WHITE       | Pixel is always 1. |
	// R2_XORPEN      | Pixel is a combination of the colors in the pen and in the screen, but not in both. |
- (void) InvertRect: (int) x1: (int) y1: (int) x2: (int) y2;
	// The InvertRect method inverts a rectangle in a window by performing a
	// logical NOT operation on the color values for each pixel in the rectangle's
	// interior.
- (void) LineTo: (int) nXEnd: (int) nYEnd;
	// The LineTo method draws a line from the current position up to, but not
	// including, the specified point.
	// The coordinates of the line's ending point are specified in logical units.
	// The line is drawn by using the current pen and, if the pen is a geometric pen,
	// the current brush.
	// If LineTo succeeds, the current position is set to the specified ending point.
- (void) MoveTo: (int) x: (int) y;
	// The MoveTo method updates the current position to the specified point and
	// returns the previous position.

// ----------------------------------------------------------------------
// Bitmap support \d
// ----------------------------------------------------------------------

- (HDC) CreateCompatibleDC;
	// The CreateCompatibleDC method creates a memory device context compatible
	// with the device.
- (HBITMAP) CreateCompatibleBitmap: (SIZE*) s;
	// The CreateCompatibleBitmap method creates a bitmap compatible with the
	// device that is associated with the device context.
// ----------------------------------------------------------------------
// Text output \d
// ----------------------------------------------------------------------

- (void) GetTextExtent: (const char*) c: (SIZE*) s;
	// The GetTextExtent method computes the width and height of the specified
	// string of text.
- (void) TextOut: (int) x: (int) y: (const char*) c;
	// The TextOut method writes a character string at the specified location,
	// using the currently selected font, background color, and text color.
- (void) DrawText: (const char*) c: (RECT*) r: (int) format;
	// The DrawText method draws formatted text in the specified rectangle.
	// It formats the text according to the specified method (expanding tabs,
	// justifying characters, breaking lines, and so forth).
	// Possible values for \i Format \d are:
	// \b DT_BOTTOM \d Justifies the text to the bottom of the rectangle. This
	// value is used only with the DT_SINGLELINE value.
	// \b DT_CALCRECT \d Determines the width and height of the rectangle. If there
	// are multiple lines of text, DrawText uses the width of the
	// rectangle pointed to by the lpRect parameter and extends the
	// base of the rectangle to bound the last line of text. If there
	// is only one line of text, DrawText modifies the right side of
	// the rectangle so that it bounds the last character in the line.
	// In either case, DrawText returns the height of the formatted
	// text but does not draw the text.
	// \b DT_CENTER \d Centers text horizontally in the rectangle.
	// \b DT_EDITCONTROL \d Duplicates the text-displaying characteristics of a multiline
	// edit control. Specifically, the average character width is
	// calculated in the same manner as for an edit control, and the
	// method does not display a partially visible last line.
	// \b DT_END_ELLIPSIS \d For displayed text, if the end of a string does not fit in the
	// rectangle, it is truncated and ellipses are added. If a word that
	// is not at the end of the string goes beyond the limits of the
	// rectangle, it is truncated without ellipses.
	// The string is not modified unless the DT_MODIFYSTRING flag is
	// specified. Compare with DT_PATH_ELLIPSIS and DT_WORD_ELLIPSIS.
	// \b DT_EXPANDTABS \d Expands tab characters. The default number of characters per
	// tab is eight. The DT_WORD_ELLIPSIS, DT_PATH_ELLIPSIS, and
	// DT_END_ELLIPSIS values cannot be used with the DT_EXPANDTABS value.
	// \b DT_EXTERNALLEADING \d Includes the font external leading in line height. Normally,
	// external leading is not included in the height of a line of text.
	// \b DT_HIDEPREFIX \d Windows 2000: Ignores the ampersand (&) prefix character in the
	// text. The letter that follows will not be underlined, but other
	// mnemonic-prefix characters are still processed. For example: \n
	// input string:    "A&bc&&d" \n
	// normal:          "Abc&d"   \n
	// DT_HIDEPREFIX:   "Abc&d"
	// Compare with DT_NOPREFIX and DT_PREFIXONLY.
	// \b DT_INTERNAL \d Uses the system font to calculate text metrics.
	// \b DT_LEFT \d Aligns text to the left.
	// \b DT_MODIFYSTRING \d Modifies the specified string to match the displayed text.
	// This value has no effect unless DT_END_ELLIPSIS or DT_PATH_ELLIPSIS
	// is specified.
	// \b DT_NOCLIP \d Draws without clipping. DrawText is somewhat faster when DT_NOCLIP
	// is used.
	// \b DT_NOFULLWIDTHCHARBREAK \d Windows 98, Windows 2000: Prevents a line break at a DBCS
	// (double-wide character string), so that the line breaking rule is
	// equivalent to SBCS strings. For example, this can be used in Korean
	// windows, for more readability of icon labels. This value has no effect
	// unless DT_WORDBREAK is specified.
	// \b DT_NOPREFIX \d Turns off processing of prefix characters. Normally, DrawText interprets
	// the mnemonic-prefix character & as a directive to underscore the character
	// that follows, and the mnemonic-prefix characters && as a directive to
	// print a single &. By specifying DT_NOPREFIX, this processing is turned
	// off. For example, \n
	// input string:   "A&bc&&d"  \n
	// normal:         "Abc&d"    \n
	// DT_NOPREFIX:    "A&bc&&d"
	// Compare with DT_HIDEPREFIX and DT_PREFIXONLY.
	// \b DT_PATH_ELLIPSIS \d For displayed text, replaces characters in the middle of the string with
	// ellipses so that the result fits in the specified rectangle. If the string
	// contains backslash (\) characters, DT_PATH_ELLIPSIS preserves as much as
	// possible of the text after the last backslash. The string is not modified
	// unless the DT_MODIFYSTRING flag is specified.
	// Compare with DT_END_ELLIPSIS and DT_WORD_ELLIPSIS.
	// \b DT_PREFIXONLY \d   Windows 2000: Draws only an underline at the position of the character
	// following the ampersand (&) prefix character. Does not draw any other
	// characters in the string. For example, \n
	// input string:    "A&bc&&d" \n
	// normal:          "Abc&d"   \n
	// DT_PREFIXONLY:   " _   "
	// Compare with DT_HIDEPREFIX and DT_NOPREFIX.
	// \b DT_RIGHT \d Aligns text to the right.
	// \b DT_RTLREADING \d Layout in right-to-left reading order for bi-directional text when the font
	// selected into the hdc is a Hebrew or Arabic font. The default reading order
	// for all text is left-to-right.
	// \b DT_SINGLELINE \d Displays text on a single line only. Carriage returns and line feeds do not
	// break the line.
	// \b DT_TABSTOP \d Sets tab stops. Bits 15–8 (high-order byte of the low-order word) of the
	// uFormat parameter specify the number of characters for each tab. The default
	// number of characters per tab is eight.The DT_CALCRECT, DT_EXTERNALLEADING,
	// DT_INTERNAL, DT_NOCLIP, and DT_NOPREFIX values cannot be used with the
	// DT_TABSTOP value.
	// \b DT_TOP \d Justifies the text to the top of the rectangle.
	// \b DT_VCENTER \d Centers text vertically. This value is used only with the DT_SINGLELINE value.
	// \b DT_WORDBREAK \d Breaks words. Lines are automatically broken between words if a word would
	// extend past the edge of the rectangle specified by the lpRect parameter. A
	// carriage return-line feed sequence also breaks the line.
	// \b DT_WORD_ELLIPSIS \d Truncates any word that does not fit in the rectangle and adds ellipses.
	// Compare with DT_END_ELLIPSIS and DT_PATH_ELLIPSIS.

// ----------------------------------------------------------------------
// ----------------------------------------------------------------------

- (void) BitBlt: (POINT*) nDest: (SIZE*) s: (HDC) src: (POINT*) nSrc: (DWORD) Rop;
	// The BitBlt method performs a bit-block transfer of the color data corresponding
	// to a rectangle of pixels from the specified source device context into a
	// destination device context.
	// nXDest \d x-coord of destination upper-left corner
	// nYDest \d y-coord of destination upper-left corner
	// nWidth \d width of destination rectangle
	// nHeight \d height of destination rectangle
	// hdcSrc \d handle to source DC
	// nXSrc \d x-coordinate of source upper-left corner
	// nYSrc \d y-coordinate of source upper-left corner
	// dwRop \d
// ----------------------------------------------------------------------
// Line and Curve methods \d
// ----------------------------------------------------------------------

- (void) Arc: (int) nLeftRect: (int) nTopRect: (int) nRightRect: (int) nBottomRect: (int) nXStartArc: (int) nYStartArc: (int) nXEndArc: (int) nYEndArc;
// The Arc method draws an elliptical arc.
// The arc is drawn using the current pen; it is not filled.
// The current position is neither used nor updated by Arc.
// Windows 95/98: The drawing direction is always counterclockwise.
// Windows NT/2000: Use the GetArcDirection: and SetArcDirection: methods
// to get and set the current drawing direction for a device
// context. The default drawing direction is counterclockwise.
// nLeftRect \d x-coord of rectangle's upper-left corner
// nTopRect \d y-coord of rectangle's upper-left corner
// nRightRect \d x-coord of rectangle's lower-right corner
// nBottomRect \d y-coord of rectangle's lower-right corner
// nXStartArc \d x-coord of first radial ending point
// nYStartArc \d y-coord of first radial ending point
// nXEndArc \d x-coord of second radial ending point
// nYEndArc \d y-coord of second radial ending point
@end

#import "Colors.h"

@interface WinDC : gdiDC
{
	@private
	HDC hDC;    // Handle to the device context
				// I can't get rid of it since some old applications
				// are accesing this ivar like this: dc.hDC
}
- (void) PutHandle: (HDC) h;
- (void) LineColor: (ColorObject*) c;
- (void) BrushColor: (ColorObject*) c;
- (void) SetPixel: (int) x: (int) y: (COLORREF) c;
- (void) FillRect: (RECT*) r: (HBRUSH) hb;
	// The FillRect method fills a rectangle by using the specified brush.
	// This method includes the left and top borders, but excludes the right
	// and bottom borders of the rectangle.
	// Note: \i hBrush \d can be a valid brush handle or the address of a GdiBrush class !
- (void) FillArea: (RECT*) r: (ColorObject*) c;
- (void) FrameRect: (RECT*) r: (HBRUSH) hb;
	// The FrameRect method draws a border around the specified rectangle
	// by using the specified brush. The width and height of the border are
	// always one logical unit.
	// Note: \i hBrush \d can be a valid brush handle or the address of a GdiBrush class !
- (void) BitmapBlt: (POINT*) nDest: (SIZE*) s: (HBITMAP) hbmp;
- (void) Circle: (int) x: (int) y: (int) radius;
@end

#endif DC_H */

/*
*
* #include "../Includes/Macros.h"

#include "DC.h"

#define WINERROR(X, S) { if (!(X)) { MYMESSAGE(S, "WinError") } }
// #define WINERROR(X, S) { if (!(X)) { DWORD err = GetLastError(); printf("%s: ERROR # %ld !!\n\n", S, err); system("PAUSE"); } }

gdiObject::gdiObject()
{
	hObject = 0;
}
gdiObject::~gdiObject()
{
}

HGDIOBJ gdiObject::GetHandle()
{
	return hObject;
}

void gdiObject::SetHandle(HGDIOBJ h)
{
	this->Destroy();
	hObject = h;
}

DWORD gdiObject::GetType() { return GetObjectType(hObject); }

BOOL gdiObject::destroyable()
{
	DWORD t = this->GetType();
	return ((t == OBJ_PEN) || (t == OBJ_EXTPEN) || (t == OBJ_BRUSH) || (t == OBJ_FONT) || (t == OBJ_BITMAP) || (t == OBJ_REGION) || (t == OBJ_PAL));
}

void gdiObject::Destroy()
{
	if (this->destroyable()) WINERROR(DeleteObject(hObject), "DeleteObject");
	hObject = 0;
}

HGDIOBJ gdiDC::SelectObject(HGDIOBJ h) { return ::SelectObject((HDC) hObject, h); }
HGDIOBJ gdiDC::GetStockObject(int f) { return ::GetStockObject(f); }
HGDIOBJ gdiDC::SelectStockObject(int f) { return this->SelectObject(this->GetStockObject(f)); }
int gdiDC::SetBackgroundMode(int m) { return SetBkMode((HDC) hObject, m); }
COLORREF gdiDC::SetTextColor(COLORREF c) { return ::SetTextColor((HDC) hObject, c); }
COLORREF gdiDC::SetBackgroundColor(COLORREF c) { return ::SetBkColor((HDC) hObject, c); }
int gdiDC::SetROP(int m) { return SetROP2((HDC) hObject, m); }
void gdiDC::InvertRect(int x1, int y1, int x2, int y2)
	{
		RECT r = { x1, y1, x2, y2 };
		::InvertRect((HDC) hObject, &r);
	}
HDC gdiDC::CreateCompatibleDC() { return ::CreateCompatibleDC((HDC) hObject); }
HBITMAP gdiDC::CreateCompatibleBitmap(SIZE* s) { return ::CreateCompatibleBitmap((HDC) hObject, s->cx, s->cy); }
void gdiDC::LineTo(int nXEnd, int nYEnd)
	{
		//assert(nXEnd >= 0);
		//assert(nYEnd >= 0);
		WINERROR(::LineTo((HDC) hObject, nXEnd, nYEnd), "LineTo");
	}
void gdiDC::MoveTo(int x, int y)
	{
		WINERROR(MoveToEx((HDC) hObject, x, y, 0), "MoveToEx");
	}
void gdiDC::GetTextExtent(const char* c, SIZE* s)
	{
		WINERROR(GetTextExtentPoint32((HDC) hObject, c, strlen(c), s), "GetTextExtentPoint32");
	}
void gdiDC::TextOut(int x, int y, const char* c) { WINERROR(::TextOut((HDC) hObject, x, y, c, strlen(c)), "TextOut"); }
void gdiDC::DrawText(const char* c, RECT* r, int format)
	{
		WINERROR(::DrawText((HDC) hObject, c, strlen(c), r, format), "DrawText");
	}
void gdiDC::BitBlt(POINT* nDest, SIZE* s, HDC src, POINT* nSrc, DWORD Rop)
	{
		assert(hObject);
		WINERROR(::BitBlt((HDC)hObject, nDest->x, nDest->y, s->cx, s->cy, src, nSrc->x, nSrc->y, Rop), "BitBlt [gdiDC]");
	}
void gdiDC::Arc(int nLeftRect, int nTopRect, int nRightRect, int nBottomRect, int nXStartArc, int nYStartArc, int nXEndArc, int nYEndArc)
	{
		WINERROR(::Arc((HDC)hObject, nLeftRect, nTopRect, nRightRect, nBottomRect, nXStartArc, nYStartArc, nXEndArc, nYEndArc), "Arc");
	}

void WinDC::PutHandle(HDC h)
	{
		hDC = h;
		hObject = (HGDIOBJ) h;
		///printf("h=%d\n", (int) hObject);
	}
void WinDC::LineColor(ColorObject* c)
	{
		HPEN p = c->Pen();
		this->SelectObject(p);
	}
void WinDC::BrushColor(ColorObject* c)
	{
		HBRUSH b = c->Brush();
		this->SelectObject(b);
	}
void WinDC::SetPixel(int x, int y, COLORREF c)
	{
		::SetPixel((HDC) hObject, x, y, c);
	}
void WinDC::FillRect(RECT* r, HBRUSH hb)
	{
		assert(hObject);
		assert(hb);
		WINERROR(::FillRect((HDC) hObject, r, hb), "FillRect");
	}
void WinDC::FillArea(RECT* r, ColorObject* c)
	{
		this->FillRect(r, c->Brush());
	}
void WinDC::FrameRect(RECT* r, HBRUSH hb)
	{
		WINERROR(::FrameRect((HDC) hObject, r, hb), "WINERROR: FrameRect");
	}
void WinDC::BitmapBlt(POINT* nDest, SIZE* s, HBITMAP hbmp)
	{
	   HDC hMem = ::CreateCompatibleDC((HDC) hObject);
	   ::SelectObject(hMem, hbmp);
	   WINERROR(::BitBlt((HDC) hObject, nDest->x, nDest->y, s->cx, s->cy, hMem, 0, 0, SRCCOPY), "BitBlt");
	   DeleteDC(hMem);
	}
void WinDC::Circle(int x, int y, int radius)
	{
		this->Arc(x - radius, y - radius, x + radius, y + radius, 0, 0, 0, 0);
	}


*/

/*

// Zeichenfenster.m

#include "Zeichenfenster.h"
#include "../../C-Includes/Macros.h"

#undef ZEICHENFENSTERLOG

@implementation Leinwand : Colorierer
- (id) init: (HDC) dc
	{
		///if (!(self = [super init])) return nil;
		[self obj_create: &MeinDC: "WinDC"];
		[self obj_create: &MeineGrenzen: "Viereck"];
		[MeinDC init];
		[MeinDC PutHandle: dc];
		///self->vga_bitmap = 0;
		return self;
	};
///- (void) Maus_fangen { SetCapture(hWnd); };
///- (void) Maus_loslassen { ReleaseCapture(); };
- (HDC) MeinDC { return [MeinDC GetHandle]; };
- (void) neue_Grenzen: (RECT*) r0 { assert(MeineGrenzen); [MeineGrenzen SetRect: r0]; };
///- (void) On_Init { [super On_Init]; };
- (WinDC*) DerDC { return MeinDC; };
- (RECT*) ermittle_Grenzen { return [MeineGrenzen GetRect]; };
- (BOOL) innerhalb: (int) x: (int) y { return [MeineGrenzen innerhalb: x: y]; };
@end

int DLLIMPORT Leinwandtest(HDC dc)
{
	Class class = (Class) objc_getClass("WinDC");
	WinDC* MeinDC = (id) class_createInstance(class, 0);
	[MeinDC PutHandle: dc];
	[MeinDC Circle: 100: 100: 100];
	[MeinDC InvertRect: 0: 0: 100: 100];
	return -1;
};

#define WINERROR(X, S) { if (!(X)) { DWORD err = GetLastError(); printf("%s: ERROR # %ld !!\n\n", S, err); system("PAUSE"); } }

@implementation Zeichenfenster : Child_Window
- (id) init
	{
		if (!(self = [super init])) return nil;
		Class class = (Class) objc_getClass("WinDC");
		MeinDC = (id) class_createInstance(class, 0);
		[MeinDC init];
		self->vga_bitmap = 0;
		return self;
	};
- (HDC) MeinDC { return [MeinDC GetHandle]; };
- (void) Maus_fangen { SetCapture(hWnd); };
- (void) Maus_loslassen { ReleaseCapture(); };
- (void) On_Init { [super On_Init]; };
- (void) On_Done
	{
		if ([MeinDC GetHandle])
		{
			DeleteDC([MeinDC GetHandle]);
		}
		WINERROR(DeleteObject(vga_bitmap), "DeleteObject");
		vga_bitmap = 0;
		[super On_Done];
	};
- (int) Y_Offset { return 0; };
- (void) On_Paint
	{
		POINT nullp; nullp.x = nullp.y = 0;
		POINT vp; vp.x = 0; vp.y = [self Y_Offset];
		SIZE s; [self GetSize: &s];
		#ifdef ZEICHENFENSTERLOG
		printf("On Paint fuer Handle %d auf DC %d (w:%d h:%d)\n", (int) hWnd, (int) [MeinDC GetHandle], (int) s.cx, (int) s.cy);
		#endif
		assert([dc GetHandle]);
		[dc BitBlt: &nullp: &s: [MeinDC GetHandle]: &vp: SRCCOPY];
	};
- (int) wm_create: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l
	{
		assert(vga_bitmap == 0);
		HDC hh = [self GetDC];
		assert(dc);
		assert(hh);
		[dc PutHandle: hh];
		//printf("h=%d\n", (int) [dc GetHandle]);
		assert([dc GetHandle]);
		HDC hdc = CreateCompatibleDC(0);
		assert(hdc);
		[MeinDC PutHandle: hdc];
		SIZE s; [self MaxSize: &s];
		assert(s.cx > 10);
		assert(s.cy > 10);
		#ifdef ZEICHENFENSTERLOG
		printf("\nWM_CREATE mit w=%d: h=%d\n", (int) s.cx, (int) s.cy);
		#endif
		vga_bitmap = [dc CreateCompatibleBitmap: &s];
		WINERROR(vga_bitmap, "vga_bitmap");
		assert(vga_bitmap);
		[MeinDC SelectObject: vga_bitmap];
		[MeinDC SelectStockObject: OEM_FIXED_FONT];
		[MeinDC SelectStockObject: WHITE_PEN];
		[MeinDC SetBackgroundColor: 0];
		[MeinDC SetBackgroundMode: TRANSPARENT];
		assert([dc GetHandle]);
		[self ReleaseDC: [dc GetHandle]];
		return 0;
	};
@end
/*
@implementation Zeichenfenster : Zeichenbasis
- (void) On_Paint
	{
		// #ifdef ZEICHENFENSTERLOG
		// printf("On Paint fuer Handle %d auf DC %d\n", (int) hWnd, (int) [MeinDC GetHandle]);
		// #endif
		POINT nullp; nullp.x = nullp.y = 0;
		WINSIZE s; [self GetSize: &s];
		assert([dc GetHandle]);
		[dc BitBlt: &nullp: &s: [MeinDC GetHandle]: &nullp: SRCCOPY];
	};
- (int) wm_create: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l
	{
		assert(vga_bitmap == 0);
		[dc PutHandle: [self GetDC]];
		HDC hdc = CreateCompatibleDC(0);
		assert(hdc);
		[MeinDC PutHandle: hdc];
		WINSIZE s; [self MaxSize: &s];
		assert(s.w > 10);
		assert(s.h > 10);
		#ifdef ZEICHENFENSTERLOG
		printf("WM_CREATE mit w=%d: h=%d\n", s.w, s.h);
		#endif
		vga_bitmap = [dc CreateCompatibleBitmap: &s];
		[MeinDC SelectObject: vga_bitmap];
		[MeinDC SelectStockObject: OEM_FIXED_FONT];
		[MeinDC SelectStockObject: WHITE_PEN];
		[MeinDC SetBackgroundColor: 0];
		[MeinDC SetBackgroundMode: TRANSPARENT];
		[self ReleaseDC: [dc GetHandle]];
		return 0;
	};
@end
*/























