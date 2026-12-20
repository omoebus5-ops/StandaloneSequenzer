#pragma once

#include <objidl.h>
#include <gdiplus.h>
using namespace Gdiplus;

#include "ALE-Liste.h"
#include "Editorfenster.h"

#include "../Daten/Daten-Library.h"

class Listendisplay : public ALEListe, public Kommandant
{
private:
    int dargestellte_Spur = 0;
    int Starteintrag = 0;

    int Startzeile = 0;

    int Positionstick = 0;
    int Starttick = 0;
    int Endtick = 0;

    TimeSigDialog* DerTimeSigDialog;
    KeySigDialog* DerKeySigDialog;
    TempoDialog* DerTempoDialog;
    // TastendruckDialog* DerTastendruckDialog;
    // ControllerDialog* DerControllerDialog;
    // ProgrammDialog* DerProgrammDialog;
    // KanaldruckDialog* DerKanaldruckDialog;
    // PitchbendDialog* DerPitchbendDialog;
    // Texteingabe* DieTexteingabe;
    // NotenDialog* DerNotenDialog;

public:
    Listendisplay(); 
    virtual ~Listendisplay();

    void zeichne_Hintergrund(Graphics*);

    void planen()
    {
        __super::planen();
    }

    void nach_Iteratorstand_aktualisieren(Graphics*, MIDIIterator*);
    void auf_Starteintrag_aktualisieren(Graphics*);

    void zeichnen(Graphics*);

    void Maus_unten_rechts(HWND, int, int);

    // aus 'Kommandant' .....
    virtual void kommandiere(int, int, int, int);

};

/*

#include "ALE-Liste.h"
#include "MIDI-Editor-Dialoge.h"
#include "Notendisplay.h"
#include "../Grafik/Dialogvorlagen.h" 
#include "../../C/ALE/ALE-Funcs.h"

@interface Texteingabe : VorlageTexteingabe
	{
		int Status;
		char Edittext[128];
	}
- (void) setze_Status: (int) n;
@end

@interface Listendisplay : MIDIListe <Kommandant>
    {
        @public
    
        @private
        int gezogen;
        int geklickter_Index;
        int Auditionszeile;
        int alte_Botschaft;
        BOOL				Zeit_in_Ticks;
        void*				Mseciterator;
        Geoinfo             MeinGeoinfo;
    }
- (id) init: (HDC) dc;
- (void) setze_Positionstick: (int) t;
- (void) setze_Startzeile: (int) y;
- (int) ermittle_Startzeile;
- (void) auf_Positionstick_aktualisieren;
- (void) Iteratoren_erzeugen;
- (void) Iteratoren_zerstoeren;
- (void) zeichne_Hintergrund;
- (void) zeichne_Vordergrund: (int) Spur;
- (void) OnLeftDown: (int) x: (int) y;
- (void) OnLeftUp: (int) x: (int) y;
- (void) OnRightDown: (int) x: (int) y;
@end

*/
