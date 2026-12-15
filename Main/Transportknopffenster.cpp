// Transportknopffenster.m

#include <assert.h>
#include <windows.h>
#include "winuser.h"

#include "../../DieMappe/StandaloneApp/Resource.h"

#include "Transportknopffenster.h"
// #include "../C/Grafik/Farbwerte.h"
// #include "../C/GUI/Tips.h"
// #include "Hauptfenster.h"

Transportwerkzeuge::Transportwerkzeuge(HINSTANCE hInstance)
{ 
	this->Anzahl_Knoepfe = 4;
	s.cx = 40; s.cy = 50;

	BMPHandles[0] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP1)); // PLAY
	BMPHandles[1] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP3)); // STOP
	BMPHandles[2] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP5)); // CONT
	BMPHandles[3] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP7)); // RECO

	altBMPHandles[0] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP2)); // PLAY_M
	altBMPHandles[1] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP4)); // STOP_M
	altBMPHandles[2] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP6)); // CONT_M
	altBMPHandles[3] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP8)); // RECO_M

	assert(BMPHandles[0]);
	
	// char lokaler_Text[64];
	// snprintf(lokaler_Text, 64, "BITMAP %p\n", (void*) BMPHandles[0]);
	// MYMESSAGE(lokaler_Text, "Message");
}
Transportwerkzeuge::~Transportwerkzeuge()
{
}

void Transportwerkzeuge:: Playaktion()
{
	// MessageBoxA(NULL, "Playaktion!", "Success", MB_OK);
	/* int z = DerPythonruf(PYTH_TRANSPORT, PYTH_SEQUENZERZUSTAND, 0, 0);
	if (z) return;
	int res = DerPythonruf(PYTH_TRANSPORT, PYTH_PLAY, 0, 0);
	if (res)
	{
		*/
		this->anschalten(0);
		//Sequenzermenue_abhaken(0, 1);
		// [self ausschalten : 1] ;
		//Sequenzermenue_abhaken(1, 0);
		// [self ausschalten : 2] ;
		//Sequenzermenue_abhaken(2, 0);
		// this->zeichnen();
		/*
	} */
}

void Transportwerkzeuge::Maus_unten_links(int x)
{
	// MessageBoxA(NULL, "Maus_unten_links!", "Success", MB_OK);
	int w = xrel(x) / Kastenbreite;
	switch (w)
	{
		case 0: this->Playaktion(); break;
		// case 1: [self Stoppaktion] ; break;
		// case 2: [self Fortsetzaktion] ; break;
		// case 3: [self Aufnahmeaktion] ; break;
	};
};

