#pragma once

#include <objidl.h>
#include <gdiplus.h>
using namespace Gdiplus;

#include "Windows.h"
#include "Displays.h"

class Menueknopf
{
protected:
	Display* MeinDisplay;
	// const char* Tiptext;

public:
	Menueknopf();
	virtual ~Menueknopf();

	void neue_Grenzen(RectF*);
	void zeichnen(Graphics*, const WCHAR*);
};

class Menueanzeige : public Child_Window
{
	// Display * MeinDisplay;
};
// - (id)init : (HDC)dspdc;
// -(void)neue_Grenzen: (RECT*)r0;
// -(void)zeichnen: (const char*)c;
// @end

class Editordisplay : public Display
{
protected:
	// HMENU CurrentPopup = NULL;

public:
	virtual void neue_Grenzen(RECT* r)
	{
		__super::neue_Grenzen(r);
	};

	RectF* ermittle_Grenzen() { return __super::ermittle_Grenzen(); }
};

class Editorsubfenster: public Editordisplay
{

};

/*
#include "../Grafik/Rahmenfenster.h"
#include "../Grafik/Dialogvorlagen.h"
#include "MIDI-Editor-Dialoge.h"
#include "../../C/ALE/ALE-Funcs.h"
#include "../Pythdef.def"
#include "Msecleiste.h"
#include "Taktleiste.h"

#define ZEITLEISTEHOEHE 30
#define TAKTLEISTEHOEHE 70 
extern RECT Msecleistenrect;
extern RECT Taktleistenrect;
extern Msecleiste* MeineMsecleiste;
extern Taktleiste* MeineTaktleiste;

typedef int CALLBACK (*Pythonruf) (int, int, int, int);

@protocol Editorfenster
- (id) init: (Pythonruf) r;
- (void) On_Init;
- (void) MinSize: (SIZE*) s;
- (void) MaxSize: (SIZE*) s;
- (void) StartSize: (SIZE*) s;
- (void) On_Size: (int) w;
- (void) RefreshAll;
- (void) planen;
- (void) zeichnen;
- (void) Positionsdarstellung_aktualisieren;
- (void) Start: (Window*) p;
@end

@protocol Editorsubfenster
- (id) init: (HDC) dc: (Pythonruf) r;
- (void) planen;
- (void) zeichnen;
@end

@interface Msecrahmen : Child_Window
    {
    }
@end

@interface Taktrahmen : Child_Window
    {
    }
@end

@interface Absolutrahmenfenster : Rahmenfenster
    {
        Msecrahmen* MeinMsecrahmen;
        Viereck* Msecrect;
    }
- (void) Zeitleiste_neu_begrenzen;
- (void) UpdateLeiste;
- (void) RefreshLeiste;
- (void) Zeitleiste_ausschalten;
- (Viereck*) GetDisplayviereck;
@end

*/

class Taktrahmenfenster : public Rahmenfenster
{

};

