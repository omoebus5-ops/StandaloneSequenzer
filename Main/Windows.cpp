// -----------------------------------------------------------
//
// 
//				Windows.cpp
// 
// 
// -----------------------------------------------------------

#include <stdio.h>
#include <windows.h>
#include "Windowsx.h"
#include <assert.h>

#include "Windows.h"

void Generic_Window::DestroyWindow()
{
    if (hWnd)
    {
        ::DestroyWindow(hWnd);
        hWnd = 0;
    }
}

void Generic_Window::Close() { this->DestroyWindow(); }

void Generic_Window::Paint()
{
    if (hWnd) { ::InvalidateRect(hWnd, 0, 1); }
}

void Generic_Window::Update()
{
    ::UpdateWindow(hWnd);
}

void Generic_Window::Move(int x, int y, int w, int h)
{
    if (hWnd) ::MoveWindow(hWnd, x, y, w, h, 1);
}

void Generic_Window::Show(int state)
{
    if (hWnd)
    {
        DWORD d1 = GetWindowThreadProcessId(hWnd, 0);
        DWORD d2 = GetCurrentThreadId();
        if (d1 == d2) ::ShowWindow(hWnd, state); else ::ShowWindowAsync(hWnd, state);
    }
}

static const char* int_zu_WMBotschaft(int n)
{
    switch (n)
    {
    case WM_NULL:               return "WM_NULL";
    case WM_CREATE:             return "WM_CREATE";
    case WM_MOVE:               return "WM_MOVE";
    case WM_SIZE:               return "WM_SIZE";
    case WM_RBUTTONDOWN:        return "WM_RBUTTONDOWN";
    case WM_WINDOWPOSCHANGED:   return "WM_WINDOWPOSCHANGED";
    case WM_ERASEBKGND:         return "WM_ERASEBKGND";
    case WM_WINDOWPOSCHANGING:  return "WM_WINDOWPOSCHANGING";
    case WM_PAINT:              return "WM_PAINT";
    case WM_SETFOCUS:           return "WM_SETFOCUS";
    case WM_KILLFOCUS:          return "WM_KILLFOCUS";
    case WM_NCCREATE:           return "WM_NCCREATE";
    case WM_NCCALCSIZE:         return "WM_NCCALCSIZE";
    case WM_NCDESTROY:			return "WM_NCDESTROY";
    case WM_GETMINMAXINFO:      return "WM_GETMINMAXINFO";
    case WM_SETTEXT:            return "WM_SETTEXT";
    case WM_SHOWWINDOW:         return "WM_SHOWWINDOW";
    case WM_NCPAINT:            return "WM_NCPAINT";
    case WM_MENUSELECT:         return "WM_MENUSELECT";
    case WM_ENTERMENULOOP:      return "WM_ENTERMENULOOP";
    case WM_EXITMENULOOP:       return "WM_EXITMENULOOP";
    case WM_MOUSEMOVE:          return "WM_MOUSEMOVE";
    case WM_ACTIVATEAPP:        return "WM_ACTIVATEAPP";
    case WM_GETTEXT:            return "WM_GETTEXT";
    case WM_SETCURSOR:          return "WM_SETCURSOR";
    case WM_NCHITTEST:          return "WM_NCHITTEST";
    case WM_TIMER:              return "WM_TIMER";
    case WM_SYNCPAINT:          return "WM_SYNCPAINT";
    case WM_ACTIVATE:           return "WM_ACTIVATE";
    case WM_NCMOUSEMOVE:        return "WM_NCMOUSEMOVE";
    case WM_NCACTIVATE:         return "WM_NCACTIVATE";
    case WM_KEYUP:              return "WM_KEYUP";
    case WM_KEYDOWN:            return "WM_KEYDOWN";
    case WM_CHAR:               return "WM_CHAR";
    }
    return "nicht bekannt";
};

static LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT message, WPARAM w, LPARAM l)
{
    Window* wd = nullptr;

    if (message == WM_NCCREATE)
    {
        // Extract 'this' from CREATESTRUCT and store in GWLP_USERDATA
        CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(l);
        wd = static_cast<Window*>(cs->lpCreateParams);
        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(wd));
        wd->hWnd = hWnd;
    }
    else
    {
        // Retrieve stored pointer
        wd = reinterpret_cast<Window*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    }

    if (wd)
    {
        switch (message) /* handle the messages */
        {
        case WM_CLOSE:          wd->wm_close(hWnd, message, w, l); 		    break;
        case WM_CREATE:         wd->wm_create(hWnd, message, w, l);  	    break;
        case WM_DESTROY:        wd->wm_destroy(hWnd, message, w, l);  	    break;
        case WM_PAINT:          wd->wm_paint(hWnd, message, w, l);  		break;
        case WM_ERASEBKGND:     wd->wm_erasebkgnd(hWnd, message, w, l);  	break;
        case WM_SIZE:           wd->wm_size(hWnd, message, w, l);			break;
        case WM_COMMAND:        wd->wm_command(hWnd, message, w, l);		break;
        case WM_KEYDOWN:        wd->wm_keydown(hWnd, message, w, l);		break;
        case WM_KEYUP:          wd->wm_keyup(hWnd, message, w, l);		    break;
        case WM_TIMER:          wd->wm_timer(hWnd, message, w, l);		    break;
        case WM_LBUTTONDOWN:    wd->wm_lbuttondown(hWnd, message, w, l);	break;
        case WM_LBUTTONUP:      wd->wm_lbuttonup(hWnd, message, w, l);	    break;
        case WM_RBUTTONDOWN:    wd->wm_rbuttondown(hWnd, message, w, l);	break;
        case WM_MOUSEMOVE:      wd->wm_mousemove(hWnd, message, w, l);	    break;
        case WM_MOUSEWHEEL:     wd->wm_mousewheel(hWnd, message, w, l);	    break;
        case WM_HSCROLL:        wd->wm_hscroll(hWnd, message, w, l);		break;
        case WM_VSCROLL:        wd->wm_vscroll(hWnd, message, w, l);		break;
        case WM_NOTIFY:         wd->wm_notify(hWnd, message, w, l);		    break;
        case WM_MOVE:           wd->wm_move(hWnd, message, w, l);			break;

        case WM_GETMINMAXINFO:  wd->wm_getminmaxinfo(hWnd, message, w, l);	break;

        default: /* for messages that we don't deal with */
            return DefWindowProc(hWnd, message, w, l);
        }
    }
    // Default processing if no pointer yet
    return DefWindowProc(hWnd, message, w, l);
}

void Window::On_Init() {}

int Window::wm_create(HWND, UINT, WPARAM, LPARAM)
{
    return 0;
}

int Window::wm_size(HWND h, UINT m, WPARAM w, LPARAM l)
{
    int ww = LOWORD(l);
    int hh = HIWORD(l);
    if (ww > 0 && hh > 0) { Width = ww; Height = hh; }
    this->On_Size();
    return 0;
}

int Window::wm_move(HWND h, UINT m, WPARAM w, LPARAM l)
{
    RECT r = { 0, 0, 0, 0 };
    if (::GetWindowRect(h, &r))	// adjust the window
    {
        Origin.x = r.left;
        Origin.y = r.top;
    }
    return 0;
}

int Window::wm_getminmaxinfo(HWND h, UINT m, WPARAM w, LPARAM l)
{
    MINMAXINFO* minmax = (MINMAXINFO*) l;
    SIZE ws;
    this->MaxSize(&ws);
    minmax->ptMaxSize.x = ws.cx;
    minmax->ptMaxSize.y = ws.cy;
    minmax->ptMaxTrackSize.x = ws.cx;
    minmax->ptMaxTrackSize.y = ws.cy;
    this->MinSize(&ws);
    minmax->ptMinTrackSize.x = ws.cx;
    minmax->ptMinTrackSize.y = ws.cy;
    return 0;
}

int Window::wm_close(HWND h, UINT m, WPARAM w, LPARAM l)
{
    this->Close();
    return 0;
} 

int Window::wm_destroy(HWND h, UINT m, WPARAM w, LPARAM l)
{
    this->On_Done();
    hWnd = 0;
    return this->DefWindowProc(h, m, w, l);
}

int Window::wm_erasebkgnd(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return this->On_EraseBackground(h, m, w, l);
}

int Window::wm_paint(HWND h, UINT m, WPARAM w, LPARAM l)
{
    if (GetUpdateRect(hWnd, 0, 0))
    {
        PAINTSTRUCT ps;
        HDC tempdc = BeginPaint(hWnd, &ps);
        if (!tempdc)
        {
            return 0;
        }
        // [dc SetHandle : tempdc];
        this->On_Paint(tempdc);
        EndPaint(hWnd, &ps);
        // [dc SetHandle : 0] ;
    }
    return 0;
}

