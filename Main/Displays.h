#pragma once

#include "GUI.h"

class Display
{
public:
	Display();
	virtual ~Display();

	virtual void neue_Grenzen(RECT*);
	virtual void neue_Grenzen(RectF*);
	RectF* ermittle_Grenzen();
	BOOL innerhalb(int x, int y);
	Viereck* MeineGrenzen;

	Color ermittle_Fuellung();
	Color ermittle_Linienfarbe();
	Color ermittle_Hintergrundfarbe();
	Color ermittle_Textfarbe();
	Color ermittle_Positionsfarbe();

	void invalidieren(HWND);

	/*

	const char* Tiptext;

	void uebertragen(HDC);

	void zeichneBitmap(HDC, POINT&, SIZE&, HBITMAP);

	*/
	BOOL nicht_mehr_aktuell;

	int xrel(int x)
	{
		return x - (int)MeineGrenzen->Left();
	};
};

class Auswahldisplay : public Display
{
public:
	Auswahldisplay();
	virtual ~Auswahldisplay();

	void planen();
	void zeichnen(Graphics*);

protected:
	int Kastenbreite;
	int Kastenhoehe;
	int Anzahl_Knoepfe;

	// TooltipInfo tipInfo[16];
	BOOL alt[16];
	BOOL dis[16];
	HBITMAP BMPHandles[16];
	HBITMAP altBMPHandles[16];
	HBITMAP disBMPHandles[16];

	SIZE s;
	BOOL vertikal;

	void anschalten(int n);
	void umschalten(int n);

private:
	RECT a;
	RECT k;
	Viereck Kastenviereck;
	POINT off;

	/*
	RECT Kastenviereck;
	const char* Tiptexte[16];

	@protected

}
- (id) init: (HDC) dc;
- (void) On_Done;
- (void) planen;
- (void) anschalten: (int) n;
- (void) ausschalten: (int) n;
- (void) setzen: (BOOL) b: (int) n;
- (void) exklusiv_anschalten: (int) n;
- (void) ausser_Betrieb_nehmen: (int) n;
- (void) in_Betrieb_nehmen: (int) n;
@end*/

};
