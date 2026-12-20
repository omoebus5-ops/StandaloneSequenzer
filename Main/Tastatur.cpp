// Tastatur.cpp

#include <assert.h>

#include "Tastatur.h"
#include "../Includes/Macros.h"

#undef TASTENBILDLOG

#define Tastenhintergrund1              RGB(110,    85,  155)
#define Tastenhintergrund2              RGB(130,    105, 175)
#define Spuranimationhintergrund        RGB(10,     10,  30)
#define Lokatorschleifenhintergrund     RGB(50,     90,  60)
#define Grautastenhintergrund1          RGB(128,    123, 	130)
#define Grautastenhintergrund2          RGB(160,    133,  	160)
#define Markierungsfarbe          		RGB(160,  	255,  	35)

/*
extern "C"
{*/
	// #include "../../C/Grafik/Grafikfunktionen.h"
/*}; */

class Mutexx
{
	private:
	CRITICAL_SECTION DerMutex;
	
	public:
	Mutexx()
	{
		InitializeCriticalSection(&DerMutex);
	};
	
	~Mutexx()
	{
		DeleteCriticalSection(&DerMutex);
	};
	
	void betreten()
	{
		EnterCriticalSection(&DerMutex);
	};
	
	void verlassen()
	{
		LeaveCriticalSection(&DerMutex);
	};
};

/*extern "C"
{*/
	void* erzeuge_Mutexx()
	{
		return (void*) new Mutexx();
	};

	void loesche_Mutexx(void* v)
	{
		delete (Mutexx*) v;
	};

	void betritt_Mutexx(void* v)
	{
		((Mutexx*) v)->betreten();
	};

	void verlasse_Mutexx(void* v)
	{
		((Mutexx*) v)->verlassen();
	};
/*};*/

int TastenoffsetsV[] = { 0, 1, 2, 4, 5, 6, 7, 8, 10, 11, 12, 13 };
//						 g  fb f  e  eb d  db c  h   bb  a   g  
int Zeilenoffsets[] = { 0, 1, 2, 2, 3, 4, 5, 6, 7, 7, 8, 9, 10, 11 };

int TastenoffsetsH[] = { 0, 1, 2, 3, 4, 6, 7, 8, 9, 10, 11, 12 };
//						 c  c# d  d# e  f  f# g  g# a   a#  h

int SpaltenoffsetsBunt[]    = { 0, 1, 2, 3, 4, 4, 5, 6, 7, 8, 9, 10, 11, 11 };
int SpaltenoffsetsWeiss[]   = { 0, 0, 2, 2, 4, 4, 5, 5, 7, 7, 9, 9,  11, 11 };

void TastaturV::initialisiere_DCs_und_Bitmaps()
{
    for (int i = 0; i < 128; i++)
    {
        tRettungsDC[i] = NULL;
        tRettungsBitmap[i] = NULL;
    }
};

void TastaturV::loesche_DCs_und_Bitmaps()
{
    for (int i = 0; i < 128; i++)
    {
        if (tRettungsDC[i])     DeleteObject(tRettungsDC[i]);
        if (tRettungsBitmap[i]) DeleteObject(tRettungsBitmap[i]);
    }
    initialisiere_DCs_und_Bitmaps();
};

