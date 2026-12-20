#pragma once

#include "../GUI/Displays.h"

#include "Editorfenster.h"

class Pianodisplay : public Taktzeitdisplay, public TickgetimtesFenster, public Achsenuebersetzer
{
protected:
	bool Velozug;
	bool Notenzug;
	bool kopieren;
	RECT rec2[64];
	bool rec2_gezeichnet;
	int v2[64];
	int ldiff;
	int vdiff;
	POINT Refmaus;
	int zdiff;
	int tdiff;
	bool alle_Spuren_darstellen;

	// Linealist* DerLinealist;

	Color PianoHintergrund1 = DUNKELSTGRAU;
	Color PianoHintergrund2 = ECHTDUNKELGRAU;
	Color PianoHintergrund3 = GRAU;
	Color PianoHintergrund4 = GESPERRT;

	COLORREF TempCol;
	COLORREF Notenrahmen1;
	COLORREF Notenrahmen2;
	COLORREF Schnittfarbe;
	COLORREF Schnittfarbe2;

	Viereck WeisseZeile;

	int Startzeile = 52;
	int Zeilenhoehe = 10;

	void drucke_Eintrag(Graphics*, ALE*, bool);

public:
	virtual void neue_Grenzen(RectF*) override;

	virtual void zeichne_Taktstrich(Graphics*, int) override;
	virtual void zeichne_Schlagstrich(Graphics*, int) override;

	void zeichne_Vordergrund(Graphics*);
	void zeichne_Hintergrund(Graphics*);

};

/*

#ifndef PIANODISPLAY_H
#define PIANODISPLAY_H

#include "Taktzeitfenster.h"
#include "Editorfenster.h"
#include "../../Defines/Defines.def"
// #include "Taktzeitfenster.h"
// #include "../../C-Includes/ALE.h"
// #include "../../C/GUI/Werte.h"

/ ******************************************************************************* /

typedef struct
{
	char num;
	char name[32];
} Tastenmap;

@interface DrummapIterator : Object
	{
		BOOL aktualisiert;
		int numTasten;
		Tastenmap t[128];
	}
- (void) init;
- (void) aktualisieren;
- (int) finde_Taste: (char) num;
- (int) ermittle_numTasten;
- (const char*) String_auf_Index: (int) i;
- (int) Nummer_auf_Index: (int) i;
@end

@interface Pianodisplay : Taktzeitfenster <TickgetimtesFenster, Achsenuebersetzer>
	{
		ColorObject* TempCol;
		ColorObject* Notenrahmen1;
		ColorObject* Notenrahmen2;
		ColorObject* Schnittfarbe;
		ColorObject* Schnittfarbe2;
		BOOL Velozug;
		BOOL Notenzug;
		BOOL kopieren;
		RECT rec2[64];
		BOOL rec2_gezeichnet;
		int v2[64];
		int ldiff;
		int vdiff;
		POINT Refmaus;
		int zdiff;
		int tdiff;
		BOOL alle_Spuren_darstellen;
		Linealist* DerLinealist;
		//Noteneditor* DerNoteneditor;
		int Startzeile;
		int Zeilenhoehe;
		Geoinfo MeinGeoinfo;
        Pythonruf DerPythonruf;
        int tempSpur;
        int tempKanal;
		DrummapIterator* DerDrummapIterator;
	}
- (id) init: (HDC) dc: (Pythonruf) r;
- (int) ermittle_Startzeile;
// - (void) horizontal_hineinzoomen;
// - (void) horizontal_hinauszoomen;
// - (void) setze_Positionstick: (int) t;
// - (void) loesche_Positionsmarkierung;
// - (void) verschiebe_Starttick: (int) t;
// - (BOOL) Rahmen_ist_sichtbar;
// - (void) neupositionieren;
// - (void) zeichnen;
- (void) zeichne_Einschnitt: (int) Tick: (int) Farbwahl;
- (Geoinfo*) ermittle_vertikale_Geoinfo;
- (void) setze_Startzeile: (int) y;
- (void) OnLeftDown: (HWND) hWnd: (POINT*) letzte_Mausposition;
- (void) OnLeftUp: (HWND) hWnd: (POINT*) letzte_Mausposition;
- (void) OnMove: (HWND) hWnd: (POINT*) letzte_Mausposition;
- (int) OnRightDown: (HWND) hWnd: (POINT*) letzte_Mausposition;
- (void) horizontal_hineinzoomen;
- (void) horizontal_hinauszoomen;
- (void) vertikal_hineinzoomen;
- (void) vertikal_hinauszoomen;
- (void) OnHover: (int) x: (int) y;
- (DrummapIterator*) ermittle_Iterator;
@end

void Menue_des_Pianofensters_zeigen(HWND Handle_des_Parentfensters, int x, int y);

*/