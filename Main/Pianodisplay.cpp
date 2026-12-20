// Pianodisplay.cpp

#include "../MIDI/Macros.h"

#include "Pianodisplay.h"

/*

#include <windows.h>
#include <wingdi.h>
#include <math.h>

#include "Pianodisplay.h"
#include "../../C-Includes/Macros.h"
#include "../../C-Includes/ALE.h"
#include "../Hauptfenster.h"
// #include "../../C-Includes/Menudefs.h"
#include "../../C/Grafik/Farbwerte.h"
#include "../../C/Grafik/Fonts.h"
#include "../../C/GUI/Namen.h"
// #include "../../C/Skalen/Skalen.h"
// #include "../../C/Rahmen/Rahmen.h"
// #include "../../C/GUI/Tips.h"
#include "Msecleiste.h"
#include "Taktleiste.h"
#include "Iteratoren-Lib.h"

#define PIANODISPLAYLOG

/ ******************************************************************************* /

extern Sequenzerhandler* DerSequenzerhandler;
extern Ensemblehandler* DerEnsemblehandler;
extern Parthandler* DerParthandler;

extern Pianofenster* DasPianofenster;

typedef int (CALLBACK* Befehlscallback) (int, int, int, int, int);
extern Befehlscallback Spurbefehl;

static HMENU Pianomenue = 0;
void Menue_des_Pianofensters_zeigen(HWND Handle_des_Parentfensters, int x, int y)
{
	if (Pianomenue) DestroyMenu(Pianomenue);
	Pianomenue = CreatePopupMenu();
	AppendMenu(Pianomenue, MF_POPUP, 0x100, "Select All Events\tCtrl+A");
	AppendMenu(Pianomenue, MF_POPUP, 0x101, "Deselect All Events");
	AppendMenu(Pianomenue, MF_SEPARATOR, 0, "");
	AppendMenu(Pianomenue, MF_POPUP, 0x102, "Edit Quantize Settings ...\tCtrl+Shift+Q");
	AppendMenu(Pianomenue, MF_SEPARATOR, 0, "");
	AppendMenu(Pianomenue, MF_POPUP, 0x103, "Note On Quantize\tQ");
	AppendMenu(Pianomenue, MF_POPUP, 0x104, "Note Off Quantize");
	AppendMenu(Pianomenue, MF_POPUP, 0x105, "Fixed Length");
	AppendMenu(Pianomenue, MF_SEPARATOR, 0, "");
	AppendMenu(Pianomenue, MF_POPUP, 0x106, "Legato\tG");
	AppendMenu(Pianomenue, MF_SEPARATOR, 0, "");
	AppendMenu(Pianomenue, MF_POPUP, 0x107, "Freeze Quantize");
	AppendMenu(Pianomenue, MF_POPUP, 0x108, "Undo Quantize");
	TrackPopupMenu(Pianomenue, TPM_LEFTALIGN, x, y, 0, Handle_des_Parentfensters, 0);
};

static int Rec2index = 0;
static int Rec2OrigX = 0;
static int Rec2OrigY = 0;

typedef void (*Quadselektor) (int, int, int, int);

@implementation DrummapIterator : Object
- (void)init
{
	aktualisiert = NO;
};
-(void)aktualisieren
{
	if (aktualisiert == NO)
	{
		int Index = 0;
		int i;
		for (i = 0; i < 127; i++)
		{
			const char* name = Tonname(i, 0, 9);
			if (strlen(name) > 1)
			{
				t[Index].num = i;
				snprintf(&(t[Index].name[0]), 32, "%s", name);
				// printf("%s\n", t[Index].name);
				Index++;
			}
		}
		numTasten = Index;
		aktualisiert = YES;
	}
};
-(int)finde_Taste: (char)num
{
	assert(aktualisiert == YES);
	int ergebnis = -1;
	int i;
	for (i = 0; i < numTasten; i++)
	{
		if (t[i].num == num)
		{
			ergebnis = i;
			return ergebnis;
		}

	}
	return ergebnis;
};
-(int)ermittle_numTasten
{
	return numTasten;
};
-(const char*)String_auf_Index: (int)i
{
	if (i < 0 || i >= numTasten) return 0;
	return &(t[i].name[0]);
};
-(int)Nummer_auf_Index: (int)i
{
	if (i < 0 || i >= numTasten) return -1;
	return t[i].num;
};
@end

@implementation Pianodisplay : Taktzeitfenster
- (id)init : (HDC)dc : (Pythonruf)r
{
	if (!(self = [super init : dc])) return nil;
	DerPythonruf = r;

	Class class;
	// 
	// class = (Class) objc_getClass("Noteneditor");
	// DerNoteneditor = (id) class_createInstance(class, 0);
	// [DerNoteneditor init: self];

	class = (Class)objc_getClass("Linealist");
	DerLinealist = (id)class_createInstance(class, 0);
	[DerLinealist init] ;

	class = (Class)objc_getClass("Viereck");
	WeisseZeile = (id)class_createInstance(class, 0);
	[WeisseZeile init] ;

	class = (Class)objc_getClass("DrummapIterator");
	DerDrummapIterator = (id)class_createInstance(class, 0);
	[DerDrummapIterator init] ;

	[self color_create : &TempCol : "OPAL"] ;
	[self color_create : &Notenrahmen1 : "WEISS"] ;
	[self color_create : &Notenrahmen2 : "DUNKELGRAU"] ;
	[self color_create : &Schnittfarbe : "HELLBLAU"] ;
	[self color_create : &Schnittfarbe2 : "OPAL"] ;

	alle_Spuren_darstellen = NO;

	///Tiptext = Luatipp(0, "Pianodisplaytipp");

	Startzeile = 64;
	Zeilenhoehe = 10;

	return self;
};
-(int)ermittle_Startzeile { return Startzeile; };
// - (void) On_Init
	// {
		// [super On_Init];
		// assert(hWnd);
		// [DerNoteneditor Start: self];
	// };
-(void)horizontal_hineinzoomen
{
	TicksProPixel = maximum(2, TicksProPixel / 2);
};
-(void)horizontal_hinauszoomen
{
	TicksProPixel = minimum(100, TicksProPixel * 2);
};
-(void)vertikal_hineinzoomen
{
	Zeilenhoehe = minimum(30, Zeilenhoehe * 2);
};
-(void)vertikal_hinauszoomen
{
	Zeilenhoehe = maximum(6, Zeilenhoehe / 2);
};
// - (void) planen 
	// {
		// [super planen];
	// };
-(void)zeichne_Einschnitt: (int)Tick : (int)Farbwahl
{
	if (Tick >= [self ermittle_Starttick] && Tick < [self ermittle_Stopptick])
	{
		int x = [MeineGrenzen Left] + [self Tick_zu_Pixel : Tick];
		int y1 = [MeineGrenzen Top];
		int y2 = [MeineGrenzen Bottom];
		[MeinDC LineColor : Farbwahl == 0 ? Schnittfarbe : Schnittfarbe2] ;
		[MeinDC MoveTo : x: y1] ;
		[MeinDC LineTo : x: y2] ;
	}
};

*/