int Window::wm_keydown(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return this->DefWindowProc(h, m, w, l);
}

int Window::wm_keyup(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return this->DefWindowProc(h, m, w, l);
}

int Window::wm_timer(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return this->DefWindowProc(h, m, w, l);
}

int Window::wm_lbuttondown(HWND h, UINT m, WPARAM w, LPARAM l)
{
    int mausx = GET_X_LPARAM(l);
    int mausy = GET_Y_LPARAM(l);
    letzte_Mausposition.x = mausx;
    letzte_Mausposition.y = mausy;
    Mausdifferenz.cx = 0;
    Mausdifferenz.cy = 0;
    this->OnLeftDown();
    return 0;
}

int Window::wm_rbuttondown(HWND h, UINT m, WPARAM w, LPARAM l)
{
    int mausx = GET_X_LPARAM(l);
    int mausy = GET_Y_LPARAM(l);
    letzte_Mausposition.x = mausx;
    letzte_Mausposition.y = mausy;
    this->OnRightDown();
    return 0;
}

int Window::wm_lbuttonup(HWND h, UINT m, WPARAM w, LPARAM l)
{
    this->OnLeftUp();
    letzte_Mausposition.x = letzte_Mausposition.y = 0;
    return 0;
}

int Window::wm_mousemove(HWND h, UINT m, WPARAM w, LPARAM l)
{
    int mausx = GET_X_LPARAM(l);
    int mausy = GET_Y_LPARAM(l);
    if (letzte_Mausposition.x | letzte_Mausposition.y)
    {
        Mausdifferenz.cx = mausx - letzte_Mausposition.x;
        Mausdifferenz.cy = mausy - letzte_Mausposition.y;
        letzte_Mausposition.x = mausx;
        letzte_Mausposition.y = mausy;
        this->OnMousemove();
    }
    this->OnHover(mausx, mausy);
    return 0;
}

int Window::wm_mousewheel(HWND h, UINT m, WPARAM w, LPARAM l)
{
    int mausx = GET_X_LPARAM(l);
    int mausy = GET_Y_LPARAM(l);
    letzte_Mausposition.x = mausx; // Vorsicht ! Das sind nunmehr Screenkoordinaten !
    letzte_Mausposition.y = mausy;
    float delta = GET_WHEEL_DELTA_WPARAM(w) / 120.0f;
    this->OnWheel(delta);
    letzte_Mausposition.x = letzte_Mausposition.y = 0; // Gleich wieder löschen ...
    return 0;
}

int Window::wm_hscroll(HWND h, UINT m, WPARAM w, LPARAM l) { return 0; };
int Window::wm_vscroll(HWND h, UINT m, WPARAM w, LPARAM l) { return 0; };

int Window::wm_command(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return 0;
    // return[self OnWmCommand : h: m: w: l];
}

int Window::wm_notify(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return 0;
}

void Window::GetSize(SIZE* s)   { s->cx = Width; s->cy = Height; };
void Window::SetSize(SIZE* s)   { Width = s->cx; Height = s->cy; };
int  Window::GetWidth()         { return Width; };
int  Window::GetHeight()        { return Height; };

int Window::WndClassStyle() 
{ 
    return CS_BYTEALIGNWINDOW | CS_HREDRAW | CS_VREDRAW; 
}

bool Window::register_the_class()
{
    return ::RegisterClass(&wndcl);
}

void Window::SetOrigin(int x, int y)
{
    int w, h;
    screen_size(&w, &h);
    Origin.x = maxmin(0, w - Width,     x);
    Origin.y = maxmin(0, h - Height,    y);
}

int Window::WindowStyle()   { return WS_OVERLAPPEDWINDOW; };
int Window::ExWindowStyle() { return 0; };

const WCHAR* Window::WindowTitle() { return L"Window"; };

void Window::MinSize(SIZE* s) { s->cx = 10; s->cy = 10; };
void Window::MaxSize(SIZE* s) { s->cx = 8192; s->cy = 8192; };

void Window::StartSize(SIZE* s) { s->cx = Width; s->cy = Height; };
void Window::StartPos(POINT* p) { p->x = Origin.x; p->y = Origin.y; };

int Window::On_EraseBackground(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return this->DefWindowProc(h, m, w, l);
}