void TastaturV::Tastenbild(HDC memdc, int Taste)
{
    int y = Taste_zu_Y(Taste);
    if (y < Tastenrect.top || y > Tastenrect.bottom) return;
	//printf("zeichne Taste %d .... \n", Taste);

    POINT Tastenpunkte[16];
    // char Tastenname[32];

    Status_loeschen();
    loesche_DCs_und_Bitmaps();
    
    COLORREF a;
    a = (Zeilenhoehe < 12) ? DUNKELGRAU : GRAU;

    if (!Trommelflag && ist_schwarz(Taste))
    {
        g_ystufen
            (
                memdc,
                Tastenrect.left + 1, y + 2,
                Tastenrect.left + wBlack, y + Zeilenhoehe,
                a,
                SCHWARZ
            );
 
        if (Zeilenhoehe > 8)
        {
            /*
            sprintf(Tastenname, "H"); ///%s", Tonklassenname(Taste, 0));
            g_text(memdc, Tastenrect.left + 5, y + 1, Tastenname, WEISS);
            */
        }
    }
    else if (!Trommelflag)
    {
        int npunkte = 0;

        RECT r = { Tastenrect.left, y - (Zeilenhoehe >> 1), Tastenrect.right, y - (Zeilenhoehe >> 1) + (Zeilenhoehe << 1) };

        HRGN clipreg1;
        HRGN clipreg2 = ::CreateRectRgn
                (
                        Tastenrect.left + wBlack + 1,
                        y - (Zeilenhoehe >> 1) + 1,
                        Tastenrect.right - 1,
                        y + Zeilenhoehe + (Zeilenhoehe >> 1) - 1
                );

         HRGN rgn = CreateRectRgn
                            (
                                    Tastenrect.left,
                                    Tastenrect.top,
                                    Tastenrect.right,
                                    Tastenrect.bottom
                            );

        if (ist_schwarz(Taste + 1) && ist_schwarz(Taste - 1))
        {
            Tastenpunkte[0].x = Tastenrect.left;
            Tastenpunkte[0].y = y;
            Tastenpunkte[1].x = Tastenrect.left + wBlack;
            Tastenpunkte[1].y = y;
            Tastenpunkte[2].x = Tastenrect.left + wBlack;
            Tastenpunkte[2].y = y - (Zeilenhoehe >> 1);
            Tastenpunkte[3].x = Tastenrect.right;
            Tastenpunkte[3].y = y - (Zeilenhoehe >> 1);
            Tastenpunkte[4].x = Tastenrect.right;
            Tastenpunkte[4].y = y + Zeilenhoehe + (Zeilenhoehe >> 1);
            Tastenpunkte[5].x = Tastenrect.left + wBlack;
            Tastenpunkte[5].y = y + Zeilenhoehe + (Zeilenhoehe >> 1);
            Tastenpunkte[6].x = Tastenrect.left + wBlack;
            Tastenpunkte[6].y = y + Zeilenhoehe;
            Tastenpunkte[7].x = Tastenrect.left;
            Tastenpunkte[7].y = y + Zeilenhoehe;
            Tastenpunkte[8].x = Tastenrect.left;
            Tastenpunkte[8].y = y;
            npunkte = 9;
            clipreg1 = ::CreateRectRgn(Tastenrect.left + 1, y + 1, Tastenrect.right - 1, y + Zeilenhoehe - 1);
        }
        else
        {
            if (ist_schwarz(Taste + 1))
            {
                Tastenpunkte[0].x = Tastenrect.left;
                Tastenpunkte[0].y = y;
                Tastenpunkte[1].x = Tastenrect.left + wBlack;
                Tastenpunkte[1].y = y;
                Tastenpunkte[2].x = Tastenrect.left + wBlack;
                Tastenpunkte[2].y = y - (Zeilenhoehe >> 1);
                Tastenpunkte[3].x = Tastenrect.right;
                Tastenpunkte[3].y = y - (Zeilenhoehe >> 1);
                Tastenpunkte[4].x = Tastenrect.right;
                Tastenpunkte[4].y = y + Zeilenhoehe + (Zeilenhoehe >> 1);
                Tastenpunkte[5].x = Tastenrect.left;
                Tastenpunkte[5].y = y + Zeilenhoehe + (Zeilenhoehe >> 1);
                Tastenpunkte[6].x = Tastenrect.left;
                Tastenpunkte[6].y = y;
                npunkte = 7;
                clipreg1 = ::CreateRectRgn(Tastenrect.left + 1, y + 1, Tastenrect.right - 1, y + Zeilenhoehe + (Zeilenhoehe >> 1) - 1);
            }
            else
            {
                Tastenpunkte[0].x = Tastenrect.left;
                Tastenpunkte[0].y = y - (Zeilenhoehe >> 1);
                Tastenpunkte[1].x = Tastenrect.right;
                Tastenpunkte[1].y = y - (Zeilenhoehe >> 1);
                Tastenpunkte[2].x = Tastenrect.right;
                Tastenpunkte[2].y = y + Zeilenhoehe + (Zeilenhoehe >> 1);
                Tastenpunkte[3].x = Tastenrect.left + wBlack;
                Tastenpunkte[3].y = y + Zeilenhoehe + (Zeilenhoehe >> 1);
                Tastenpunkte[4].x = Tastenrect.left + wBlack;
                Tastenpunkte[4].y = y + Zeilenhoehe;
                Tastenpunkte[5].x = Tastenrect.left;
                Tastenpunkte[5].y = y + Zeilenhoehe;
                Tastenpunkte[6].x = Tastenrect.left;
                Tastenpunkte[6].y = y - (Zeilenhoehe >> 1);
                npunkte = 7;
                clipreg1 = ::CreateRectRgn(Tastenrect.left + 1, y - (Zeilenhoehe >> 1) + 1, Tastenrect.right - 1, y + Zeilenhoehe - 1);
            }
        }

        CombineRgn(clipreg1, clipreg1, clipreg2, RGN_OR);
        CombineRgn(clipreg1, clipreg1, rgn, RGN_AND);
        ::SelectClipRgn(memdc, clipreg1);

        COLORREF a, b;
        a = (Zeilenhoehe < 10) ? Grautastenhintergrund1 : Grautastenhintergrund2;
        b = WEISS;

        g_ystufen
            (
                memdc,
                r.left, r.top, r.right, r.bottom, a, b
            );

        ::SelectClipRgn(memdc, rgn);
        ::DeleteObject((HGDIOBJ) clipreg1);
        ::DeleteObject((HGDIOBJ) clipreg2);
        ::DeleteObject(rgn);

        if (Zeilenhoehe > 8)
        {
            /*
            sprintf(Tastenname, "H"); ///"%s", Tonklassenname(Taste, 0));
            g_text(memdc, Tastenrect.left + 60 /+ !!!!!!!!!!! +/ , y + 1, Tastenname, WEISS);
            */
        }    
        
        //printf("Vor Polyline\n"); system("PAUSE");
        Polyline(memdc, Tastenpunkte, npunkte);
        //printf("Nach Polyline\n"); system("PAUSE");
    }
    else
    {
        g_ystufen
            (
                memdc,
                Tastenrect.left, y, Tastenrect.right, y + Zeilenhoehe,
                Grautastenhintergrund2, Tastenhintergrund2
            );
        if (Zeilenhoehe > 11)
        {
/*             if (Keymapzeiger)
            {
                const char* c = Keymapzeiger->Taste[Taste].Name;
                g_text(memdc, Tastenrect.left + 4, y + 1, c, WEISS);
            } */
        }
    }
};