void Pianodisplay::neue_Grenzen(RectF* r)
{
	r->Width  = r->Width  - GetSystemMetrics(SM_CXVSCROLL) - 3;
	r->Height = r->Height - GetSystemMetrics(SM_CXHSCROLL) - 3;

	RectF r0 = *r;
	r0.Height = TAKTLEISTEHOEHE;
	MeineTaktleiste->neue_Grenzen(&r0);

	r->Y = r->Y + TAKTLEISTEHOEHE;
	r->Height = r->Height - TAKTLEISTEHOEHE;
	__super::neue_Grenzen(r);
}

void Pianodisplay::zeichne_Hintergrund(Graphics* graphics)
{
	Pen			linienPen(ermittle_Linienfarbe());
	SolidBrush  hintergrundBrush(ermittle_Hintergrundfarbe());

	SolidBrush  pianoHintergrund1Brush(PianoHintergrund1);
	SolidBrush  pianoHintergrund2Brush(PianoHintergrund2);
	SolidBrush  pianoHintergrund3Brush(PianoHintergrund3);
	SolidBrush  pianoHintergrund4Brush(PianoHintergrund4);

	/*
	Pen pen(Color(255, 0, 0, 255));
	graphics->DrawLine(&pen, 0, 0, 200, 100);

	SolidBrush  brush(Color(255, 0, 0, 255));
	FontFamily  fontFamily(L"Times New Roman");
	Font        font(&fontFamily, 24, FontStyleRegular, UnitPixel);
	PointF      pointF(70.0f, 50.0f);
	graphics->DrawString(L"Hello World!", -1, &font, pointF, &brush);
	*/

	graphics->FillRectangle(&hintergrundBrush, *ermittle_Grenzen());
	graphics->DrawRectangle(&linienPen, *ermittle_Grenzen());

	int p1 = Startzeile;
	int p2 = Zeilenhoehe;

	char belegt[128];
	for (int i = 0; i < 127; i++)
	{
		belegt[i] = 1;
	}
	for (int i = 0; i < 127; i++)
	{
		int k = 127 - i - p1;
		if (k > 0)
		{
			int p3 = i * p2;
			if (p3 < MeineGrenzen->Height())
			{
				int t = k % 12;
				int p4 = (int) MeineGrenzen->Width();
				WeisseZeile.SetRect(MeineGrenzen, 1, p3 + 1, p4 - 1, p3 + p2 - 1);
				if (belegt[k] > 0)
				{
					if (t == 0)
					{
						graphics->FillRectangle(&pianoHintergrund3Brush, *WeisseZeile.GetRect());
					}
					else if ((t == 2) || (t == 4) || (t == 5) || (t == 7) || (t == 9) || (t == 11))
					{
						graphics->FillRectangle(&pianoHintergrund2Brush, *WeisseZeile.GetRect());
					}
					else
					{
						graphics->FillRectangle(&pianoHintergrund1Brush, *WeisseZeile.GetRect());
					}
				}
				else
				{
					graphics->FillRectangle(&pianoHintergrund4Brush, *WeisseZeile.GetRect());
				}
			}
		}
	}
}


/*

-(void)zeichne_Hintergrund
{
	[MeinDC FillRect : [MeineGrenzen GetRect] : [Hintergrund Brush] ] ;
	[MeinDC FrameRect : [MeineGrenzen GetRect] : [Linien Brush] ] ;

	int i;
	int p1 = Startzeile;
	int p2 = Zeilenhoehe;

	tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
	if (Trommelkanalmodus && tempKanal == 9)
	{
		/// assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren];
		int numTasten = [DerDrummapIterator ermittle_numTasten];

		[MeinDC SelectObject: WinzigerFont()];
		[MeinDC SetTextColor: [Text Color]];

		for (i = 0; i < numTasten; i++)
		{
			int Zeile = numTasten - i - p1;
			// printf("Zeile = %d\n", Zeile);
			if (Zeile > 0)
			{
				int p3 = i * p2;
				if (p3 < [MeineGrenzen Height])
				{
					char c[32];
					const char* name = [DerDrummapIterator String_auf_Index: Zeile];
					if (name && strlen(name) > 1)
					{
						int x0 = [MeineGrenzen Left];
						int y0 = [MeineGrenzen Top];
						int x1 = [MeineGrenzen Right];
						int y1 = [MeineGrenzen Bottom];
						int xx0 = x0 + 5;
						int yy0 = y0 + p3 + 1;
						int xx1 = x0 + 80;
						int yy1 = y0 + p3 + p2 - 1;
						if (xx1 < x1 && yy0 >= y0 && yy1 < y1)
						{
							snprintf(c, 32, "%s", name);
							RECT r = { xx0, yy0, xx1, yy1 };
							// printf("%s %d %d %d %d\n", c, xx0, yy0, xx1, yy1);
							[MeinDC DrawText: c: &r: DT_SINGLELINE | DT_LEFT | DT_VCENTER];
							// printf("----\n");
						}
					}
				}
			}
		} ///
	}
	else
	{
	......................................................
	}
};
*/
void Pianodisplay::drucke_Eintrag(Graphics* graphics, ALE* a, bool b)
{
	int Zeit = a->__members._zeit;
	int Laenge = a->__members.__aux._auxLW & 0x7FFF;
	int val1 = a->__members.__botschaft.__val1 & 0x7F;
	int val2 = a->__members.__botschaft.__val2 & 0x7F;
	bool selektiert = (a->__members.__botschaft.__val1 & 0x80);

	if ((a->__members.__botschaft._status & 0xF0) == 0x90)
	{
		int x1 = maxmin(0, (int) MeineGrenzen->Width(), this->Tick_zu_Pixel(Zeit));
		int x2 = maxmin(0, (int) MeineGrenzen->Width(), this->Tick_zu_Pixel(Zeit + Laenge));
		int y1 = Zeilenhoehe * ((127 - val1) - Startzeile);
		int y2 = y1 + Zeilenhoehe;
		int h = (int) MeineGrenzen->Height();
		if (y1 < h && y2 > 0)
		{
			float xa1 = MeineGrenzen->Left() + x1;
			float xa2 = MeineGrenzen->Left() + x2;
			float ya0 = MeineGrenzen->Top()  + y1;
			RectF r = { xa1, ya0, xa2 - xa1, (float) Zeilenhoehe };
			
			COLORREF col0 = Intensitaetsfarbe(val2);
			COLORREF col = VerbindeFarben(col0, RGB(0, 0, 0));
			col = Farbkombination(col, 0x7F7F7F, b ? 0.75f : 0.15f);
			if (ermittle_ALE_Spiegelstatus(a)) { col = Eingrauung(col); }

			char _r = (char) ROTANTEIL(col);
			char _g = (char) GRUENANTEIL(col);
			char _b = (char) BLAUANTEIL(col);

			Color tempcol(255, _r, _g, _b);
						
			SolidBrush tempBrush(tempcol);

			graphics->FillRectangle(&tempBrush, r);
			/*
			[MeinDC FillRect : &r : [TempCol Brush] ] ;
			int v1 = a->__members.__botschaft.__val1 & 0x7F;
			if (b)
			{
				const char* c;
				if (a->__members.__botschaft.__val3) c = Tonklassenname(v1, a->__members.__botschaft.__val3); else c = Tonname(v1, 0, tempKanal);
				SIZE s; [MeinDC GetTextExtent : c: &s] ;
				int w = s.cx + 8;
				// printf("-->");
				if (w < (x2 - x1))[MeinDC DrawText : c: &r : DT_SINGLELINE | DT_CENTER | DT_VCENTER];
				// printf("<--\n");
				[MeinDC FrameRect : &r : (selektiert) ? [Notenrahmen1 Brush] : [Notenrahmen2 Brush] ] ;
			}
			*/
		}
	}
};

