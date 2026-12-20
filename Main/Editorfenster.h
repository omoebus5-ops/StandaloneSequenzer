#pragma once

#include <objidl.h>
#include <gdiplus.h>
using namespace Gdiplus;

#include "../GUI/Windows.h"
#include "../GUI/Displays.h"
#include "../GUI/Farben.h"
#include "../GUI/Panel.h"

#define ZEITLEISTEHOEHE 30
#define TAKTLEISTEHOEHE 70 

#define MAXKUGELN 256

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

*/

/*
extern RECT Msecleistenrect;
extern RECT Taktleistenrect;
extern Msecleiste* MeineMsecleiste = nullptr;
extern Taktleiste* MeineTaktleiste = nullptr;
*/

/*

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
*/
class Msecrahmen :public Child_Window
{
};

class Taktrahmen : public Child_Window
{
};

/*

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
protected:
	Msecrahmen* MeinMsecrahmen;
	Taktrahmen* MeinTaktrahmen;
	Viereck Msecrect;
	Viereck Taktrect;
public:
    // void zeichne_Leisten(Graphics*);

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
- (void) Zeitleisten_ausschalten;
- (Viereck*) GetDisplayviereck;
@end


*/

class Einzelspureditor : public Taktrahmenfenster
{
};

class Mehrspureditor : public Taktrahmenfenster
{
public:
	// virtual void zeichne_Titel() override;
};


/*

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

class Zeitleiste : public Display
{
protected:
	int Strichlaenge;
	int vorletzter_Strich, letzter_Strich;
	int vorletzter_Frame, letzter_Frame;
	Color Rahmenfarbe = ZEITRAHMENFARBE;
};

/*

#ifndef ZEITLEISTE_H
#define ZEITLEISTE_H

#include "../Grafik/Displayfenster.h"
#include "../Grafik/Colors.h"

    @interface Zeitleiste : Display
    {
        int Strichlaenge;
        int vorletzter_Strich, letzter_Strich;
        int vorletzter_Frame, letzter_Frame;
        ColorObject* Rahmenfarbe;
    }
    - (id)init: (HDC)dc;
    // - (void) MaxSize: (WINSIZE*) s;
    @end

*/

class Msecleiste : public Zeitleiste
{

};

/*
#ifndef MSECLEISTE_H
#define MSECLEISTE_H

#include "Zeitleiste.h"
#include "Absolutzeitfenster.h"
#include "Markierer.h"

@interface Msecleiste : Zeitleiste
{
    int Frameabstand;
    Absolutzeitfenster* r;
    long long letzter_Mausframe;
    Markierer* MeinMarkierer;
}
- (id)init: (HDC)dc : (HWND)hWnd;
-(void)verknuepfen: (Absolutzeitfenster*)r0;
-(void)zeichnen;
-(void)zeichne_Framemarkierung: (long long)s;
-(void)Lokatoren_nach_vorne;
-(void)Lokatoren_nach_hinten;
@end

int Kommando_an_Msecleiste_senden(int n, int par1, int par2);
*/

class Taktzeitdisplay;
class TimeSigDialog;
class KeySigDialog;
class TempoDialog;

class Taktleiste : public Zeitleiste, public Kommandant
{
protected:
    Viereck Taktviereck;
    Viereck Taktwechselviereck;
    Taktzeitdisplay* DasDisplay = nullptr;
    BOOL valide_Bitmap;
    HDC hdcMem;
    HBITMAP hbm;
    int letzte_Markierung;
    int letzter_Taktwechselvermerk;
    long long letzter_Mausframe;
    int letzter_Maustick;
    TimeSigDialog* DerTimeSigDialog = nullptr;
    KeySigDialog* DerKeySigDialog = nullptr;
    TempoDialog* DerTempoDialog = nullptr;
    int Anzahl_Hauptkugeln;
    int Hkx[MAXKUGELN];
    int Anzahl_Nebenkugeln;
    int Nkx[MAXKUGELN];

public:
    Taktleiste(Taktzeitdisplay*);
    virtual ~Taktleiste();