void TastaturV::Tastenerleuchtung(HDC memdc, int i, int xRand)
{
    //LOG(PIANO, "Tastenerleuchtung...\n");
    int x1Anim, x2Anim;
    int Kaestchenumfang = minimum(4, (Zeilenhoehe >> 1) - (Zeilenhoehe >> 2)) - 1;
    if (Kaestchenumfang <= 0) return;
    
    int w = Tastenrect.right - Tastenrect.left;
    if (Trommelflag)
    {
        x1Anim = Tastenrect.left + 40 + (w >> 1) - Kaestchenumfang;
        x2Anim = Tastenrect.left + 40 + (w >> 1) + Kaestchenumfang;
    }
    else
    {
        x1Anim = Tastenrect.left + (w >> 1) - Kaestchenumfang;
        x2Anim = Tastenrect.left + (w >> 1) + Kaestchenumfang;
    }
    
    if (ist_schwarz(i))
    {
        int x1 = x1Anim + xRand;
        int y0 = Taste_zu_Y(i) + (Zeilenhoehe >> 1) - 1;
        int y1 = y0 - Kaestchenumfang;
        int x2 = x2Anim + xRand;
        int y2 = y0 + Kaestchenumfang;
        if (!tRettungsDC[i] && !tRettungsBitmap[i]) 
        {
            tRettungsrect[i].left = x1;
            tRettungsrect[i].top  = y1;
            tRettungsrect[i].right = x2 + 1;
            tRettungsrect[i].bottom = y2 + 1;
            g_rette(memdc, &tRettungsrect[i], &tRettungsDC[i], &tRettungsBitmap[i]);
        }
        g_areal(memdc, x1, y1, x2, y2, farbeHELLROT);
        g_rahmen(memdc, x1, y1, x2, y2, farbeSIGNALGELB, 1);
    }
    else
    {
        int x1 = x1Anim + xRand;
        int y0 = Taste_zu_Y(i) + (Zeilenhoehe >> 1) - 1;
        int y1 = y0 - Kaestchenumfang;
        int x2 = x2Anim + xRand;
        int y2 = y0 + Kaestchenumfang;
        if (!tRettungsDC[i] && !tRettungsBitmap[i])
        {
            tRettungsrect[i].left = x1;
            tRettungsrect[i].top  = y1;
            tRettungsrect[i].right = x2 + 1;
            tRettungsrect[i].bottom = y2 + 1;
            g_rette(memdc, &tRettungsrect[i], &tRettungsDC[i], &tRettungsBitmap[i]);
        }
        g_areal(memdc, x1, y1, x2, y2, farbeHELLROT);
        g_rahmen(memdc, x1, y1, x2, y2, farbeSIGNALGELB, 1);
    }
}

