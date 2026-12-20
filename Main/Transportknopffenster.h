#pragma once

#include "../GUI/Displays.h"

// #include "MIDIDaten/Markierer.h"
// #include "Pythdef.def"

// #include "../Includes/Macros.h"
// #include "../Includes/Interfaces.h"

// typedef int CALLBACK (*Pythonruf) (int, int, int, int);

class Transportwerkzeuge : public Auswahldisplay
{
public:
	Transportwerkzeuge(HINSTANCE);
	virtual ~Transportwerkzeuge();

	void Playaktion();
	void Maus_unten_links(int);
};

/*
@interface  : Auswahlfenster
    {
        Pythonruf DerPythonruf;
		Quadmarkierer* MeinMarkierer;
		int letzter_Schlag;
    }
- (id) init: (HDC) dc: (Pythonruf) r;
- (void) Playaktion;
- (void) Stoppaktion;
- (void) Fortsetzaktion;
- (void) Aufnahmeaktion;
- (void) zeige_Schlag: (int) sg;
- (void) OnLeftDown: (int) x;
@end
/
/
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
/


/ 
:Class Transportwerkzeuge <super Transportknopffenster

:M ClassInit:   ( -- )
	ClassInit: super
	4 to Anzahl_Knoepfe
	40 50 setze_Bitmapmaße: self
;M

;Class

:Class Transportmoduswerkzeuge <super Transportmodusknopffenster

:M ClassInit:   ( -- )
	ClassInit: super
	3 to Anzahl_Knoepfe
	40 30 setze_Bitmapmaße: self
;M

;Class 
*/


