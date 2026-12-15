#pragma once

#include <windows.h>

#include "GUI.h"

class Generic_Window
{
public:
    HWND hWnd;

    void DestroyWindow();
    // Destroy the window. The handle is always zero after executing this method. In a
    // multi-tasking application this method causes an error if executed by a task that
    // didn't create the window.

    void Close();

    void Paint();
    // Force window repaint. A WM_PAINT message is posted to the message queue
    
    void Show(int);
    // The ShowWindow function sets the specified window's show state. \n
    // Possible values for state are:
    // SW_FORCEMINIMIZE   | Windows 2000: Minimizes a window, even if the thread that owns the window is hung. This flag should only be used when minimizing windows from a different thread. |
    // SW_HIDE            | Hides the window and activates another window. |
    // SW_MAXIMIZE        | Maximizes the specified window. |
    // SW_MINIMIZE        | Minimizes the specified window and activates the next top-level window in the Z order. |
    // SW_RESTORE         | Activates and displays the window. If the window is minimized or maximized, the system restores it to its original size and position. An application should specify this flag when restoring a minimized window. |
    // SW_SHOW            | Activates the window and displays it in its current size and position.  |
    // SW_SHOWDEFAULT     | Sets the show state based on the SW_ value specified in the STARTUPINFO structure passed to the CreateProcess function by the program that started the application. |
    // SW_SHOWMAXIMIZED   | Activates the window and displays it as a maximized window. |
    // SW_SHOWMINIMIZED   | Activates the window and displays it as a minimized window. |
    // SW_SHOWMINNOACTIVE | Displays the window as a minimized window. This value is similar to SW_SHOWMINIMIZED, except the window is not activated. |
    // SW_SHOWNA          | Displays the window in its current size and position. This value is similar to SW_SHOW, except the window is not activated. |
    // SW_SHOWNOACTIVATE  | Displays a window in its most recent size and position. This value is similar to SW_SHOWNORMAL, except the window is not actived. |
    // SW_SHOWNORMAL      | Activates and displays a window. If the window is minimized or maximized, the system restores it to its original size and position. An application should specify this flag when displaying the window for the first time. |
    // If the window belongs to a different task or application the WM_SHOW is posted to the
    // the message queue to prevent the current task hanging. If the window belongs to the
    // current task the message is sent.

    void Update();
    void Move(int, int, int, int);
};

/*

// Window.m

#include "Window.h"
#include "Windowsx.h"
#include "../../C-Includes/Maxmin.h"
#include "../../C-Includes/Macros.h"

#define WLOG

#define WINERROR(X, S) { if (!(X)) { DWORD err = GetLastError(); printf("%s: ERROR # %ld !!\n\n", S, err); } }

*/

static void screen_size(int* w, int* h) // get windows screen size
{
    *w = GetSystemMetrics(SM_CXSCREEN); // screen width
    *h = GetSystemMetrics(SM_CYSCREEN); // screen height
};

static LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

static int ClassNameID = 0;

class Window : public Generic_Window
{

protected:
    HMENU 	 CurrentPopup;          // current right mouse popup menu
    HMENU 	 CurrentMenu;           // current menubar
    int 	 Width = 200;           // current width of client area
    int 	 Height = 200;          // current height of client area
    POINT 	 Origin = { 800, 400 };
    bool 	 cursor_on;
    bool 	 have_focus;
    bool 	 tracking;
    bool 	 clicking;
    WCHAR*	 WindowClassName = new WCHAR[128];
    WNDCLASS wndcl;
    POINT    letzte_Mausposition;
    SIZE     Mausdifferenz;

public:
    int wm_create(HWND, UINT, WPARAM, LPARAM);
    int wm_size(HWND, UINT, WPARAM, LPARAM);
    int wm_getminmaxinfo(HWND, UINT, WPARAM, LPARAM);
    int wm_move(HWND, UINT, WPARAM, LPARAM);
    int wm_close(HWND, UINT, WPARAM, LPARAM);
    int wm_destroy(HWND, UINT, WPARAM, LPARAM);
    int wm_erasebkgnd(HWND, UINT, WPARAM, LPARAM);
    int wm_keydown(HWND, UINT, WPARAM, LPARAM);
    int wm_keyup(HWND, UINT, WPARAM, LPARAM);
    int wm_timer(HWND, UINT, WPARAM, LPARAM);
    int wm_notify(HWND, UINT, WPARAM, LPARAM);
    int wm_command(HWND, UINT, WPARAM, LPARAM);
    int wm_lbuttondown(HWND, UINT, WPARAM, LPARAM);
    int wm_rbuttondown(HWND, UINT, WPARAM, LPARAM);
    int wm_lbuttonup(HWND, UINT, WPARAM, LPARAM);
    int wm_mousemove(HWND, UINT, WPARAM, LPARAM);
    int wm_mousewheel(HWND, UINT, WPARAM, LPARAM);