void TastaturV::Tastenverdunkelung(HDC memdc, int i, int)
{
    //LOG(PIANO, "Tastenverdunkelung beginnt...\n");
    if (tRettungsDC[i] && tRettungsBitmap[i])
    {
        g_zurueck(memdc, &tRettungsrect[i], tRettungsDC[i]);
        DeleteDC(tRettungsDC[i]);
        DeleteObject(tRettungsBitmap[i]);
        tRettungsDC[i] = NULL;
        tRettungsBitmap[i] = NULL;
    }
    //LOG(PIANO, "Tastenverdunkelung fertig...\n");
}

void TastaturV::neue_Animation(HDC memdc, int Kontext, char (*Ausleseaktion)(int, int))
{
	// int s = ermittle_aktuelle_Spur(); // !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	for (int i = 0; i < 128; i++)
	{
		// char neuer_Status = MIDITastenmonitor_auslesen(s, i);
		char neuer_Status = Ausleseaktion(Kontext, i);
		if (Status[i] && !neuer_Status)
		{
			Tastenverdunkelung(memdc, i, 0);
		}
		else if (!Status[i] && neuer_Status)
		{
			Tastenerleuchtung(memdc, i, 0);
		}
		Status[i] = neuer_Status;
	}
};

/* **************************************************************************** */

void TastaturH::initialisiere_DCs_und_Bitmaps()
{
    for (int i = 0; i < 128; i++)
    {
        tRettungsDC[i] = NULL;
        tRettungsBitmap[i] = NULL;
    }
}

void TastaturH::loesche_DCs_und_Bitmaps()
{
    for (int i = 0; i < 128; i++)
    {
        if (tRettungsDC[i])     DeleteObject(tRettungsDC[i]);
        if (tRettungsBitmap[i]) DeleteObject(tRettungsBitmap[i]);
    }
    initialisiere_DCs_und_Bitmaps();
}

// extern "C" { void Taste_zu_Note_umdeuten(int t, int* nt, DWORD* saencode, float* stimmung); };