int Window::DefWindowProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    return (int) ::DefWindowProc(h, m, w, l);
}

void Window::SetPopupBar(HMENU h) { CurrentPopup = h; }

void Window::TrackPopup()
{
    if (!CurrentPopup) return;

    POINT p = { 0, 0 };
    ClientToScreen(hWnd, &p);
    TrackPopupMenuEx(CurrentPopup, TPM_LEFTALIGN | TPM_RIGHTBUTTON, p.x, p.y, hWnd, NULL);
}

/*
    -(void)TrackPopup;
    {
        if (!CurrentPopup) return;
        p.x = mausx; p.y = mausy;
        ClientToScreen(hWnd, &p);
        HMENU m = GetSubMenu(CurrentPopup, 0);
    };
    -(void)SetMenuBar: (HMENU)h { CurrentMenu = h; };
    -(void)SetPopupBar: (HMENU)h { CurrentPopup = h; };
*/

/*

@implementation Window : Generic_Window
- (id)init
{
    if (!(self = [super init])) return nil;
    Origin.x = Origin.y = 100;
    cursor_on = have_focus = tracking = clicking = NO;
    CurrentPopup = 0; CurrentMenu = (HMENU)0;
    Parent = nil;
    memset(WindowClassName, 0, sizeof(WindowClassName));
    Width = 640; Height = 480;

    [self obj_create : &WinRect : "Viereck"] ;
    [self obj_create : &dc : "WinDC"] ;

    //Class class;
    // class = (Class) objc_getClass("Viereck");
    // WinRect = (id) class_createInstance(class, 0);
    // [WinRect init];

    // class = (Class) objc_getClass("WinDC");
    // dc = (id) class_createInstance(class, 0);
    // [dc init];

    hWndParent = 0;
    // mydialoglink = 0;
    return self;
};

-(BOOL)WindowHasMenu { return NO; };
-(HICON)DefaultIcon
// 101 appInst Call LoadIcon dup 0=
// if  drop 100 z" w32fConsole.dll" Call GetModuleHandle Call LoadIcon
// then ;M
{
    return 0;
};
-(LPSTR)DefaultCursor { return IDC_ARROW; };
-(HWND)GetParentWindow
{
    if (Parent) return[Parent GetHandle]; else return 0;
};
-(void)default_window_class
{
    HINSTANCE hInst = 0;
    wndcl.style = [self WndClassStyle];
    wndcl.lpfnWndProc = &WindowProcedure;
    wndcl.hInstance = hInst;
    wndcl.hIcon = [self DefaultIcon];
    wndcl.hCursor = LoadCursor(hInst, [self DefaultCursor]);
    wndcl.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndcl.lpszMenuName = 0;
    wndcl.lpszClassName = WindowClassName;
    wndcl.cbClsExtra = 0; wndcl.cbWndExtra = 4;
};
-(BOOL)register_frame_window
{
    [self default_class_name] ;
    [self default_window_class] ;
    return[self register_the_class];
};
-(HWND)create_frame_window;
{
#ifdef WLOG
    printf("Fenstergroesse adjustieren");
#endif
    // calc window rect
    SIZE ws;
    [self StartSize : &ws] ; Width = ws.cx; Height = ws.cy;
#ifdef WLOG
    printf(" ... ");
#endif
    assert(Width > 0);
    assert(Height > 0);
    [WinRect SetRect : 0 : 0 : Width : Height] ; // adjust x,y relative to 0,0
#ifdef WLOG
    printf(" ... ");
#endif
    WINERROR(AdjustWindowRectEx([WinRect GetRect], [self WindowStyle], [self WindowHasMenu], [self ExWindowStyle]), "AdjustWindowRectEx");
    // create the window
#ifdef WLOG
    printf("OK\n");
    printf("Fenster erschaffen...");
#endif
    POINT p; [self StartPos : &p] ;
#ifdef WLOG
    printf(" ... ");
#endif
    const char* wintitle = [self WindowTitle];
    assert(WinRect);
    printf(" ... ");
    HWND h = CreateWindowEx
    (
        [self ExWindowStyle],
        WindowClassName,
        wintitle,
        [self WindowStyle],
        p.x, p.y,
        [WinRect Width],
        [WinRect Height],
        [self GetParentWindow],
        CurrentMenu,
        NULL,
        (LPVOID)self
    );
    if (!h) { printf("WIN ERROR: %ld\n", GetLastError()); }
    assert(h);
    [WinRect EraseRect] ;
#ifdef WLOG
    printf("OK\n");
#endif
    return h;
};
//- (int) am_Anfang_sichtbar { return SW_SHOWNORMAL; };
-(void)Start
{
#ifdef WLOG
    printf("starte Fenster...\n");
#endif
    if (hWnd == 0)
    {
#ifdef WLOG
        printf("(WLOG) Window: registriere das Fenster...\n");
#endif
        [self register_frame_window];
#ifdef WLOG
        printf("(WLOG) Window: erzeuge das Fenster...\n");
#endif
        hWnd = [self create_frame_window];
        assert(hWnd);
#ifdef WLOG
        printf("(WLOG) Window: rufe die 'On Init'-Methode...\n");
#endif
        [self On_Init];
#ifdef WLOG
        printf("(WLOG) Window: zeige das Fenster...\n");
#endif
        [self Show : SW_SHOWNORMAL];
        [self Update] ;
#ifdef WLOG
        printf("(WLOG) Window: Fenster wurde gestartet...\n");
#endif
    }
    else
    {
        [self SetFocus] ;
    }
};
-(void)Start: (Window*)p
{
#ifdef WLOG
    printf("starte Fenster mit Parent...\n");
#endif
    Parent = p;
    [self Start] ;
};

-(void)On_Paint {};

// -----------------------------------------------------------------
// Menu support
// -----------------------------------------------------------------

-(void)TrackPopup;
{
    if (!CurrentPopup) return;
    POINT p;
    p.x = mausx; p.y = mausy;
    ClientToScreen(hWnd, &p);
    HMENU m = GetSubMenu(CurrentPopup, 0);
    TrackPopupMenu(m, TPM_LEFTALIGN | TPM_RIGHTBUTTON, p.x, p.y, 0, hWnd, 0);
};
-(void)SetMenuBar: (HMENU)h { CurrentMenu = h; };

// // -----------------------------------------------------------------
// // Cursor (caret) support
// // -----------------------------------------------------------------


-(int)OnKeyDown: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l { return[self DefWindowProc : h: m: w: l]; }
- (int)OnKeyUp : (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l { return[self DefWindowProc : h: m: w: l]; }

-(int)OnWmCommand: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
    return 0;
};

-(void)OnLeftDown {};
-(void)OnRightDown { [self TrackPopup] ; };
-(void)OnLeftUp {};
-(void)OnMove {};
-(void)OnHover: (int)x : (int)y {};
-(void)OnWheel: (float)delta {};
// -----------------------------------------------------------------
// Message handling
// -----------------------------------------------------------------

-(void)GetDeskTopSize: (SIZE*)s
{
    RECT r;
    SystemParametersInfo(SPI_GETWORKAREA, 0, &r, 0);
    s->cx = r.right - r.left;
    s->cy = r.bottom - r.top;
};
-(void)GetPositionParent: (POINT*)p : (SIZE*)s
{
    if (hWndParent > 0)
    {
        // // hWndParent dup 0>
        // // if   pad 16 erase
        // // pad swap Call GetWindowRect  ?win-error
        // // pad 2@ swap pad 8 + 2@ swap
    }
    else
    {
        p->x = 0; p->y = 0; // take the desktop when there is no parent.
        [self GetDeskTopSize : s] ;
    }
};

-(void)CenterWindow: (POINT*)p
{
};


*/