    void neue_Grenzen(RectF*);

    void zeichne_Hauptstrich(Graphics*, int);
    void zeichne_Nebenstrich(Graphics*, int);
    void zeichne_Taktstriche(Graphics*);
    void zeichne_Markierungen(Graphics*);

    void zeichne_Rahmen(Graphics*);

    void zeichnen(Graphics*);

    virtual void kommandiere(int p1, int p2, int p3, int p4) override;
};

/*
#ifndef TAKTLEISTE_H
#define TAKTLEISTE_H

#include "Zeitleiste.h"
#include "Taktzeitfenster.h"
#include "../MIDIDaten/MIDI-Editor-Dialoge.h"

- (id)init: (HDC)dc;
-(void)verknuepfen: (Taktzeitfenster*)r0;
-(void)zeichne_Positionsmarkierung: (int)d;
-(void)loesche_Positionsmarkierung;
-(void)zeichne_Taktstriche;
//- (void) Taktversetzung: (int) Polaritaet;
@end

int Kommando_an_Taktleiste_senden(int n, int par1, int par2);

*/

class Absolutzeitdisplay : public Display
{
protected:
    long long Startframe;
    int Schrittweite;
    // DATAHANDLE Audiodatenobjekt;
    float sr_khz;
    int Samples[2];
    int yLMin;
    int yLMax;
    int yLAvg;
    int yRMin;
    int yRMax;
    int yRAvg;
    float VZoom;
    int X_Start;
    int X_Ende;
    int Y_Mitte;
};

/*
#ifndef ABSOLUTZEITFENSTER_H
#define ABSOLUTZEITFENSTER_H

#include "../Grafik/Displayfenster.h"
#include "../../C-Includes/Typen.h"

@interface Absolutzeitfenster : Display
{
    long long Startframe;
    int Schrittweite;
    DATAHANDLE Audiodatenobjekt;
    float sr_khz;
    int Samples[2];
    int yLMin;
    int yLMax;
    int yLAvg;
    int yRMin;
    int yRMax;
    int yRAvg;
    float VZoom;
    int X_Start;
    int X_Ende;
    int Y_Mitte;
    ColorObject* lminCol;
    ColorObject* lmaxCol;
    ColorObject* lavgCol;
    ColorObject* rminCol;
    ColorObject* rmaxCol;
    ColorObject* ravgCol;
    Msecleiste* MeineMsecleiste;
}
- (id)init: (HDC)dc;
-(void)setze_Audiodatenobjekt: (DATAHANDLE)v;
-(DATAHANDLE)ermittle_Audiodatenobjekt;
-(long long)ermittle_Startframe;
-(void)setze_Startframe: (long long)s;
-(long long)ermittle_Stoppframe;
-(int)durch_Schrittweite: (long long)s;
-(int)Frame_zu_Pixel: (long long)s;
-(long long)Pixel_zu_Frame: (int)i;
-(double)Frame_zu_Msec: (long long)s;
-(long long)Msec_zu_Frame: (double)d;
-(void)drucke_Samples: (short*)shortSamples : (int)numSamples : (int)xoff : (int)yoff;
-(void)setze_Lokatorstart: (long long)s;
-(void)setze_Lokatorstopp: (long long)s;
-(void)loesche_Lokatoren;
-(long long)ermittle_Lokatorstart;
-(long long)ermittle_Lokatorstopp;
-(void)Frameposition_versetzen: (long long)s;
-(int)X_Start;
-(int)X_Ende;
-(void)setze_Msecleiste: (Msecleiste*)m;
@end

 */

 /*

 #ifndef MARKIERER_H
 #define MARKIERER_H

 #include "C:\MinGW\lib\gcc\mingw32\6.3.0\include\objc\Object.h"
 #include "../Grafik/Displayfenster.h"

 @interface Markierer : Object
 {
     HWND ParentHwnd;
     BOOL valide_Bitmap;
     HDC hdcMem;
     HBITMAP hbm;
     int letzte_Markierung;
     ColorObject* Linien;
     int Xbreite;
     int Yhoehe;
 }
 - (id)init: (COLORREF)col : (HWND)hWnd;
 -(void)auf_0;
 -(void)zeichne: (Viereck*)v : (WinDC*)Dc : (int)sx;
 -(void)setze_Hoehe: (int)h;
 @end

 @interface Quadmarkierer : Markierer
 {
     ColorObject * QuadLinien[4];
 }
 - (id)init : (COLORREF*)colors : (HWND)hWnd;
 -(void)zeichne: (Viereck*)v : (WinDC*)Dc : (RECT*)r : (int)idx;
 @end

 */