/*

@interface Taktrahmenfenster : Kinderrahmenfenster
    {
        Msecrahmen* MeinMsecrahmen;
        Taktrahmen* MeinTaktrahmen;
        Viereck* Msecrect;
        Viereck* Taktrect;
    }
- (void) Zeitleisten_neu_begrenzen;
- (void) UpdateLeisten;
- (void) RefreshLeisten;
- (void) Zeitleisten_ausschalten;
- (Viereck*) GetDisplayviereck;
@end

@interface Einzelspureditor : Taktrahmenfenster
- (void) zeichne_Titel;
@end

void auf_Listenfenster_umschalten();
void auf_Notenfenster_umschalten();
void auf_Spurfenster_umschalten();
void auf_Pianofenster_umschalten();
void auf_Mixerfenster_umschalten();
void auf_Audiofenster_umschalten();
void auf_bevorzugten_Einzeleditor_umschalten();

@interface Noteneditor : STObject
{
	NotenDialog* DerNotenDialog;
	int alte_Taste;
	int alter_Kanal;
}
- (id) init: (Display*) d;
///- (void) Start: (HWND) hWnd;
- (void) zeigen: (int) Zeit: (DecodierteBotschaft) d: (int) Info;
- (void) abfragen;
@end

/ ***************************************************************************** /
/ 
typedef struct
{
	int sz1; int sz2;
	int sw1; int sw2;
} Linealkasten; /

typedef struct
{
	int sz1; int sz2;
	int sw1; int sw2;
} Linealkasten;

/ @interface Linealist : STObject
	{
		BOOL Kastenzug;
		int LinealX;
		int LinealY;
		Viereck* Fokusrect;
		int LinealStartzeit;
		int LinealStoppzeit;
		int LinealStartwert;
		int LinealStoppwert;
	}
- (id) init;
- (void) LinealStartzeit: (int) i;
- (void) LinealStoppzeit: (int) i;
- (void) LinealStartwert: (int) i;
- (void) LinealStoppwert: (int) i;
- (void) Rahmen_starten: (int) x: (int) y;
- (BOOL) Rahmen_veraendern: (int) x: (int) y: (RECT*) r;
- (void) Rahmen_zeichnen: (WinDC*) MeinDC: (RECT*) r;
- (BOOL) Rahmen_abfragen: (Linealkasten*) lk;
@end /
	
@interface Linealist : STObject
	{
		BOOL Kastenzug;
		int LinealX;
		int LinealY;
		Viereck* Fokusrect;
		int LinealStartzeit;
		int LinealStoppzeit;
		int LinealStartwert;
		int LinealStoppwert;
	}
- (id) init;
- (void) LinealStartzeit: (int) i;
- (void) LinealStoppzeit: (int) i;
- (void) LinealStartwert: (int) i;
- (void) LinealStoppwert: (int) i;
- (void) Rahmen_starten: (int) x: (int) y;
- (BOOL) Rahmen_veraendern: (int) x: (int) y: (RECT*) r;
- (void) Rahmen_zeichnen: (WinDC*) MeinDC: (RECT*) r: (RECT*) grenzen;
- (BOOL) Rahmen_abfragen: (Linealkasten*) lk;
@end

/ ***************************************************************************** /

#ifndef GUIELEMENT_H
#define GUIELEMENT_H

#include "C:\MinGW\lib\gcc\mingw32\6.3.0\include\objc\Object.h"

#include "../../C-Includes/Macros.h"

#include "../Grafik/Window.h"
#include "../Grafik/Colors.h"
#include "../../C/GUI/Namen.h"
#include "../../C/Grafik/Farbwerte.h"
//#include "../../Cpp/Grafik/Tooltips.h"
#include "Regler.h"

*/

class GUIFaerber
{
public:
	COLORREF Hintergrund;
};

/*

@interface GUIFaerber : Object
    {
        ColorObject* Hintergrund;
        ColorObject* Linien;
        ColorObject* Linien2a;
        ColorObject* Linien2b;
        ColorObject* Linien2c;
        ColorObject* Raster;
        ColorObject* Textfarbe;
        ColorObject* Marker1;
        ColorObject* Marker2;
        ColorObject* Hintergrundtext;
    }
- (id) init;
- (ColorObject*) Hintergrund;
- (ColorObject*) Linien;
- (ColorObject*) Linien2a;
- (ColorObject*) Linien2b;
- (ColorObject*) Linien2c;
- (ColorObject*) Raster;
- (ColorObject*) Textfarbe;
- (ColorObject*) Marker1;
- (ColorObject*) Marker2;
- (ColorObject*) Hintergrundtext;
@end

extern GUIFaerber* DerFaerber;

extern int letzte_Parameternummer;
extern int letzte_Komponentennummer;
extern PLUGHANDLE letztes_Pluginobjekt;

*/

class GUISchneiderei;
class Parameter;

class GUIElement : public Viereck
{
};