/*

-(void)drucke_Trommeleintrag: (ALE*)a : (BOOL)b
{
	int Zeit = a->_zeit;
	int Laenge = a->_auxLW & 0x7FFF;
	int v1 = a->__val1 & 0x7F;
	int val2 = a->__val2 & 0x7F;
	BOOL selektiert = (a->__val1 & 0x80);

	if ((a->_status & 0xF0) == 0x90)
	{
		int x1 = maxmin(0, [MeineGrenzen Width], [self Tick_zu_Pixel : Zeit]);
		int x2 = maxmin(0, [MeineGrenzen Width], [self Tick_zu_Pixel : Zeit + Laenge]);

		assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren] ;
		int numTasten = [DerDrummapIterator ermittle_numTasten];

		int Index = [DerDrummapIterator finde_Taste : v1];
		// printf("Index = %d\n", Index);
		if (Index < 0) return;

		int y1 = Zeilenhoehe * ((numTasten - Index) - Startzeile);
		int y2 = y1 + Zeilenhoehe;
		if (y1 < [MeineGrenzen Height] && y2 > 0)
		{
			int x0 = [MeineGrenzen Left];
			int y0 = [MeineGrenzen Top];
			RECT r = { x0 + x1, y0 + y1, x0 + x2, y0 + y2 };
			COLORREF col0 = Intensitaetsfarbe(val2);
			COLORREF col = VerbindeFarben(col0, RGB(0, 0, 0));
			col = Farbverbindung(col, 0x7F7F7F, b ? 0.75f : 0.15f);
			if (ermittle_ALE_Spiegelstatus(a)) { col = Eingrauung(col); }
			[TempCol NewColor : col];
			[MeinDC FillRect : &r : [TempCol Brush] ] ;
			// int v1 = a->__val1 & 0x7F;
			if (b)
			{
				const char* c = [DerDrummapIterator String_auf_Index : Index];
				/// if (a->__val3) c = Tonklassenname(v1, a->__val3); else c = Tonname(v1, 0, tempKanal);
				SIZE s; [MeinDC GetTextExtent : c: &s] ;
				int w = s.cx + 8;
				// printf("-->");
				if (w < (x2 - x1))[MeinDC DrawText : c: &r : DT_SINGLELINE | DT_CENTER | DT_VCENTER];
				// printf("<--\n");
				[MeinDC FrameRect : &r : (selektiert) ? [Notenrahmen1 Brush] : [Notenrahmen2 Brush] ] ;
			}
		}
	}
};

*/

void Pianodisplay::zeichne_Taktstrich(Graphics* graphics, int x)
{
	Pen linienPen(Taktfarbe);

	float x1 = (float) x;
	float y1 = MeineGrenzen->Top() - TAKTLEISTEHOEHE;
	float y2 = MeineGrenzen->Bottom();

	graphics->DrawLine(&linienPen, x1, y1, x1, y2);
}

void Pianodisplay::zeichne_Schlagstrich(Graphics* graphics, int x)
{
	Pen linienPen(Schlagfarbe);
	linienPen.SetDashStyle(DashStyleDot);

	float x1 = (float) x;
	float y1 = MeineGrenzen->Top() - TAKTLEISTEHOEHE;
	float y2 = MeineGrenzen->Bottom();

	graphics->DrawLine(&linienPen, x1, y1, x1, y2);
}

void Pianodisplay::zeichne_Vordergrund(Graphics* graphics)
{
	assert(MeineTaktleiste);
	MeineTaktleiste->zeichne_Taktstriche(graphics);
	MeineTaktleiste->zeichne_Markierungen(graphics);

	int i = 0;
	int as = 0;

	MIDIIterator* Iterator = neue_MIDIIteration(i);
	setze_MIDISuchbereich(Iterator, this->Pixel_zu_Tick(0), this->Pixel_zu_Tick((int) MeineGrenzen->Width()));

	ALE* a = MIDIIteration_erster_Eintrag(Iterator);

	while (a)
	{
		bool b = i == as;
		this->drucke_Eintrag(graphics, a, b);
		a = MIDIIteration_naechster_Eintrag(Iterator);
	}

	MIDIIteration_beendet(Iterator);

	MeineTaktleiste->zeichnen(graphics); // zeichne den Rahmen zuletzt .....

}