    int wm_hscroll(HWND, UINT, WPARAM, LPARAM);
    int wm_vscroll(HWND, UINT, WPARAM, LPARAM);

    virtual int wm_paint(HWND, UINT, WPARAM, LPARAM);
    // Check if the window has an update region.
    // If not don't call On_Paint:


    // -----------------------------------------------------------------
    // Window sizing
    // -----------------------------------------------------------------

    void GetSize(SIZE* s);
    // Get the size (width and height) of the window.
    void SetSize(SIZE* s);
    // Set the size of the window.
    // ** Note: The window itself will not be resized.
    int GetWidth();
    // Get the width of the window.
    int GetHeight();
    // Get the height of the window

    virtual void default_class_name()
    {
        swprintf_s(WindowClassName, 128, L"Kroetenweide%d", ClassNameID++);
    };

    virtual int WndClassStyle();
    // User windows should override the WndClassStyle: method to
    // set the style member of the the WNDCLASS structure associated with the window.
    // Default style is CS_DBLCLKS, CS_HREDRAW and CS_VREDRAW.
    // To prevent flicker on sizing of the window your method should return CS_DBLCLKS
    // only.

    bool register_the_class();
    // Register the window class.

    void SetOrigin(int, int);
    // To set the upper left corner of the window when it's created
    // call the SetOrigin: method before you create the window.

    virtual int WindowStyle();
    // User windows should override the WindowStyle: method to
    // set the window style. Default is WS_OVERLAPPEDWINDOW.

    virtual int ExWindowStyle();
    // User windows should override the ExWindowStyle: method to
    // set the extended window style. Default is NULL.

    virtual const WCHAR* WindowTitle();
    // User windows should override the WindowTitle: method to
    // set the window caption. Default is "Window".

    virtual void MinSize(SIZE* s);
    // To change the minimum window size, override the MinSize: method. Default is 10 by 10.
    virtual void MaxSize(SIZE* s);
    // To change the maximum window size, override the MaxSize: method. Default is 8192 by 8192.

    virtual void StartSize(SIZE* s);
    // To change the size of the window when it's created, override the StartSize: method
    // or call the SetSize: method before you create the window.

    virtual void StartPos(POINT* p);
    // User windows should override the StartPos: method to set
    // the upper left corner of the window when it's created.

    virtual void On_Size() {};
    // User windows should override the On_Size: method. When this method is
    // called, the variables Width and Height will have already been set. \n
    // Default does nothing

    virtual void On_Init();
    // Thing's to do during creation of the window.
    // Default does nothing.

    virtual void On_Done() {};
    // Thing's to do when the window will be destroyed. Default does nothing.

    virtual int On_EraseBackground(HWND, UINT, WPARAM, LPARAM);
    // User windows should override the On_EraseBackground: method to handle
    // WM_ERASEBKGND messages. \n
    // Default does nothing.