class Taktzeitdisplay : public Absolutzeitdisplay
{
protected:
    int Starttick = 0;
    // int Endtick = 1000;
    int TicksProPixel = 10;
  
    int letzte_Markierung = 0;
    Color Taktfarbe = GRAU;
    Color Schlagfarbe = GRAU;
    Taktleiste* MeineTaktleiste = nullptr;

    Absolutzaehler* Millisekundeniterator;
    Taktzaehler* Taktiterator;

public:
    Taktzeitdisplay();
    virtual ~Taktzeitdisplay();
    // void setze_Taktleiste(Taktleiste*);

    virtual void zeichne_Taktstrich(Graphics*, int) = 0;
    virtual void zeichne_Schlagstrich(Graphics*, int) = 0;

    Color ermittle_Taktfarbe();
    Color ermittle_Schlagfarbe();

    void zeichnen(Graphics*);

    void Iteratoren_erzeugen();
    void Iteratoren_zerstoeren();
    int  ermittle_Starttick();
    void setze_Starttick(int);
    int  ermittle_Stopptick();

    int Tick_zu_Pixel(int t);
    int Pixel_zu_Tick(int p);

    void auf_Tick(int);
    int  aktuelle_Taktzeit();
    int  naechste_Taktzeit();
    int  Schlaege_pro_Takt();
    int  Ticks_pro_Schlag();
    int  aktuelle_Taktnummer();
    int  letzter_Taktwechsel();
    void naechster_Takt();
};

/*

#ifndef TAKTZEITFENSTER_H
#define TAKTZEITFENSTER_H

#include "Absolutzeitfenster.h"

@class Taktleiste;

@interface Taktzeitfenster : Absolutzeitfenster
{
    int Starttick;
    int Endtick;
    int TicksProPixel;
    ColorObject* Taktfarbe;
    ColorObject* Schlagfarbe;
    Taktleiste* MeineTaktleiste;
}
- (id)init: (HDC)dc;
-(COLORREF)ermittle_Taktfarbe;
-(COLORREF)ermittle_Schlagfarbe;
///- (int) Frame_zu_Pixel: (long long) f;
///- (long long) Pixel_zu_Frame: (int) p;
-(long long)Tick_zu_Frame: (int)t;
-(int)Frame_zu_Tick: (long long)s;
-(int)Msec_zu_Tick: (double)m;
-(double)Tick_zu_Msec: (int)t;
///- (long long) ermittle_Startframe;
///- (long long) ermittle_Stoppframe;
-(long long)quantisiere_Frameposition: (long long)ll;
-(int)quantisiere_Tickposition: (int)t;
-(void)Zeitleisten_neuzeichnen;
-(void)zeichne_Taktstrich: (int)x;
-(void)zeichne_Schlagstrich: (int)x;
-(void)setze_Taktleiste: (Taktleiste*)m;
@end

*/

class TickgetimtesFenster
{
public:
    //    virtual void aktualisieren(int, int) = 0;
};

/*
@protocol TickgetimtesFenster
- (int)aktualisieren: (int)Position : (int)laueft_die_Wiedergabe;
@end

*/

class SamplegetimtesFenster
{
public:
    //   virtual void aktualisieren(int, int) = 0;
};

