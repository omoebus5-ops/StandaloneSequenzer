#ifndef TASTATUR_H
#define TASTATUR_H

#include <windows.h>
#include <stdio.h>

/* extern "C"
{ */
	#include "../bibliothekGrafik/Farbwerte.h"
	// #include "../../C/GUI/Namen.h"
	#include "../bibliothekGrafik/Grafikfunktionen.h"
	#include "../Includes/Maxmin.h"
	///#include "../../C-Includes/Keymaps.h"
/*};*/

extern int TastenoffsetsV[12];
extern int TastenoffsetsH[12];
extern int Zeilenoffsets[14];
extern int SpaltenoffsetsBunt[14];
extern int SpaltenoffsetsWeiss[14];

#define ta_offset 3

class Tastatur
{
    protected:
    bool Trommelflag;

    inline bool ist_schwarz(int i)
    {
        int tk = i % 12;
        return (tk == 1 || tk == 3 || tk == 6 || tk == 8 || tk == 10);
    };

    public:
    Tastatur()
    {
        Trommelflag = false;
    };
};

class TastaturV : public Tastatur
{
    private:
    RECT Tastenrect;
    int wBlack;
    int Startzeile;
    int Zeilenhoehe;
    char Status[128];
    
    ///Keymap* Keymapzeiger;

    const COLORREF farbeSCHWARZ = ist_Farbe("SCHWARZ");
    const COLORREF farbeWEISS = ist_Farbe("WEISS");
    const COLORREF farbeHELLROT = ist_Farbe("HELLROT");
    const COLORREF farbeSIGNALGELB = ist_Farbe("SIGNALGELB");
    const COLORREF farbeDUNKELGRAU = ist_Farbe("DUNKELGRAU");
    const COLORREF farbeGRAU = ist_Farbe("GRAU");

public:
    ///void setze_Keymap(Keymap* k) { Keymapzeiger = k; };
    
    void Status_loeschen()
    {
    	memset(Status, 0, 128);
    };
            
    private:
    inline int Tastenoffset(int Taste)
    {
        return TastenoffsetsV[Taste % 12];
    };

    inline int Taste_zu_Zeile(int Taste)
    {
        int t = 127 - Taste;
        return Tastenoffset(t) + 14 * (t / 12) - Startzeile;
    };

    inline int Taste_zu_Y(int Taste)
    {
        return Tastenrect.top + (Taste_zu_Zeile(Taste) * Zeilenhoehe);
    };

    inline int Zeilenoffset(int Zeile)
    {
    	return Zeilenoffsets[Zeile % 14];
    };
    
    inline int Zeile_zu_Taste(int z)
    {
            int z2 = z + Startzeile;
            return 127 - (12 * (z2 / 14)) - Zeilenoffset(z2);       
    };

    inline int Y_zu_Taste(int y)
    {
    	return Zeile_zu_Taste((y - Tastenrect.top) / Zeilenhoehe); 
    };

    RECT    tRettungsrect[128];
    HDC     tRettungsDC[128];
    HBITMAP tRettungsBitmap[128];

    void initialisiere_DCs_und_Bitmaps();   
    void loesche_DCs_und_Bitmaps();
        
    public:
    TastaturV(RECT* r, int b, int s, int z)
            : wBlack(b), Startzeile(s), Zeilenhoehe(z)
    {
    	Tastenrect.left = r->left;
    	Tastenrect.top = r->top;
    	Tastenrect.right = r->right;
    	Tastenrect.bottom = r->bottom;
    	int w = Tastenrect.right - Tastenrect.left;
        if (wBlack > w) wBlack = w;
        initialisiere_DCs_und_Bitmaps();
        Trommelflag = false;
        ///Keymapzeiger = NULL;
        // SCHWARZ = ist_Farbe("SCHWARZ");
        Trommelflag = false;
        Status_loeschen();
    };
    
    void setze_Trommelflag(bool b) { Trommelflag = b; };
    // 
    // Tastatur(int x, int w, int b) : wBlack(b)
    // {
            // xPiano = x;
            // wPiano = w;
            // if (wBlack > wPiano) wBlack = wPiano;
            // initialisiere_DCs_und_Bitmaps();
    // };

    void setze_Zeilenhoehe(int n)   { Zeilenhoehe = n; };
    void setze_Startzeile(int n)    
    { 
        Status_loeschen();
    	Startzeile = n; 
    };
    int ermittle_Zeilenhoehe() { return Zeilenhoehe; };
    
    ~TastaturV()
    {
    	loesche_DCs_und_Bitmaps();
    }

    void Tastenbild(HDC memdc, int Taste);
    void Tastenerleuchtung(HDC, int, int xRand = 0);
    void Tastenverdunkelung(HDC, int, int xRand = 0);
    
    void Bild_loeschen(HDC memdc)
    {
        g_areal(memdc, Tastenrect.left, Tastenrect.top, Tastenrect.right, Tastenrect.bottom, farbeSCHWARZ);
    };

    void zuruecksetzen()
    {
        loesche_DCs_und_Bitmaps();
        initialisiere_DCs_und_Bitmaps();
    };

    RECT* Rahmen() { return &Tastenrect; };
    
    void neue_Animation(HDC memdc, int Kontext, char (*Ausleseaktion)(int, int));
};

#define ABSTAND_LEGENDE 30

class TastaturH : public Tastatur
{
    private:
    RECT Tastenrect;
    RECT Legendenrect;
    int hBlack;
    int Startspalte;
    int Spaltenbreite;
    char Status[128];
    
    ///Keymap* Keymapzeiger;