	virtual void On_Paint(HDC) {};
	// User windows should override the On_Paint: method to handle WM_PAINT messages. \n
	// Before this method is called BeginPaint will be called so that the PAINTSTRUCT
	// (&PS ivar) and the window device context (DC ivar) are initialized. \n
	// Check ps_fErase in your method to see if the background of the window should
	// be drawn and use ps_left, ps_top, ps_right and ps_bottom to see which part of
	// the window should be painted. \n
	// Default does nothing.

    virtual void OnLeftDown() {};
    virtual void OnLeftUp() {};
    virtual void OnMousemove() {};
    virtual void OnHover(int, int) {};
    virtual void OnWheel(float) {};

    virtual int DefWindowProc(HWND, UINT, WPARAM, LPARAM);
    // Call the DefaultWindowProc for the window.

    void SetPopupBar(HMENU h);
    void TrackPopup();

    virtual void OnRightDown() { TrackPopup(); };
};

/*

#ifndef WINDOW_H
#define WINDOW_H

#include <stdio.h>
#include <windows.h>

#include "Generic.h"
#include "Viereck.h"
#include "../../C-Includes/Maxmin.h"

void screen_size(int* w, int* h); // get windows screen size

LRESULT CALLBACK WindowProcedure(HWND, UINT, WPARAM, LPARAM);

@interface Window : Generic_Window
{
    @protected
    Window* Parent;  		// object address of the parent window
                            // Note: this ivar was moved here from the child-window class some
                            // time ago. Altough it's not realy needed in the window class I
                            // left it here in order not to break too much code (Sonntag, Juni 04 2006 dbu).
    HWND hWndParent;
    // int mydialoglink
    Viereck* WinRect;
    WinDC* dc;
    // The window's device context.
    // It will be valid only when handling the WM_PAINT message
    // (see On_Paint: method)
}
- (id) init;


// -----------------------------------------------------------------
// Window creation
// -----------------------------------------------------------------

- (BOOL) WindowHasMenu;
    // Flag is true if the window has a menu. Override this method if your window has a
    // menu. Default is false.
- (HICON) DefaultIcon;
    // User windows should override the WindowStyle: method to
    // set the default icon handle for window. Default is the W32F icon.
- (LPSTR) DefaultCursor;
    // User windows should override the DefaultCursor: method to
    // set the default cursor for window. Default is IDC_ARROW.
- (HWND) GetParentWindow;
    // Get the handle of the owner window (0 if no parent).
- (void) default_window_class;
    // Fill in the defaults for the window class.
- (void) default_class_name;
    // The a default window class name for this window. Every window
    // will become it's own class name and it's own window class.
    // Note: If the window class name is set with SetClassName: before
    // the Start: method is called no default class name will be set.
- (BOOL) register_frame_window;
    // Init the window class and register it.
- (HWND) create_frame_window;
    // void SetClassLong(int longval, int offset);
    // int GetClassLong(int offset);
//- (int) am_Anfang_sichtbar;
- (void) Start;
    // Create the window.
    // Before the window is created a default window class name for this window will
    // be set. Every window will become it's own class name and it's own window class.
    // Note: If the window class name is set with SetClassName: before the Start: method
    // is called no default class name will be set.
    // The default window class is appropriate for frame windows. Child
    // windows will define their own window class. \n
    // The default window class has the following properties: \n
    // Style: CS_DBLCLKS, CS_HREDRAW and CS_VREDRAW \n
    // White background
    // Application icon
- (void) Start: (Window*) p;


// -----------------------------------------------------------------
// Painting
// -----------------------------------------------------------------

// -----------------------------------------------------------------
// Menu support
// -----------------------------------------------------------------

- (void) TrackPopup;
- (void) SetMenuBar: (HMENU) h;

// -----------------------------------------------------------------
// Keyboard and mouse handling
// -----------------------------------------------------------------

-(int)OnKeyDown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)OnKeyUp: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;

-(int)OnWmCommand: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;


// -----------------------------------------------------------------
// Message handling
// -----------------------------------------------------------------



// -----------------------------------------------------------------
// everything else...
// -----------------------------------------------------------------

-(void)GetDeskTopSize: (SIZE*)s;
// Retrieves the size (width and height) of the work area on the primary
// display monitor. The work area is the portion of the screen not obscured
// by the system taskbar or by application desktop toolbars. \n
// Width and height are expressed in virtual screen coordinates.

-(void)GetPositionParent: (POINT*)p : (SIZE*)s;


#endif // WINDOW_H

*/

