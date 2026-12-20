// -----------------------------------------------------------
//
// 
//				Pianoumgebung.cpp
// 
// 
// -----------------------------------------------------------

#include <assert.h>
#include <windows.h>
#include <winuser.h>

#include "../../DieMappe/StandaloneApp/Resource.h"

#include "Pianoumgebung.h"

Pianoeditorauswahl::Pianoeditorauswahl(HINSTANCE hInstance)
{
	this->Anzahl_Knoepfe = 8;
	s.cx = 40; s.cy = 26;
	BMPHandles[0] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP14));		// PFEIL_1
	BMPHandles[1] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP15));		// PFEIL_2
	BMPHandles[2] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP16));		// PFEIL_3
	BMPHandles[3] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP17));		// PFEIL_4
	BMPHandles[4] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP20));		// SPIEL_EINS
	BMPHandles[5] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP21));		// SPIEL_MEHR
	BMPHandles[6] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP9));		// Schrittpfeil_unten
	BMPHandles[7] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP10));		// Schrittpfeil_oben
	assert(BMPHandles[0]);
}

Pianoeditorauswahl::~Pianoeditorauswahl()
{
}


/*

// Pianoumgebung.m

#include "Pianofenster.h"
#include "Pianoumgebung.h"
#include "../../C/GUI/Tips.h"

extern Pianofenster* DasPianofenster;

#define NPIANOKNOEPFE 9

@implementation Pianoeditorauswahl : Auswahlfenster
- (id) init: (HDC) dc: (Pythonruf) r
	{
		if (!(self = [super init: dc])) return nil;
		DerPythonruf = r;
		self->Anzahl_Knoepfe = NPIANOKNOEPFE;
		s.cx = 40; s.cy = 26;
		BMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "SPUREN");
		BMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "NOTEN");
		BMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "LISTE");
		BMPHandles[3] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEILO");
		BMPHandles[4] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEILU");
		BMPHandles[5] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL2");
		BMPHandles[6] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL1");
		BMPHandles[7] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL4");
		BMPHandles[8] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL3");
		//int i; for (i = 0; i < NPIANOKNOEPFE; i++) Tiptexte[i] = Luatipp(i, "Pianoeditortipp");
		return self;
	};
- (void) OnLeftDown: (int) x
	{
		int w = x / Kastenbreite;
		switch (w)
		{
			case 0: auf_Spurfenster_umschalten(); break;
			case 1: auf_Notenfenster_umschalten(); break;
			case 2: auf_Listenfenster_umschalten(); break;
			case 3: DerPythonruf(PYTH_GLOBAL, PYTH_SPUR_ABWAERTS, 0, 0); break;
			case 4: DerPythonruf(PYTH_GLOBAL, PYTH_SPUR_AUFWAERTS, 0, 0); break;
			case 5: [DasPianofenster horizontal_hineinzoomen]; break;
			case 6: [DasPianofenster horizontal_hinauszoomen]; break;
			case 7: [DasPianofenster vertikal_hineinzoomen]; break;
			case 8: [DasPianofenster vertikal_hinauszoomen]; break;
		};
	};
@end

*/


Pianomausmodifenster::Pianomausmodifenster()
{
}

Pianomausmodifenster::~Pianomausmodifenster()
{
}	

void Pianomausmodifenster::zeichnen(Graphics* graphics)
{
	Menueknopf::zeichnen(graphics, L"Mausmodus");
		// ermittle_Mausmodusnamen([DasPianofenster Mausmodus])];
}


/*

extern Pianofenster* DasPianofenster;

@implementation Pianomausmodifenster : Menueknopf
- (id)init
{
	if (!(self = [super init])) return nil;
	Tiptext = Luatipp(1, "Pianodisplaytipp");
	return self;
};
-(void)zeichnen
{
	[self zeichnen : Mausmodusname([DasPianofenster Mausmodus])] ;
};
-(int)OnWmCommand: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	[DasPianofenster setze_Mausmodus : w] ;
	return 0;
};
@end

@implementation Pianoaufloesungsfenster : Menueknopf
- (id)init
{
	if (!(self = [super init])) return nil;
	Tiptext = Luatipp(2, "Pianodisplaytipp");
	return self;
};
-(void)zeichnen
{
	char c[32];
	sprintf(c, "Snap : %s", Snapname([DasPianofenster Snap]));
	[self zeichnen : c] ;
};
-(int)OnWmCommand: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	[DasPianofenster setze_Snap : w] ;
	return 0;
};
@end

@implementation Pianolaengenfenster : Menueknopf
- (id)init
{
	if (!(self = [super init])) return nil;
	Tiptext = Luatipp(3, "Pianodisplaytipp");
	return self;
};
-(void)zeichnen
{
	char c[32];
	sprintf(c, "Length : %s", Snapname([DasPianofenster Einfuegelaenge]));
	[self zeichnen : c] ;
};
-(int)OnWmCommand: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	[DasPianofenster setze_Einfuegelaenge : w] ;
	return 0;
};
@end

@implementation Pianomaustonhoehenfenster : Menueanzeige
- (const char*)ermittle_Fuellfarbenname { return "SCHWARZ"; };
-(void)zeichnen
{
	char c[32];
	sprintf(c, "--");
	[self zeichnen : c] ;
};
-(void)zeichne_Text: (char*)c;
{
	[self zeichnen : c] ;
};
@end

*/


















