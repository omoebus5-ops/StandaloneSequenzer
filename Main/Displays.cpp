// -----------------------------------------------------------
//
// 
//				Displays.cpp
// 
// 
// -----------------------------------------------------------

#include <assert.h>

#include "Displays.h"

/* Display.cpp */

Display::Display()
{
	MeineGrenzen = new Viereck();
	/*
		Hintergrund = new ColorObject(SCHWARZ);
		Fuellung = new ColorObject(FUELLFARBE1);
		Linien = new ColorObject(GRAU);
		Text = new ColorObject(WEISS);

		Tiptext = NULL;

		nicht_mehr_aktuell = TRUE;
	*/

}

Display::~Display()
{
	// Clean up resources
	delete MeineGrenzen;

	/*
	delete Hintergrund;
	delete Fuellung;
	delete Linien;
	delete Text; */
}

void Display::neue_Grenzen(RectF* r0)
{
	if (!MeineGrenzen)
	{
		return;
	}
	MeineGrenzen->SetRect(r0);
	/*
	SIZE s;
	s.cx = (int) MeineGrenzen->Width();
	s.cy = (int) MeineGrenzen->Height();

	assert(s.cx > 0);

	RECT r0z = { 0, 0, s.cx, s.cy };
	MeineZeichenflaeche->SetRect(&r0z);
	*/
}

void Display::neue_Grenzen(RECT* r0)
{
	if (!MeineGrenzen)
	{
		return;
	}
	MeineGrenzen->SetRect(r0);

	// assert(vga_bitmap == NULL);

	// HDC hdcScreen = GetDC(NULL);
	// memDC = CreateCompatibleDC(hdcScreen);
	/*
	SIZE s;
	s.cx = (int) MeineGrenzen->Width();
	s.cy = (int) MeineGrenzen->Height();

	assert(s.cx > 0);

	RECT r0z = { 0, 0, s.cx, s.cy };
	MeineZeichenflaeche->SetRect(&r0z);
	*/
	// Create a compatible bitmap with passenden dimensions 
	// vga_bitmap = CreateCompatibleBitmap(hdcScreen, s.cx, s.cy);

	/*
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
	*/

	// ::SelectObject(memDC, vga_bitmap);
	// ::SelectObject(memDC, GetStockObject(OEM_FIXED_FONT));
	// ::SelectObject(memDC, GetStockObject(WHITE_PEN));
	// ::SetBkColor(memDC, 0);
	// ::SetBkMode(memDC, TRANSPARENT);

	// ReleaseDC(NULL, hdcScreen);
}

RectF* Display::ermittle_Grenzen() { return MeineGrenzen->GetRect(); }
BOOL Display::innerhalb(int x, int y) { return MeineGrenzen->innerhalb(x, y); }
/*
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
*/

Color Display::ermittle_Fuellung()
{
	return Color(255, 65, 79, 127);
}

Color Display::ermittle_Linienfarbe()
{
	return Color(255, 0x7F, 0x7F, 0x7F);
}

Color Display::ermittle_Hintergrundfarbe()
{
	return Color(255, 0, 0, 0);
}

Color Display::ermittle_Textfarbe()
{
	return Color(255, 255, 255, 255);
}

Color Display::ermittle_Positionsfarbe()
{
	return Color(255, 240, 240, 177);
}

void Display::invalidieren(HWND hWnd)
{
	RectF* rf = this->ermittle_Grenzen();
	RECT r0 = { (int)rf->X, (int)rf->Y, (int)rf->X + (int)rf->Width, (int)rf->Y + (int)rf->Height };
	::InvalidateRect(hWnd, &r0, FALSE);
	nicht_mehr_aktuell = TRUE;
}

/*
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


// Auswahlfenster.cpp

// #include "Farbwerte.h"
// #include "../Includes/Macros.h"

#undef AUSWAHLFENSTERLOG

// extern HWND ermittle_Hauptfensterhandle();

Auswahldisplay::Auswahldisplay()
{
	// assert(MeineZeichenflaeche);

	this->Kastenbreite = 0;
	this->Anzahl_Knoepfe = 4;
	s.cx = 40; s.cy = 26;
	int i;
	for (i = 0; i < 16; i++)
	{
		alt[i] = dis[i] = false;
		BMPHandles[i] = altBMPHandles[i] = disBMPHandles[i] = 0;
		// tipInfo[i].hwnd = 0;
	}
}
Auswahldisplay::~Auswahldisplay()
{
}
/*
@implementation Auswahlfenster : Display
- (id) init: (HDC) dc
	{
		if (!(self = [super init: dc])) return nil;


		vertikal = NO;

		return self;
	};
- (void) On_Done
	{
		//[super On_Done];
		int i;
		for (i = 0; i < Anzahl_Knoepfe; i++)
		{
			if (BMPHandles[i]    != 0) DeleteObject(BMPHandles[i]);
			if (altBMPHandles[i] != 0) DeleteObject(altBMPHandles[i]);
			if (disBMPHandles[i] != 0) DeleteObject(disBMPHandles[i]);
		}
	}; */