void TastaturH::Tastenbild(HDC memdc, int Taste)
{
	#ifdef TASTENBILDLOG
	printf("drucke Taste Nr. %d [l:%ld, t:%ld, r:%ld, b:%ld]<%ld, %ld, %ld, %ld>\n", Taste, Tastenrect.left, Tastenrect.top, Tastenrect.right, Tastenrect.bottom, 
		Legendenrect.left, Legendenrect.top, Legendenrect.right, Legendenrect.bottom);
	#endif
    int x = Taste_zu_X(Taste);
    if (x < Tastenrect.left || x > Tastenrect.right) 
    {
    	return;
    }

    HRGN rgn = CreateRectRgn(Tastenrect.left, Tastenrect.top, Tastenrect.right, Tastenrect.bottom);
    HRGN legreg = ::CreateRectRgn(Legendenrect.left, Legendenrect.top, Legendenrect.right, Legendenrect.bottom);
    assert(rgn);
    assert(legreg);

    POINT Tastenpunkte[16];
    // char Tastenname[32];

    Status_loeschen();
	loesche_DCs_und_Bitmaps();

    COLORREF a;
    a = (Spaltenbreite < 12) ? DUNKELGRAU : GRAU;

    if (!Trommelflag && ist_schwarz(Taste))
    {
        ::SelectClipRgn(memdc, rgn);
        g_ystufen
            (
                memdc,
                x + 1, Tastenrect.top + 1,
                x + Spaltenbreite, Tastenrect.top + hBlack,
                a,
                SCHWARZ
            );
        if (Spaltenbreite > 8)
        {
            /*
        	::SelectClipRgn(memdc, legreg);
			int nt; DWORD saencode; float stimmung;
			Taste_zu_Note_umdeuten(Taste, &nt, &saencode, &stimmung);
            sprintf(Tastenname, "%s", Tonklassenname(nt, saencode));
            g_text(memdc, x + 1, Legendenrect.top + 5, Tastenname, WEISS);
            */
        }
    }
    else if (!Trommelflag)
    {
        int npunkte = 0;

        RECT r = { x - (Spaltenbreite >> 1), Tastenrect.top, x - (Spaltenbreite >> 1) + (Spaltenbreite << 1), Tastenrect.bottom };

        HRGN clipreg1;
        HRGN clipreg2 = ::CreateRectRgn
                (
                        x - (Spaltenbreite >> 1) + 1,
                        Tastenrect.top + hBlack + 1,
                        x + Spaltenbreite + (Spaltenbreite >> 1) - 1,
                        Tastenrect.bottom - 1
                );

        if (ist_schwarz(Taste + 1) && ist_schwarz(Taste - 1))
        {
            Tastenpunkte[0].x = x;
            Tastenpunkte[0].y = Tastenrect.top;
            Tastenpunkte[1].x = x;
            Tastenpunkte[1].y = Tastenrect.top + hBlack;
            Tastenpunkte[2].x = x - (Spaltenbreite >> 1);
            Tastenpunkte[2].y = Tastenrect.top + hBlack;
            Tastenpunkte[3].x = x - (Spaltenbreite >> 1);
            Tastenpunkte[3].y = Tastenrect.bottom;
            Tastenpunkte[4].x = x + Spaltenbreite + (Spaltenbreite >> 1);
            Tastenpunkte[4].y = Tastenrect.bottom;
            Tastenpunkte[5].x = x + Spaltenbreite + (Spaltenbreite >> 1);
            Tastenpunkte[5].y = Tastenrect.top + hBlack;
            Tastenpunkte[6].x = x + Spaltenbreite;
            Tastenpunkte[6].y = Tastenrect.top + hBlack;
            Tastenpunkte[7].x =  x + Spaltenbreite;
            Tastenpunkte[7].y = Tastenrect.top;
            Tastenpunkte[8].x = x;
            Tastenpunkte[8].y = Tastenrect.top;
            npunkte = 9;
            clipreg1 = ::CreateRectRgn(x + 1, Tastenrect.top + 1, x + Spaltenbreite - 1, Tastenrect.bottom - 1 );
        }
        else
        {
            if (ist_schwarz(Taste - 1))
            {
                Tastenpunkte[0].x = x;
                Tastenpunkte[0].y = Tastenrect.top;
                Tastenpunkte[1].x = x;
                Tastenpunkte[1].y = Tastenrect.top + hBlack;
                Tastenpunkte[2].x = x - (Spaltenbreite >> 1);
                Tastenpunkte[2].y = Tastenrect.top + hBlack;
                Tastenpunkte[3].x = x - (Spaltenbreite >> 1);
                Tastenpunkte[3].y = Tastenrect.bottom;
                Tastenpunkte[4].x = x + Spaltenbreite + (Spaltenbreite >> 1);
                Tastenpunkte[4].y = Tastenrect.bottom;
                Tastenpunkte[5].x = x + Spaltenbreite + (Spaltenbreite >> 1);
                Tastenpunkte[5].y = Tastenrect.bottom;
                Tastenpunkte[6].x = x;
                Tastenpunkte[6].y = Tastenrect.bottom;
                npunkte = 7;
                clipreg1 = ::CreateRectRgn(x + 1, Tastenrect.top + 1, x + Spaltenbreite + (Spaltenbreite >> 1) - 1, Tastenrect.bottom - 1);
            }
            else
            {
                Tastenpunkte[0].x = x - (Spaltenbreite >> 1);
                Tastenpunkte[0].y = Tastenrect.top;
                Tastenpunkte[1].x = x - (Spaltenbreite >> 1);
                Tastenpunkte[1].y = Tastenrect.bottom;
                Tastenpunkte[2].x = x + Spaltenbreite + (Spaltenbreite >> 1);
                Tastenpunkte[2].y = Tastenrect.bottom;
                Tastenpunkte[3].x = x + Spaltenbreite + (Spaltenbreite >> 1);
                Tastenpunkte[3].y = Tastenrect.top + hBlack;
                Tastenpunkte[4].x = x + Spaltenbreite;
                Tastenpunkte[4].y = Tastenrect.top + hBlack;
                Tastenpunkte[5].x = x + Spaltenbreite;
                Tastenpunkte[5].y = Tastenrect.top;
                Tastenpunkte[6].x = x - (Spaltenbreite >> 1);
                Tastenpunkte[6].y = Tastenrect.top;
                npunkte = 7;
                clipreg1 = ::CreateRectRgn(x - (Spaltenbreite >> 1) + 1, Tastenrect.top + 1, x + Spaltenbreite - 1, Tastenrect.bottom - 1);
            }
        }

        CombineRgn(clipreg1, clipreg1, clipreg2, RGN_OR);
        CombineRgn(clipreg1, clipreg1, rgn, RGN_AND);
        ::SelectClipRgn(memdc, clipreg1);

        COLORREF a, b;
        a = (Spaltenbreite < 10) ? Grautastenhintergrund1 : Grautastenhintergrund2;
        b = WEISS;

        g_ystufen
            (
                memdc,
                r.left, r.top, r.right, r.bottom, a, b
            );

        if (Spaltenbreite > 8)
        {
            /*
        	::SelectClipRgn(memdc, legreg);
			int nt; DWORD saencode; float stimmung;
			Taste_zu_Note_umdeuten(Taste, &nt, &saencode, &stimmung);
            sprintf(Tastenname, "%s", Tonklassenname(nt, saencode));
            g_text(memdc, x + 1, Legendenrect.top + 17, Tastenname, WEISS);
            */
        }   

        ::SelectClipRgn(memdc, rgn);
        ::DeleteObject((HGDIOBJ) clipreg1);
        ::DeleteObject((HGDIOBJ) clipreg2);

        //printf("Vor Polyline\n"); system("PAUSE");
        Polyline(memdc, Tastenpunkte, npunkte);
        //printf("Nach Polyline\n"); system("PAUSE");
    }
    else
    {
        g_ystufen
            (
                memdc,
                x, Tastenrect.top, x + Spaltenbreite, Tastenrect.bottom, 
                Grautastenhintergrund2, Tastenhintergrund2
            );
        // if (Zeilenhoehe > 11)
        // {
            // if (Keymapzeiger)
            // {
                // const char* c = Keymapzeiger->Taste[Taste].Name;
                // g_text(memdc, Tastenrect.left + 4, y + 1, c, WEISS);
            // }
        // }
    }
	::DeleteObject(rgn);
	::DeleteObject(legreg);
}