/*

@interface GUIElement : Viereck
    {
        GUISchneiderei* MeineSchneiderei;
        Parameter* MeinParameter;
        Regler* MeinRegler;
        int Kastenbreite;
        int Kastenhoehe;
        int Kaesten_horizontal;
        int Kaesten_vertikal;
        Viereck* Pfeile[6];
        Viereck* Schrift_oben;
        Viereck* Schrift_unten;
        Viereck* gerastert;
        POINT Mittelpunkt;
        PLUGHANDLE Pluginobjekt;
        int Komponentennummer;
        int Parameternummer;
        HWND Handle_des_Parentfensters;
        Uebersetzer ue;
        COLORREF gColor1;
        COLORREF gColor2;
        char Tiptext[256];
        //TooltipInfo tipInfo;
        Viereck* Nullsymbol;
        int CommandOffset;
    }
- (BOOL) bin_Listenelement;
- (void) setze_IDs: (int) prn: (int) kn: (PLUGHANDLE) pln;
- (void) setze_Parameter: (Parameter*) p;
- (void) Uebersetzer: (Uebersetzer) ue0;
- (int) Parameternummer;
- (void) neuer_Umfang: (GUISchneiderei*) s;
- (BOOL) enthaelt_Matrix;
- (void) rastern: (int) nx: (int) ny;
- (void) aufschalten: (int) x: (int) y;
- (int) anwaehlen: (int) x: (int) y;
- (void) beim_umschalten: (int) x: (int) y;
- (void) merken;
- (void) umschalten: (int) xoff: (int) yoff;
- (void) verfolgen: (int) x: (int) y;
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
- (void) setze_Elternhandle: (HWND) h;
- (int) reglerabhaengig_veraendern: (POINT*) diff;
- (int) distanzabhaengig_veraendern: (int) x: (int) y: (float) delta;
- (int) absolut_veraendern: (int) d;
- (int) prozentual_veraendern: (float) f;
- (void) setzen: (int) n;
- (int) Reglerindex;
- (int) Reglerwert: (int) idx;
- (int) Matrizenindex;
- (int) Matrizenwert: (int) idx;
- (void) setze_Tipptext: (const char*) c;
- (void) loesche_Tipp;
- (void) neue_Tiptextversetzung: (int) Versetzung;

// :M setze_Wert: ( n -- ) setze_Wert: [ MeinParameter ] ;M \ Listenelemente müssen von außen verändert werde
- (void) drucke_Raster: (WinDC*) mdc: (int) x: (int) y;
// :M .Querstreben:        ( -- ) { dc \ -- }

        // GELB LineColor: [ dc ]

        // right: gerastert left: gerastert
        // ?DO
                // bottom: gerastert top: gerastert
                // ?DO
                        // j 1+ i Kastenhoehe + 1-  moveto: [ dc ]
                        // j Kastenbreite + 1- i 1+ lineto: [ dc ]
                // Kastenhoehe +LOOP
        // Kastenbreite +LOOP

        // ;M
- (void) drucke_Markierung: (WinDC*) mdc: (int) idx;
- (void) drucke_Ziffer: (WinDC*) mdc: (int) ix: (int) iy: (int) w;

// :M .Flare:      ( -- ) { wert dc idx \ ix iy -- }
        // idx Kästen_vertikal /mod to ix to iy
        // left ix Kastenbreite * + 3 +
        // top  iy Kastenhoehe  * + 6 +
        // over Kastenbreite +
        // over Kastenhoehe  + 1-
        // SetRect: Ziffernviereck

        // wert 0 <# [char] x hold # #>
        // Ziffernviereck [ DT_CENTER DT_VCENTER or DT_SINGLELINE or ] literal
        // DrawText: [ dc ]

        // ;M

// :M .Velo:       ( -- ) { wert dc idx \ ix iy -- }
        // idx Kästen_vertikal /mod to ix to iy
        // left ix Kastenbreite * + 3 +
        // top  iy Kastenhoehe  * + 6 +
        // over Kastenbreite +
        // over Kastenhoehe  + 1-
        // SetRect: Ziffernviereck

        // wert
        // CASE
                // 1 OF s" ppp"    ENDOF
                // 2 OF s" pp"    ENDOF
                // 3 OF s" p"    ENDOF
                // 4 OF s" mp"    ENDOF
                // 5 OF s"  "    ENDOF
                // 6 OF s" mf"    ENDOF
                // 7 OF s" f"    ENDOF
                // 8 OF s" ff"    ENDOF
                // 9 OF s" fff"    ENDOF
        // ENDCASE \ 0 <# # #> Ziffernviereck
        // Ziffernviereck [ DT_CENTER DT_VCENTER or DT_SINGLELINE or ] literal
        // DrawText: [ dc ]

        // ;M

// :M .Tonklasse:  ( -- ) { wert dc idx \ ix iy -- }
        // idx Kästen_vertikal /mod to ix to iy
        // left ix Kastenbreite * + 3 +
        // top  iy Kastenhoehe  * + 6 +
        // over Kastenbreite +
        // over Kastenhoehe  + 1-
        // SetRect: Ziffernviereck

        // wert
        // CASE
                // 1  OF s" C  "    ENDOF
                // 2  OF s" C# "    ENDOF
                // 3  OF s" D  "    ENDOF
                // 4  OF s" D# "    ENDOF
                // 5  OF s" E  "    ENDOF
                // 6  OF s" F  "    ENDOF
                // 7  OF s" F# "    ENDOF
                // 8  OF s" G  "    ENDOF
                // 9  OF s" G# "    ENDOF
                // 10 OF s" A  "    ENDOF
                // 11 OF s" A# "    ENDOF
                // 12 OF s" B  "    ENDOF
        // ENDCASE \ 0 <# # #> Ziffernviereck
        // Ziffernviereck [ DT_CENTER DT_VCENTER or DT_SINGLELINE or ] literal
        // DrawText: [ dc ]
// ;M
- (void) drucke_Schieber: (WinDC*) mdc: (int) n: (int) idx: (int) x: (int) y;
@end

@interface Listenelement : GUIElement
    {
        HMENU MeinMenue;
    }
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
- (int) neuregeln: (POINT*) diff;
- (void) beim_umschalten: (int) xoff: (int) yoff;
@end

@interface Algoelement : Listenelement
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
@end

@interface Zahlenelement : GUIElement
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
- (int) reglerabhaengig_veraendern: (POINT*) diff;
- (int) distanzabhaengig_veraendern: (int) x: (int) y: (float) delta;
- (int) absolut_veraendern: (int) d;
- (int) prozentual_veraendern: (float) f;
@end

@interface VSTKontrolle : Zahlenelement
- (void) auf_DC_zeichnen: (WinDC*) mdc;
@end

@interface Knopfmatrix : GUIElement
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
- (void) beim_umschalten: (int) xoff: (int) yoff;
@end

@interface unipolRegler : GUIElement
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
- (void) verfolgen: (int) x: (int) y;
@end

@interface bipolRegler : GUIElement
- (void) auf_DC_zeichnen: (WinDC*) mdc: (int) x: (int) y;
- (void) verfolgen: (int) x: (int) y;
@end

/ ***************************************************************************** /

*/