/*

-(void)zeichne_Vordergrund
{
	tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	// [MeinDC SelectObject: KleinerFont()];
	// [MeinDC SetTextColor: [Text Color]];
	// // [self zeichne_Taktstriche];
// 
	int sa = DerParthandler->Spuranzahl();
	int as = DerParthandler->Fokusspurnummer();

	int i;
	for (i = 0; i < sa; i++)
	{
		if ((i == as) || alle_Spuren_darstellen)
		{
			void* Iterator = neue_MIDIIteration(i);
			setze_MIDISuchbereich(Iterator, [self Pixel_zu_Tick : 0], [self Pixel_zu_Tick : [MeineGrenzen Width] ]);
			ALE* a = MIDIIteration_erster_Eintrag(Iterator);
			tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
			tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
			BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
			if (Trommelkanalmodus && tempKanal == 9)
			{
				while (a)
				{
					[self drucke_Trommeleintrag : a: (i == as)] ;
					a = MIDIIteration_naechster_Eintrag(Iterator);
				}
			}
			else
			{
				while (a)
				{
					[self drucke_Eintrag : a: (i == as)] ;
					a = MIDIIteration_naechster_Eintrag(Iterator);
				}
			}
			MIDIIteration_beendet(Iterator);
		}
	}
	// generiere_ALE(0);
	[MeineTaktleiste zeichne_Taktstriche] ;
	// [self Paint];
};
// - (void) setze_Positionstick: (int) t
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// [p setze_Positionstick: t];
	// };
// - (void) loesche_Positionsmarkierung
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// [p loesche_Positionsmarkierung];
	// };
// - (void) verschiebe_Starttick: (int) t
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// [p verschiebe_Starttick: t];
	// };
-(int)MauspositionY_zu_Taste: (int)y
{
	tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
	if (Trommelkanalmodus && tempKanal == 9)
	{
		assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren] ;
		int numTasten = [DerDrummapIterator ermittle_numTasten];
		int Zeile = numTasten - ((y / Zeilenhoehe) + Startzeile);
		return[DerDrummapIterator Nummer_auf_Index : Zeile];
	}
	else
	{
		return maxmin(0, 127, (127 - (Startzeile + y / Zeilenhoehe)));
	}
};
-(int)Taste_zu_Y: (int)t
{
	tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
	if (Trommelkanalmodus && tempKanal == 9)
	{
		assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren] ;
		int numTasten = [DerDrummapIterator ermittle_numTasten];
		int Index = [DerDrummapIterator finde_Taste : t];
		return maxmin(0, 127, Zeilenhoehe * ((numTasten - Index) - Startzeile));
	}
	else
	{
		return maxmin(0, 127, Zeilenhoehe * ((127 - t) - Startzeile));
	}
};
-(void)Rec2_mit_Note_fuellen: (ALE*)a
{
	if (Rec2index >= 64) return;
	int ww = [MeineGrenzen Width];
	int Zeit = a->_zeit;//ermittle_ALE_Zeit(a);
	int Laenge = a->_auxLW & 0x7FFF; //ermittle_ALE_Laenge(a);
	if ((Zeit + Laenge) < Starttick) return;
	int val1 = a->__val1 & 0x7F;
	int val2 = a->__val2 & 0x7F;
	rec2[Rec2index].left = [MeineGrenzen Left] + maxmin(0, ww, [self Tick_zu_Pixel : Zeit]);
	rec2[Rec2index].right = [MeineGrenzen Left] + maxmin(0, ww, [self Tick_zu_Pixel : Zeit + Laenge]);
	v2[Rec2index] = val2;
	rec2[Rec2index].top = [MeineGrenzen Top] + [self Taste_zu_Y : val1];
	rec2[Rec2index].bottom = rec2[Rec2index].top + Zeilenhoehe;
	Rec2index++;
	rec2_gezeichnet = NO;
};
-(void)Rec2_mit_Noten_fuellen
{
	// Pianofenster* p = (Pianofenster*) Parent;
	int ww = [MeineGrenzen Width];
	// generiere_ALE(ermittle_aktuelle_Spur());
	int as = DerParthandler->Fokusspurnummer();
	void* Iterator = neue_MIDIIteration(as);
	setze_MIDISuchbereich(Iterator, [self Pixel_zu_Tick : 0], [self Pixel_zu_Tick : ww]);
	ALE* a = MIDIIteration_erster_Eintrag(Iterator);
	int j = 0;
	while (j < 64 && a)
	{
		DecodierteBotschaft d;
		decodiere_Botschaft(a->_botschaft, &d);
		int Laenge = ermittle_ALE_Laenge(a);
		BOOL selektiert = (ermittle_ALE_Selektion(a));
		if (selektiert && d.Status == 0x90)
		{
			int Zeit = ermittle_ALE_Zeit(a);
			if ((Zeit + Laenge) >= Starttick)
			{
				rec2[j].left = [MeineGrenzen Left] + maxmin(0, ww, [self Tick_zu_Pixel : Zeit]);
				rec2[j].right = [MeineGrenzen Left] + maxmin(0, ww, [self Tick_zu_Pixel : Zeit + Laenge]);
				// //int Val1 = (a->Botschaft & 0x7F00) >> 8;
				v2[j] = d.Val2;
				rec2[j].top = [MeineGrenzen Top] + [self Taste_zu_Y : d.Val1];
				rec2[j].bottom = rec2[j].top + Zeilenhoehe;
			}
			j++;
		}
		a = MIDIIteration_naechster_Eintrag(Iterator);
	}
	MIDIIteration_beendet(Iterator);
	rec2_gezeichnet = NO;
};
-(void)Rec2_verschieben: (int)Modus : (int)x : (int)y
{
	int mgr = [MeineGrenzen Right];
	int mgb = [MeineGrenzen Bottom];
	[MeinDC SetROP : R2_XORPEN] ;
	///[MeinDC LineColor: Text];

	int dx = x - Rec2OrigX;
	int dy = y - Rec2OrigY;
	Rec2OrigX = x;
	Rec2OrigY = y;

	int j = 0;
	while (j < 64 && (rec2[j].left < rec2[j].right))
	{
		if (rec2_gezeichnet)
		{
			if (Modus == 0)
			{
				COLORREF col = Intensitaetsfarbe(v2[j]);
				[TempCol NewThickColor : col: 2] ;
				[MeinDC LineColor : TempCol] ;
				RECT r2 = { rec2[j].left - 4, rec2[j].top - 4, rec2[j].right + 4, rec2[j].bottom + 4 };
				[self XORRect : &r2] ;
				RECT r3 = { r2.left - 4, r2.top - 4, r2.right + 4, r2.bottom + 4 };
				[self XORRect : &r3] ;
			}
			else
			{
				[MeinDC LineColor : Notenrahmen1] ;
				[self XORRect : &(rec2[j])] ;
			}
			// // [MeinDC MoveTo: rec2[j].left: rec2[j].top];
			// // [MeinDC LineTo: rec2[j].left: rec2[j].bottom - 1];
			// // [MeinDC LineTo: rec2[j].right: rec2[j].bottom - 1];
			// // [MeinDC LineTo: rec2[j].right: rec2[j].top];
			// // [MeinDC LineTo: rec2[j].left: rec2[j].top];
		}

		if (Modus == 0)
		{
			v2[j] = maxmin(0, 127, v2[j] - dy);
			COLORREF col = Intensitaetsfarbe(v2[j]);
			[TempCol NewThickColor : col: 2] ;
			[MeinDC LineColor : TempCol] ;
			rec2[j].right = maxmin(rec2[j].left + 2, mgr, rec2[j].right + dx);
			RECT r2 = { rec2[j].left - 4, rec2[j].top - 4, rec2[j].right + 4, rec2[j].bottom + 4 };
			[self XORRect : &r2] ;
			RECT r3 = { r2.left - 4, r2.top - 4, r2.right + 4, r2.bottom + 4 };
			[self XORRect : &r3] ;
			// // [MeinDC MoveTo: rec2[j].left: rec2[j].top];
			// // [MeinDC LineTo: rec2[j].left: rec2[j].bottom - 1];
			// // [MeinDC LineTo: rec2[j].right: rec2[j].bottom - 1];
			// // [MeinDC LineTo: rec2[j].right: rec2[j].top];
			// // [MeinDC LineTo: rec2[j].left: rec2[j].top];
		}
		else
		{
			[MeinDC LineColor : Notenrahmen1] ;
			rec2[j].left = maxmin(0, mgr, rec2[j].left + dx);
			rec2[j].right = maxmin(0, mgr, rec2[j].right + dx);
			rec2[j].top = maxmin(0, mgb, rec2[j].top + dy);
			rec2[j].bottom = maxmin(0, mgb, rec2[j].bottom + dy);
			[self XORRect : &(rec2[j])] ;
			// // [MeinDC MoveTo: rec2[j].left: rec2[j].top];
			// // [MeinDC LineTo: rec2[j].left: rec2[j].bottom - 1];
			// // [MeinDC LineTo: rec2[j].right: rec2[j].bottom - 1];
			// // [MeinDC LineTo: rec2[j].right: rec2[j].top];
			// // [MeinDC LineTo: rec2[j].left: rec2[j].top];
		}
		j++;
	}
	rec2_gezeichnet = YES;
	[MeinDC SetROP : R2_COPYPEN] ;
};
-(void)Linealrahmen_starten: (int)x : (int)y
{
	[DerLinealist Rahmen_starten : x: y] ;
};
-(void)OnLeftDown: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	// [self Maus_fangen];

	int i; for (i = 0; i < 64; i++) rec2[i].left = rec2[i].right = 0;
	ldiff = vdiff = zdiff = tdiff = 0;
	Refmaus.x = letzte_Mausposition->x;
	Refmaus.y = letzte_Mausposition->y;
	Rec2index = 0;
	Rec2OrigX = letzte_Mausposition->x;
	Rec2OrigY = letzte_Mausposition->y;

	int Zeit = [self Pixel_zu_Tick : letzte_Mausposition->x];
	int Taste = [self MauspositionY_zu_Taste : letzte_Mausposition->y];

	int Mausmodus = Spurbefehl(0, 0, 0, 0, SPURBEFEHL_ERMITTLE_PIANOMAUSMODUS);
	if (Mausmodus == MAUSMODUS_ZEICHNEN) DerEnsemblehandler->Undostufe_anlegen("Draw Note");
	else if (Mausmodus == MAUSMODUS_LOESCHEN) DerEnsemblehandler->Undostufe_anlegen("Delete Note");
	int res = Spurbefehl(Zeit, Taste, Mausmodus, 0, SPURBEFEHL_NOTATOR_RUFEN);
	//printf("SPURBEFEHL_NOTATOR_RUFEN %d ", res);
	if (!res)
	{
		if (Mausmodus == MAUSMODUS_SHIFT || Mausmodus == MAUSMODUS_DUP || Mausmodus == MAUSMODUS_ZIEHEN)
		{
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_DESELEKTIEREN);
		}
		else if (Mausmodus == MAUSMODUS_SEL)
		{
			[self Linealrahmen_starten : letzte_Mausposition->x : letzte_Mausposition->y] ;
		}
	}
	else
	{
		if (Mausmodus == MAUSMODUS_ZIEHEN)
		{
			Velozug = YES;
			[self Rec2_mit_Noten_fuellen] ;
			return;
		}
		else if (Mausmodus == MAUSMODUS_SHIFT || Mausmodus == MAUSMODUS_DUP)
		{
			if (Mausmodus == MAUSMODUS_SHIFT)
			{
				Notenzug = YES;
				kopieren = NO;
				[self Rec2_mit_Noten_fuellen] ;
			}
			else if (Mausmodus == MAUSMODUS_DUP)
			{
				Notenzug = YES;
				kopieren = YES;
				[self Rec2_mit_Noten_fuellen] ;
			}
		}
		// else if ([p Mausmodus] == PMAUSMOD)
		// {
			// if (ist_aktive_Taste(Spur, Zeit, Taste))
			// {
				// Undostufe_anlegen("Split Note");
				// eventuellen_Spiegelpart_realisieren(Spur, Zeit);
				// if (Taste_qua_Dauer_selektieren(Spur, Zeit, Taste))
				// {
					// int Quant = Schnappwert([p Einfuegelaenge]);
					// Note_teilen(Spur, Zeit, Taste, Quant);
					// alle_Sequenzerfenster_neuzeichnen(1);
					// return;
				// }
			// }
		// }
		// Noten_deselektieren(Spur);
		// [DerLinealist Rahmen_starten: letzte_Mausposition.x: letzte_Mausposition.y];
		// alle_Sequenzerfenster_neuzeichnen(0);
		// return;
	}
};
-(int)Linealrahmen_abfragen: (Quadselektor)quadsel
{
	Linealkasten lk;
	if ([DerLinealist Rahmen_abfragen : &lk])
	{
		Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_DESELEKTIEREN);
#ifdef PIANODISPLAYLOG
		printf("PIANODISPLAY: selektieren %d %d %d %d\n", lk.sz1, lk.sz2, lk.sw1, lk.sw2);
#endif
		if (lk.sz1 < lk.sz2) quadsel(lk.sz1, lk.sz2, lk.sw1, lk.sw2);
		return 1;
	}
	return 0;
};
-(void)OnLeftUp: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	if (Velozug)
	{
		DerEnsemblehandler->Undostufe_anlegen("Size Note");
		Velozug = NO;
		ldiff = letzte_Mausposition->x - Refmaus.x;
		vdiff = Refmaus.y - letzte_Mausposition->y;
		Spurbefehl([self Pixel_zu_Tick : ldiff], vdiff, 0, 0, SPURBEFEHL_TASTEN_VERAENDERN);
	}
	else if (Notenzug)
	{
		Notenzug = NO;
		int refzeit = [self Pixel_zu_Tick : Refmaus.x];
		int zeit = [self Pixel_zu_Tick : letzte_Mausposition->x];
		zdiff = zeit - refzeit;
		zdiff = [DasPianofenster Quanttick : zdiff];
		tdiff = (int)roundf((float)(Refmaus.y - letzte_Mausposition->y) / (float)Zeilenhoehe);
		if (kopieren)
		{
			DerEnsemblehandler->Undostufe_anlegen("Duplicate Keys");
		}
		else
		{
			DerEnsemblehandler->Undostufe_anlegen("Shift Keys");
		}
		Spurbefehl(zdiff, tdiff, kopieren, 0, SPURBEFEHL_TASTEN_VERSCHIEBEN);
		// #ifdef PIANODISPLAYLOG
		// printf("PIANODISPLAY: zdiff = %d, tdiff = %d\n", zdiff, tdiff);
		// #endif
		// int qz = quantisiere(Schnappwert([p Snap]), [self Pixel_zu_Tick: zdiff] - [self Pixel_zu_Tick: 0]);
		// int qt = (int) roundf((float) tdiff / (float) [p Zeilenhoehe]);
			// if (abs(qz) > 0 || abs(qt) > 0) 
			// {
				// selektierte_Tasten_duplizieren(qz, qt);
			// }
		// }
		// else
		// {
			// if (abs(qz) > 0 || abs(qt) > 0) 
			// {
				// Undostufe_anlegen("Shift Keys");
				// #ifdef PIANODISPLAYLOG
				// printf("PIANODISPLAY: verschieben um %d, %d\n", qz, qt);
				// #endif
				// selektierte_Tasten_verschieben(qz, qt);
			// }
		// }
		// alle_Sequenzerfenster_neuzeichnen(1);
	}
	else
	{
		Quadselektor quadsel = (Quadselektor)Spurbefehl(0, 0, 0, 0, SPURBEFEHL_ERMITTLE_QUADSELEKTOR);
		[self Linealrahmen_abfragen : quadsel] ;
	}
};
-(void)Linealrahmen_veraendern: (int)x : (int)y
{
	RECT r;
	if ([DerLinealist Rahmen_veraendern : x: y: &r])
	{
		//printf("qz = %d, qt = %d\n\n\n", (int) x, (int) y);
		[DerLinealist LinealStartzeit : [self Pixel_zu_Tick : maximum(0, r.left)] ] ;
		[DerLinealist LinealStoppzeit : [self Pixel_zu_Tick : maximum(0, r.right)] ] ;
		int idx_lo = 0;
		int idx_hi = 0;
		tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
		tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
		BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
		if (Trommelkanalmodus && tempKanal == 9)
		{
			assert(DerDrummapIterator);
			[DerDrummapIterator aktualisieren] ;
			int numTasten = [DerDrummapIterator ermittle_numTasten];
			idx_lo = maxmin(0, 127, numTasten - (Startzeile + (r.top / Zeilenhoehe)));
			idx_hi = maxmin(0, 127, numTasten - (Startzeile + (r.bottom / Zeilenhoehe)));
		}
		else
		{
			idx_lo = maxmin(0, 127, 127 - (Startzeile + (r.top / Zeilenhoehe)));
			idx_hi = maxmin(0, 127, 127 - (Startzeile + (r.bottom / Zeilenhoehe)));
		}
		[DerLinealist LinealStartwert : idx_lo];
		[DerLinealist LinealStoppwert : idx_hi] ;
		[MeinDC LineColor : Linien] ;
		[DerLinealist Rahmen_zeichnen : MeinDC: &r : [MeineGrenzen GetRect] ] ;
	}
};
-(void)OnMove: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	// printf("Pianodisplay: OnMove");
	[self Linealrahmen_veraendern : letzte_Mausposition->x : letzte_Mausposition->y] ;
	// Pianofenster* p = (Pianofenster*) Parent;
	// RECT r;
	// if ([DerLinealist Rahmen_veraendern: letzte_Mausposition.x: letzte_Mausposition.y: &r])
	// {
		// [DerLinealist LinealStartzeit: [self Pixel_zu_Tick: maximum(0, r.left)]];
		// [DerLinealist LinealStoppzeit: [self Pixel_zu_Tick: maximum(0, r.right)]];
		// [DerLinealist LinealStartwert: maxmin(0, 127, 127 - ([p Startzeile] + (r.top 	/ [p Zeilenhoehe])))];
		// [DerLinealist LinealStoppwert: maxmin(0, 127, 127 - ([p Startzeile] + (r.bottom  / [p Zeilenhoehe])))];
		// [MeinDC LineColor: Linien];
		// [DerLinealist Rahmen_zeichnen: MeinDC: &r];
		// [self Paint];
	// }
	// else 
	if (Velozug)
	{
		[self Rec2_verschieben : 0 : letzte_Mausposition->x : letzte_Mausposition->y] ;
		// [self Paint];
	}
	else if (Notenzug)
	{
		// zdiff += Mausdifferenz.w;
		// tdiff -= Mausdifferenz.h;
		[self Rec2_verschieben : 1 : letzte_Mausposition->x : letzte_Mausposition->y] ;
		// [self Paint];
	}
	// printf("...\n");
};
-(void)OnHover: (int)x : (int)y
{
	// printf("Pianodisplay: OnHover");
	[DasPianofenster neue_Tonhoehenmaus : y] ;
	// printf("...\n");
};
-(int)OnRightDown: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	Spurbefehl(0, 0, letzte_Mausposition->x, letzte_Mausposition->y, SPURBEFEHL_PIANOMENUE);
	// Spurfenster* p = (Spurfenster*) Parent;
	// pEiffelPart pPart = [self Part_ermitteln]; // setzt auch Klickspur
	// if (Partbeginn || Partende)
	// {
		// [p Partmenue_einrichten: Klickspur: pPart];
		// [super OnRightDown];
	// }
	return -1;
};
// - (void) OnRightDown
// {
	// int as = ermittle_aktuelle_Spur();
	// int Zeit = [self Pixel_zu_Tick: letzte_Mausposition.x];
	// int Taste = [self MauspositionY_zu_Taste];
	// int ALEZeit, ALEInfo;
	// DecodierteBotschaft ALEBotschaft;
	// ALEBotschaft.Botschaft = -1;
	// suche_ALE_Ton((ALE*) ermittle_ALEZeiger(as), ermittle_ALELaenge(as), Zeit, Taste, &ALEZeit, &ALEBotschaft, &ALEInfo);
	// if (ALEBotschaft.Botschaft >= 0)
	// {
		// [DerNoteneditor zeigen: ALEZeit: ALEBotschaft: ALEInfo];
	// }
// };
// - (int) wm_command: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l
	// {
		// switch (l)
		// {
			// case 0x90:
			// [DerNoteneditor abfragen];
			// break;
		// }
		// return 0;
	// };
// // :M ermittle_Lokatorstart: ( -- d ) ermittle_linken_Lokator Tick_zu_Msec: self s>d ;M
// // :M ermittle_Lokatorstopp: ( -- d ) ermittle_rechten_Lokator Tick_zu_Msec: self s>d ;M
-(void)setze_Lokatorstart: (long long)s
{
	//printf("%ld \n", (long int) s);
	DerSequenzerhandler->setze_aktiven_linken_Lokator([self Msec_zu_Tick : [self Frame_zu_Msec : s] ]);
};
-(void)setze_Lokatorstopp: (long long)s
{
	//printf("%ld \n", (long int) s);
	DerSequenzerhandler->setze_aktiven_rechten_Lokator([self Msec_zu_Tick : [self Frame_zu_Msec : s] ]);
};
-(void)loesche_Lokatoren
{
	DerSequenzerhandler->Lokatoren_abschalten();
};
-(long long)ermittle_Lokatorstart { return[self Msec_zu_Frame : [self Tick_zu_Msec : DerSequenzerhandler->ermittle_linken_Lokator()] ]; };
-(long long)ermittle_Lokatorstopp { return[self Msec_zu_Frame : [self Tick_zu_Msec : DerSequenzerhandler->ermittle_rechten_Lokator()] ]; };
// - (long long) quantisiere_Frameposition: (long long) ll 
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// int qt = quantisiere(Schnappwert([p Snap]), [self Msec_zu_Tick: [self Frame_zu_Msec: ll]]);
		// return [self Msec_zu_Frame: [self Tick_zu_Msec: qt]];
	// };
// - (int) quantisiere_Tickposition: (int) t 
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// return quantisiere(Schnappwert([p Snap]), t);
	// };
// - (void) Frameposition_versetzen: (long long) s
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// int t = [self Msec_zu_Tick: [self Frame_zu_Msec: s]];
		// [p setze_Einfuegetick: t];
		// Sequenzer_versetzen(t);
		// [p zeichne_Einfuegemarkierung];
	// };
-(void)Zeitleisten_neuzeichnen
{
	[MeineMsecleiste zeichnen] ;
	[MeineTaktleiste zeichnen] ;
};
// - (BOOL) Rahmen_ist_sichtbar
	// {
		// Pianofenster* p = (Pianofenster*) Parent;
		// return [p ist_sichtbar];
	// };
-(Geoinfo*)ermittle_horizontale_Geoinfo
{
	MeinGeoinfo.im_Fenster = [MeineGrenzen Width] * TicksProPixel;
	MeinGeoinfo.gesamt = -1;
	return &MeinGeoinfo;
};
-(Geoinfo*)ermittle_vertikale_Geoinfo
{
	MeinGeoinfo.im_Fenster = [MeineGrenzen Height] / Zeilenhoehe;

	tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
	if (Trommelkanalmodus && tempKanal == 9)
	{
		assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren] ;
		MeinGeoinfo.gesamt = [DerDrummapIterator ermittle_numTasten];
	}
	else
	{
		MeinGeoinfo.gesamt = 128;
	}
	return &MeinGeoinfo;
};
-(int)aktualisieren: (int)Position : (int)laueft_die_Wiedergabe;
{
	if (Position <[self ermittle_Starttick] || Position >[self ermittle_Stopptick])
	{
		if (laueft_die_Wiedergabe)
		{
			[self setze_Starttick : Position] ;
			return -2;
		}
	}
	else
	{
		[MeineMsecleiste zeichne_Framemarkierung : [self Tick_zu_Frame : Position] ] ;
		return -1;
	}
	return 0;
};
// - (void) neupositionieren
	// {
		// int Tick = ermittle_aktuellen_Sequenzertick();
		// if (Tick >= [self ermittle_Starttick] && Tick < [self ermittle_Stopptick])
		// {
			// [self setze_Positionstick: Tick];
		// }
		// else if (Umblaettermodus)
		// {
			// [self verschiebe_Starttick: Tick];
		// }
		// else 
		// {
			// [self loesche_Positionsmarkierung];
		// }
	// };
-(void)setze_Startspalte: (int)t
{
	[self setze_Starttick : t] ;
};
-(void)setze_Startzeile: (int)y
{
	//[super setze_Startzeile: y];
	Startzeile = y;
};
-(int)uebersetze_X: (char*)String : (int*)Wert
{
	*Wert = [self Pixel_zu_Tick : *Wert];
	snprintf(String, 32, "%s", Seqtickname(*Wert));
	return -1;
};
-(int)uebersetze_Y: (char*)String : (int*)Wert
{
	tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
	if (Trommelkanalmodus && tempKanal == 9)
	{
		assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren] ;
		int numTasten = [DerDrummapIterator ermittle_numTasten];
		int Zeile = numTasten - ((*Wert / Zeilenhoehe) + Startzeile);
		*Wert = [DerDrummapIterator Nummer_auf_Index : Zeile];
		const char* name = [DerDrummapIterator String_auf_Index : Zeile];
		snprintf(String, 32, "%s", name);
	}
	else
	{
		*Wert = 127 - ((*Wert / Zeilenhoehe) + Startzeile);
		snprintf(String, 32, "%s", Tonname(*Wert, 0, tempKanal));
	}
	return -1;
};
-(DrummapIterator*)ermittle_Iterator { return DerDrummapIterator; };
@end

Pianodisplay* MeinPianodisplay;

int DLLIMPORT neues_Piano(HDC dc)
{
	Class class = (Class)objc_getClass("Pianodisplay");
	MeinPianodisplay = (id)class_createInstance(class, 0);
	assert(MeinPianodisplay);
	[MeinPianodisplay init : dc] ;
	[MeinPianodisplay Iteratoren_erzeugen] ;
	return -1;
};

Pianodisplay* DLLIMPORT ermittle_Pianodisplay()
{
	assert(MeinPianodisplay);
	return MeinPianodisplay;
};

int DLLIMPORT neue_Grenzen_fuer_Piano(RECT* r)
{
	assert(MeinPianodisplay);
	[MeinPianodisplay neue_Grenzen : r] ;
	return -1;
};

int DLLIMPORT Piano_zeichnet_Vordergrund()
{
	[MeinPianodisplay zeichne_Vordergrund] ;
	return -1;
};

int DLLIMPORT Piano_zeichnet_Hintergrund()
{
	[MeinPianodisplay zeichne_Hintergrund] ;
	return -1;
};

Geoinfo* DLLIMPORT Pianodisplay_ermittelt_horizontale_Geoinfo()
{
	assert(MeinPianodisplay);
	return[MeinPianodisplay ermittle_horizontale_Geoinfo];
};

Geoinfo* DLLIMPORT Pianodisplay_ermittelt_vertikale_Geoinfo()
{
	assert(MeinPianodisplay);
	return[MeinPianodisplay ermittle_vertikale_Geoinfo];
};

int DLLIMPORT neue_Startspalte_fuer_Pianodisplay(int n)
{
	assert(MeinPianodisplay);
	//printf("Startspalte auf %d\n", n);
	//[MeinPianodisplay setze_Startspalte: n];
	return -1;
};

int DLLIMPORT neue_Startzeile_fuer_Pianodisplay(int n)
{
	assert(MeinPianodisplay);
	//printf("Startspalte auf %d\n", n);
	[MeinPianodisplay setze_Startzeile : n] ;
	return -1;
};

int DLLIMPORT Piano_druckt_einen_Eintrag(ALE* a)
{
	assert(MeinPianodisplay);
	[MeinPianodisplay drucke_Eintrag : a: TRUE] ;
	return -1;
};

int DLLIMPORT tickgetimtes_Display_aktualisieren(Display <TickgetimtesFenster>* d, int Position, int laueft_die_Wiedergabe)
{
	assert(d);
	return[d aktualisieren : Position: laueft_die_Wiedergabe];
};

int DLLIMPORT X_an_Achsenuebersetzer(Display <Achsenuebersetzer>* d, char* String, int* Wert)
{
	assert(d);
	return[d uebersetze_X : String: Wert];
};

int DLLIMPORT Y_an_Achsenuebersetzer(Display <Achsenuebersetzer>* d, char* String, int* Wert)
{
	assert(d);
	return[d uebersetze_Y : String: Wert];
};

int DLLIMPORT Pianodisplay_beginnt_Rec2(int x, int y)
{
	Rec2index = 0;
	Rec2OrigX = x;
	Rec2OrigY = y;
	return -1;
};

int DLLIMPORT Pianodisplay_beendet_Rec2()
{
	Rec2index = 0;;
	return -1;
};

int DLLIMPORT Pianodisplay_fuellt_Rec2_mit_Note(ALE* a)
{
	[MeinPianodisplay Rec2_mit_Note_fuellen : (ALE*)a] ;
	return -1;
};

int DLLIMPORT Pianodisplay_verschiebt_Rec2(int Modus, int x, int y)
{
	[MeinPianodisplay Rec2_verschieben : Modus: x: y] ;
	return -1;
};

int DLLIMPORT Pianodisplay_startet_Linealrahmen(int x, int y)
{
	[MeinPianodisplay Linealrahmen_starten : x: y] ;
	return -1;
};

int DLLIMPORT Pianodisplay_veraendert_Linealrahmen(int x, int y)
{
	[MeinPianodisplay Linealrahmen_veraendern : x: y] ;
	return -1;
};

int DLLIMPORT Pianodisplay_fragt_Linealrahmen_ab(Quadselektor quadsel)
{
	[MeinPianodisplay Linealrahmen_abfragen : quadsel] ;
	return -1;
};

int DLLIMPORT Pianodisplay_horizontal_hineinzoomen()
{
	[MeinPianodisplay horizontal_hineinzoomen] ;
	return -1;
};

int DLLIMPORT Pianodisplay_horizontal_hinauszoomen()
{
	[MeinPianodisplay horizontal_hinauszoomen] ;
	return -1;
};

int DLLIMPORT Pianodisplay_vertikal_hineinzoomen()
{
	[MeinPianodisplay vertikal_hineinzoomen] ;
	return -1;
};

int DLLIMPORT Pianodisplay_vertikal_hinauszoomen()
{
	[MeinPianodisplay vertikal_hinauszoomen] ;
	return -1;
};

*/