int TastaturH::Markerlinie(HDC memdc, int Taste, const char* c)
{
    int x = Taste_zu_X(Taste);
    if (x < Tastenrect.left || x > Tastenrect.right) 
    {
    	return -1;
    }
    int y1Marker = Tastenrect.top + 7;
    int y2Marker = Tastenrect.top + 15;

    int xMitte = x + Spaltenbreite / 2;
    // if (!Trommelflag)
    // {
        // if (ist_schwarz(Taste + 1) && ist_schwarz(Taste - 1))
        // {
        	// xMitte = x + Spaltenbreite / 2;
        // }
        // else
        // {
            // if (ist_schwarz(Taste - 1))
            // {
            	// xMitte = x + Spaltenbreite / 2;
            // }
            // else
            // {
            	// xMitte = x + Spaltenbreite / 2;
            // }
        // }
    // }
    // else
    // {
       	// xMitte = x + Spaltenbreite / 2;
    // }

    ::MoveToEx(memdc, xMitte, y1Marker, NULL);
    ::LineTo(memdc, xMitte, y2Marker);
    SehrKleinesBuchstabenquadrat(memdc, xMitte, y2Marker, c);
    return xMitte;
};

void TastaturH::Verbindungslinie(HDC memdc, int x1, int x2)
{
    int yMarker = Tastenrect.top + 7;
    ::MoveToEx(memdc, x1, yMarker, NULL);
    ::LineTo(memdc, x2, yMarker);
};

