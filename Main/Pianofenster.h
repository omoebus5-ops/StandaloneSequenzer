#pragma once

#include "Editorfenster.h"
#include "Pianodisplay.h"
#include "Pianoumgebung.h"

class Pianofenster : public Display, public Einzelspureditor
{
protected:
	Pianoeditorauswahl* MeineWerkzeuge = nullptr;
	Pianomausmodifenster* DieMausmodiwahl = nullptr;
	Pianodisplay* MeinDisplay;

	Viereck Displayviereck;
	Viereck Werkzeugkasten;
	Viereck Mausmodikasten;
	Viereck Aufloesungskasten;
	Viereck Laengenkasten;
	Viereck Maustonhoehenviereck;

public:
	Pianofenster(HINSTANCE);
	virtual ~Pianofenster();

	void Display_anpassen(RECT*);
	void planen();
	void zeichnen();

	virtual int WindowStyle() override;

	virtual void On_Init() override;
	virtual void On_Paint(HDC) override;

	virtual void OnLeftDown() override;

};

/*
#ifndef PIANOFENSTER_H
#define PIANOFENSTER_H

#include "Editorfenster.h"
#include "Spurfenster.h"

#include "Pianodisplay.h"
#include "Pianomenue.h"
#include "Pianoumgebung.h"
#include "PIanoanimation.h"
#include "Msecleiste.h"
#include "Taktleiste.h"

@interface Pianofenster : Einzelspureditor <Editorfenster>
	{
		Pianoaufloesungsfenster*	DieAufloesungswahl;
		Pianolaengenfenster*		DieLaengenwahl;
		Pianoanimator*				MeinAnimator;
		Pianomaustonhoehenfenster*  DieMaustonhoehen;
		int Mausmodus;
		int Snap;
		int Einfuegelaenge;
		int Startzeile;
		int Zeilenhoehe;
		BOOL autoscroll;
		int Einfuegetick;
        
        Pythonruf DerPythonruf;
	}
/- (int) Einfuegetick;
- (void) setze_Startspalte: (int) x;
- (void) setze_Startzeile: (int) y;
- (int) Startzeile;
- (int) Zeilenhoehe;/
- (int) Mausmodus;
- (int) Snap;
- (int) Einfuegelaenge;
- (void) setze_Mausmodus: (int) w;
- (void) setze_Snap: (int) w;
- (void) setze_Einfuegelaenge: (int) w;
- (void) neue_Tonhoehenmaus: (int) y;
- (void) horizontal_hineinzoomen;
- (void) horizontal_hinauszoomen;
- (void) vertikal_hineinzoomen;
- (void) vertikal_hinauszoomen;/*
- (void) setze_Positionstick: (int) t;
- (void) loesche_Positionsmarkierung;
- (void) verschiebe_Starttick: (int) t;
- (void) setze_Einfuegetick: (int) t; /
- (void) Autoscroll;
- (void) Darstellungsmodus_umschalten: (BOOL) b; / 
- (void) zeichne_Einfuegemarkierung;
- (void) zeichne_Taktstriche;
- (int) ermittle_Laengenticks; /
- (void) Zeitleisten_neu_verknuepfen;
- (int) aktualisieren: (int) Position: (int) laueft_die_Wiedergabe;
- (int) Quanttick: (int) t;
@end

*/