class Child_Window : public Window
{
protected:
    HMENU ID = 0;
    HWND hwndp = 0;

public:
    Child_Window();

    bool register_child_window();
    // Register the window class for this child window.

    HWND create_child_window(HWND);
    // Create this child window.

    void StarteMitHandle(HWND);

    virtual int WindowStyle() override;
    // User windows should override the WindowStyle: method to
    // set the window style. Default is WS_CHILD and WS_VISIBLE.	
};

/*
#ifndef CHILD_WINDOW_H
#define CHILD_WINDOW_H

#include "Window.h"

@interface Child_Window : Window
// Child-Window is the base class for all child windows.
// The windows has a parent, which is the object address,
// not the window handle. This allows the child to send
// messages to its parent.
{
    @private
    int ID; // id for this child window
}
- (id)init;
-(void)SetID: (int)i;
-(void)Start: (Window*)p;
// Create this child window. Parent is the object address of the
// parent window.
-(void)StarteMitHandle: (HWND)h;
-(HWND)GetParentWindow;
// Get the parent window handle for this child window.
// If this window has no parent the window of the console is used as the parent.
// If no console is pressent the parent handle will be NULL.
@end

#endif // CHILD_WINDOW_H

*/

/*

#ifndef ZEICHENFENSTER_H
#define ZEICHENFENSTER_H

#include "Generic.h"
#include "Dc.h"
#include "Viereck.h"

@interface Leinwand : Colorierer
    {
        WinDC* MeinDC;
        Viereck* MeineGrenzen;
        ///HGDIOBJ vga_bitmap;
    }
- (id) init: (HDC) dc;
- (HDC) MeinDC;
- (void) neue_Grenzen: (RECT*) r0;
- (WinDC*) DerDC;
- (RECT*) ermittle_Grenzen;
- (BOOL) innerhalb: (int) x: (int) y;
@end

#include "Child-Window.h"

@interface Zeichenfenster : Child_Window
    {
        WinDC* MeinDC;
        HGDIOBJ vga_bitmap;
    }
- (id) init;
- (HDC) MeinDC;
- (void) Maus_fangen;
- (void) Maus_loslassen;
- (void) On_Init;
- (void) On_Done;
- (void) On_Paint;
- (int) wm_create: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l;
- (int) Y_Offset;
@end

/*
@interface Zeichenfenster : Zeichenbasis
- (void) On_Paint;
- (int) wm_create: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l;
@end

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

    / Display.cpp /

#include "assert.h"
#include "windows.h"

#include "Display.h"
#include "../Includes/Macros.h"

Display::Display()
{
	MeineGrenzen		 = new Viereck();
	MeineZeichenflaeche	 = new Viereck();

	vga_bitmap = NULL;
	memDC = NULL;

	Hintergrund = new ColorObject(SCHWARZ);
	Fuellung = new ColorObject(FUELLFARBE1);
	Linien = new ColorObject(GRAU);
	Text = new ColorObject(WEISS);

	Tiptext = NULL;

	nicht_mehr_aktuell = TRUE;
}

Display::~Display()
{
	// Clean up resources

	if (memDC)		ReleaseDC(NULL, memDC);
	if (vga_bitmap) DeleteObject(vga_bitmap);

	delete MeineGrenzen;
	delete MeineZeichenflaeche;

	delete Hintergrund;
	delete Fuellung;
	delete Linien;
	delete Text;
}

void Display::neue_Grenzen(RECT* r0)
{
	if (!MeineGrenzen)
	{
		return;
	}
	MeineGrenzen->SetRect(r0);

	assert(vga_bitmap == NULL);

	HDC hdcScreen = GetDC(NULL);
	memDC = CreateCompatibleDC(hdcScreen);

	SIZE s;
	s.cx = MeineGrenzen->Width();
	s.cy = MeineGrenzen->Height();

	assert(s.cx > 0);

	RECT r0z = { 0, 0, s.cx, s.cy };
	MeineZeichenflaeche->SetRect(&r0z);

	// Create a compatible bitmap with passenden dimensions 
	vga_bitmap = CreateCompatibleBitmap(hdcScreen, s.cx, s.cy);

	/
	if (vga_bitmap) {
		// Successfully created the bitmap
		MessageBoxA(NULL, "Bitmap created successfully!", "Success", MB_OK);

		// Clean up resources
		// DeleteObject(hBitmap);
	}
	else {
		// Failed to create the bitmap
		MessageBoxA(NULL, "Failed to create bitmap.", "Error", MB_OK);
	}
	/

	::SelectObject(memDC, vga_bitmap);
	::SelectObject(memDC, GetStockObject(OEM_FIXED_FONT));
	::SelectObject(memDC, GetStockObject(WHITE_PEN));
	// ::SetBkColor(memDC, 0);
	// ::SetBkMode(memDC, TRANSPARENT);

	ReleaseDC(NULL, hdcScreen);
}

RECT* Display::ermittle_Grenzen() { return MeineGrenzen->GetRect(); }
BOOL Display::innerhalb(int x, int y) { return MeineGrenzen->innerhalb(x, y); }

void Display::uebertragen(HDC dc)
{ 
	POINT vp; 
	vp.x = MeineGrenzen->Left();
	vp.y = MeineGrenzen->Top();;

	SIZE s;
	s.cx = MeineGrenzen->Width();
	s.cy = MeineGrenzen->Height();

	#ifdef ZEICHENFENSTERLOG
	printf("On Paint fuer Handle %d auf DC %d (w:%d h:%d)\n", (int)hWnd, (int)[MeinDC GetHandle], (int)s.cx, (int)s.cy);
	#endif

	::BitBlt(dc, vp.x, vp.y, s.cx, s.cy, memDC, 0, 0, SRCCOPY);

	nicht_mehr_aktuell = FALSE;
}

void Display::invalidieren(HWND hWnd)
{
	::InvalidateRect(hWnd, this->ermittle_Grenzen(), FALSE);
	nicht_mehr_aktuell = TRUE;
}
void Display::zeichneBitmap(HDC dc, POINT& Dest, SIZE& s, HBITMAP hbmp)
{
	if (hbmp)
	{
		HDC hMem = ::CreateCompatibleDC(dc);
		::SelectObject(hMem, hbmp);

		BITMAP bmp;
		if (GetObject(hbmp, sizeof(BITMAP), &bmp))
		{
			s.cx = bmp.bmWidth;
			s.cy = bmp.bmHeight;
		}
		::BitBlt(dc, Dest.x, Dest.y, s.cx, s.cy, hMem, 0, 0, SRCCOPY);
		DeleteDC(hMem);
	}
};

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

class Zeichenfenster : public Child_Window
{ 
protected:
	HGDIOBJ vga_bitmap = NULL;
	HDC memDC = NULL;

public:
	virtual void On_Init() override;
	virtual void On_Paint(HDC) override;
};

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

	void Display::neue_Grenzen(RECT* r0)
{
	if (!MeineGrenzen)
	{
		return;
	}
	MeineGrenzen->SetRect(r0);

	assert(vga_bitmap == NULL);

	HDC hdcScreen = GetDC(NULL);
	memDC = CreateCompatibleDC(hdcScreen);

	SIZE s;
	s.cx = MeineGrenzen->Width();
	s.cy = MeineGrenzen->Height();

	assert(s.cx > 0);

	RECT r0z = { 0, 0, s.cx, s.cy };
	MeineZeichenflaeche->SetRect(&r0z);

	// Create a compatible bitmap with passenden dimensions
	vga_bitmap = CreateCompatibleBitmap(hdcScreen, s.cx, s.cy);

	/
	if (vga_bitmap) {
		// Successfully created the bitmap
		MessageBoxA(NULL, "Bitmap created successfully!", "Success", MB_OK);

		// Clean up resources
		// DeleteObject(hBitmap);
	}
	else {
		// Failed to create the bitmap
		MessageBoxA(NULL, "Failed to create bitmap.", "Error", MB_OK);
	}
	/
	::SelectObject(memDC, vga_bitmap);
::SelectObject(memDC, GetStockObject(OEM_FIXED_FONT));
::SelectObject(memDC, GetStockObject(WHITE_PEN));
// ::SetBkColor(memDC, 0);
// ::SetBkMode(memDC, TRANSPARENT);

ReleaseDC(NULL, hdcScreen);
}


@end

Display::Display()
{
	MeineGrenzen		 = new Viereck();
	MeineZeichenflaeche	 = new Viereck();

	vga_bitmap = NULL;
	memDC = NULL;

	Hintergrund = new ColorObject(SCHWARZ);
	Fuellung = new ColorObject(FUELLFARBE1);
	Linien = new ColorObject(GRAU);
	Text = new ColorObject(WEISS);

	Tiptext = NULL;

	nicht_mehr_aktuell = TRUE;
}

Display::~Display()
{
	// Clean up resources

	if (memDC)		ReleaseDC(NULL, memDC);
	if (vga_bitmap) DeleteObject(vga_bitmap);

	delete MeineGrenzen;
	delete MeineZeichenflaeche;

	delete Hintergrund;
	delete Fuellung;
	delete Linien;
	delete Text;
}



RECT* Display::ermittle_Grenzen() { return MeineGrenzen->GetRect(); }
BOOL Display::innerhalb(int x, int y) { return MeineGrenzen->innerhalb(x, y); }

void Display::uebertragen(HDC dc)
{
	POINT vp;
	vp.x = MeineGrenzen->Left();
	vp.y = MeineGrenzen->Top();;

	SIZE s;
	s.cx = MeineGrenzen->Width();
	s.cy = MeineGrenzen->Height();

#ifdef ZEICHENFENSTERLOG
	printf("On Paint fuer Handle %d auf DC %d (w:%d h:%d)\n", (int)hWnd, (int)[MeinDC GetHandle], (int)s.cx, (int)s.cy);
#endif

	::BitBlt(dc, vp.x, vp.y, s.cx, s.cy, memDC, 0, 0, SRCCOPY);

	nicht_mehr_aktuell = FALSE;
}

void Display::invalidieren(HWND hWnd)
{
	::InvalidateRect(hWnd, this->ermittle_Grenzen(), FALSE);
	nicht_mehr_aktuell = TRUE;
}
void Display::zeichneBitmap(HDC dc, POINT& Dest, SIZE& s, HBITMAP hbmp)
{
	if (hbmp)
	{
		HDC hMem = ::CreateCompatibleDC(dc);
		::SelectObject(hMem, hbmp);

		BITMAP bmp;
		if (GetObject(hbmp, sizeof(BITMAP), &bmp))
		{
			s.cx = bmp.bmWidth;
			s.cy = bmp.bmHeight;
		}
		::BitBlt(dc, Dest.x, Dest.y, s.cx, s.cy, hMem, 0, 0, SRCCOPY);
		DeleteDC(hMem);
	}
};

*/