/*

#ifndef PARAMETER_H
#define PARAMETER_H

#include "C:\MinGW\lib\gcc\mingw32\6.3.0\include\objc\Object.h"

#include "GUIElement.h"
#include "../../C-Includes/Typen.h"

*/

class beidseitig_verlinktes_Listenelement
{
protected:
	beidseitig_verlinktes_Listenelement* Vorgaenger = nullptr;
    beidseitig_verlinktes_Listenelement* Nachfolger = nullptr;

public:
	void vorwaerts_verbinden(beidseitig_verlinktes_Listenelement* x);
	void rueckwaerts_verbinden(beidseitig_verlinktes_Listenelement* x);
	void verbinden(beidseitig_verlinktes_Listenelement* x);
	beidseitig_verlinktes_Listenelement* ermittle_Vorgaenger();
	beidseitig_verlinktes_Listenelement* ermittle_Nachfolger();
};

/*

@interface beidseitig_verlinktes_Listenelement : Object
    {
        id Vorgaenger;
        id Nachfolger;
    }
- (void) vorwaerts_verbinden: (id) x;
- (void) rueckwaerts_verbinden: (id) x;
- (void) verbinden: (id) x;
- (id) Vorgaenger;
- (id) Nachfolger;
@end

*/

typedef const WCHAR* (*Stringermittlungsfunktion) (unsigned int, unsigned int);