    const COLORREF farbeSCHWARZ = ist_Farbe("SCHWARZ");
    const COLORREF farbeWEISS = ist_Farbe("WEISS");
    const COLORREF farbeHELLROT = ist_Farbe("HELLROT");
    const COLORREF farbeSIGNALGELB = ist_Farbe("SIGNALGELB");
    const COLORREF farbeDUNKELGRAU = ist_Farbe("DUNKELGRAU");
    const COLORREF farbeGRAU = ist_Farbe("GRAU");

    public:
    ///void setze_Keymap(Keymap* k) { Keymapzeiger = k; };
    
    void Status_loeschen()
    {
    	memset(Status, 0, 128);
    };

    private:
    inline int Tastenoffset(int Taste)
    {
        return TastenoffsetsH[Taste % 12];
    };

    inline int Taste_zu_Spalte(int Taste)
    {
        int t = Taste;
        return Tastenoffset(t) + 14 * (t / 12) - Startspalte;
    };

    inline int Taste_zu_X(int Taste)
    {
        return Tastenrect.left + (Taste_zu_Spalte(Taste) * Spaltenbreite);
    };

    inline int SpaltenoffsetBunt(int Spalte)
    {
    	return SpaltenoffsetsBunt[Spalte % 14];
    };

    inline int SpaltenoffsetWeiss(int Spalte)
    {
    	return SpaltenoffsetsWeiss[Spalte % 14];
    };
    
    inline int Spalte_zu_Taste(int s)
    {
    	int s2 = s + Startspalte;
        return 12 * (s2 / 14) + SpaltenoffsetBunt(s2);       
    };
    
    inline int Spalte_zu_weisser_Taste(int s)
    {
    	int s2 = s + Startspalte;
        return 12 * (s2 / 14) + SpaltenoffsetWeiss(s2);       
    };

	public:
    inline int X_zu_Taste(int x)
    {
    	return Spalte_zu_Taste((x - Tastenrect.left) / Spaltenbreite); 
    };
    
    inline int XY_zu_Taste(int x, int y)
    {
        x -= Tastenrect.left;
        y -= Tastenrect.top;
    	if (y < hBlack) return Spalte_zu_Taste(x / Spaltenbreite); 
    	return Spalte_zu_weisser_Taste((x + (Spaltenbreite >> 1)) / Spaltenbreite); 
    };

	private:
    RECT    tRettungsrect[128];
    HDC     tRettungsDC[128];
    HBITMAP tRettungsBitmap[128];
    bool    Trommelflag;
    

    public:
    void initialisiere_DCs_und_Bitmaps();   
    void loesche_DCs_und_Bitmaps();

    TastaturH(RECT* r, int b, int s, int z) : hBlack(b), Startspalte(s), Spaltenbreite(z)
    {
    	Tastenrect.left = r->left;
    	Tastenrect.top = r->top + ABSTAND_LEGENDE;
    	Tastenrect.right = r->right;
    	Tastenrect.bottom = r->bottom - 2;
    	Legendenrect.left = r->left;
    	Legendenrect.top = r->top;
    	Legendenrect.right = r->right;
    	Legendenrect.bottom = r->top + ABSTAND_LEGENDE;
    	int h = Tastenrect.bottom - Tastenrect.top;
        if (hBlack > h) hBlack = h;
        initialisiere_DCs_und_Bitmaps();
        Trommelflag = false;
        ///Keymapzeiger = NULL;
        Trommelflag = false;
        Status_loeschen();
    };
    
    void setze_Trommelflag(bool b) { Trommelflag = b; };
    // 
    // Tastatur(int x, int w, int b) : wBlack(b)
    // {
            // xPiano = x;
            // wPiano = w;
            // if (wBlack > wPiano) wBlack = wPiano;
            // initialisiere_DCs_und_Bitmaps();
    // };

    void setze_Spaltenbreite(int n)   { Spaltenbreite = n; };
    void setze_Startspalte(int n)    
    { 
        Status_loeschen();
    	Startspalte = n; 
    };
    int ermittle_Spaltenbreite() { return Spaltenbreite; };
    
    ~TastaturH()
    {
    	loesche_DCs_und_Bitmaps();
    }

    void Tastenbild(HDC memdc, int Taste);
    void Tastenerleuchtung(HWND, HDC, int, int xRand = 0);
    void Tastenverdunkelung(HWND, HDC, int, int xRand = 0);
    
    void Bild_loeschen(HDC memdc)
    {
        g_areal(memdc, Tastenrect.left, Tastenrect.top, Tastenrect.right, Tastenrect.bottom, farbeSCHWARZ);
    };
    
    void zuruecksetzen()
    {
        loesche_DCs_und_Bitmaps();
        initialisiere_DCs_und_Bitmaps();
    };

    RECT* Rahmen() { return &Tastenrect; };
    
    void neue_Animation(HWND hWnd, HDC memdc, int Kontext, char (*Ausleseaktion)(int, int));

    int Markerlinie(HDC memdc, int Taste, const char* c);
    void Verbindungslinie(HDC memdc, int x1, int x2);
};

//void* erzeuge_Tastatur(int l, int t, int r, int b);

void* erzeuge_Mutexx();
void loesche_Mutexx(void* v);
void betritt_Mutexx(void* v);
void verlasse_Mutexx(void* v);

TastaturH* erzeuge_Tastatur2(RECT*);
void loesche_Tastatur2(TastaturH*);
void zeichne_Tastatur2(HDC, TastaturH*);
void setze_Startspalte_der_Tastatur2(void* v, int yz);
int ermittle_Spaltenbreite_der_Tastatur2(void* v);
void neue_Animation_der_Tastatur(HWND, HDC, void*, int, char (*)(int, int));
int ermittle_Tastaturtaste2(void* v, int x, int y);
void setze_Trommelflag(void* v, int flag);

#endif // TASTATUR_H