class Rahmenfenster : public Zeichenfenster
{
public:
	virtual int WindowStyle() override;
	// private:
// public:
//    int Werkzeuge_Hoehe() { return 44; };
//    POINT DisplayOrigin = { 0, 0 };
};

/*
{
    VertikalerScroller * DerVScroller;
    HorizontalerScroller* DerHScroller;
    int Werkzeuge_Hoehe;
    POINT DisplayOrigin;
    SIZE DisplaySize;
    BOOL sichtbar;
}
- (id)init;
-(void)Fensterbalken_einstellen;
-(void)On_Init;
-(void)On_Done;
-(void)RefreshAll;
-(void)setze_Startspalte: (int)x;
-(void)setze_Startzeile: (int)y;
-(int)WindowStyle;
-(int)wm_hscroll: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_vscroll: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(BOOL)ist_sichtbar;
-(void)zeigen;
-(void)verstecken;
-(int)wm_close: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_mouseactivate: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)On_EraseBackground: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)OnKeyDown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)OnKeyUp: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_keydown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_keyup: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
*/

/*
#ifndef RAHMENFENSTER_H
#define RAHMENFENSTER_H

#include "Zeichenfenster.h"
#include "Scroller.h"

@interface Rahmenfenster : Zeichenfenster
{
    VertikalerScroller * DerVScroller;
    HorizontalerScroller* DerHScroller;
    int Werkzeuge_Hoehe;
    POINT DisplayOrigin;
    SIZE DisplaySize;
    BOOL sichtbar;
}
- (id)init;
-(int)Werkzeuge_Hoehe;
-(void)Fensterbalken_einstellen;
-(void)On_Init;
-(void)On_Done;
-(void)RefreshAll;
-(void)setze_Startspalte: (int)x;
-(void)setze_Startzeile: (int)y;
-(int)WindowStyle;
-(int)wm_hscroll: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_vscroll: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(BOOL)ist_sichtbar;
-(void)zeigen;
-(void)verstecken;
-(int)wm_close: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_mouseactivate: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)On_EraseBackground: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)OnKeyDown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)OnKeyUp: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_keydown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
-(int)wm_keyup: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l;
@end

*/