/*
@protocol SamplegetimtesFenster
- (int)aktualisieren: (long long*)Position : (int)laueft_die_Audiowiedergabe;
@end

*/


class Achsenuebersetzer
{
public:
//    virtual int uebersetze_X(char*, int*) = 0;
//    virtual int uebersetze_Y(char*, int*) = 0;

};

/*


@protocol Achsenuebersetzer
- (int)uebersetze_X: (char*)String : (int*)Wert;
-(int)uebersetze_Y: (char*)String : (int*)Wert;
@end
*/

class Mausbeantworter
{
};

/*

@protocol Mausbeantworter
- (void)OnLeftDown: (HWND)hWnd : (POINT*)letzte_Mausposition;
-(void)OnLeftUp: (HWND)hWnd : (POINT*)letzte_Mausposition;
-(void)OnMove: (HWND)hWnd : (POINT*)letzte_Mausposition;
-(int)OnRightDown: (HWND)hWnd : (POINT*)letzte_Mausposition;
@end
*/

class TempoPanel : public VorlagePanel
{
protected:
	int BPM = 120000;  

public:
	void initialisieren(int Tempo) { BPM = Tempo; };

    // aus 'Pseudopluginpanel' .......... 
    virtual int  ermittle_Parameteranzahl() override;
    virtual int  ermittle_Zeilenanzahl() override;
    virtual int  ermittle_alten_Wert(int n) override;
    virtual void setze_neuen_Wert(int n, int x) override;
    virtual void setze_Defaultwert(int n) override;
};

class TempoDialog : public Vorlage2WegeDialogMitPanel, public RemoteDialog
{
protected:
    TempoPanel* DasTempoPanel;
public:
    TempoDialog()
    {
        DasTempoPanel = new TempoPanel();
    }

    virtual ~TempoDialog()
    {
        delete DasTempoPanel;
    }
    
    void initialisieren(int t) { assert(DasTempoPanel); DasTempoPanel->initialisieren(t); }

    // aus 'RemoteDialog' .......... 
    virtual int abfragen(int) override;
    virtual void anrufen() override;
    virtual void anwenden(bool) override;
};

class TimeSigPanel : public VorlagePanel
{
protected:
    int Nominator = 4;
    int Denominator = 2;

public:
    void initialisieren(int, int);

    // aus 'Pseudopluginpanel' .......... 
    virtual int  ermittle_Parameteranzahl() override;
    virtual int  ermittle_Zeilenanzahl() override;
    virtual int  ermittle_alten_Wert(int n) override;
    virtual void setze_neuen_Wert(int n, int x) override;
    virtual void setze_Defaultwert(int n) override;
};

class TimeSigDialog : public Vorlage2WegeDialogMitPanel, public RemoteDialog
{
protected:
    TimeSigPanel* DasTimeSigPanel = nullptr;
public:
    void initialisieren_und_verknuepfen(Kommandant*);

    // -(void)initialisieren : (int)nom : (int)den;

    // aus 'RemoteDialog' .......... 
    virtual int abfragen(int) override;
    virtual void anrufen() override;
    virtual void anwenden(bool) override;

};

/*

@interface TimeSigDialog : Vorlage2WegeDialogMitPanel <RemoteDialog>
    {
        TimeSigPanel* DasTimeSigPanel;
    }
- (void) zeigen;
@end

*/

class KeySigPanel : public VorlagePanel
{
protected:
    int Wert;

public:
    void initialisieren(int);

    // aus 'Pseudopluginpanel' .......... 
    virtual int  ermittle_Parameteranzahl() override;
    virtual int  ermittle_Zeilenanzahl() override;
    virtual int  ermittle_alten_Wert(int n) override;
    virtual void setze_neuen_Wert(int n, int x) override;
    virtual void setze_Defaultwert(int n) override;
};

/*

@interface KeySigPanel : VorlagePanel <Pseudopluginpanel>
    {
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