void TastaturH::Tastenerleuchtung(HWND hWnd, HDC memdc, int Tastennum, int yRand)
{
    // //LOG(PIANO, "Tastenerleuchtung...\n");
    int y1Anim, y2Anim;
    int Kaestchenumfang = minimum(4, (Spaltenbreite >> 1) - (Spaltenbreite >> 2)) - 1;
    if (Kaestchenumfang <= 0) return;
     
    int h = Tastenrect.bottom - Tastenrect.top;
    if (Trommelflag)
    {
        y1Anim = Tastenrect.top + 40 + (h >> 1) - Kaestchenumfang;
        y2Anim = Tastenrect.top + 40 + (h >> 1) + Kaestchenumfang;
    }
    else
    {
        y1Anim = Tastenrect.top + (h >> 1) - Kaestchenumfang;
        y2Anim = Tastenrect.top + (h >> 1) + Kaestchenumfang;
    }
     
    if (ist_schwarz(Tastennum))
    {
        int y1 = y1Anim + yRand;
        int x0 = Taste_zu_X(Tastennum) + (Spaltenbreite >> 1) - 1;
        int x1 = x0 - Kaestchenumfang;
        int y2 = y2Anim + yRand;
        int x2 = x0 + Kaestchenumfang;
        if (x1 > Tastenrect.right || x2 < Tastenrect.left) return;  
        if (!tRettungsDC[Tastennum] && !tRettungsBitmap[Tastennum]) 
        {
            tRettungsrect[Tastennum].left = x1;
            tRettungsrect[Tastennum].top  = y1;
            tRettungsrect[Tastennum].right = x2 + 1;
            tRettungsrect[Tastennum].bottom = y2 + 1;
            g_rette(memdc, &tRettungsrect[Tastennum], &tRettungsDC[Tastennum], &tRettungsBitmap[Tastennum]);
        }
        g_areal(memdc, x1, y1, x2, y2, farbeHELLROT);
        g_rahmen(memdc, x1, y1, x2, y2, farbeSIGNALGELB, 1);
        InvalidateRect(hWnd, &tRettungsrect[Tastennum], 0);
    }
    else
    {
        int y1 = y1Anim + yRand;
        int x0 = Taste_zu_X(Tastennum) + (Spaltenbreite >> 1) - 1;
        int x1 = x0 - Kaestchenumfang;
        int y2 = y2Anim + yRand;
        int x2 = x0 + Kaestchenumfang;
        if (x1 > Tastenrect.right || x2 < Tastenrect.left) return;  
        if (!tRettungsDC[Tastennum] && !tRettungsBitmap[Tastennum])
        {
            tRettungsrect[Tastennum].left = x1;
            tRettungsrect[Tastennum].top  = y1;
            tRettungsrect[Tastennum].right = x2 + 1;
            tRettungsrect[Tastennum].bottom = y2 + 1;
            g_rette(memdc, &tRettungsrect[Tastennum], &tRettungsDC[Tastennum], &tRettungsBitmap[Tastennum]);
        }
        g_areal(memdc, x1, y1, x2, y2, farbeHELLROT);
        g_rahmen(memdc, x1, y1, x2, y2, farbeSIGNALGELB, 1);
        InvalidateRect(hWnd, &tRettungsrect[Tastennum], 0);
    }
}

void TastaturH::Tastenverdunkelung(HWND hWnd, HDC memdc, int Tastennum, int)
{
    // //LOG(PIANO, "Tastenverdunkelung beginnt...\n");
    if (tRettungsDC[Tastennum] && tRettungsBitmap[Tastennum])
    {
        g_zurueck(memdc, &tRettungsrect[Tastennum], tRettungsDC[Tastennum]);
        InvalidateRect(hWnd, &tRettungsrect[Tastennum], 0);
        DeleteDC(tRettungsDC[Tastennum]);
        DeleteObject(tRettungsBitmap[Tastennum]);
        tRettungsDC[Tastennum] = NULL;
        tRettungsBitmap[Tastennum] = NULL;
    }
    // //LOG(PIANO, "Tastenverdunkelung fertig...\n");
}

void TastaturH::neue_Animation(HWND hWnd, HDC memdc, int Kontext, char (*Ausleseaktion)(int, int))
{
	for (int i = 0; i < 128; i++)
	{
		char neuer_Status = Ausleseaktion(Kontext, i);
		if (Status[i] && !neuer_Status)
		{
			Tastenverdunkelung(hWnd, memdc, i, 0);
		}
		else if (!Status[i] && neuer_Status)
		{
			Tastenerleuchtung(hWnd, memdc, i, 0);
		}
		Status[i] = neuer_Status;
	}
};