// extern Hauptfenster* DasHauptfenster;
/*
@implementation Transportwerkzeuge : Auswahlfenster
- (id) init: (HDC) dc: (Pythonruf) r
	{
		if (!(self = [super init: dc])) return nil;
		DerPythonruf = r;

		self->Anzahl_Knoepfe = 4;
		BMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), );
		BMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), );
		BMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), );
		BMPHandles[3] = LoadBitmap(GetModuleHandle("Leinwand"), );
		altBMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "PLAYM");
		altBMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "STOPM");
		altBMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "CONTM");
		altBMPHandles[3] = LoadBitmap(GetModuleHandle("Leinwand"), "RECOM");
		int i; for (i = 0; i < 4; i++) Tiptexte[i] = Luatipp(i, "Transportfenstertipp");
		[self anschalten: 1];
		
		Class class = (Class) objc_getClass("Quadmarkierer");
		MeinMarkierer = (id) class_createInstance(class, 0);
		COLORREF colors[4];
		colors[0] = ist_Farbe("HELLROT");
		colors[1] = ist_Farbe("HELLBLAU");
		colors[2] = ist_Farbe("HELLGELB");
		colors[3] = ist_Farbe("HELLGRUEN");
		[MeinMarkierer init: (COLORREF*) &colors: [DasHauptfenster GetHandle]];
		
		letzter_Schlag = -1;
		
		return self;
	};
- (void) zeige_Schlag: (int) sg
	{ 
	    int pos = 4 - maxmin(1, 4, sg);
		if (pos != letzter_Schlag)
		{
		    //printf(">>%d>>", sg);
            letzter_Schlag = pos;
            RECT r = { pos * Kastenbreite, 0, Kastenbreite * (pos + 1), [MeineGrenzen Height] };
            [MeinMarkierer zeichne: MeineGrenzen: MeinDC: &r: pos];
		}
	};
- (void) zeichnen
	{ 
	    [super zeichnen];
		[MeinMarkierer auf_0];
		letzter_Schlag = -1;
		//[MeinMarkierer zeichne: MeineGrenzen: MeinDC: 0];
	};
- (void) Playaktion
	{
		int z = DerPythonruf(PYTH_TRANSPORT, PYTH_SEQUENZERZUSTAND, 0, 0);
		if (z) return;
		int res = DerPythonruf(PYTH_TRANSPORT, PYTH_PLAY, 0, 0);
		if (res)
		{
		    [self anschalten: 0]; 
            //Sequenzermenue_abhaken(0, 1);
            [self ausschalten: 1]; 
            //Sequenzermenue_abhaken(1, 0);
            [self ausschalten: 2]; 
            //Sequenzermenue_abhaken(2, 0);
            [self zeichnen]; 
		}
	};
- (void) Stoppaktion
	{
		DerPythonruf(PYTH_TRANSPORT, PYTH_STOP, 0, 0);
		//alle_Sequenzerfenster_neuzeichnen(1);
		[self exklusiv_anschalten: 1]; [self zeichnen]; 
	};
- (void) Fortsetzaktion
	{
		int z = DerPythonruf(PYTH_TRANSPORT, PYTH_SEQUENZERZUSTAND, 0, 0);
		if (z) return;
		DerPythonruf(PYTH_TRANSPORT, PYTH_CONT, 0, 0);
		//Sequenzer_fortsetzen();
		[self ausschalten: 0]; 
		//Sequenzermenue_abhaken(0, 0);
		[self ausschalten: 1]; 
		//Sequenzermenue_abhaken(1, 0);
		[self anschalten: 2]; 
		//Sequenzermenue_abhaken(2, 1);
		[self zeichnen]; 
	};
- (void) Aufnahmeaktion
	{
		int z = DerPythonruf(PYTH_TRANSPORT, PYTH_SEQUENZERZUSTAND, 0, 0);
		if (z) return;
		int res = DerPythonruf(PYTH_TRANSPORT, PYTH_TREC, 0, 0);//Sequenzer_stoppen();
		if (!res) 
		{
			[self ausschalten: 3];  
			[self Stoppaktion];
		}
		else 
		{
			[self anschalten: 3]; 
		}
		[self zeichnen]; 
	};
- (void) OnLeftDown: (int) x
	{
		int w = x / Kastenbreite;
		switch (w)
		{
			case 0: [self Playaktion]; break;
			case 1: [self Stoppaktion]; break;
			case 2: [self Fortsetzaktion]; break;
			case 3: [self Aufnahmeaktion]; break;
		};
	};
@end
	

cr .( Lade Transportknopffenster ... )

needs Forth/Grafik/Knopffenster.f

:Class Transportknopffenster <super Knopffenster

:M WM_LBUTTONDOWN ( h m w l -- res )
	set-mousexy
	mousex Kastenbreite /
	CASE
		0 OF Sequenzerstart ENDOF
		1 OF Sequenzerstopp ENDOF
		2 OF Sequenzerconti ENDOF
	ENDCASE
	0 ;M

;Class

:Class Transportmodusknopffenster <super Knopffenster

:M WM_LBUTTONDOWN ( h m w l -- res )
	set-mousexy
	mousex Kastenbreite /
	CASE
		2 OF Metronomumschaltung ENDOF
	ENDCASE
	0 ;M

;Class

cr .( Transportknopffenster geladen ... )

:Class Transportmoduswerkzeuge <super Transportmodusknopffenster

:M ClassInit:   ( -- )
	ClassInit: super
	3 to Anzahl_Knoepfe
	40 30 setze_Bitmapmaße: self
;M

;Class 
*/

