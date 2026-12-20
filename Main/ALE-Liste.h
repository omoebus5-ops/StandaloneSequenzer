#pragma once

#include "../GUI/Displays.h"

#include "../Daten/ALE-Ausgabe.h"

#define UEBERSCHRIFT 25

class ALEListe : public Display
{
protected:
	int Zeitspalte = 0;
	int Portspalte = 0;
	int Statusspalte = 0;
	int Kanalspalte = 0;
	int Val1spalte = 0;
	int Val2spalte = 0;
	int Laengenspalte = 0;

	int Schreibindex = 0;
	int Zeilenanzahl = 0;
	int Zeilenhoehe = 0;

	bool KeyOn_ist_Note = true;
	bool Echtzeit = false;

protected:
	int 				Zeitgedaechtnis[100];
	DecodierteBotschaft Botschaftsgedaechtnis[100];
	int 				Infogedaechtnis[100];

public:
	ALEListe();
	virtual ~ALEListe() {};

	void planen();

	void loeschen();

	Color ermittle_Trennerfarbe();
	Color ermittle_Statusfarbe(int);

	void drucke_Ueberschrift(Graphics*);
	void drucke_Eintrag(Graphics*, int, int, DecodierteBotschaft*, int, char);

	void vorruecken();
	void eintragen(int, int, DecodierteBotschaft*);

	const WCHAR* Zeitstring(int);
};

/*

#include "../Grafik/Displayfenster.h"
#include "../Grafik/Colors.h"
#include "../../C/ALE/ALE-Funcs.h"


@interface MIDIListe : Display
{
	@private
	int EingabeStartzeit;
	Viereck* Markierung;

	ColorObject* Markerfarbe;
	ColorObject* Trennerfarbe;
	ColorObject* HintergrundMarkiert;
	ColorObject* Cursorfarbe;
	ColorObject* Auditionsfarbe;
	
	@protected
	

	
	@public
}
- (id) init: (HDC) dc;
- (int) Zeilenanzahl;
- (int) suche_Index: (int) Zeit;
- (void) Dreieck: (int) x1: (int) y1: (int) x2: (int) y2;
- (void) drucke_Zeitmarker: (int) Zeit: (int) Ursprung;
- (void) drucke_Hervorhebung: (int) Ursprung;
- (void) drucke_Auditionsrahmen: (int) Ursprung;
- (int) Zeit_des_ersten_Eintrags;
- (int) Zeit_des_letzten_Eintrags;
- (const char*) Zeitstring: (int) Zeit;
- (void) drucke_Ueberschrift;
- (void) drucke_Liste;
- (void) zeichnen;
@end
 */