typedef struct
{
    const WCHAR* 	            Name;
    int  			            Klasse;
    int  			            Minimalwert;
    int  			            Maximalwert;
    const WCHAR* 	            Masseinheit;
    int  			            Nachkommastellen;
    int  			            Feldbreite;
    int  			            Feldhoehe;
    unsigned int	            Spezialflags;
    Stringermittlungsfunktion   Funktion;
    unsigned int	            Referenz1;
    unsigned int	            Referenz2;
    void*  	                    Kontext;
} Paramstruct;


class Parameter :public beidseitig_verlinktes_Listenelement
{
protected:
	GUIElement* Bedienelement = nullptr;
	Paramstruct p;
	int Werte[64];
	WCHAR Wert_als_Text[32];
	int Defaultwert;
};


/*

@interface Parameter : beidseitig_verlinktes_Listenelement
    {
        GUIElement* Bedienelement;
        Param p;
        int Werte[64];
        char Wert_als_Text[32];
        int Defaultwert;
    }
- (id) init;
- (void) beladen: (Param) p0;
- (void) Wertebereich: (int) o: (int) u;
- (void) Dimensionen: (int) b: (int) h;
- (void) Name: (const char*) c;
- (void) Masseinheit: (const char*) c;
- (void) Nachkomma: (int) n;
- (void) Kontext: (PLUGHANDLE) v;
- (void) Spezial: (unsigned int) u;
- (void) Funktion: (Stringermittlungsfunktion) f;
- (void) Referenz1: (unsigned int) u;
- (void) Referenz2: (unsigned int) u;
- (GUIElement*) Bedienelement;
- (void) setze_Bedienelement: (GUIElement*) e;
- (void) setze_Wert: (int) n;
- (int) ermittle_Wert;
- (Stringermittlungsfunktion) ermittle_Funktion;
- (int*) Matrize;
- (const char*) Werteausgabe;
- (const char*) VSTStringausgabe;
- (const char*) Name;
- (int) Feldbreite;
- (int) Feldhoehe;
- (int) Maximalwert;
- (int) Minimalwert;
- (PLUGHANDLE) Kontext;
- (int) Spezialflags;
- (float) skaliert;
- (int) skalieren: (float) f;
- (void) kopiere_Matrix: (int*) mp;
- (int) Matrizenindex: (int) x: (int) y;
- (int) Matrizenwert: (int) idx;
- (void) Matrizenwert_umschalten: (int) x: (int) y: (char) a;
- (int) Reglerwert: (int) idx;
- (void) Reglerwert_aendern: (int) idx: (int) n;
- (void) setze_Wert: (int) n;
- (void) setze_Defaultwert: (int) n;
- (int) ermittle_Defaultwert;
@end


// :M Maßeinheit: ( -- n ) Maßeinheit ;M

// :M Nachkomma: ( -- n ) Nachkomma ;M

// :M Kontext: ( -- n ) Kontext ;M

// :M Minimalwert: Minimum    ;M
// :M Maximalwert: Maximum    ;M

// :M umschalten: ( -- ) Wert @ 0= Wert ! ;M


// :M Matrizenwert: ( x y -- b )
                // Matrizenindex: self Wert + c@ ;M


// ;Class


/ ***************************************************************************** /

#ifndef GUIFABRIK_H
#define GUIFABRIK_H

#include <windows.h>

#include "C:\MinGW\lib\gcc\mingw32\6.3.0\include\objc\Object.h"

#include "Parameter.h"
#include "../Grafik/Window.h"

*/

class GUISchneiderei
{
protected:
	int AnzahlZeilen;
	int AnzahlSpalten;
	int Zeile;
	int Spalte;
	Viereck Rahmen;
	POINT Ursprung;
	int Kastenbreite;
	int Kastenhoehe;
};

/*

@interface GUISchneiderei : Object
    {
        int AnzahlZeilen;
        int AnzahlSpalten;
        int Zeile;
        int Spalte;
        Viereck* Rahmen;
        POINT Ursprung;
        int Kastenbreite;
        int Kastenhoehe;
    }
- (id) init;
- (void) neu;
- (void) Umfang: (RECT*) r;
- (void) Aufteilung: (SIZE*) s;
- (void) Rahmen: (RECT*) r;
- (void) obere_Ecke: (POINT*) p;
- (void) untere_Ecke: (POINT*) p;
- (void) Fortschritt: (int) n;
@end

// :M Kastenbreite: Kastenbreite ;M
// :M Kastenhoehe:  Kastenhoehe  ;M

*/

