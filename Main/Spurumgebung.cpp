// -----------------------------------------------------------
//
// 
//				Spurumgebung.cpp
// 
// 
// -----------------------------------------------------------

#include <assert.h>
#include <windows.h>
#include "winuser.h"

#include "../../DieMappe/StandaloneApp/Resource.h"

#include "Spurumgebung.h"

Spureditorauswahl::Spureditorauswahl(HINSTANCE hInstance)
{
	this->Anzahl_Knoepfe = 6;
	s.cx = 40; s.cy = 26;
	BMPHandles[0]  = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP14));		// PFEIL_1
	BMPHandles[1]  = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP15));		// PFEIL_2
	BMPHandles[2]  = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP16));		// PFEIL_3
	BMPHandles[3]  = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP17));		// PFEIL_4
	BMPHandles[4]  = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP18));		// PFEIL_5
	BMPHandles[5]  = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP19));		// PFEIL_6
	assert(BMPHandles[0]);
}

Spureditorauswahl::~Spureditorauswahl()
{
}


/*

// Spurumgebung.m

#include "Spurfenster.h"
#include "Spurumgebung.h"
#include "../Plugins/Polysynthfenster.h"

extern Spurfenster* DasSpurfenster;

@implementation Spureditorauswahl : Auswahlfenster
- (id) init: (HDC) dc: (Pythonruf) r
	{
		if (!(self = [super init: dc])) return nil;
		DerPythonruf = r;
		self->Anzahl_Knoepfe = 11;
		s.cx = 40; s.cy = 26;
		BMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "MODULE");
		BMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "MIXER");
		BMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "ZEIGEINS");
		BMPHandles[3] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEILU");
		BMPHandles[4] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEILO");
		BMPHandles[5] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEILR");
		BMPHandles[6] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEILL");
		BMPHandles[7] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL2");
		BMPHandles[8] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL1");
		BMPHandles[9] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL4");
		BMPHandles[10] = LoadBitmap(GetModuleHandle("Leinwand"), "PFEIL3");
		assert(BMPHandles[0]);
		//int i; for (i = 0; i < 6; i++) Tiptexte[i] = Luatipp(i, "Spureditortipp");
		return self;
	};
- (void) OnLeftDown: (int) x
	{
		int w = x / Kastenbreite;
		int sel, as;
		switch (w)
		{
			case 0: [DasSpurfenster Fenster_fuer_Plugin]; break;
			case 1: auf_Mixerfenster_umschalten(); break;
			case 2: sel = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
					assert(sel >= 0);
					as = DerPythonruf(PYTH_PPARAMS, PYTH_IST_AUDIOSPUR, sel, 0);
					if (as)
					{
						auf_Audiofenster_umschalten();
					}
					else
					{
						auf_bevorzugten_Einzeleditor_umschalten();
					}
					break;
			case 3: [DasSpurfenster Spur_aufwaerts]; break;
			case 4: [DasSpurfenster Spur_abwaerts]; break;
			case 5: [DasSpurfenster Part_nach_hinten]; break;
			case 6: [DasSpurfenster Part_nach_vorne]; break;
			case 7: [DasSpurfenster horizontal_hineinzoomen]; break;
			case 8: [DasSpurfenster horizontal_hinauszoomen]; break;
			case 9: [DasSpurfenster vertikal_hineinzoomen]; break;
			case 10: [DasSpurfenster vertikal_hinauszoomen]; break;
		};
	};
@end

// GRVRST          BITMAP  "Bitmaps/GrvRst.bmp"
// GRVCPY          BITMAP  "Bitmaps/GrvCpy.bmp"
// GRVRDDV         BITMAP  "Bitmaps/GrvRdDv.bmp"
// GRVRDAC         BITMAP  "Bitmaps/GrvRdAc.bmp"
// GRVRDGRPDV      BITMAP  "Bitmaps/GrvRdGrpDev.bmp"
// GRVRDGRPAC      BITMAP  "Bitmaps/GrvRdGrpAcc.bmp"
// GRVRDSUBDV      BITMAP  "Bitmaps/GrvRdSubDev.bmp"
// GRVRDSUBAC      BITMAP  "Bitmaps/GrvRdSubAcc.bmp"
/*
@implementation Spurpluginwahl1 : Auswahlfenster
- (id) init
	{
		if (!(self = [super init])) return nil;
		self->Anzahl_Knoepfe = 4;
		s.w = 40; s.h = 26;
		BMPHandles[0] = LoadBitmap(GetModuleHandle(0), "GRVRST");
		BMPHandles[1] = LoadBitmap(GetModuleHandle(0), "GRVCPY");
		BMPHandles[2] = LoadBitmap(GetModuleHandle(0), "GRVRDDV");
		BMPHandles[3] = LoadBitmap(GetModuleHandle(0), "GRVRDAC");
		int i; for (i = 0; i < 4; i++) Tiptexte[i] = Luatipp(i, "Spurplugintipp");
		return self;
	};
- (void) OnLeftDown
	{
		int x = letzte_Mausposition.x / Kastenbreite;
		switch (x)
		{
			case 0: [DasSpurfenster Groove_zuruecksetzen]; break;
			case 1: [DasSpurfenster Groove_ersten_Schlag_kopieren]; break;
			case 2: [DasSpurfenster Groove_Abweichung_reduzieren]; break;
			case 3: [DasSpurfenster Groove_Akzente_reduzieren]; break;
		};
	};
@end

@implementation Spurpluginwahl2 : Auswahlfenster
- (id) init
	{
		if (!(self = [super init])) return nil;
		self->Anzahl_Knoepfe = 4;
		s.w = 40; s.h = 26;
		BMPHandles[0] = LoadBitmap(GetModuleHandle(0), "GRVRDGRPDV");
		BMPHandles[1] = LoadBitmap(GetModuleHandle(0), "GRVRDGRPAC");
		BMPHandles[2] = LoadBitmap(GetModuleHandle(0), "GRVRDSUBDV");
		BMPHandles[3] = LoadBitmap(GetModuleHandle(0), "GRVRDSUBAC");
		int i; for (i = 0; i < 4; i++) Tiptexte[i] = Luatipp(i + 4, "Spurplugintipp");
		return self;
	};
- (void) OnLeftDown
	{
		int x = letzte_Mausposition.x / Kastenbreite;
		switch (x)
		{
			case 0: [DasSpurfenster Groove_Schlaege_angleichen]; break;
			case 1: [DasSpurfenster Groove_Subschlaege_angleichen]; break;
			case 2: [DasSpurfenster Groove_Akzente_angleichen]; break;
			case 3: [DasSpurfenster Groove_Subakzente_angleichen]; break;
		};
	};
@end
*/


