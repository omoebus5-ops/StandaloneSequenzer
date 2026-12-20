#pragma once

#include "Editorfenster.h"

#include "Spurumgebung.h"

/*

#ifndef SPURFENSTER_H
#define SPURFENSTER_H

#include "../Grafik/Rahmenfenster.h"

#include "Spurdisplay.h"
#include "Msecleiste.h"
#include "Taktleiste.h"

#include "Spurliste.h"
#include "Spurmenue.h"
#include "Spurfensteranimation.h"
 
@interface Spurnameneingabe : VorlageTexteingabe
	{
		char EditSpurname[64];
	}
@end 

@interface Partnameneingabe : VorlageTexteingabe
	{
		char EditPartname[64];
	}
@end

*/

class Spurfenster : public Mehrspureditor, public Display
{
protected:
	Spureditorauswahl* MeineWerkzeuge;

	int Mausmodus;
	int Snap;
	int Zeichenevent;
	POINT ListeOrigin;
	int Listenbreite;
	int Listenhoehe;
	int Startzeile;
	int Endzeile;
	int Spurhoehe; // 10 Minimum
	int Einfuegetick;
	HMENU MeinMenue;
	HMENU Ereignismenue;

	Viereck Displayviereck;
	Viereck Listenviereck;
	Viereck Infoviereck;
	Viereck Werkzeugkasten;
	Viereck Mausmodikasten;
	Viereck Aufloesungskasten;
	Viereck Ereigniskasten;

public:
	Spurfenster(HINSTANCE);
	virtual ~Spurfenster();

	void Display_anpassen(RECT*);
	void planen();
	void zeichnen();

	virtual void On_Paint(HDC) override;
};

	/*



@interface Spurfenster : Mehrspureditor <Editorfenster>
	{
		Spureditorauswahl*			MeineWerkzeuge;
		Spurmausmodifenster*     	DieMausmodiwahl;
		Spuraufloesungsfenster*		DieAufloesungswahl;
		Spurereignisfenster*		DieEreigniswahl;
		Arrangierfenster*        	MeinDisplay;
		Spurfensteranimator*		MeinAnimator;
		Partinfo*               	MeineInfo;
		Spurliste*               	MeineListe;
		        
        Pythonruf DerPythonruf;
        char IOArrayname[256];
        
		Spurnameneingabe* DieSpurnameneingabe;
		Partnameneingabe* DiePartnameneingabe;
	}
/ - (int) Einfuegetick; /
- (id) init: (Pythonruf) r;
- (int) Startzeile;
- (int) Endzeile;
- (int) Zeilenanzahl;
- (int) Gesamtzeilen;
- (int) Spurhoehe;
- (int) Mausmodus;
- (int) Snap;
- (int) Zeichenevent; /
- (int) Laengungsmodus; /
- (void) setze_Mausmodus: (int) w;
- (void) setze_Snap: (int) w;
- (void) setze_Zeichenevent: (int) w;
/ - (void) setze_Laengungsmodus: (int) w;
 /
- (void) horizontal_hineinzoomen;
- (void) horizontal_hinauszoomen;
- (void) vertikal_hineinzoomen;
- (void) vertikal_hinauszoomen;
- (void) vertikaler_Maximalzoom;
- (void) vertikaler_Minimalzoom;
- (void) setze_Startzeile: (int) x;
- (void) setze_Spurhoehe: (int) x;
/ - (void) setze_Positionstick: (int) t;
- (void) loesche_Positionsmarkierung;
- (void) verschiebe_Starttick: (int) t;
- (void) setze_Einfuegetick: (int) t;
- (void) Groove_zuruecksetzen;
- (void) Groove_ersten_Schlag_kopieren;
- (void) Groove_Abweichung_reduzieren;
- (void) Groove_Akzente_reduzieren;
- (void) Groove_Schlaege_angleichen;
- (void) Groove_Subschlaege_angleichen;
- (void) Groove_Akzente_angleichen;
- (void) Groove_Subakzente_angleichen;
- (void) zeichne_Einfuegemarkierung;
- (void) MIDIGenerator_zeigen: (int) i;
- (void) zeichne_Taktstriche;
- (void) Partmenue_einrichten: (int) i: (void*) pPart;
- (void) drucke_MIDIVU;
- (void) Lokatoren_einen_Takt_nach_vorne; 
- (void) Lokatoren_einen_Takt_nach_hinten; 
- (int) ermittle_Snapticks; /
- (void) Zeitleisten_neu_verknuepfen;
- (int) aktualisieren: (int) Position: (int) laueft_die_Wiedergabe;
- (void) Fenster_fuer_Plugin;
- (void) Spur_abwaerts;
- (void) Spur_aufwaerts;
- (void) Part_nach_vorne;
- (void) Part_nach_hinten;
@end

*/