class GUIFabrik
{
protected:
	Parameter* erster_Parameter = nullptr;
	Parameter* letzter_Parameter = nullptr;
	int CommandOffset = 0;
};

/*

@interface GUIFabrik : Object
    {
        Parameter* erster_Parameter;
        Parameter* letzter_Parameter;
        int CommandOffset;
    }
- (id) init: (int) CmdOff;
- (Parameter*) erster_Parameter;
- (void) neu;
- (void) beladen: (Param) p0;
- (void) Wertebereich: (int) o: (int) u;
- (void) Dimensionen: (int) b: (int) h;
- (void) Name: (const char*) c;
- (void) Masseinheit: (const char*) c;
- (void) Nachkomma: (int) n;
- (void) Kontext: (PLUGHANDLE) v;
- (void) Spezial: (unsigned int) u;
- (void) Funktion: (Stringermittlungsfunktion) f;
- (void) Referenz1: (unsigned int) u;
- (void) Referenz2: (unsigned int) u;
- (void) Spezial: (unsigned int) u;
- (void) abmessen: (GUISchneiderei*) s;
- (void) anfertigen: (HWND) h: (int) prn: (int) kn: (PLUGHANDLE) pln;
- (void) Tipptext: (const char*) c;
- (void) Defaultwert: (int) n;
- (void) Defaultmatrix: (int*) p;
- (void) ausraeumen;
- (void) Tips_versetzen: (int) Versetzung;
- (void) Wert: (int) n;
@end

// :M Leseiterator_auf_Anfang:     ( -- )
    // erster_Parameter
    // IF
        // erster_Parameter to letzter_Parameter
    // THEN
// ;M

// :M Leseiterator_weiterschalten: ( -- )
     // letzter_Parameter
     // IF
        // Nachfolger: letzter_Parameter to letzter_Parameter
     // THEN
// ;M
 */

/*

/ ***************************************************************************** /

#ifndef BD_RAHMEN_H
#define BD_RAHMEN_H

#include "C:\MinGW\lib\gcc\mingw32\6.3.0\include\objc\Object.h"
#include "GUIFabrik.h"
#include "GUIElement.h"

*/

class GUIElementfenster
{
public:
	// virtual WinDC* ermittle_WinDC() = 0;
	virtual HWND GetHandle() = 0;
	virtual void zeichnen() = 0;
	virtual void neuer_Wert(int n, int w) = 0;
	virtual void neuer_Gruppenreglerwert(int idx, int w) = 0;
	virtual void neuer_Matrizenwert(int idx, int w) = 0;
	virtual int GetOrigX() = 0;
	virtual int GetOrigY() = 0;
	virtual int GetScreenOffY() = 0;
};

/*

@protocol GUIElementfenster
- (WinDC*) ermittle_WinDC;
- (HWND) GetHandle;
// - (void) Maus_loslassen;
- (void) zeichnen;
- (void) neuer_Wert: (int) n: (int) w;
- (void) neuer_Gruppenreglerwert: (int) idx: (int) w;
- (void) neuer_Matrizenwert: (int) idx: (int) w;
- (int) GetOrigX;
- (int) GetOrigY;
- (int) GetScreenOffY;
@end

*/

class BDRahmen
{
protected:
	GUIElementfenster* DasFenster = nullptr;
	GUIFabrik* DieFabrik = nullptr;
	Parameter* aufgeschalteter_Parameter = nullptr;
	Parameter* rechtsgeklickter_Parameter = nullptr;
	GUIElement* letztes_Bedienelement = nullptr;
};

