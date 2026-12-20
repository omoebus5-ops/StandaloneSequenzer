#pragma once 

#include "../GUI/Menueknopf.h"

#include "Editorfenster.h"
#include "Listendisplay.h"

#define RandLR 10

class Listenfenster;

class Tickanzeige : public Display
{
private:
	Listenfenster* MeinListenfenster;	

protected:
	int Tick;
	int alter_Tick;
	Viereck Tickviereck;
	Viereck Plusviereck;
	Viereck Plusplusviereck;
	Viereck Minusviereck;
	Viereck Minusminusviereck;

public:
	Tickanzeige(Listenfenster* listenfenster) : MeinListenfenster(listenfenster), Tick(-1), alter_Tick(-9999) {};	
	void planen();
	void zeichnen(Graphics*);
	void Maus_unten_links(int x, int y);
};

/*
- (id)init;
-(void)MaxSize: (SIZE*)s;
-(void)zuruecksetzen;
-(void)zeichnen;
@end
*/

class Listenwerkzeuge : public Auswahldisplay
{
public:
	Listenwerkzeuge(HINSTANCE);
	virtual ~Listenwerkzeuge();

	int Maus_unten_links(int);

};

class Listenfenster : public Display, public Rahmenfenster
{
private:
	const int Typauswahlbreite		= 150;
	const int Tickanzeigenbreite	= 150;

private:
	Listenwerkzeuge*	MeineWerkzeuge;
	Tickanzeige*		DieTickanzeige;
	Listendisplay*		MeinDisplay;
	Menueknopf*			DieTypauswahl;

	Viereck Werkzeugviereck;
	Viereck Displayviereck;
	Viereck Tickanzeigeviereck;
	Viereck Typauswahlviereck;

	void positioniere_Display();

	int WerkzeugHoehe = 45;
	int WerkzeugTeilungX;
	int WerkzeugY;

	WCHAR* Taktstring = nullptr;

	Taktzaehler* Taktiterator = nullptr;

	void Iteratoren_erzeugen();
	void Iteratoren_zerstoeren();

public:
	int Einfuegetick = 0;

	Listenfenster(HINSTANCE);
	virtual ~Listenfenster();

	void Display_anpassen(RECT*);
	void planen();
	void zeichnen();

	void setze_Einfuegetick(int n) { Einfuegetick = n; }	;

	void Standardereignis_erzeugen();

	const WCHAR* erzeuge_Taktstring(int);

	virtual void On_Paint(HDC) override;

	virtual void OnLeftDown() override;
	virtual void OnRightDown() override;


};

/*
#include "Listenwahl.h"
#include "Listenanimation.h"

@interface Listenfenster : Kinderrahmenfenster <Editorfenster>
	{
		Typfilterauswahl*	 	DasTypfilter;
		Listendisplay*       	MeinDisplay;
		Viereck*				Typfilterviereck;
		Viereck*				Tickanzeigeviereck;
		Viereck*				Displayviereck;
		Listenanimator*			MeinAnimator;
		int Mausmodus;
		void* Millisekundeniterator;
		BOOL DasFilter[256];
        
        Pythonruf DerPythonruf;
	}
- (int) Einfuegetick;
- (void*) Taktiterator;
- (const char*) Taktstring: (int) n;
- (BOOL) ungefiltert: (int) Status;
- (void) zeichnen;
- (void) Start: (Window*) p;
- (void) neuer_Einfuegetick: (int) n;
- (void) im_Filter_umschalten: (int) Typ;
- (void) im_Filter_ausschalten: (int) Typ;
/- (void) einen_Eintrag_aufwaerts;
- (void) einen_Eintrag_abwaerts;/
- (void) OnTimer;
@end

*/