Child_Window::Child_Window()
{
	ID = 0;
}

bool Child_Window::register_child_window()
{
	this->default_class_name();
	HINSTANCE hInst = 0;
	wndcl.style = this->WndClassStyle();
	wndcl.lpfnWndProc = &WindowProcedure;
	wndcl.hInstance = hInst;
    wndcl.hIcon = NULL; //  [self DefaultIcon] ;
	wndcl.hCursor = LoadCursor(hInst, IDC_ARROW);
	wndcl.hbrBackground = NULL;
	wndcl.lpszMenuName = NULL;
	wndcl.lpszClassName = WindowClassName;
	wndcl.cbClsExtra = 0; wndcl.cbWndExtra = 4;
	return this->register_the_class();
}

HWND Child_Window::create_child_window(HWND h)
{
    POINT p;    this->StartPos(&p);
    SIZE s;     this->StartSize(&s);
    hwndp = h;
    int winxstyle = this->ExWindowStyle();
    const WCHAR* wintit = this->WindowTitle();
    int winstyle = this->WindowStyle();
    LPVOID lpself = (LPVOID) this;
    hWnd = CreateWindowExW(winxstyle, WindowClassName, wintit, winstyle, p.x, p.y, s.cx, s.cy, hwndp, ID, 0, lpself);
    this->On_Init();
    assert(hWnd);
    return hWnd;
}