/*

@interface BDRahmen : Object
{
    Colorierer <GUIElementfenster>* 	DasFenster;
    GUIFabrik* 							DieFabrik;
    Parameter*							aufgeschalteter_Parameter;
    Parameter* 							rechtsgeklickter_Parameter;
    GUIElement*							letztes_Bedienelement;
}
- (id) init: (Colorierer <GUIElementfenster>*) win: (int) CmdOff;
- (Parameter*) erster_Parameter;
- (Parameter*) rechtsgeklickter_Parameter;
- (GUIElement*) letztes_Bedienelement;
- (GUIFabrik*) BDFabrik;
- (void) OnLeftDown: (int) x: (int) y;
- (void) OnLeftUp;
- (BOOL) OnRightDown: (int) x: (int) y;
- (void) OnMove: (int) x: (int) y: (POINT*) dp;
- (void) OnWheel: (float) delta: (int) x: (int) y;
@end

*/

class Pseudopluginpanel
{
public:
    virtual int  ermittle_Parameteranzahl() = 0;
    virtual int  ermittle_Zeilenanzahl() = 0;
    virtual int  ermittle_alten_Wert(int n) = 0;
    virtual void setze_neuen_Wert(int n, int x) = 0;
    virtual void setze_Defaultwert(int n) = 0;
};

class VorlagePanel : public Zeichenfenster, public Pseudopluginpanel, public GUIElementfenster
{
protected:
    BDRahmen* DerRahmen = nullptr;
    Paramstruct p[128];
    int idx;
};

/*

#ifndef PANELVORLAGEN_H
#define PANELVORLAGEN_H

#include "../Grafik/Zeichenfenster.h"
#include "../Grafik/Controls.h"
#include "../Grafik/Colors.h"
#include "../Plugins/BD-Rahmen.h"
#include "../../C/Grafik/Farbwerte.h"
#include "Dialogvorlagen.h"

@protocol Pseudopluginpanel
- (id) init;
- (int) ermittle_Parameteranzahl;
- (int) ermittle_Zeilenanzahl;
- (int) ermittle_AlterWert: (int) n;
- (void) setze_NeuerWert: (int) n: (int) x;
- (void) setze_Defaultwert: (int) n;
@end

@interface VorlagePanel : Zeichenfenster <Pseudopluginpanel, GUIElementfenster>
    {
        BDRahmen* DerRahmen;
        Param p[128];
        int idx;
    }
- (const char*) ermittle_Tipptext: (int) i;
- (int) ermittle_Maximalwert: (int) n;
- (int) ermittle_Minimalwert: (int) n;
- (const char*) ermittle_Name: (int) n;
- (const char*) ermittle_Masseinheit: (int) n;
- (int) ermittle_Nachkomma: (int) n;
- (int) ermittle_Spezialflags: (int) n;
- (void*) ermittle_Breakpointlink: (int) n;
- (void) loesche_Breakpointlink: (int) n;
- (void) setze_Breakpointlink: (int) n: (void*) v;
- (void) Aufbau;
- (void) zeichnen;
- (void) anwenden: (BOOL) b;
- (void) testen;
- (void) OnLeftDown;
- (void) OnLeftUp;
- (void) OnMove;
- (void) OnWheel: (float) delta: (int) x: (int) y;
@end

#define AbstandH 10

*/

class Kommandant : public Display
{
public:
	virtual void kommandiere(int p1, int p2, int p3, int p4) = 0;
};

/*

@protocol Kommandant
- (void) kommandiere: (int) p1: (int) p2: (int) p3: (int) p4;
@end

*/

class VorlageDialogMitPanel : public Child_Window
{
protected:
    VorlagePanel* Panel;
    Kommandant* DerRufer;
    int AnzahlParameter;
    // ColorObject* Hintergrund;
};

/*

@interface VorlageDialogMitPanel : Child_Window
    {
        VorlagePanel* Panel;
        Display <Kommandant>* DerRufer;
        int AnzahlParameter;
        ColorObject* Hintergrund;
    }
- (id) init;
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d;
- (int) WindowStyle;
- (int) Panelbreite;
- (int) Panelhoehe;
// - (int) plus_Panelbreite: (int) n;
// - (int) plus_Panelhoehe: (int) n;
- (void) StartSize: (SIZE*) s;
// :M StartPos: ( -- x y ) 230 230 ;M
- (void) On_Init;
- (void) zeichnen;
- (void) On_Paint;
- (void) SetPanel: (VorlagePanel*) p;
- (int) am_Anfang_sichtbar;
- (void) zeigen;
- (void) verstecken;
- (void) anrufen;
@end
*/