/*

@interface Kinderrahmenfenster : Child_Window
{
    VertikalerScroller * DerVScroller;
    HorizontalerScroller* DerHScroller;
    int Werkzeuge_Hoehe;
    POINT DisplayOrigin;
    SIZE DisplaySize;
    BOOL sichtbar;
    void* MeinMutex;
}
- (id)init;
-(void)setze_Startspalte: (int)x;
-(void)setze_Startzeile: (int)y;
-(void)Fensterbalken_einstellen;
-(void)On_Init;
-(BOOL)ist_sichtbar;
-(void)zeigen;
-(void)verstecken;
-(void)Mutex_betreten;
-(void)Mutex_verlassen;
-(void)Maus_fangen;
-(void)Maus_loslassen;
@end
*/

class Control : public Generic_Window
{
protected:
	Window* Parent;
	const char* title;
	int ID;

public:
	Control();
	virtual int WindowStyle();
	virtual void* CreateStruct();
	// This pointer to a structure, depends on what kind of window you are
	// creating, so we just default it to NULL.
	virtual void create_control(const char* n);
	virtual void StartPos(POINT* p);
	// Get the start position of this control.
	// Override this method to change it.
	virtual void StartSize(SIZE* s);
	// Get the start size of this control.
	// Override this method to change it.
	virtual int ExWindowStyle();
	// Get the extended window style of this control
	virtual void SetID(int n);
	// Set the ID of this control. Normaly you don't need to do this, because
	// every control get's an unique ID when it's created.
	virtual int GetID();
	// Get the ID of this control
};

/*
#ifndef CONTROLS_H
#define CONTROLS_H

#include "Control.h"
#include "Window.h"

@interface ListControl : Control
- (int) WindowStyle;
- (void) Start: (Window*) p;
@end

@interface ComboControl : Control
- (int) WindowStyle;
- (void) Start: (Window*) p;
@end
*/

class ButtonControl : public Control
{
protected:
	int WindowStyle();
	void Start(Window* p);
};
	/*

@interface ButtonControl : Control
- (int) WindowStyle;
- (void) Start: (Window*) p;
@end

@interface EditControl : Control
- (int) WindowStyle;
- (void) Start: (Window*) p;
@end

@interface StaticControl : Control
- (int) WindowStyle;
- (void) Start: (Window*) p;
@end

*/