/*extern "C"
{*/
	// #include "Tastatur.h"

    TastaturH* /*DLLIMPORT*/ erzeuge_Tastatur(RECT* rec)
	{
		///RECT rec = { l, t, r, b };
		return new TastaturH(rec, 30/*((rec->bottom - rec->top) * 2 ) / 3*/, 0, 17);
	};

    TastaturH* erzeuge_Tastatur2(RECT* rec)
	{
		return new TastaturH(rec, 30, 0, 10);
	};

	void /*DLLIMPORT*/ loesche_Tastatur(TastaturH* t)
	{
		delete t;
	};

	void loesche_Tastatur2(TastaturH* t)
	{
		delete t;
	};	

	void zeichne_Tastatur2(HDC DC, TastaturH* t)
	{
		assert(DC);
		HRGN rgn = CreateRectRgn(t->Rahmen()->left, t->Rahmen()->top - ABSTAND_LEGENDE, t->Rahmen()->right, t->Rahmen()->bottom);
        ::SelectClipRgn(DC, rgn);
		g_areal(DC, 0, t->Rahmen()->top - ABSTAND_LEGENDE, t->Rahmen()->right, t->Rahmen()->bottom, 0x261636);
		{
			HPEN hpen = CreatePen(PS_SOLID, 1, 0xFFFFFF);
			SelectObject(DC, hpen);
			for (int i = 0; i < 128; i++) 
			{
				t->Tastenbild(DC, i);
			}
			DeleteObject(hpen);
		}
		{
			::SelectClipRgn(DC, rgn);
			HPEN hpen = CreatePen(PS_SOLID, 1, Markierungsfarbe);
			SelectObject(DC, hpen);
/* 			int nt, ee; float ss;
			int s = -1; int e = -1; int x = -1;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD0, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "0"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD1, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "1"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD2, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "2"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD3, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "3"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD4, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "4"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD5, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "5"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD6, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "6"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD7, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "7"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD8, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "8"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen);
			virtuelle_Taste_uebersetzen(VK_NUMPAD9, &nt, &ee, &ss); if (nt >= 0) x = t->Markerlinie(DC, nt, "9"); if (x >= 0) e = x; if (s < 0) s = e;
			SelectObject(DC, hpen); */
			///if (s >= 0 && e >= 0) t->Verbindungslinie(DC, s, e);
			DeleteObject(hpen);
		}
        //DeleteObject(rgn);
		//rgn = CreateRectRgn(0, 0, 4000, 2000);
        ::SelectClipRgn(DC, NULL);
        DeleteObject(rgn);
    };
	
	void /*DLLIMPORT*/ zeichne_Tastatur(HDC DC, TastaturH* t) { zeichne_Tastatur2(DC, t); };

    void /*DLLIMPORT*/ setze_Startspalte_der_Tastatur(TastaturH* t, int sp)
    {
    	t->setze_Startspalte(sp);
    };
    
    void setze_Startspalte_der_Tastatur2(TastaturH* t, int sp)
    {
    	t->setze_Startspalte(sp);
    };
 
    int /*DLLIMPORT*/ ermittle_Spaltenbreite_der_Tastatur(TastaturH* t)
    {
    	return t->ermittle_Spaltenbreite();
    };
 
    int ermittle_Spaltenbreite_der_Tastatur2(TastaturH* t)
    {
    	return t->ermittle_Spaltenbreite();
    };

    void neue_Animation_der_Tastatur(HWND hWnd, HDC DC, TastaturH* t, int Kontext, char (*Ausleseaktion)(int, int))
    {
		HRGN rgn = CreateRectRgn(t->Rahmen()->left, 0, t->Rahmen()->right, t->Rahmen()->bottom);
        ::SelectClipRgn(DC, rgn);
    	t->neue_Animation(hWnd, DC, Kontext, Ausleseaktion);
        DeleteObject(rgn);
    };

    int /*DLLIMPORT*/ ermittle_Tastaturtaste(TastaturH* t, int x)
    {
    	return t->X_zu_Taste(x);
    };

    int ermittle_Tastaturtaste2(TastaturH* t, int x, int y)
    {
    	return t->XY_zu_Taste(x, y);
    };
    
    void setze_Trommelflag(TastaturH* t, int flag)
    {
    	t->setze_Trommelflag(flag);
    };
  /*};*/
















