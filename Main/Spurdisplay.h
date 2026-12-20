#pragma once

#include "Editorfenster.h"

class Spurdisplay : public Taktzeitdisplay, public TickgetimtesFenster, public Achsenuebersetzer, public Mausbeantworter
{
};

/*

#ifndef SPURDISPLAY_H
#define SPURDISPLAY_H

//#include "Editorfenster.h"
#include "Pianodisplay.h"
#include "../Audiodaten/Audiofenster.h"
//#include "../GUI/Dialogvorlagen.h"
//#include "../../C-Includes/ALE.h"

@interface Arrangierfenster : Taktzeitfenster <TickgetimtesFenster, Achsenuebersetzer, Mausbeantworter>
	{
		int ControllerverfolgungX[132];
		int ControllerverfolgungY[132];
		ColorObject* EventCol;
		int Partbeginn;
		int Partende;
		int Klickzeit;
		int Klickspur;
		int Partlaenge;
		int Zugstoppzeit;
		BOOL Zeichenmodus;
		BOOL Loeschmodus;
		BOOL Selektklick;
		BOOL Partzug;
		BOOL Laengenzug;
		BOOL duplizieren;
		BOOL vereinen;
		int LinealX;
		int LinealY;
		int LinealStartzeit;
		int LinealStoppzeit;
		int LinealStartwert;
		int LinealStoppwert;
		Viereck* Fokusrect;
		int Startzeile;
		int Endzeile;
		int Gesamtzeilen;
		int Zeilenanzahl;
		int Spurhoehe; // 10 Minimum
		ColorObject* PartSelCol;
		Geoinfo MeinGeoinfo;
	}
- (id) init: (HDC) dc;
// //- (void) drucke_Eintrag: (ALE*) a: (int) y0;
- (void) horizontal_hineinzoomen;
- (void) horizontal_hinauszoomen;
// - (void) mit_Audioclip_verknuepfen: (int) n;
// - (void) von_Audioclip_trennen;
// - (int) ermittle_Klickspur;
// - (int) ermittle_Partbeginn;
// - (void) setze_Positionstick: (int) t;
// - (void) loesche_Positionsmarkierung;
// - (void) verschiebe_Starttick: (int) t;
// - (BOOL) Rahmen_ist_sichtbar;
// - (void) drucke_MIDIVU;
// - (void) neupositionieren;
// - (const char*) ermittle_Textfarbenname;
- (void) zeichne_Hintergrund;
- (int) ermittle_Zeilenanzahl;
- (int) ermittle_Gesamtzeilen;
- (int) ermittle_Startzeile;
- (Geoinfo*) ermittle_vertikale_Geoinfo;
- (void) setze_Spurhoehe: (int) x;
- (void) setze_Startzeile: (int) y;
@end

void MIDIPartmenue_des_Spurfensters_zeigen(HWND Handle_des_Parentfensters, int x, int y);
void Audiopartmenue_des_Spurfensters_zeigen(HWND Handle_des_Parentfensters, int x, int y);


*/
