// Spurdisplay.m


/*

#include <windows.h>
#include <wingdi.h>
#include <limits.h>

#include "Spurdisplay.h"
#include "../../C-Includes/Globals.def"
#include "../../Defines/Defines.def"
#include "../../C-Includes/Macros.h"
#include "../../C-Includes/Typen.h"
#include "../../C-Includes/ALE.h"
#include "Spurfenster.h"
#include "../../C/Grafik/Farbwerte.h"
#include "../../C/GUI/Namen.h"
#include "../../C/Grafik/Fonts.h"
#include "../../C/GUI/Werte.h"
#include "Msecleiste.h"
#include "Taktleiste.h"

#include "Iteratoren-Lib.h"
int* ermittle_ALEZeiger(int n);

#undef SPURDISPLAYLOG

extern Sequenzerhandler* DerSequenzerhandler;

Parthandler* DerParthandler = NULL;
int DLLIMPORT setze_Parthandler(Parthandler* m)
{
	DerParthandler = m;
	return -1;
};

Ensemblehandler* DerEnsemblehandler = NULL;
int DLLIMPORT setze_Ensemblehandler(Ensemblehandler* m)
{
	DerEnsemblehandler = m;
	return -1;
};

typedef int (CALLBACK* Befehlscallback) (int, int, int, int, int);
Befehlscallback Spurbefehl;
int DLLIMPORT setze_Spurbefehl(Befehlscallback c) { Spurbefehl = c; return -1; };

extern Spurfenster* DasSpurfenster;

static HMENU Partmenue = 0;
static HMENU Leiermenue = 0;

void MIDIPartmenue_des_Spurfensters_zeigen(HWND Handle_des_Parentfensters, int x, int y)
{
	if (Partmenue) DestroyMenu(Partmenue);
	Partmenue = CreatePopupMenu();
	Leiermenue = CreatePopupMenu();
	AppendMenu(Partmenue, MF_STRING, 0x109, "(Re)name");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_STRING, 0x100, "Load MIDI Array");
	AppendMenu(Partmenue, MF_STRING, 0x101, "Save MIDI Array");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_POPUP, (UINT)Leiermenue, "Repeat ...");
	AppendMenu(Leiermenue, MF_STRING, 0x120, "16 times");
	AppendMenu(Leiermenue, MF_STRING, 0x121, "32 times");
	AppendMenu(Leiermenue, MF_STRING, 0x122, "64 times");
	AppendMenu(Leiermenue, MF_STRING, 0x123, "128 times");
	AppendMenu(Leiermenue, MF_STRING, 0x124, "256 times");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_STRING, 0x102, "Auto-Synthesize");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_STRING, 0x103, "Parameter Freeze");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_STRING, 0x104, "Edit Quantize Settings ...\tCtrl+Shift+Q");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_STRING, 0x105, "Note On Quantize\tQ");
	AppendMenu(Partmenue, MF_STRING, 0x106, "Note Off Quantize");
	AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	AppendMenu(Partmenue, MF_STRING, 0x107, "Freeze Quantize");
	AppendMenu(Partmenue, MF_STRING, 0x108, "Undo Quantize");
	TrackPopupMenu(Partmenue, TPM_LEFTALIGN, x, y, 0, Handle_des_Parentfensters, 0);
};

int DLLIMPORT zeige_Partmenue(HWND Handle_des_Parentfensters, int x, int y)
{
	MIDIPartmenue_des_Spurfensters_zeigen(Handle_des_Parentfensters, x, y);
	return -1;
};

static HMENU Audiopartmenue = 0;

void Audiopartmenue_des_Spurfensters_zeigen(HWND Handle_des_Parentfensters, int x, int y)
{
	if (Audiopartmenue) DestroyMenu(Audiopartmenue);
	Audiopartmenue = CreatePopupMenu();
	// Ainstrumenue = CreatePopupMenu();
	// Beinstrumenue = CreatePopupMenu();
	// VSTiAPopup = CreatePopupMenu();
	// // VSTiBPopup = CreatePopupMenu();
	// AppendMenu(Spurgeneratorenmenue, MF_POPUP, (UINT) Ainstrumenue, "Live Instrument A");
	// AppendMenu(Spurgeneratorenmenue, MF_POPUP, (UINT) Beinstrumenue, "Live Instrument B");
	AppendMenu(Audiopartmenue, MF_POPUP, 0x200, "Import Clip");
	AppendMenu(Audiopartmenue, MF_POPUP, 0x201, "Export Clip");
	// AppendMenu(Ainstrumenue, MF_POPUP, (UINT) VSTiAPopup, "VSTi Plugin");
	// AppendMenu(Partmenue, MF_POPUP, 0x101, "Save MIDI Array");
	// AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	// AppendMenu(Partmenue, MF_POPUP, 0x102, "Synthesize Part");
	// AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	// AppendMenu(Partmenue, MF_POPUP, 0x103, "Part Parameter Freeze");
	// AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	// AppendMenu(Partmenue, MF_POPUP, 0x104, "Edit Quantize Settings ...\tCtrl+Shift+Q");
	// AppendMenu(Partmenue, MF_SEPARATOR, 0, "");
	// AppendMenu(Partmenue, MF_POPUP, 0x105, "Note On Quantize\tQ");
	// AppendMenu(Partmenue, MF_POPUP, 0x106, "Note Off Quantize");
	// AppendMenu(Beinstrumenue, MF_POPUP, (UINT) VSTiBPopup, "VSTi Plugin");
	/ int n = DerMixerhandler->ermittle_Anzahl_VSTPlugins();
	int i;
	for (i = 0; i < n; i++)
	{
		if (DerMixerhandler->VSTPlugin_ist_VSTi(i) && DerMixerhandler->Ausgaenge_des_VSTPlugin(i) == 2)
		{
			const char* c = DerMixerhandler->ermittle_VSTPlugin_Namen(i);
			AppendMenu(VSTiAPopup, MF_STRING, 0x2000 + i, c);
			AppendMenu(VSTiBPopup, MF_STRING, 0x3000 + i, c);
		}
	} /
	TrackPopupMenu(Audiopartmenue, TPM_LEFTALIGN, x, y, 0, Handle_des_Parentfensters, 0);
};

#include "../../C/Dateien/Dateiauswahl.h"
#include "../../C-Includes/Stringfunktionen.h"

void DLLIMPORT Arraydateiname(char* zielchars)
{
	const char* c;
	const char* c2;
	char c3[MAXPATH];
	c2 = erzeuge_Arraysubpfad("Parts");
	c = waehle_Arraydatei(c2);
	snprintf(c3, MAXPATH, "%s", c);
	entferne_Extension(c3);
	snprintf(zielchars, MAXPATH, "%s.sta", c3);
};

void DLLIMPORT Arrayspeicherort(char* zielchars)
{
	const char* c;
	const char* c2;
	char c3[MAXPATH];
	c2 = erzeuge_Arraysubpfad("Parts");
	c = waehle_Arrayspeicherort(c2);
	snprintf(c3, MAXPATH, "%s", c);
	entferne_Extension(c3);
	snprintf(zielchars, MAXPATH, "%s.sta", c3);
};

static float event_hoehenzoom;
static float tempo_hoehenzoom;
static BOOL maus_wurde_bewegt = NO;

@implementation Arrangierfenster : Taktzeitfenster
- (id)init : (HDC)dc
{
	if (!(self = [super init : dc])) return nil;

	[self obj_create : &Fokusrect : "Viereck"] ;

	[self color_create : &EventCol : "SCHWARZ"] ;
	[self color_create : &PartSelCol : "HELLGRUEN"] ;

	//[Text NewColor: ist_Farbe("WEISSNICHTBLAU")];

	Spurhoehe = 68;

	// Tiptext = Luatipp(0, "Spurdisplaytipp");

	return self;
};
-(COLORREF)ermittle_Taktfarbe { return ist_Farbe("MEHRGRUEN"); };
-(COLORREF)ermittle_Schlagfarbe { return ist_Farbe("MEHRGRUEN"); };
-(const char*)ermittle_Textfarbenname { return "WEISSNICHTBLAU"; };
-(void)On_Init
{
	//[super On_Init];
	//[DieTexteingabe Start: self];
};
-(void)planen
{
	//[super planen];
};
-(int)ermittle_Schrittweite // = Samples_pro_Pixel
{
	return Schrittweite;
};
-(void)Controllerlinie: (int*)px : (int*)py : (int)x : (int)y
{
	int mgl = [MeineGrenzen Left];
	int mgt = [MeineGrenzen Top];
	if (*px >= 0 && y >= 0)
	{
		[MeinDC MoveTo : mgl + maximum(0, *px) : mgt + maximum(0, *py)] ;
		[MeinDC LineTo : mgl + maximum(0, x) : mgt + maximum(0, *py)] ;
		[MeinDC LineTo : mgl + maximum(0, x) : mgt + maximum(0, y)] ;
	}
	else if (*py >= 0)
	{
		[MeinDC MoveTo : mgl + maximum(0, *px) : mgt + maximum(0, *py)] ;
		[MeinDC LineTo : mgl + maximum(0, x) : mgt + maximum(0, *py)] ;
	}
	*px = x; *py = y;
};
-(COLORREF)Eintragsfarbe_nach_Namen_waehlen: (ALE*)a : (const char*)farbname
{
	COLORREF c = ist_Farbe(farbname);
	if (ermittle_ALE_Spiegelstatus(a)) { c = Eingrauung(c); }
	return c;
};
-(COLORREF)Eintragsfarbe_waehlen: (ALE*)a : (COLORREF)c
{
	if (ermittle_ALE_Spiegelstatus(a)) { c = Eingrauung(c); }
	return c;
};
-(void)drucke_Eintrag: (ALE*)a : (int)y0
{
	int Zeit = a->_zeit;//ermittle_ALE_Zeit(a);
	int Laenge = a->_auxLW & 0x7FFF;//ermittle_ALE_Laenge(a);
	int val1 = a->__val1 & 0x7F;
	int val2 = a->__val2 & 0x7F;
	// //long Botschaft = a->Botschaft & 0xFFFFFF;
	///BOOL selektiert = (a->__val1 & 0x80); 
	// int Zeit = ermittle_ALE_Zeit(a);
	// int Laenge = ermittle_ALE_Laenge(a);
	// int Info = ermittle_ALE_Info(a);
	// DecodierteBotschaft d;
	// decodiere_Botschaft(a->_botschaft, &d);
	// //long Botschaft = a->Botschaft & 0xFFFFFF;
	//int Info = a->Aux & 0x7FFF;
	// 
	int x1 = maxmin(0, [MeineGrenzen Width] - 1, [self Tick_zu_Pixel : Zeit]);
	// 
		// // int Val1 = (Botschaft & 0x7F00) >> 8;
		// // int Val2 = (Botschaft & 0x7F0000) >> 16;
		// 

	int mgl = [MeineGrenzen Left];
	int mgt = [MeineGrenzen Top];

	//printf("<%d %x>", Zeit, a->_status);
	int y1;
	switch (a->_status)
	{
	case 0x51:
		[EventCol NewColor : [self Eintragsfarbe_nach_Namen_waehlen : a: "WEISSROT"] ] ;
		[MeinDC LineColor : EventCol] ;
		//printf("tempo = %f\n", (float) a->_aux / 1000.0f);
		y1 = maximum(0, y0 + (int)(tempo_hoehenzoom * (260.0f - (((float)a->_aux / 1000.0f)))));
		[self Controllerlinie : &ControllerverfolgungX[129] : &ControllerverfolgungY[129] : x1 : y1] ;
		break;
	case 0x90 ... 0x9F:
		[EventCol NewColor : [self Eintragsfarbe_nach_Namen_waehlen : a: "ORANGE"] ] ;
		[MeinDC LineColor : EventCol] ;
		int t2 = [self Tick_zu_Pixel : Zeit + Laenge];
		int x2 = maxmin(0, [MeineGrenzen Width] - 1, t2);
		//if (t2 != x2) printf("cut(%d, %d->%d) ", x1, t2, x2);
		int y = y0 + (int)(event_hoehenzoom * (127 - val1));
		if (x1 < x2)
		{
			[MeinDC MoveTo : mgl + x1 : mgt + y] ;
			[MeinDC LineTo : mgl + x2 : mgt + y] ;
		}
		else
		{
			//printf("%d %d! ", x1, x2);
		}
		break;
	case 0xB0 ... 0xBF:
		[EventCol NewColor : [self Eintragsfarbe_waehlen : a: Controllerfarbe(val1)] ] ;
		[MeinDC LineColor : EventCol] ;
		y1 = y0 + (int)(event_hoehenzoom * (127 - val2));
		[self Controllerlinie : &ControllerverfolgungX[val1] : &ControllerverfolgungY[val1] : x1 : y1] ;
		break;

	case 0xD0:
		[EventCol NewColor : [self Eintragsfarbe_waehlen : a: Statusfarbe(0xD0)] ] ;
		[MeinDC LineColor : EventCol] ;
		y1 = y0 + (int)(event_hoehenzoom * (127 - val1));
		[self Controllerlinie : &ControllerverfolgungX[130] : &ControllerverfolgungY[130] : x1 : y1] ;
		break;

	case 0xE0:
		[EventCol NewColor : [self Eintragsfarbe_waehlen : a: Statusfarbe(0xE0)] ] ;
		[MeinDC LineColor : EventCol] ;
		y1 = y0 + (int)(event_hoehenzoom * (127 - val2));
		[self Controllerlinie : &ControllerverfolgungX[128] : &ControllerverfolgungY[128] : x1 : y1] ;
		break;
	};
};
// - (void) zeichne_Taktstrich: (int) x
	// {
		// assert([Fensterviereck Top] >= 0);
		// assert([Fensterviereck Bottom] >= 0);
		// int y1 = [Fensterviereck Top];
		// int y2 = [Fensterviereck Bottom];
		// [MeinDC LineColor: Taktfarbe];
		// [MeinDC MoveTo: x: y1];
		// [MeinDC LineTo: x: y2];
	// };
// - (void) zeichne_Schlagstrich: (int) x
	// {
		// assert([Fensterviereck Top] >= 0);
		// assert([Fensterviereck Bottom] >= 0);
		// int y1 = [Fensterviereck Top];
		// int y2 = [Fensterviereck Bottom];
		// [MeinDC LineColor: Schlagfarbe];
		// [MeinDC MoveTo: x: y1];
		// [MeinDC LineTo: x: y2];
	// };
-(void)setze_Spurhoehe: (int)x
{
	Spurhoehe = x;
};
-(int)ermittle_Startzeile
{
	return Startzeile;
};
-(void)setze_Startzeile: (int)y
{
	//[super setze_Startzeile: y];
	Startzeile = y;
};
-(int)ermittle_Zeilenanzahl
{
	Zeilenanzahl = maximum(1, [MeineGrenzen Height] / Spurhoehe);
	return Zeilenanzahl;
};
-(int)ermittle_Gesamtzeilen
{
	Gesamtzeilen = DerParthandler->Spuranzahl();
	return Gesamtzeilen;
};
-(void)zeichne_Hintergrund
{
	assert([MeineGrenzen Width] > 1);
	// Spurfenster* p = (Spurfenster*) Parent;
	[MeinDC FillRect : [MeineGrenzen GetRect] : [Hintergrund Brush] ] ;
	[MeinDC FrameRect : [MeineGrenzen GetRect] : [Linien Brush] ] ;
	[MeinDC SetTextColor : [Text Color] ] ;
	[MeinDC SelectObject : NormalerFont()] ;
	// 
	int i;
	int a1 = [self ermittle_Zeilenanzahl];
	int a2 = [self ermittle_Gesamtzeilen];
	int a3 = Startzeile;

	int mgl = [MeineGrenzen Left];
	int mgt = [MeineGrenzen Top];

	for (i = 0; i <= a1; i++)
	{
		int j = i + a3;
		if (j >= a2) break;
		RECT r0 = { mgl + 1, mgt + i * Spurhoehe + 1,[MeineGrenzen Right] - 1, mgt + (i + 1) * Spurhoehe - 1 };
		gfillv([MeinDC GetHandle], &r0, 0x4000, 0x1000, 0x5000, 0x8654, 0x0124, 0x4879);

#ifdef SPURDISPLAYLOG
		printf("Spurdisplay: zeichne Parts fuer Spur # %d... \n", j);
#endif

		void* EifPart = DerParthandler->erster_Part(j);
		///int pn = 0;
		do
		{
			if (!EifPart) break;
			int Partstoppzeit, Partstartzeit;
			DerParthandler->Partgrenzen(EifPart, &Partstartzeit, &Partstoppzeit);
			assert(Partstartzeit >= 0);
			assert(Partstartzeit < Partstoppzeit);
			X_Start = maxmin(0, [MeineGrenzen Width] - 1, [self Tick_zu_Pixel : Partstartzeit]);
			X_Ende = maxmin(0, [MeineGrenzen Width] - 1, [self Tick_zu_Pixel : Partstoppzeit]);
			if (X_Start < X_Ende)
			{
				double Partstart_in_Msec = [self Tick_zu_Msec : Partstartzeit];
				double Partstopp_in_Msec = [self Tick_zu_Msec : Partstoppzeit];
				double Partlaenge_in_Msec = Partstopp_in_Msec - Partstart_in_Msec;
				long long Partlaenge_in_Frames = [self Msec_zu_Frame : Partlaenge_in_Msec];
				int Partlaenge_in_Pixel = X_Ende - X_Start;
				assert(Partlaenge_in_Pixel > 0);
				int Frames_pro_Pixel = (int)(Partlaenge_in_Frames / Partlaenge_in_Pixel);
				Schrittweite = Frames_pro_Pixel;

				RECT r = { mgl + X_Start + 1, mgt + i * Spurhoehe + 1, mgl + X_Ende - 1, mgt + (i + 1) * Spurhoehe - 1 };
				assert(r.top < r.bottom);
				if (r.right > r.left)
				{
					int link = DerParthandler->ermittle_Audiolink(EifPart);
					// printf("Audiolink (EifPart) = %d\n", link);
					if (link >= 0)
					{
						COLORREF cr1, cr2;
						if (DerParthandler->ist_Part_selektiert(EifPart))
						{
							cr1 = Farbverbindung(RGB(0xFF0, 0x00, 0x10), 0x1F1F1F, 0.5f);
							cr2 = Farbverbindung(RGB(0xBF, 0xAF, 0x18), 0x1F1F1F, 0.5f);
						}
						else
						{
							cr1 = Farbverbindung(RGB(0x20, 0x10, 0x40), 0x1F1F1F, 0.5f);
							cr2 = Farbverbindung(RGB(0x00, 0x00, 0x28), 0x1F1F1F, 0.5f);
						}
						if (DerParthandler->ist_Part_ein_Spiegel(EifPart))
						{
							cr1 = Eingrauung(cr1);
							cr2 = Eingrauung(cr2);
						}
						gfillh8([MeinDC GetHandle], &r, cr1, cr2);
						// // [MeinDC FillRect: &r: [Hintergrund Brush]];
						// // [ Spurfensterlog ] [IF] cr ." zeichne Audiodarstellung ..." [THEN]

						LLo2I relativer_Startframe;
						relativer_Startframe.ll = maximum(0LL, [self ermittle_Startframe] - [self Msec_zu_Frame : Partstart_in_Msec]);
						Sampleauslesung* sal = (Sampleauslesung*)Spurbefehl(
							link,
							relativer_Startframe.i[0],
							relativer_Startframe.i[1],
							0,
							SPURBEFEHL_SAMPLELESUNG);
						/// assert, dass link == fokusaudio !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
						DATAHANDLE Fokusaudio;
						Spurbefehl((int)&Fokusaudio, 0, 0, 0, FOKUSAUDIO_HOLEN);
						[self setze_Audiodatenobjekt : Fokusaudio] ;
						// Audiodatenobjekt = ermittle_Audioclip(ermittle_Audiolink(EifPart));
						if (sal)
						{
							printf("sal->buf: %p\n", sal->buf);
							printf("sal->num: %x\n", sal->num);
							printf("sal->buf[0]: %d\n", sal->buf[0]);

							Y_Mitte = i * Spurhoehe + (Spurhoehe / 2);
							VZoom = (float)(Spurhoehe / 2) / (float)SHRT_MAX;
							// #ifdef SPURDISPLAYLOG
							// printf("Spurdisplay: drucke Kombisamples ... \n");
							// #endif
							//int Starttick = [self Pixel_zu_Tick: 0];

							X_Ende -= 4;
							[self drucke_Samples : sal->buf : sal->num : mgl : mgt] ;
							X_Ende += 4;
						}
					}
					else
					{
						COLORREF cr1, cr2;
						if (DerParthandler->ist_Part_selektiert(EifPart))
						{
							cr1 = Farbverbindung(RGB(0xFF0, 0x00, 0x10), 0x7F7F7F, 0.5f);
							cr2 = Farbverbindung(RGB(0xBF, 0xAF, 0x18), 0x7F7F7F, 0.5f);
						}
						else
						{
							cr1 = Farbverbindung(RGB(0x40, 0x60, 0xA0), 0x7F7F7F, 0.5f);
							cr2 = Farbverbindung(RGB(0x00, 0x48, 0x81), 0x7F7F7F, 0.5f);
						}
						if (DerParthandler->ist_Part_ein_Spiegel(EifPart))
						{
							cr1 = Eingrauung(cr1);
							cr2 = Eingrauung(cr2);
						}
						gfillh8([MeinDC GetHandle], &r, cr1, cr2);
					}
					ColorObject* co = DerParthandler->ist_Part_fokussiert(EifPart) ? PartSelCol : Linien;
					[MeinDC FrameRect : &r : [co Brush] ] ;
					RECT rx2 = { r.left + 2, r.top + 2, r.right - 2, r.bottom - 2 };
					if (co == PartSelCol)[MeinDC FrameRect : &rx2 : [co Brush] ];

					const char* ccc = DerParthandler->ermittle_Partnamen(EifPart);
					RECT r2 = { mgl + X_Start + 5, mgt + i * Spurhoehe + 5, mgl + X_Ende - 5, mgt + (i + 1) * Spurhoehe - 5 };
					if (strlen(ccc) && r2.right > r2.left && r2.bottom > r2.top)[MeinDC DrawText : ccc: &r2 : DT_SINGLELINE];
				}
			}
			if (EifPart) EifPart = DerParthandler->naechster_Part(EifPart, j);
		} while (EifPart);
	}
	// 
		// #ifdef SPURDISPLAYLOG
		// printf("Spurdisplay: zeichne Noten und Controller ... \n");
		// #endif
		// generiere_ALE(0);
	event_hoehenzoom = (Spurhoehe - 8) / 128.0f;
	tempo_hoehenzoom = (Spurhoehe - 8) / 260.0f;
	// // [ Spurfensterlog ] [IF] cr ." zeichne Events ..." [THEN]
	for (i = a3; i < a2; i++)
	{
		if (!ermittle_ALEZeiger(i)) continue;// generiere_ALE(i);

#ifdef SPURDISPLAYLOG
		printf("Spurdisplay: zeichne Events fuer Spur # %d... \n", i);
#endif

		// //printf("drucke Zeile %d (%d-%d)\n", i, [p Startzeile], [p Endzeile]);
		if (i >= a3 + a1) break;
		int j;
		for (j = 0; j < 132; j++)
		{
			ControllerverfolgungX[j] = ControllerverfolgungY[j] = -1;
		}
		[EventCol NewColor : ist_Farbe("GRAU")];
		[MeinDC LineColor : EventCol] ;
		int y0 = (i - a3) * Spurhoehe;
		assert(y0 >= 0);
		[MeinDC MoveTo : mgl + 0 : mgt + y0] ;
		[MeinDC LineTo : mgl + [MeineGrenzen Width] : mgt + y0] ;

		// // Startzeile i + dup ermittle_Zeilen_gesamt: MeineSpurliste >= IF drop LEAVE THEN
#ifdef SPURDISPLAYLOG
		printf("Iterator fuer %d ... \n", i);
#endif	
		void* Iterator = neue_MIDIIteration(i);
		setze_MIDISuchbereich(Iterator, [self Pixel_zu_Tick : 0], [self Pixel_zu_Tick : [MeineGrenzen Width] ]);
		ALE* a = MIDIIteration_erster_Eintrag(Iterator);
		while (a)
		{
			[self drucke_Eintrag : a: (i - Startzeile) * Spurhoehe + 4] ;
			a = MIDIIteration_naechster_Eintrag(Iterator);
		}
		MIDIIteration_beendet(Iterator);
	}
	// // left: Datenkasten top: Datenkasten right: Datenkasten bottom: Datenkasten Brush: GRAY FrameRect: MeinDC
	// #ifdef SPURDISPLAYLOG
	// printf("Spurdisplay: zeichne Taktstriche ... \n");
	// #endif
	// [p zeichne_Taktstriche];
	// [self Paint];
};
// - (void) setze_Positionstick: (int) t
	// {
		// Spurfenster* p = (Spurfenster*) Parent;
		// [p setze_Positionstick: t];
	// };
// - (void) loesche_Positionsmarkierung
	// {
		// Spurfenster* p = (Spurfenster*) Parent;
		// [p loesche_Positionsmarkierung];
	// };
// - (void) verschiebe_Starttick: (int) t
	// {
		// Spurfenster* p = (Spurfenster*) Parent;
		// [p verschiebe_Starttick: t];
	// };
-(void)horizontal_hineinzoomen
{
	TicksProPixel = maximum(2, TicksProPixel / 2);
	[self planen] ;
	///[self zeichnen];
};
-(void)horizontal_hinauszoomen
{
	TicksProPixel = minimum(100, TicksProPixel * 2);
	[self planen] ;
	///[self zeichnen];
};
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
// - (long long) quantisiere_Frameposition: (long long) ll 
	// {
		// Spurfenster* p = (Spurfenster*) Parent;
		// int qt = quantisiere(Schnappwert([p Snap]), [self Msec_zu_Tick: [self Frame_zu_Msec: ll]]);
		// return [self Msec_zu_Frame: [self Tick_zu_Msec: qt]];
	// };
-(long long)ermittle_Lokatorstart { return[self Msec_zu_Frame : [self Tick_zu_Msec : DerSequenzerhandler->ermittle_linken_Lokator()] ]; };
-(long long)ermittle_Lokatorstopp { return[self Msec_zu_Frame : [self Tick_zu_Msec : DerSequenzerhandler->ermittle_rechten_Lokator()] ]; };
-(int)quantisiere_Tickposition: (int)t
{
	int s = [DasSpurfenster Snap];
	if (s == 0) return[super quantisiere_Tickposition : t];
	Taktiteration_auf_Tick(Taktiterator, t);
	int at = aktuelle_Taktzeit(Taktiterator);
	int diff = t - at;
	diff = quantisiere(Schnappwert(s), diff);
	return at + diff;
};
-(void)Frameposition_versetzen: (long long)s
{
#ifdef SPURDISPLAYLOG
	printf("<Spurdisplay> Frameposition versetzen ...\n");
#endif
	DerSequenzerhandler->Sequenzer_versetzen([self Frame_zu_Tick : s]);
#ifdef SPURDISPLAYLOG
	printf("<Spurdisplay> Frameposition versetzt ...\n");
#endif
};
-(int)Mausspur: (int)y
{
	// Spurfenster* p = (Spurfenster*) Parent;
	return Startzeile + y / Spurhoehe;
};
// // :M von_Audioclip_trennen: ( -- )
	// // mousex Pixel_zu_Tick: self Mausspur call ermittle_Part call loesche_Audiolink drop
	// // zeichnen: self
// // ;M
// - (void) mit_Audioclip_verknuepfen: (int) n
	// { 
		// // Vorsicht! Nicht im Audiodirektbetrieb rufen !
		// if (n >= 0)
		// {
			// int s = [self Mausspur];
			// void* ac = ermittle_Audioclip(n);
			// if (ac)
			// {
				// in_Wiedergabeliste_kopieren(ac, s);
				// setze_Audiolink(ermittle_Part(s, [self Pixel_zu_Tick: letzte_Mausposition.x]), n);
				// alle_Sequenzerfenster_neuzeichnen(1);
			// }
		// }
		// [self zeichnen];
	// };
// - (void) von_Audioclip_trennen 
	// { 
		// // Vorsicht! Nicht im Audiodirektbetrieb rufen !
		// int s = [self Mausspur];
		// void* v = loesche_Audiolink(ermittle_Part(s, [self Pixel_zu_Tick: letzte_Mausposition.x])); 
		// if (v)
		// {
			// Clipwiedergabe_deaktivieren();
			// entferne_aus_Wiedergabeliste(v, s);
			// Sequenzer_aktualisieren_und_neustarten();
			// Clipwiedergabe_reaktivieren();
			// alle_Sequenzerfenster_neuzeichnen(1);
		// }
		// [self zeichnen];
	// };

// - (int) ermittle_Klickspur { return Klickspur; };
// - (int) ermittle_Partbeginn { return Partbeginn; };
-(void*)Part_ermitteln: (int)x
{
	Partbeginn = Partende = 0;
	Klickzeit = [self Pixel_zu_Tick : x];
	Klickspur = Spurbefehl(0, 0, 0, 0, SPURBEFEHL_SELEKTIERTE_SPUR);
	void* EifPart = DerParthandler->erster_Part(Klickspur);
	while (EifPart)
	{
		DerParthandler->Partgrenzen(EifPart, &Partbeginn, &Partende);
		if (Klickzeit >= Partbeginn && Klickzeit < Partende) break;
		Partbeginn = Partende = 0;
		EifPart = DerParthandler->naechster_Part(EifPart, Klickspur);
	}
	return EifPart;
};
-(void)OnLeftDown: (HWND)hWnd : (POINT*)letzte_Mausposition
{
#ifdef NOTENDISPLAYLOG
	printf("LEFT DOWN ...\n");
#endif	
	assert(Spurbefehl);
	int Mausmodus = Spurbefehl(0, 0, 0, 0, SPURBEFEHL_ERMITTLE_MAUSMODUS);
	///printf("LEFT DOWN ..%d.\n", Mausmodus);
	[Fokusrect EraseRect] ;
	maus_wurde_bewegt = NO;

	void* EifPart = [self Part_ermitteln : letzte_Mausposition->x];
	if (Partbeginn || Partende)
	{
		Partzug = NO;
		Partlaenge = [self Tick_zu_Pixel : Partende - Partbeginn];
		Zugstoppzeit = Partende;
		switch (Mausmodus)
		{
			// case PMAUSMOD: 
			// Undostufe_anlegen("Split Part");
			// aendere_aktuelle_Spur(Klickspur);
			// alle_Parts_deselektieren();
			// LinealX = [self Pixel_zu_Tick: letzte_Mausposition.x];
			// LinealX = quantisiere(Schnappwert([p Snap]), LinealX);
			// lokal_zerschneiden(Klickspur, LinealX);
			// alle_Sequenzerfenster_neuzeichnen(1);
			// break;
			// case SMAUSMOD: Selektklick = YES; break;
		case MAUSMODUS_DUP:
			Partzug = YES; duplizieren = YES; vereinen = NO;
			Klickzeit = Partbeginn;
			break;
		case MAUSMODUS_SHIFT:
			Partzug = YES; duplizieren = NO; vereinen = NO;
			Klickzeit = Partbeginn;
			break;
		case MAUSMODUS_VEREINEN:
			Partzug = YES; duplizieren = NO; vereinen = YES;
			Klickzeit = Partbeginn;
			break;
		case MAUSMODUS_ZIEHEN:
			Laengenzug = YES;
			duplizieren = NO;
			break;
		case MAUSMODUS_WIEDERHOLEN:
			Laengenzug = YES;
			duplizieren = YES;
			break;
		case MAUSMODUS_ZEICHNEN:
			Spurbefehl([self Pixel_zu_Tick : letzte_Mausposition->x], 0, 0, 0, SPURBEFEHL_PART_FOKUSSIEREN);
			Zeichenmodus = YES;
			break;
		case MAUSMODUS_LOESCHEN:
			Loeschmodus = YES;
			break;
		}
	}
	else
	{
		if (Mausmodus != MAUSMODUS_ZEICHNEN) Spurbefehl(0, 0, 0, 0, SPURBEFEHL_ALLE_PARTS_DESELEKTIEREN);
		else Spurbefehl(0, 0, Klickzeit, Klickspur, SPURBEFEHL_PART_ERZEUGEN);
		// alle_Parts_deselektieren();
		// [self zeichnen];
	}
	if (EifPart && Partzug)
	{
		LinealX = letzte_Mausposition->x;
		LinealY = letzte_Mausposition->y;
		// Part_selektieren(EifPart);
		// [self zeichnen];
	}
	else if (Zeichenmodus || Loeschmodus)
	{
		LinealX = letzte_Mausposition->x;
		LinealY = letzte_Mausposition->y;
		LinealStartzeit = LinealStoppzeit = 0;
		// // Klickspur Startzeile - Spurhöhe * to dy
		// // mousey dy - 0max Spurhöhe 1- min dup to LinealStartwert to LinealStoppwert
	}
	// // false to wurde_bewegt
};
-(void)OnLeftUp: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	// Spurfenster* p = (Spurfenster*) Parent;
	if (Selektklick)
	{
		// Part_umschalten(ermittle_Part(Klickspur, Klickzeit));
		// [self zeichnen];
	}
	else if (Laengenzug)
	{
		int z = [self Pixel_zu_Tick : letzte_Mausposition->x];
		Zugstoppzeit = z;
		if (!duplizieren)
		{
			DerEnsemblehandler->Undostufe_anlegen("Size Part");
			// z = quantisiere(Schnappwert([p Snap]), z);
			// aendere_aktuelle_Spur(Klickspur);
			// assert(z >= 0);
			// neue_Partlaenge(Klickspur, Klickzeit, z);
			Spurbefehl(0, Klickspur, Klickzeit, Zugstoppzeit, SPURBEFEHL_PART_VERLAENGERN);
		}
		else
		{
			DerEnsemblehandler->Undostufe_anlegen("Repeat Part");
			// int q = Schnappwert([p Snap]);
			// int z = Zugstoppzeit;
			// z = quantisiere(q, z);
			// aendere_aktuelle_Spur(Klickspur);
			// assert(z >= 0);
			// Part_wiederholen(Klickspur, Klickzeit, z, q);
			Spurbefehl(0, Klickspur, Klickzeit, Zugstoppzeit, SPURBEFEHL_PART_WIEDERHOLEN);
		}
	}
	else if (Partzug)
	{
		if (maus_wurde_bewegt)
		{
			int Zielzeit = [self Pixel_zu_Tick : letzte_Mausposition->x];
			// z = quantisiere(Schnappwert([p Snap]), z);
			int tdiff = Klickzeit - Zielzeit;
			int Zielspur = [self Mausspur : letzte_Mausposition->y];
			int sdiff = Klickspur - Zielspur;

			if (vereinen)
			{
				Spurbefehl(Klickspur, Klickzeit, Zielspur, Zielzeit, SPURBEFEHL_PARTS_VEREINEN);
			}
			else
			{
				if (duplizieren)
				{
					// Undostufe_anlegen("Duplicate Parts");
					Spurbefehl(0, 0, sdiff, tdiff, SPURBEFEHL_PARTS_DUPLIZIEREN);
				}
				else
				{
					// Undostufe_anlegen("Shift Parts");
					Spurbefehl(0, 0, sdiff, tdiff, SPURBEFEHL_PARTS_VERSCHIEBEN);
				}
			}
			// alle_Parts_deselektieren();
		}
		// alle_Sequenzerfenster_neuzeichnen(1);
		// [self zeichnen];
	}
	else if (Zeichenmodus)
	{
		int w1 = maxmin(0, 127, (127.0f * (1.0f - ((float)LinealStartwert / (float)(Spurhoehe - 1)))));
		int w2 = maxmin(0, 127, (127.0f * (1.0f - ((float)LinealStoppwert / (float)(Spurhoehe - 1)))));
		if (LinealStartzeit < LinealStoppzeit)
		{
			Spurbefehl(LinealStartzeit, LinealStoppzeit, w1, w2, SPURBEFEHL_EREIGNISSE_ZEICHNEN);

			// switch ([p Zeichenevent])
			// {
				// case 0:
				// Undostufe_anlegen("Draw Tempo");
				// Tempolinie(Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 1: 
				// Undostufe_anlegen("Draw Pitch Bend");
				// Pitchbendlinie(Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 2: 
				// Undostufe_anlegen("Draw Channel Pressure");
				// Chanpresslinie(Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 3: 
				// Undostufe_anlegen("Draw Modulation");
				// Controllerlinie(1, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 4: 
				// Undostufe_anlegen("Draw Volume");
				// Controllerlinie(7, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 5: 
				// Undostufe_anlegen("Draw Panorama");
				// Controllerlinie(10, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 6: 
				// Undostufe_anlegen("Draw X-Controller");
				// Controllerlinie(44, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 7: 
				// Undostufe_anlegen("Draw Y-Controller");
				// Controllerlinie(45, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2); 
				// break;
				// case 8: 
				// Undostufe_anlegen("Draw Z-Controller");
				// Controllerlinie(46, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2);  break;
				// case 9: 
				// Undostufe_anlegen("Draw Balance");
				// Controllerlinie(8, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2);  break;
				// case 10: 
				// Undostufe_anlegen("Draw Expression");
				// Controllerlinie(11, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2);  break;
				// default: Controllerlinie(1, Klickspur, LinealStartzeit, LinealStoppzeit, Schnappwert([p Snap]), w1, w2);
		// // swap Klickspur
		// // Ereignis
		// // CASE
		// // eTempo 		OF call Tempolinie drop ENDOF
		// // eModulation OF 1  call Controllerlinie drop ENDOF
		// // eVolume 	OF 7  call Controllerlinie drop ENDOF
		// // eBalance 	OF 8  call Controllerlinie drop ENDOF
		// // ePan 		OF 10 call Controllerlinie drop ENDOF
		// // eExpression OF 11 call Controllerlinie drop ENDOF
			// }
			// alle_Sequenzerfenster_neuzeichnen(1);
		}
		// // ELSE
			// // 2drop 3drop
			// // zeichnen: self
		// // THEN
	}
	else if (Loeschmodus)
	{
		DerEnsemblehandler->Undostufe_anlegen("Delete Parts");
		Spurbefehl(0, 0, 0, 0, SPURBEFEHL_PARTS_LOESCHEN);

		// if (LinealStartzeit < LinealStoppzeit)
		// {				
			// switch ([p Zeichenevent])
			// {
				// case 0: 
				// Undostufe_anlegen("Erase Tempo");
				// Tempoloeschung(Klickspur, LinealStartzeit, LinealStoppzeit); break;
				// case 1: 
				// Undostufe_anlegen("Erase Pitch Bend");
				// Pitchbendloeschung(Klickspur, LinealStartzeit, LinealStoppzeit); break;
				// case 2: 
				// Undostufe_anlegen("Erase Channel Pressure");
				// Chanpressloeschung(Klickspur, LinealStartzeit, LinealStoppzeit); break;
				// case 3: 
				// Undostufe_anlegen("Erase Modulation");
				// Controllerloeschung(1, Klickspur, LinealStartzeit, LinealStoppzeit); break; 
				// case 4: 
				// Undostufe_anlegen("Erase Volume");
				// Controllerloeschung(7, Klickspur, LinealStartzeit, LinealStoppzeit); break;
				// case 5: 
				// Undostufe_anlegen("Erase Panorama");
				// Controllerloeschung(10, Klickspur, LinealStartzeit, LinealStoppzeit); break; 
				// case 6: 
				// Undostufe_anlegen("Erase X-Controller");
				// Controllerloeschung(44, Klickspur, LinealStartzeit, LinealStoppzeit); 
				// break; 
				// case 7: 
				// Undostufe_anlegen("Erase Y-Controller");
				// Controllerloeschung(45, Klickspur, LinealStartzeit, LinealStoppzeit); 
				// break; 
				// case 8: 
				// Undostufe_anlegen("Erase Z-Controller");
				// Controllerloeschung(46, Klickspur, LinealStartzeit, LinealStoppzeit); break; 
				// case 9: 
				// Undostufe_anlegen("Erase Balance");
				// Controllerloeschung(8, Klickspur, LinealStartzeit, LinealStoppzeit); break; 
				// case 10: 
				// Undostufe_anlegen("Erase Expression");
				// Controllerloeschung(11, Klickspur, LinealStartzeit, LinealStoppzeit); break; 
				// default: Controllerloeschung(1, Klickspur, LinealStartzeit, LinealStoppzeit); break; 
		// // swap Klickspur
		// // Ereignis
		// // CASE
		// // eTempo 		OF call Tempoloeschung drop ENDOF
		// // eModulation OF 1  call Controllerloeschung drop ENDOF
		// // eVolume 	OF 7  call Controllerloeschung drop ENDOF
		// // eBalance 	OF 8  call Controllerloeschung drop ENDOF
		// // ePan 		OF 10 call Controllerloeschung drop ENDOF
		// // eExpression OF 11 call Controllerloeschung drop ENDOF
			// }
			// alle_Sequenzerfenster_neuzeichnen(1);
		// }
		// // 2drop
		// // zeichnen: self
	// // THEN
	}
	Laengenzug = NO;
	Partzug = NO;
	// Selektklick = NO;
	Zeichenmodus = NO;
	Loeschmodus = NO;
	// // false to wurde_bewegt
};
-(void)OnMove: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	// Spurfenster* p = (Spurfenster*) Parent;
	// 
	//if (maus_wurde_bewegt || / Mausdifferenz.w > 5 || Mausdifferenz.h > 5 /)
	{
		maus_wurde_bewegt = YES;
		if (Partzug)
		{
			if ([Fokusrect Height] > 0)
			{
				DrawFocusRect([MeinDC GetHandle], [Fokusrect GetRect]);
			}
			int sx1 = [MeineGrenzen Left] + letzte_Mausposition->x;
			int sy1 = [MeineGrenzen Top] + letzte_Mausposition->y;
			int sx2 = sx1 + Partlaenge;
			int sy2 = sy1 + Spurhoehe;
			[Fokusrect SetRect : sx1: sy1: sx2: sy2] ;
			DrawFocusRect([MeinDC GetHandle], [Fokusrect GetRect]);
			// [self Paint];
		}
		else if (Laengenzug)
		{
			if ([Fokusrect Height] > 0)
			{
				DrawFocusRect([MeinDC GetHandle], [Fokusrect GetRect]);
			}
			int sx1 = [MeineGrenzen Left] + [self Tick_zu_Pixel : maximum(0, Partbeginn)];
			int sy1 = [MeineGrenzen Top] + Spurhoehe * (Klickspur - Startzeile);
			int sx2 = maximum(sx1 + 2, [MeineGrenzen Left] + letzte_Mausposition->x);
			//Zugstoppzeit = [self Pixel_zu_Tick: sx2];
			// //printf("neue Zugstoppzeit = %d (aus %d--%d [%d])\n", Zugstoppzeit, sx1, sx2, Partbeginn);
			[Fokusrect SetRect : sx1: sy1: sx2: sy1 + Spurhoehe] ;
			DrawFocusRect([MeinDC GetHandle], [Fokusrect GetRect]);
		}
		if (Zeichenmodus && [self Mausspur : letzte_Mausposition->y] == Klickspur)
		{
			int mx = letzte_Mausposition->x;
			int dy = Spurhoehe * (Klickspur - Startzeile);
			int my = dy + maxmin(0, Spurhoehe - 1, letzte_Mausposition->y - dy);
			int sx1, sy1, sx2, sy2;
			if (mx < LinealX)
			{
				sx1 = mx; sy1 = my; sx2 = LinealX; sy2 = LinealY;
			}
			else
			{
				sx1 = LinealX; sy1 = LinealY; sx2 = mx; sy2 = my;
			}
			LinealStartzeit = [self Pixel_zu_Tick : maximum(0, sx1)];// sx1 0max Pixel_zu_Tick: self Auflösung tick->quanttick to LinealStartzeit
			LinealStoppzeit = [self Pixel_zu_Tick : maximum(0, sx2)];// sx2 0max Pixel_zu_Tick: self Auflösung tick->quanttick to LinealStoppzeit
			LinealStartwert = sy1 - dy;
			LinealStoppwert = sy2 - dy;
			LinealStartzeit = maximum(LinealStartzeit, Partbeginn);
			LinealStoppzeit = minimum(LinealStoppzeit, Partende);
			if (LinealStartzeit < LinealStoppzeit)
			{
				[MeinDC SetROP : R2_XORPEN] ;
				[EventCol NewColor : ist_Farbe("KAUMHELLGRAU")] ;
				[MeinDC LineColor : EventCol] ;
				// // LTCYAN PenColor: MeinDC
				if ([Fokusrect Width])
				{
					[MeinDC MoveTo : [Fokusrect Left] : [Fokusrect Top] ] ;
					[MeinDC LineTo : [Fokusrect Right] : [Fokusrect Bottom] ] ;
					// // left: Fokusrect 10 - top: Fokusrect 10 - over 20 + over 20 +
					// // 2over 2dup Arc: MeinDC
					// // right: Fokusrect 10 - bottom: Fokusrect 10 - over 20 + over 20 +
					// // 2over 2dup Arc: MeinDC
				}
				[Fokusrect SetRect : [MeineGrenzen Left] + sx1 : [MeineGrenzen Top] + sy1 : [MeineGrenzen Left] + sx2 : [MeineGrenzen Top] + sy2];
				[MeinDC MoveTo : [Fokusrect Left] : [Fokusrect Top] ] ;
				[MeinDC LineTo : [Fokusrect Right] : [Fokusrect Bottom] ] ;
				// // left: Fokusrect 10 - top: Fokusrect 10 - over 20 + over 20 +
				// // 2over 2dup Arc: MeinDC
				// // right: Fokusrect 10 - bottom: Fokusrect 10 - over 20 + over 20 +
				// // 2over 2dup Arc: MeinDC
				[MeinDC SetROP : R2_COPYPEN];
				// [self Paint];
			}
		}
		// else if (Loeschmodus && [self Mausspur] == Klickspur)
		// {
			// int sx1, sx2;
			// if (letzte_Mausposition.x < LinealX) 
			// {
				// sx1 = letzte_Mausposition.x;
				// sx2 = LinealX;
			// }
			// else
			// {
				// sx1 = LinealX;
				// sx2 = letzte_Mausposition.x;
			// }
			// LinealStartzeit = [self Pixel_zu_Tick: maximum(0, sx1)];
			// LinealStoppzeit = [self Pixel_zu_Tick: maximum(0, sx2)];
			// LinealStartzeit = maximum(LinealStartzeit, Partbeginn);
			// LinealStoppzeit = minimum(LinealStoppzeit, Partende);
			// if (LinealStartzeit < LinealStoppzeit)
			// {
				// [MeinDC SetROP: R2_XORPEN];	
				// [EventCol NewColor: ist_Farbe("VIOLETT")];
				// [MeinDC LineColor: EventCol];
				// if ([Fokusrect Width])
				// {
					// [MeinDC MoveTo: [Fokusrect Left]: [Fokusrect Top]];
					// [MeinDC LineTo: [Fokusrect Left]: [Fokusrect Bottom]];
					// [MeinDC LineTo: [Fokusrect Right]: [Fokusrect Bottom]];
					// [MeinDC LineTo: [Fokusrect Right]: [Fokusrect Top]];
					// [MeinDC LineTo: [Fokusrect Left]: [Fokusrect Top]];
				// }
				// int dy = [p Spurhoehe] * (Klickspur - [p Startzeile]);
				// [Fokusrect SetRect: sx1: dy: sx2: dy + [p Spurhoehe]];
				// [MeinDC MoveTo: [Fokusrect Left]: [Fokusrect Top]];
				// [MeinDC LineTo: [Fokusrect Left]: [Fokusrect Bottom]];
				// [MeinDC LineTo: [Fokusrect Right]: [Fokusrect Bottom]];
				// [MeinDC LineTo: [Fokusrect Right]: [Fokusrect Top]];
				// [MeinDC LineTo: [Fokusrect Left]: [Fokusrect Top]];
				// [MeinDC SetROP: R2_COPYPEN];
				// [self Paint];
			// }
		// }
	}
};
-(int)OnRightDown: (HWND)hWnd : (POINT*)letzte_Mausposition
{
	Spurbefehl(0, 0, letzte_Mausposition->x, letzte_Mausposition->y, SPURBEFEHL_PARTMENUE);
	// Spurfenster* p = (Spurfenster*) Parent;
	// pEiffelPart pPart = [self Part_ermitteln]; // setzt auch Klickspur
	// if (Partbeginn || Partende)
	// {
		// [p Partmenue_einrichten: Klickspur: pPart];
		// [super OnRightDown];
	// }
	return -1;
};
// - (int) wm_command: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l
	// {
		// int s = [self Mausspur];
		// void* vp = ermittle_Part(s, [self Pixel_zu_Tick: letzte_Mausposition.x]);
		// if (w >= 0x1000 && w < 0x2000)
		// {
			// if (vp)
			// {
				// int num = w - 0x1000;
				// [self mit_Audioclip_verknuepfen: num]; 
			// }
			// return 0;
		// }
		// switch (w)
		// {	
			// case PARTNAME: [DieTexteingabe Start: self]; break;
			// case AUDIOFROST:
			// setze_auf_Audiodirektbetrieb();
			// [self mit_Audioclip_verknuepfen: Audioclip_aus_MIDIPart_generieren(vp, s)];
			// setze_auf_Mischpultbetrieb();
			// break;
			// case DETACH_CLIP: 	
			// [self von_Audioclip_trennen]; 
			// break;
			// case ATTACH_MIDIGEN:
			// if (vp)
			// {
				// //c = ermittle_Partnamen(vp);
				// int res = erzeuge_neuen_MIDIGenerator(s);
				// if (res >= 0)
				// {
					// [self mit_MIDIGenerator_verknuepfen: res];
				// }
				// else
				// {
					// MESSAGE("Too many MIDI generators active");
				// }
			// }
			// break; 
			// case DETACH_MIDIGEN: 
			// [self von_MIDIGenerator_trennen]; 
			// case EDIT_MIDIGEN: 
			// [self MIDIGenerator_bearbeiten]; 
			// break;
		// }
		// return 0;
	// };
-(void)Zeitleisten_neuzeichnen
{
	[MeineMsecleiste zeichnen] ;
	[MeineTaktleiste zeichnen] ;
};
// - (void) drucke_MIDIVU 
	// {
		// Spurfenster* p = (Spurfenster*) Parent;
		// [p drucke_MIDIVU];
	// };
// - (BOOL) Rahmen_ist_sichtbar
	// {
		// Spurfenster* p = (Spurfenster*) Parent;
		// return [p ist_sichtbar];
	// };
-(Geoinfo*)ermittle_vertikale_Geoinfo
{
	MeinGeoinfo.im_Fenster = [self ermittle_Zeilenanzahl];
	MeinGeoinfo.gesamt = [self ermittle_Gesamtzeilen];
	return &MeinGeoinfo;
};
-(int)aktualisieren: (int)Position : (int)laueft_die_Wiedergabe;
{
	if (Position <[self ermittle_Starttick] || Position >[self ermittle_Stopptick])
	{
		if (laueft_die_Wiedergabe || Position == 0)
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
-(int)uebersetze_X: (char*)String : (int*)Wert
{
	*Wert = [self Pixel_zu_Tick : *Wert];
	snprintf(String, 32, "%s", Seqtickname(*Wert));
	return -1;
};
-(int)uebersetze_Y: (char*)String : (int*)Wert
{
	*Wert = (*Wert / Spurhoehe) + Startzeile;
	snprintf(String, 32, "Hugbert");
	return -1;
};
@end

Arrangierfenster* MeinArrangierfenster;

int DLLIMPORT neuer_Arrangeur(HDC dc)
{
	Class class = (Class)objc_getClass("Arrangierfenster");
	MeinArrangierfenster = (id)class_createInstance(class, 0);
	assert(MeinArrangierfenster);
	[MeinArrangierfenster init : dc] ;
	[MeinArrangierfenster Iteratoren_erzeugen] ;
	return -1;
};

Arrangierfenster* DLLIMPORT ermittle_Spurdisplay()
{
	assert(MeinArrangierfenster);
	return MeinArrangierfenster;
};

int DLLIMPORT neue_Grenzen_fuer_Arrangeur(RECT* r)
{
	assert(MeinArrangierfenster);
	[MeinArrangierfenster neue_Grenzen : r] ;
	return -1;
};

int DLLIMPORT Arrangeur_zeichnet_Hintergrund()
{
	[MeinArrangierfenster zeichne_Hintergrund] ;
	return -1;
};

int DLLIMPORT Arrangeur_umarrangieren(int w)
{
	switch (w)
	{
	case 0:
		[MeinArrangierfenster horizontal_hineinzoomen] ; break;
	case 1:
		[MeinArrangierfenster horizontal_hinauszoomen] ; break;
	}
	/	- (void) horizontal_hineinzoomen
		{
			[self Fensterbalken_einstellen];
			[self zeichnen];
		};
	- (void) horizontal_hinauszoomen
		{
			[self Fensterbalken_einstellen];
			[self zeichnen];
		};
	- (void) vertikal_hineinzoomen
		{
			[MeineListe vertikal_hineinzoomen];
			[MeinDisplay planen];
			[MeinDisplay zeichnen];
			[self Fensterbalken_einstellen];
		};
	- (void) vertikal_hinauszoomen
		{
			[MeineListe vertikal_hinauszoomen];
			[MeinDisplay planen];
			[MeinDisplay zeichnen];
			[self Fensterbalken_einstellen];
		}; /
		///[MeinArrangierfenster zeichne_Hintergrund];
	return -1;
};

*/