void Child_Window::StarteMitHandle(HWND phWnd)
{
    if (phWnd != 0)
    {
        this->register_child_window();
        hWnd = this->create_child_window(phWnd);
        assert(hWnd);
        if (hWnd != 0) this->Show(SW_SHOWNORMAL);
    }
}

int Child_Window::WindowStyle() 
{ 
    return WS_CHILD | WS_VISIBLE;
}

void Zeichenfenster::On_Init()
{ 
    assert(vga_bitmap == NULL);

    HDC hdcScreen = GetDC(NULL);
    memDC = CreateCompatibleDC(hdcScreen);

    SIZE s;
    s.cx = Width;
    s.cy = Height;

    assert(s.cx > 0);

    // RECT r0z = { 0, 0, s.cx, s.cy };
    // MeineZeichenflaeche->SetRect(&r0z);

    // Create a compatible bitmap with passenden dimensions
    vga_bitmap = CreateCompatibleBitmap(hdcScreen, s.cx, s.cy);

    ::SelectObject(memDC, vga_bitmap);
    ::SelectObject(memDC, GetStockObject(OEM_FIXED_FONT));
    ::SelectObject(memDC, GetStockObject(WHITE_PEN));
}

void Zeichenfenster::On_Paint(HDC dc)
{ 
    /*
    Graphics graphics(memDC);

    Pen pen(Color(255, 0, 0, 255));
    graphics.DrawLine(&pen, 0, 0, 200, 100);

    SolidBrush  brush(Color(255, 0, 0, 255));
    FontFamily  fontFamily(L"Times New Roman");
    Font        font(&fontFamily, 24, FontStyleRegular, UnitPixel);
    PointF      pointF(70.0f, 50.0f);
    graphics.DrawString(L"Hello World!", -1, &font, pointF, &brush);
    */

    POINT vp;
    vp.x = 0;
    vp.y = 0;

    SIZE s;
    s.cx = Width;
    s.cy = Height;

#ifdef ZEICHENFENSTERLOG
    printf("On Paint fuer Handle %d auf DC %d (w:%d h:%d)\n", (int)hWnd, (int)[MeinDC GetHandle], (int)s.cx, (int)s.cy);
#endif

    BitBlt(dc, vp.x, vp.y, s.cx, s.cy, memDC, 0, 0, SRCCOPY);
}

int Rahmenfenster::WindowStyle()
{
    return WS_CHILD | WS_VISIBLE | WS_BORDER;
}

/*

@implementation Kinderrahmenfenster : Child_Window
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
-(void)On_Init
{
    [super On_Init] ;
    MeinMutex = erzeuge_Mutexx();
};
-(void)On_Done
{
    loesche_Mutexx(MeinMutex);
    [super On_Done] ;
};
-(void)Mutex_betreten { betritt_Mutexx(MeinMutex); };
-(void)Mutex_verlassen { verlasse_Mutexx(MeinMutex); };
-(void)RefreshAll {};
-(void)setze_Startspalte: (int)x
{
    [DerHScroller HPosition : x] ;
};
-(void)setze_Startzeile: (int)y
{
    [DerVScroller VPosition : y] ;
};
-(void)Fensterbalken_einstellen
{
    [DerVScroller Fensterbalken_einstellen : hWnd] ;
    [DerHScroller Fensterbalken_einstellen : hWnd] ;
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
-(void)SetOrigin: (int)x : (int)y
{
    DisplayOrigin.x = x; DisplayOrigin.y = y;
    [super SetOrigin : x: y] ;
};
-(BOOL)ist_sichtbar { return sichtbar; };
-(void)zeigen { sichtbar = YES; [self Show : SW_SHOWNORMAL] ; };
-(void)verstecken { sichtbar = NO; [self Show : SW_HIDE] ; };
-(void)Maus_fangen { SetCapture(hWnd); };
-(void)Maus_loslassen { ReleaseCapture(); };

*/