void Auswahldisplay::planen()
{
	// assert(Anzahl_Knoepfe > 2);
#ifdef AUSWAHLFENSTERLOG
	printf("[Auswahlfenster planen ...]\n");
#endif
	a.left = (int) MeineGrenzen->Left();
	a.top = (int) MeineGrenzen->Top();
	a.right = (int) MeineGrenzen->Right();
	a.bottom = (int) MeineGrenzen->Bottom();
	assert(a.right > 0);
	if (!vertikal)
	{
		Kastenbreite = (int) MeineGrenzen->Width() / Anzahl_Knoepfe;
		off.x = maximum(0, Kastenbreite - s.cx) / 2;
		off.y = maximum(0, (int) MeineGrenzen->Height() - s.cy) / 2;
		Kastenhoehe = 0;
	}
	else
	{
		Kastenhoehe = (int) MeineGrenzen->Height() / Anzahl_Knoepfe;
		off.x = maximum(0, (int)MeineGrenzen->Width() - s.cx) / 2;
		off.y = maximum(0, Kastenhoehe - s.cy) / 2;
		Kastenbreite = 0;
	}
	// for (int i = 0; i < Anzahl_Knoepfe; i++)
	// {
	// }
		// Anzahl_Knoepfe 0
		// DO
			// Tooltips i cells+ @ 0<>
			// IF
				// i Kastenrect_setzen GetRect: Kastenrect 4reverse Tooltips i cells+ @ call Tooltip_fuer_Bereich drop
			// THEN
		// LOOP
}
void Auswahldisplay::zeichnen(Graphics* graphics)
{
	if (!(Anzahl_Knoepfe > 2))
	{
		// MYMESSAGE("!(Anzahl_Knoepfe > 2)", "Error")
		return;
	}
	// assert(vertikal ? Kastenhoehe : Kastenbreite);
#ifdef AUSWAHLFENSTERLOG
	printf("[Auswahlfenster zeichnen mit vertikal = %d..., Kastenbreite = %d (Breite = %d)\n", (int)vertikal, Kastenbreite, [MeineGrenzen Width]);
#endif
	int i;

	// HBRUSH lhb = Linien->Brush();

	Pen linienPen(this->ermittle_Linienfarbe());
	SolidBrush  fuellungBrush(this->ermittle_Fuellung());
	/*
	if (!lhb)
	{
		// MYMESSAGE("!lhb", "Error")
		return;
	}*/
	int l = (int) MeineGrenzen->Left();
	int t = (int) MeineGrenzen->Top();
	// int r = MeineGrenzen->Right();
	int b = (int) MeineGrenzen->Bottom();
	for (i = 0; i < Anzahl_Knoepfe; i++)
	{
		if (!vertikal)
		{
			k.left = l + (i * Kastenbreite) + 2;
			k.top = t + 2;
			k.right = l + ((i == (Anzahl_Knoepfe - 1)) ? (int) MeineGrenzen->Width() - 2 : ((i + 1) * Kastenbreite) - 1);
			k.bottom = b - 3;
		}
		else
		{
			k.left = l + 2;
			k.top = (int) MeineGrenzen->Top() + (i * Kastenhoehe) + 2;
			k.right = l + (int) MeineGrenzen->Width() - 3;
			k.bottom = (int) MeineGrenzen->Top() + ((i == (Anzahl_Knoepfe - 1)) ? (int) MeineGrenzen->Height() - 2 : ((i + 1) * Kastenhoehe) - 1);
		}
		if (!(k.right > k.left) || !(k.bottom > k.top))
		{
			// char lokaler_Text[64];
			// snprintf(lokaler_Text, 64, "Auswahl mit vertikal = %d..., Kastenbreite = %d (Breite = %d)\n", (int) vertikal, Kastenbreite, MeineGrenzen->Width());
			// MYMESSAGE(lokaler_Text, "Nicht gut?")
			// snprintf(lokaler_Text, 64, "Kasten zeichnen mit %d, %d, %d, %d...\n", (int)  k.left, (int) k.top, (int) k.right, (int) k.bottom);
			// MYMESSAGE(lokaler_Text, "Nicht gut?")
			// MYMESSAGE("!(k.right > k.left) || !(k.bottom > k.top)", "Error")
			return;
		}

		// RectF kf = { k.left, k.top, k.right, k.bottom };
		Kastenviereck.SetRect(&k);
		graphics->FillRectangle(&fuellungBrush, *Kastenviereck.GetRect());
		graphics->DrawRectangle(&linienPen, *Kastenviereck.GetRect());

		// assert(BMPHandles[i] != 0);
		if (dis[i])
		{
			/* #ifdef Auswahlfensterlog
			printf(" dis]\n");
			printf("[Kasten zeichnen mit %d, %d, %d, %d...]\n",(int)  k.left, (int) k.top, (int) k.right, (int) k.bottom);
			#endif
			POINT Dest = { l + i * Kastenbreite + off.x, [MeineGrenzen Top] + i * Kastenhoehe + off.y };
			//printf("BITMAPBLT %d, %d, %d, %d -- %d", Dest.x, Dest.y, s.w, s.h, BMPHandles[i]);
			[MeinDC BitmapBlt: &Dest: &s: disBMPHandles[i]]; */
		}
		else
		{
#ifdef Auswahlfensterlog
			printf(" alt/norm]\n");
#endif
			if (!alt[i])
			{
				POINT Dest = { l + i * Kastenbreite + off.x, (int)MeineGrenzen->Top() + i * Kastenhoehe + off.y };
#ifdef AUSWAHLFENSTERLOG
				printf("BITMAPBLT %ld, %ld, %ld, %ld -- %d\n", Dest.x, Dest.y, s.cx, s.cy, (int)BMPHandles[i]);
#endif
				// char lokaler_Text[64];
				// snprintf(lokaler_Text, 64, "BITMAPBLT %ld, %ld, %ld, %ld -- %p\n", Dest.x, Dest.y, s.cx, s.cy, (void*) BMPHandles[i]);
				// MYMESSAGE(lokaler_Text, "Message");
				// 

				Bitmap* bmp = Bitmap::FromHBITMAP(BMPHandles[i], NULL);
				graphics->DrawImage(bmp, (float)Dest.x, (float)Dest.y);
				// zeichneBitmap(memDC, Dest, s, BMPHandles[i]);
			}
			else if (altBMPHandles[i] != 0)
			{
				POINT Dest = { l + i * Kastenbreite + off.x, (int)MeineGrenzen->Top() + i * Kastenhoehe + off.y };
				Bitmap* bmp = Bitmap::FromHBITMAP(altBMPHandles[i], NULL);
				graphics->DrawImage(bmp, (float)Dest.x, (float)Dest.y);
				// zeichneBitmap(memDC, Dest, s, altBMPHandles[i]);
			}
		} /*
		if (Tiptexte[i])
		{
			HWND hWnd = HauptfensterHandle();
			if (vertikal)
			{
				int y1 = t + i * Kastenhoehe + off.y;
				int y2 = y1 + Kastenhoehe;
				RECT rct = { l, y1, r, y2 };
				if (tipInfo[i].hwnd)
				{
					NewRectForTooltip(hWnd, tipInfo[i], &rct);
				}
				else
				{
					tipInfo[i] = CreateToolTipForRect(hWnd, &rct, Tiptexte[i]);
				}
			}
			else
			{
				int x1 = l + i * Kastenbreite + off.x;
				int x2 = x1 + Kastenbreite;
				RECT rct = { x1, t, x2, b };
				if (tipInfo[i].hwnd)
				{
					NewRectForTooltip(hWnd, tipInfo[i], &rct);
				}
				else
				{
					tipInfo[i] = CreateToolTipForRect(hWnd, &rct, Tiptexte[i]);
				}
			}
		} */
	} /*
	#ifdef Auswahlfensterlog
	printf("[Auswahlfenster zeichnen beendet]\n");
	#endif */
	nicht_mehr_aktuell = TRUE;
}
void Auswahldisplay::anschalten(int n) { if (!dis[n]) alt[n] = TRUE; };
void Auswahldisplay::umschalten(int n) { if (!dis[n]) alt[n] = !alt[n]; }
/*
- (void) anschalten: (int) n { if (!dis[n]) alt[n] = YES; };
- (void) ausschalten: (int) n { if (!dis[n]) alt[n] = NO; };
- (void) setzen: (BOOL) b: (int) n { if (!dis[n]) alt[n] = b; };
- (void) On_Size: (int) w
	{
		// HWND hWnd = HauptfensterHandle();
		// int i;
		// for (i = 0; i < 16; i++)
		// {
		//     if (Tiptexte[i]) NewRectForTooltip(hWnd, tipInfo[i], int ll, int rr);
		// };
	};
- (void) exklusiv_anschalten: (int) n
	{
		if (dis[n]) return;
		int i;
		for (i = 0; i < Anzahl_Knoepfe; i++)
		{
			if (i == n) [self anschalten: i]; else [self ausschalten: i];
		}
	};
- (void) ausser_Betrieb_nehmen: (int) n { dis[n] = YES; };
- (void) in_Betrieb_nehmen: (int) n { dis[n] = NO; };
*/