class Vorlage2WegeDialogMitPanel : public VorlageDialogMitPanel
{
protected:
	ButtonControl* Button_1;
	ButtonControl* Button_2;
};

/*
@interface Vorlage2WegeDialogMitPanel : VorlageDialogMitPanel
    {
        ButtonControl* Button_1;
        ButtonControl* Button_2;
    }
//- (id) init;
//- (void) verknuepfen: (Window*) w;
- (void) On_Init;
- (int) wm_command: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l;
@end

@interface Vorlage3WegeDialogMitPanel : VorlageDialogMitPanel
    {
        ButtonControl* Button_1;
        ButtonControl* Button_2;
        ButtonControl* Button_3;
    }
- (id) init;
//- (void) verknuepfen: (Window*) w;
- (void) On_Init;
- (int) wm_command: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l;
@end

*/

class RemoteDialog
{
public:
    virtual int abfragen(int i) = 0;
    virtual void anrufen() = 0;
    virtual void anwenden(BOOL b) = 0;
};

class TempoPanel : public VorlagePanel
{
protected:
	int BPM;  
	void initialisieren(int Tempo) { BPM = Tempo; };
};

class TempoDialog : public Vorlage2WegeDialogMitPanel, public RemoteDialog
{
protected:
    TempoPanel* DasTempoPanel;
};
//- (void) initialisieren: (int) Tempo;

/*

@interface TimeSigPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Nominator;
        int Denominator;
    }
- (void) initialisieren: (int) nom: (int) den;
@end

@interface TimeSigDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        TimeSigPanel* DasTimeSigPanel;
    }
- (void) initialisieren: (int) nom: (int) den;
- (void) zeigen;
@end

@interface KeySigPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Wert;
    }
- (void) initialisieren: (int) w;
@end

@interface KeySigDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        KeySigPanel* DasKeySigPanel;
    }
- (void) initialisieren: (int) w;
- (void) zeigen;
@end

@interface NotenPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Kanal;
        int Ton;
        int Velo;
        int Laenge;
        int Systemhinweis;
        int Stimmenhinweis;
        int Vorzeichenhinweis;
    }
- (void) initialisieren: (int) k: (int) t: (int) v: (int) l: (int) f;
@end

@interface NotenDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        NotenPanel* DasNotenPanel;
    }
- (void) initialisieren: (int) k: (int) t: (int) v: (int) l: (int) f;
- (void) zeigen;
@end

@interface TastendruckPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Kanal;
        int Ton;
        int Val;
    }
- (void) initialisieren: (int) k: (int) t: (int) v;
@end

@interface TastendruckDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        TastendruckPanel* DasTastendruckPanel;
    }
- (void) initialisieren: (int) k: (int) t: (int) v;
- (void) zeigen;
@end

@interface ControllerPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Kanal;
        int Typ;
        int Val;
    }
- (void) initialisieren: (int) k: (int) t: (int) v;
@end

@interface ControllerDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        ControllerPanel* DasControllerPanel;
    }
- (void) initialisieren: (int) k: (int) t: (int) v;
- (void) zeigen;
@end

@interface ProgrammPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Kanal;
        int Val;
    }
- (void) initialisieren: (int) k: (int) v;
@end

@interface ProgrammDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        ProgrammPanel* DasProgrammPanel;
    }
- (void) initialisieren: (int) k: (int) v;
- (void) zeigen;
@end

@interface KanaldruckPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Kanal;
        int Val;
    }
- (void) initialisieren: (int) k: (int) v;
@end

@interface KanaldruckDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        KanaldruckPanel* DasKanaldruckPanel;
    }
- (void) initialisieren: (int) k: (int) v;
- (void) zeigen;
@end

@interface PitchbendPanel : VorlagePanel <Pseudopluginpanel>
    {
        int Kanal;
        int Val;
    }
- (void) initialisieren: (int) k: (int) v;
@end

@interface PitchbendDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        PitchbendPanel* DasPitchbendPanel;
    }
- (void) initialisieren: (int) k: (int) v;
- (void) zeigen;
@end

*/