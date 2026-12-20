// -----------------------------------------------------------
//
// 
//				Spurfenster.cpp
// 
// 
// -----------------------------------------------------------

#include "../GUI/Menueknopf.h"

#include "Editorfenster.h"

#include "Spurfenster.h"

Spurfenster::Spurfenster(HINSTANCE hInstance)
{
	MeineWerkzeuge = new Spureditorauswahl(hInstance);
}

Spurfenster::~Spurfenster()
{
	if (MeineWerkzeuge) delete MeineWerkzeuge;
}

void Spurfenster::Display_anpassen(RECT* r)
{
	Display::neue_Grenzen(r);

	int Werkzeuge_Hoehe = 44;

	int ww = (int) (MeineGrenzen->Width() / 5 * 3);
	int wwm = Width - ww;

	RECT r0 = { (int) MeineGrenzen->Left(), (int) MeineGrenzen->Top(), (int) MeineGrenzen->Left() + ww, (int) MeineGrenzen->Top() + Werkzeuge_Hoehe };
	Werkzeugkasten.SetRect(&r0);

	MeineWerkzeuge->neue_Grenzen(Werkzeugkasten.GetRect());

	/*
	-(void)On_Size: (int)w
	{
		if (Width > 0)
		{
			int ww = Width / 5 * 3;
			int wwm = Width - ww;
			RECT r0 = { DisplayOrigin.x, DisplayOrigin.y, DisplayOrigin.x + ww, DisplayOrigin.y + Werkzeuge_Hoehe };
			[Werkzeugkasten SetRect : &r0] ;
			[MeineWerkzeuge neue_Grenzen : [Werkzeugkasten GetRect] ] ;
			[MeineWerkzeuge planen] ;
			[Werkzeugkasten verschirme : [Parent GetHandle] ] ;
			[Werkzeugkasten entschirme : hWnd] ;

			RECT r1a = { r0.right, DisplayOrigin.y, r0.right + wwm / 3, DisplayOrigin.y + Werkzeuge_Hoehe };
			[Mausmodikasten SetRect : &r1a] ;
			[DieMausmodiwahl neue_Grenzen : [Mausmodikasten GetRect] ] ;
			[Mausmodikasten verschirme : [Parent GetHandle] ] ;
			[Mausmodikasten entschirme : hWnd] ;
			{
				SIZE sz = { [Mausmodikasten Width] ,[Mausmodikasten Height] };
				[DieMausmodiwahl SetSize : &sz] ;
				if ([DieMausmodiwahl GetHandle])[DieMausmodiwahl Move : [Mausmodikasten Left] : [Mausmodikasten Top] : sz.cx : sz.cy];
			}
			RECT r1b = { r1a.right, DisplayOrigin.y, r1a.right + wwm / 3, DisplayOrigin.y + Werkzeuge_Hoehe };
			[Aufloesungskasten SetRect : &r1b] ;
			[DieAufloesungswahl neue_Grenzen : [Aufloesungskasten GetRect] ] ;
			[Aufloesungskasten verschirme : [Parent GetHandle] ] ;
			[Aufloesungskasten entschirme : hWnd] ;
			{
				SIZE sz = { [Aufloesungskasten Width] ,[Aufloesungskasten Height] };
				[DieAufloesungswahl SetSize : &sz] ;
				if ([DieAufloesungswahl GetHandle])[DieAufloesungswahl Move : [Aufloesungskasten Left] : [Aufloesungskasten Top] : sz.cx : sz.cy];
			}
			RECT r1c = { r1b.right, DisplayOrigin.y, DisplayOrigin.x + Width, DisplayOrigin.y + Werkzeuge_Hoehe };
			[Ereigniskasten SetRect : &r1c] ;
			[DieEreigniswahl neue_Grenzen : [Ereigniskasten GetRect] ] ;
			[Ereigniskasten verschirme : [Parent GetHandle] ] ;
			[Ereigniskasten entschirme : hWnd] ;
			{
				SIZE sz = { [Ereigniskasten Width] ,[Ereigniskasten Height] };
				[DieEreigniswahl SetSize : &sz] ;
				if ([DieEreigniswahl GetHandle])[DieEreigniswahl Move : [Ereigniskasten Left] : [Ereigniskasten Top] : sz.cx : sz.cy];
			}

			int dym = Werkzeuge_Hoehe + ZEITLEISTEHOEHE + TAKTLEISTEHOEHE;
			int dy1 = dym + DisplayOrigin.y;

			[Infoviereck SetRect : DisplayOrigin.x : DisplayOrigin.y + Werkzeuge_Hoehe : DisplayOrigin.x + Width / 3 : dy1] ;
			[MeineInfo neue_Grenzen : [Infoviereck GetRect] ] ;
			[Infoviereck verschirme : [Parent GetHandle] ] ;
			[Infoviereck entschirme : hWnd] ;

			[Listenviereck SetRect : DisplayOrigin.x : dy1 : DisplayOrigin.x + Width / 3 : DisplayOrigin.y + Height] ;
			[MeineListe neue_Grenzen : [Listenviereck GetRect] ] ;
			[Listenviereck verschirme : [Parent GetHandle] ] ;
			[Listenviereck entschirme : hWnd] ;

			[Displayviereck SetRect : DisplayOrigin.x + Width / 3 : dy1 : DisplayOrigin.x + Width : DisplayOrigin.y + Height] ;
			[MeinDisplay neue_Grenzen : [Displayviereck GetRect] ] ;
			[Displayviereck verschirme : [Parent GetHandle] ] ;
			[Displayviereck entschirme : hWnd] ;

			[MeineInfo planen] ;
			[MeineListe planen] ;

			if (Msecrect)[self Zeitleisten_neu_begrenzen];
		}

		*/
}

void Spurfenster::planen()
{
	MeineWerkzeuge->planen();
}

void Spurfenster::zeichnen()
{
	Graphics graphics(memDC);
	MeineWerkzeuge->zeichnen(&graphics);
}

void Spurfenster::On_Paint(HDC dc)
{
	this->zeichnen();
	__super::On_Paint(dc);
}


/*

#include "Spurfenster.h"
#include "../../C-Includes/Menu-Defs.h"
#include "../../C/GUI/Werte.h"
//#include "../../C/Sequenzer/Playback.h"
#include "../../C-Includes/Param-Defs.h"
#include "../../Defines/Defines.def"
//#include "../../Cpp/Audiodaten/Audiodaten-Lib.h"
#include "../../C-Includes/Typen.h"
#include "Quant-Dialog.h"

extern Sequenzerhandler* DerSequenzerhandler;

#undef SPURFENSTERLOG

#define RandLR 10
#define Spurzeitleiste_Hoehe 30
#define Spurtaktleiste_Hoehe 70

typedef int (CALLBACK* Befehlscallback) (int, int, int, int, int);
extern Befehlscallback Spurbefehl;

int sqQuant = -1;
int sqBereich = -1;
int sqAttraktion = -1;
int sqSwing = -1;

static void Spurfenster_quantisiert(int m)
{
	if (sqQuant >= 0) Spurbefehl(Quantwert(sqQuant), sqBereich, sqAttraktion, sqSwing, SPURBEFEHL_NOTEON_QUANT_ALLE);
};

HMENU Partmenue;

static int SpurXPos;
static int SpurYPos;
static char SpurXDesc[32];
static char SpurYDesc[32];

extern Parthandler* DerParthandler;

@implementation Spurnameneingabe
- (const char*)Anfangstext
{
	const char* cc = DerParthandler->Spurnamen(SpurYPos);
	if (!cc) return "??";
	if (strlen(cc)) return cc;
	return "Unnamed Track";
};
-(const char*)WindowTitle / Fenstertext / { return "Enter New Track Name:"; };
-(int)wm_command: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	switch (w)
	{
	case IDOK:
		GetDlgItemText(hWnd, 100, EditSpurname, sizeof(EditSpurname));
		Spurbefehl((int)EditSpurname, SpurYPos, 0, 0, SPURBEFEHL_SPURNAME);
	case IDCANCEL: [self Close] ; break;
	}
	return 0;
};
@end

@implementation Partnameneingabe
- (const char*)Anfangstext
{
	void* v = DerParthandler->Fokuspart();
	assert(v);
	const char* cc = DerParthandler->ermittle_Partnamen(v);
	if (!cc) return "??";
	if (strlen(cc)) return cc;
	return "Unnamed Part";
};
-(const char*)WindowTitle / Fenstertext / { return "Enter New Part Name:"; };
-(int)wm_command: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	switch (w)
	{
	case IDOK:
		GetDlgItemText(hWnd, 100, EditPartname, sizeof(EditPartname));
		Spurbefehl((int)EditPartname, 0, 0, 0, SPURBEFEHL_PARTNAME);
	case IDCANCEL: [self Close] ; break;
	}
	return 0;
};
@end

@implementation Spurfenster : Mehrspureditor
- (id)init : (Pythonruf)r
{
	if (!(self = [super init])) return nil;

	DerPythonruf = r;

	[self obj_create : &DieSpurnameneingabe : "Spurnameneingabe"] ;
	[DieSpurnameneingabe verknuepfen : self] ;
	[self obj_create : &DiePartnameneingabe : "Partnameneingabe"] ;
	[DiePartnameneingabe verknuepfen : self] ;

	Spurhoehe = 68;
	Mausmodus = SMAUSMOD;
	Snap = SNAP_2;
	Einfuegetick = 0;
	Zeichenevent = 0x07;

	return self;
};
-(void)On_Init
{
	[super On_Init] ;
	assert(hWnd); // Child-Windows können ohne Handle des Parent nicht erzeugt werden ????????
#ifdef SPURFENSTERLOG
	printf("Spurfenster startet seine Subfenster...\n");
#endif

	Class class;
	class = (Class)objc_getClass("Viereck");
	Displayviereck = (id)class_createInstance(class, 0);
	Listenviereck = (id)class_createInstance(class, 0);
	Infoviereck = (id)class_createInstance(class, 0);
	Werkzeugkasten = (id)class_createInstance(class, 0);
	Mausmodikasten = (id)class_createInstance(class, 0);
	Aufloesungskasten = (id)class_createInstance(class, 0);
	Ereigniskasten = (id)class_createInstance(class, 0);

	[self obj_create : &MeineWerkzeuge : "Spureditorauswahl"] ;
	[MeineWerkzeuge init : HauptfensterDCHandle() : DerPythonruf] ;

	[self obj_create : &DieMausmodiwahl : "Spurmausmodifenster"] ;
	[DieMausmodiwahl init : HauptfensterDCHandle()] ;
	[DieMausmodiwahl Start : self] ;
	[self obj_create : &DieAufloesungswahl : "Spuraufloesungsfenster"] ;
	[DieAufloesungswahl init : HauptfensterDCHandle()] ;
	[DieAufloesungswahl Start : self] ;
	[self obj_create : &DieEreigniswahl : "Spurereignisfenster"] ;
	[DieEreigniswahl init : HauptfensterDCHandle()] ;
	[DieEreigniswahl Start : self] ;

	[self obj_create : &MeineListe : "Spurliste"] ;
	[MeineListe init : HauptfensterDCHandle() : DerPythonruf] ;

	[self obj_create : &MeineInfo : "Partinfo"] ;
	[MeineInfo init : HauptfensterDCHandle() : DerPythonruf] ;

	[self obj_create : &MeinDisplay : "Arrangierfenster"] ;
	[MeinDisplay init : HauptfensterDCHandle()] ;
	[MeinDisplay Iteratoren_erzeugen] ;

	[self SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "SPURMENUE")] ;

	[DieMausmodiwahl SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "MAUSMODUSMENUE1")] ;
	[DieAufloesungswahl SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "SNAPMENUE")] ;

	Ereignismenue = LoadMenu(GetModuleHandle("Leinwand"), "ZEICHENEVENTMENUE");
	[DieEreigniswahl SetPopupBar : Ereignismenue] ;
	MENUITEMINFO info;
	info.cbSize = sizeof(MENUITEMINFO);
	info.fMask = MIIM_SUBMENU;
	GetMenuItemInfo(Ereignismenue, 0, 1, &info);
	AppendMenu(info.hSubMenu, MF_SEPARATOR, 0, "");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x10, "GPC 1");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x11, "GPC 2");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x12, "GPC 3");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x13, "GPC 4");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x14, "GPC 5");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x15, "GPC 6");
	AppendMenu(info.hSubMenu, MF_SEPARATOR, 0, "");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x46, "Sound Controller 1 (Sound Variation)");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x47, "Sound Controller 2 (Harmonic Content)");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x48, "Sound Controller 3 (Release Time)");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x49, "Sound Controller 4 (Attack Time)");
	AppendMenu(info.hSubMenu, MF_POPUP, ZEICHENEVENT + 0x4A, "Sound Controller 5 (Brightness)");
#ifdef SPURFENSTERLOG
	printf("Subfenster des Spurfensters wurden gestartet ...\n");
#endif
};
-(void)On_Done
{
	[super On_Done] ;
	[MeinDisplay Iteratoren_zerstoeren] ;
};
-(Viereck*)GetDisplayviereck { return Displayviereck; };
-(void)Zeitleisten_neu_verknuepfen
{
	[MeineMsecleiste verknuepfen : MeinDisplay] ;
	[MeineTaktleiste verknuepfen : MeinDisplay] ;
};
-(void)setze_Startspalte: (int)n
{
	[super setze_Startspalte : n] ;
	[MeinDisplay setze_Starttick : n * TICKBASIS] ;
};
-(void)setze_Startzeile: (int)n
{
	assert(n >= 0);
	Startzeile = n;
	[super setze_Startzeile : n] ;
	[MeinDisplay setze_Startzeile : n] ;
};
-(int)Einfuegetick { return Einfuegetick; };
-(int)Startzeile { return Startzeile; };
-(int)Endzeile { return Endzeile; };
-(int)Zeilenanzahl { return[MeinDisplay ermittle_Zeilenanzahl]; };
-(int)Gesamtzeilen { return[MeinDisplay ermittle_Gesamtzeilen]; };
-(int)Mausmodus { return Mausmodus; };
-(int)Zeichenevent { return Zeichenevent; };
-(int)Snap { return Snap; };
-(void)setze_Mausmodus: (int)w
{
	Mausmodus = w;
	[DieMausmodiwahl zeichnen] ;
	[Mausmodikasten verschirme : hWnd] ;
	[Mausmodikasten entschirme : [Parent GetHandle] ] ;
	InvalidateRect([Parent GetHandle], [Mausmodikasten GetRect], 0);
	[Mausmodikasten verschirme : [Parent GetHandle] ] ;
	[Mausmodikasten entschirme : hWnd] ;
};
-(void)setze_Snap: (int)w
{
	Snap = w;
	[DieAufloesungswahl zeichnen] ;
	[Aufloesungskasten verschirme : hWnd] ;
	[Aufloesungskasten entschirme : [Parent GetHandle] ] ;
	InvalidateRect([Parent GetHandle], [Aufloesungskasten GetRect], 0);
	[Aufloesungskasten verschirme : [Parent GetHandle] ] ;
	[Aufloesungskasten entschirme : hWnd] ;
};
-(int)ermittle_Snapticks { return Schnappwert(Snap); };
-(void)setze_Zeichenevent: (int)w
{
	Zeichenevent = w;
	[DieEreigniswahl zeichnen] ;
	[Ereigniskasten verschirme : hWnd] ;
	[Ereigniskasten entschirme : [Parent GetHandle] ] ;
	InvalidateRect([Parent GetHandle], [Ereigniskasten GetRect], 0);
	[Ereigniskasten verschirme : [Parent GetHandle] ] ;
	[Ereigniskasten entschirme : hWnd] ;
};
-(void)MinSize: (SIZE*)s { s->cx = 700; s->cy = 200; };
-(void)MaxSize: (SIZE*)s { s->cx = 1280; s->cy = 1048; };
-(void)StartSize: (SIZE*)s { [super StartSize : s] ; };
-(int)WindowStyle { return[super WindowStyle] | WS_VSCROLL | WS_HSCROLL; };
-(void)Schieber_anpassen
{
	int maxSpurlaenge = DerPythonruf(PYTH_GLOBAL, PYTH_MAXIMALE_SPURLAENGE, 0, 0);
	int TicksProFenster = [MeinDisplay Pixel_zu_Tick : [Displayviereck Width] ];
	[DerHScroller setze_Geometrie : TicksProFenster / TICKBASIS : (maxSpurlaenge + TicksProFenster) / TICKBASIS] ;
	int hpos = [MeinDisplay ermittle_Starttick] / TICKBASIS;
	[DerHScroller setze_Position : hpos] ;

	Geoinfo* geo = [MeinDisplay ermittle_vertikale_Geoinfo];
	[DerVScroller setze_Geometrie : geo->im_Fenster : geo->gesamt] ;
	int vpos = [MeinDisplay ermittle_Startzeile];
	[DerVScroller setze_Position : vpos] ;

	[self Fensterbalken_einstellen] ;
};
-(void)RefreshAll
{
	[self Mutex_betreten] ;

	[self Schieber_anpassen] ;

	[MeinDisplay zeichne_Hintergrund] ;
	InvalidateRect([Parent GetHandle], [MeinDisplay ermittle_Grenzen], 0);
	[self RefreshLeisten] ;
	[MeineListe zeichnen] ;
	InvalidateRect([Parent GetHandle], [MeineListe ermittle_Grenzen], 0);
	[self Mutex_verlassen] ;
};
-(void)bemesse_Subfenster
{
};
-(int)aktualisieren: (int)Position : (int)laueft_die_Wiedergabe
{
	return[MeinDisplay aktualisieren : Position: laueft_die_Wiedergabe];
};
-(void)zeichnen
{
#ifdef SPURFENSTERLOG
	printf("Spurfenster: startet ...\n");
#endif
	[self Mutex_betreten];

	// Sicherstellen, dass selektierte Spur im sichtbaren Fensterbereich liegt ...
	int selektierte_Spur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	assert(selektierte_Spur >= 0);
	if (selektierte_Spur < Startzeile)[self setze_Startzeile : selektierte_Spur];
	int Gesamtzeilen = DerPythonruf(PYTH_GLOBAL, PYTH_ERMITTLE_SPURANZAHL, 0, 0);
	int Zeilenanzahl = [MeinDisplay ermittle_Zeilenanzahl];
	if (Zeilenanzahl > 0 && selektierte_Spur >= (Startzeile + Zeilenanzahl))
	{
		printf("-.-.-.-. %d, %d, %d\n\n", Gesamtzeilen, selektierte_Spur, Zeilenanzahl);
		int neue_Startzeile = minimum(Gesamtzeilen - 1, selektierte_Spur - (Zeilenanzahl - 1));
		assert(neue_Startzeile >= 0);
		[self setze_Startzeile : neue_Startzeile] ;
	}

	[self Schieber_anpassen] ;
	[MeineWerkzeuge zeichnen] ;
	[DieMausmodiwahl zeichnen] ;
	[DieAufloesungswahl zeichnen] ;
	[DieEreigniswahl zeichnen] ;
	[MeinDisplay zeichne_Hintergrund] ;
	[MeineInfo zeichnen] ;
#ifdef SPURFENSTERLOG
	printf("Spurfenster: zeichne Liste ...\n");
#endif
	[MeineListe zeichnen];
	[self RefreshLeisten] ;
#ifdef SPURFENSTERLOG
	printf("Spurfenster: fertig ...\n");
#endif

	[self Mutex_verlassen];
};
-(void)Start: (Window*)p
{
#ifdef SPURFENSTERLOG
	printf("Spurfenster: startet ...\n");
#endif
	[super Start : p];
#ifdef SPURFENSTERLOG
	printf("Spurfenster: ist gestartet ...\n");
#endif
};
-(void)zeichne_Einfuegemarkierung
{
	[MeineTaktleiste zeichne_Positionsmarkierung : Einfuegetick] ;
	///---------[MeineTaktleiste Paint];
};
-(void)setze_Positionstick: (int)t
{
	[MeineTaktleiste zeichne_Positionsmarkierung : t] ;
	///---------[MeineTaktleiste Paint];
};
-(void)loesche_Positionsmarkierung
{
	[MeineTaktleiste loesche_Positionsmarkierung] ;
	///---------[MeineTaktleiste Paint];
};
-(void)verschiebe_Starttick: (int)t
{
	/ [DerHScroller HPosition: t / TICKBASIS];
	[MeinDisplay setze_Starttick: [DerHScroller ermittle_Position] * TICKBASIS];
	[self RefreshAll];
	[MeineTaktleiste zeichne_Positionsmarkierung: t]; /
};
-(void)horizontal_hineinzoomen
{
	[MeinDisplay horizontal_hineinzoomen] ;
	[self Fensterbalken_einstellen] ;
	DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
};
-(void)horizontal_hinauszoomen
{
	[MeinDisplay horizontal_hinauszoomen] ;
	[self Fensterbalken_einstellen] ;
	DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
};
-(void)vertikal_hineinzoomen
{
	[MeineListe vertikal_hineinzoomen] ;
	[self Fensterbalken_einstellen] ;
	DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
};
-(void)vertikal_hinauszoomen
{
	[MeineListe vertikal_hinauszoomen] ;
	[self Fensterbalken_einstellen] ;
	DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
};
-(void)vertikaler_Maximalzoom
{
	/ [MeineListe vertikaler_Maximalzoom];
	///---------[MeinDisplay planen];
	///---------[MeinDisplay zeichnen];
	[self Fensterbalken_einstellen]; /
};
-(void)vertikaler_Minimalzoom
{
	/ [MeineListe vertikaler_Minimalzoom];
	///---------[MeinDisplay planen];
	///---------[MeinDisplay zeichnen];
	[self Fensterbalken_einstellen]; /
};
-(int)Spurhoehe
{
	return Spurhoehe;
};
-(void)setze_Spurhoehe: (int)x
{
	Spurhoehe = x;
	[MeinDisplay setze_Spurhoehe : x] ;
};
-(int)wm_timer: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	///---------if ([self ist_sichtbar]) [MeinAnimator OnTimer];
	return 0;
};
-(void)setze_Einfuegetick: (int)t
{
	Einfuegetick = quantisiere(Schnappwert([self Snap]), t + 1);
};
-(int)Quanttick: (int)t
{
	return quantisiere(Schnappwert([self Snap]), t + 1);
};
-(int)Quanttick_aufgerundet: (int)t
{
	return quantisiere_aufgerundet(Schnappwert([self Snap]), t + 1);
};
-(int)Schnappwert
{
	return Schnappwert([self Snap]);
};
// :M Auto-Fokus:
	// selektierte_Spur setze_Startzeile: self
	// vertikal_auf_Maximum_hineinzoomen: MeineListe
	// planen: MeinDisplay
	// zeichnen: MeinDisplay
	// Fensterbalken_einstellen: self
// ;M

// :M setze_Mausmodus: ( n -- )
	// dup setze_Mausmodus: MeinDisplay setze_Mausmodus: MeineMausmodi	zeichnen: MeineMausmodi ;M

// :M setze_Auflösung: ( n -- )
	// dup setze_Auflösung: MeineAuflösung setze_Auflösung: MeinDisplay zeichnen: MeineAuflösung
// ;M

// :M setze_Zeichenereignis: ( n -- )
	// dup setze_Ereignis: MeinEreignis setze_Ereignis: MeinDisplay zeichnen: MeinEreignis
// ;M

// :M neuer_linker_Lokator:  linken_Lokator_setzen:  MeineZeitleiste ;M
// :M neuer_rechter_Lokator: rechten_Lokator_setzen: MeineZeitleiste ;M
// :M Lokatoren_auf_0: Lokatoren_auf_0: MeinDisplay zeichnen: MeineZeitleiste ;M

// :M neuer_Part: neuer_Part: MeinDisplay ;M

// ;Class

// :NONAME neues_Objekt: DasModulfenster ; is neues_Maschinenobjekt
/  - (void) Groove_zuruecksetzen { [MeineListe Groove_zuruecksetzen]; };
- (void) Groove_ersten_Schlag_kopieren { [MeineListe Groove_ersten_Schlag_kopieren]; };
- (void) Groove_Abweichung_reduzieren { [MeineListe Groove_Abweichung_reduzieren]; };
- (void) Groove_Akzente_reduzieren { [MeineListe Groove_Akzente_reduzieren]; };
- (void) Groove_Schlaege_angleichen { [MeineListe Groove_Schlaege_angleichen]; };
- (void) Groove_Subschlaege_angleichen { [MeineListe Groove_Subschlaege_angleichen]; };
- (void) Groove_Akzente_angleichen { [MeineListe Groove_Akzente_angleichen]; };
- (void) Groove_Subakzente_angleichen { [MeineListe Groove_Subakzente_angleichen]; };  /

-(void)zeichne_Taktstriche
{
	[MeineTaktleiste zeichne_Taktstriche] ;
};
-(void)drucke_MIDIVU
{
	//[MeineListe drucke_MIDIVU];
};
-(void)Lokatoren_einen_Takt_nach_vorne
{
	///---------[MeineTaktleiste Taktversetzung: -1]; 
};
-(void)Lokatoren_einen_Takt_nach_hinten;
{
	///---------[MeineTaktleiste Taktversetzung: 1]; 
};
-(void)Positionsdarstellung_aktualisieren { [MeinAnimator Darstellung_aktualisieren] ; };
-(void)uebersetze_X: (int)x
{
	if (x >= 0 && x < [Displayviereck Width])
	{
		SpurXPos = x;
		[MeinDisplay uebersetze_X : SpurXDesc: &SpurXPos] ;
	}
	else
	{
		SpurXPos = -1;
	}
};
-(long long)uebersetze_Tick_in_Frames: (int)x
{
	return[MeinDisplay Pixel_zu_Frame : [MeinDisplay Tick_zu_Pixel : x] ];
};
-(int)uebersetze_Frames_in_Tick: (long long)x
{
	return[MeinDisplay Pixel_zu_Tick : [MeinDisplay Frame_zu_Pixel : x] ];
};
-(void)uebersetze_Y: (int)y
{
	if (y >= 0 && y < [Displayviereck Height])
	{
		SpurYPos = y;
		[MeinDisplay uebersetze_Y : SpurYDesc: &SpurYPos] ;
	}
	else
	{
		SpurYPos = -1;
	}
};
-(void)OnLeftDown
{
	//printf("Spur OnLeftDown ...\n");
	if ([Werkzeugkasten innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		//[Werkzeugkasten ausdrucken];
		[MeineWerkzeuge OnLeftDown : letzte_Mausposition.x - [Werkzeugkasten Left]] ;
	}

	if ([Infoviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		//[Listenviereck ausdrucken];
		[MeineInfo OnLeftDown : letzte_Mausposition.x - [Infoviereck Left] : letzte_Mausposition.y - [Infoviereck Top]] ;
	}

	if ([Listenviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		//[Listenviereck ausdrucken];
		[MeineListe OnLeftDown : letzte_Mausposition.x - [Listenviereck Left] : letzte_Mausposition.y - [Listenviereck Top]] ;
	}

	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		//[Displayviereck ausdrucken];
		[self uebersetze_X : letzte_Mausposition.x - [Displayviereck Left]] ;
		[self uebersetze_Y : letzte_Mausposition.y - [Displayviereck Top]] ;
		if (SpurXPos >= 0 && SpurYPos >= 0)
		{
			DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR_AENDERN, SpurYPos, 0);
			Spurbefehl(0, 0, SpurYPos, SpurXPos, SPURBEFEHL_ARRANGEUR_RUFEN);
		}
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		//printf("MeinDisplay OnLeftDown ...\n");
		[MeinDisplay OnLeftDown : [Parent GetHandle] : &p] ;
	}
};
-(void)OnLeftUp
{
	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnLeftUp : [Parent GetHandle] : &p] ;
	}
};
-(void)OnMove
{
	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnMove : [Parent GetHandle] : &p] ;
		InvalidateRect([Parent GetHandle], [MeinDisplay ermittle_Grenzen], 0);
	}
};
-(void)OnRightDown
{
	if ([Infoviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		//[Listenviereck ausdrucken];
		[MeineInfo OnRightDown : letzte_Mausposition.x - [Infoviereck Left] : letzte_Mausposition.y - [Infoviereck Top]] ;
	}
	if ([Listenviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		[self uebersetze_Y : letzte_Mausposition.y - [Listenviereck Top]] ;
		assert(DieSpurnameneingabe);
		[DieSpurnameneingabe Start : self] ;
	}
	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		[self uebersetze_X : letzte_Mausposition.x - [Displayviereck Left]] ;
		[self uebersetze_Y : letzte_Mausposition.y - [Displayviereck Top]] ;
		if (SpurXPos >= 0 && SpurYPos >= 0)
		{
			DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR_AENDERN, SpurYPos, 0);
		}
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnRightDown : [Parent GetHandle] : &p] ;
	}
};
-(void)Fenster_fuer_Plugin
{
	DerPythonruf(PYTH_PLUGIN, PYTH_GEN_WIN, 0, 0);
};
-(void)Spur_abwaerts
{
	DerPythonruf(PYTH_GLOBAL, PYTH_SPUR_ABWAERTS, 0, 0);
};
-(void)Spur_aufwaerts
{
	DerPythonruf(PYTH_GLOBAL, PYTH_SPUR_AUFWAERTS, 0, 0);
};
-(void)Part_nach_vorne
{
	DerPythonruf(PYTH_GLOBAL, PYTH_PART_NACH_VORNE, 0, 0);
};
-(void)Part_nach_hinten
{
	DerPythonruf(PYTH_GLOBAL, PYTH_PART_NACH_HINTEN, 0, 0);
};
-(void)Autowiederholung: (int)w
{
	Spurbefehl(0, 0, SpurYPos, SpurXPos, SPURBEFEHL_SETZE_FOKUSPART);
	int Spur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	if (Spur < 0) return;
	void* p = DerParthandler->Fokuspart();
	int Startzeit, Stoppzeit;
	DerParthandler->Partgrenzen(p, &Startzeit, &Stoppzeit);
	if (Startzeit < 0) return;
	int Partlaenge = Stoppzeit - Startzeit;
	if (Partlaenge < 0) return;
	int neue_Stoppzeit = Startzeit + Partlaenge * w;
	if (neue_Stoppzeit < Stoppzeit) return;
	Spurbefehl(0, Spur, Startzeit, neue_Stoppzeit, SPURBEFEHL_PART_WIEDERHOLEN);
};
-(int)wm_command: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	if (w >= 0x2000 && w < 0x6000)
	{
		int ID = w & 0x7F;
		int idx = (w - 0x2000) / 0x1000;
		Spurbefehl(0, 0, ID, idx, SPURBEFEHL_NEUES_VSTI);
	}
	else if (w >= 0x6000 && w < 0xDFEF)
	{
		int ID = w & 0x7F;
		int idx = (w - 0x6000) / 0x1000;
		Spurbefehl(0, 0, ID, idx, SPURBEFEHL_NEUER_SYNTH);
		//printf("wm_command: startet %x ...\n", w);
	}
	else if (w >= 0xE000 && w < 0xE100)
	{
		int ID = w & 0x7F;
		int idx = (w - 0xE000);
		Spurbefehl(0, 0, ID, -1 - idx, SPURBEFEHL_NEUER_PORT);
	}
	else if (w >= 0xDFEF && w < 0xE000)
	{
		int idx = (w - 0xDFF0);
		Spurbefehl(0, 0, 0, idx, SPURBEFEHL_NEUER_INPORT);
	}
	else if (w >= 0xE100 && w < 0xE200)
	{
		int ID = w & 0x7F;
		int idx = (w - 0xE100);
		Spurbefehl(0, 0, ID, idx, SPURBEFEHL_NEUER_PORT);
	}
	else if (w >= 0xE200 && w < 0xE2FF)
	{
		int ID = w & 0x7F;
		int idx = -5 - (w - 0xE200);
		Spurbefehl(0, 0, ID, idx, SPURBEFEHL_NEUER_PORT);
	}
	else if (w >= 0xE2FF && w < 0xE37F)
	{
		int idx = (w - 0xE300);
		Spurbefehl(0, 0, 0, idx, SPURBEFEHL_NEUER_OUTKANAL);
	}
	else if (w >= 0xE37F && w < 0xE3FF)
	{
		int idx = (w - 0xE380);
		Spurbefehl(0, 0, 0, idx, SPURBEFEHL_NEUER_INKANAL);
	}
	else if (w >= 0xE400 && w < 0xE500)
	{
		//printf("wm_command: erhalte %x ...\n", w);
		//int ID = w & 0x7F;
		int idx = (w - 0xE400);
		int n = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
		int port = DerPythonruf(PYTH_PPARAMS, PYTH_PORT, n, 0);
		if (port >= 0) DerPythonruf(PYTH_PPARAMS, PYTH_SPP_SETZEN, 4, idx); else DerPythonruf(PYTH_PPARAMS, PYTH_PPP_SETZEN, PN_PROGRAM, idx);

	}
	else if (w >= 0xE500 && w < 0xF000)
	{
		printf("wm_command: erhalte %x ...\n", w);
		int ID = w & 0x7F;
		Spurbefehl(0, 0, ID, 0, SPURBEFEHL_NEUES_MIDIVSTI);
	}
	else
	{
		switch (w)
		{
		case 0x109:
			assert(DiePartnameneingabe);
			[DiePartnameneingabe Start : self] ;
			break;
		case 0x100:
			Spurbefehl(0, (int)IOArrayname, SpurYPos, SpurXPos, SPURBEFEHL_ARRAY_LADEN);
			break;
		case 0x101:
			Spurbefehl(0, (int)IOArrayname, SpurYPos, SpurXPos, SPURBEFEHL_ARRAY_SPEICHERN);
			break;
		case 0x102:
			Spurbefehl(0, (int)IOArrayname, SpurYPos, SpurXPos, SPURBEFEHL_SYNTH_PART);
			break;
		case 0x103:
			Spurbefehl(0, 0, SpurYPos, SpurXPos, SPURBEFEHL_PART_PARAMETERFROST);
			break;
		case 0x104:
			editiere_Quantwerte(MeinDisplay, hWnd, &sqQuant, &sqBereich, &sqAttraktion, &sqSwing);
			break;
		case 0x105:
			if (sqQuant < 0) editiere_Quantwerte(MeinDisplay, hWnd, &sqQuant, &sqBereich, &sqAttraktion, &sqSwing);
			Spurbefehl(0, 0, SpurYPos, SpurXPos, SPURBEFEHL_SETZE_FOKUSPART);
			Spurfenster_quantisiert(0);
			break;
		case 0x106:
			if (sqQuant < 0) editiere_Quantwerte(MeinDisplay, hWnd, &sqQuant, &sqBereich, &sqAttraktion, &sqSwing);
			Spurbefehl(0, 0, SpurYPos, SpurXPos, SPURBEFEHL_SETZE_FOKUSPART);
			Spurfenster_quantisiert(1);
			break;
		case 0x107:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_SELEKTIEREN);
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_FREEZE_QUANT);
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_DESELEKTIEREN);
			break;
		case 0x108:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_SELEKTIEREN);
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_UNDO_QUANT);
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_DESELEKTIEREN);
			break;
		case 0x120:
			[self Autowiederholung : 16] ;
			break;
		case 0x121:
			[self Autowiederholung : 32] ;
			break;
		case 0x122:
			[self Autowiederholung : 64] ;
			break;
		case 0x123:
			[self Autowiederholung : 128] ;
			break;
		case 0x124:
			[self Autowiederholung : 256] ;
			break;
		case 0x200:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_NEUER_CLIP);
			break;
		case 0x201:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_CLIPEXPORT);
			break;
		}
	}
	return 0;
};
-(Spurliste*)ermittle_Spurliste { return MeineListe; };
@end

extern Spurfenster* DasSpurfenster;

int DLLIMPORT Mausmodus_des_Spurfensters()
{
	int mm = [DasSpurfenster Mausmodus];
	switch (mm)
	{
	case SMAUSMOD: return MAUSMODUS_SEL;
	case DMAUSMOD: return MAUSMODUS_DUP;
	case HMAUSMOD: return MAUSMODUS_SHIFT;
	case PMAUSMOD: return MAUSMODUS_SPALTEN;
	case WMAUSMOD: return MAUSMODUS_ZEICHNEN;
	case ZMAUSMOD: return MAUSMODUS_ZIEHEN;
	case RMAUSMOD: return MAUSMODUS_WIEDERHOLEN;
	case EMAUSMOD: return MAUSMODUS_LOESCHEN;
	case MMAUSMOD: return MAUSMODUS_VEREINEN;
	}
	return -1;
};

int DLLIMPORT x_Uebersetzung(int x)
{
	[DasSpurfenster uebersetze_X : x] ;
	return SpurXPos;
};

long long DLLIMPORT Tick_in_Frames_Uebersetzung(int x)
{
	return[DasSpurfenster uebersetze_Tick_in_Frames : x];
};

int DLLIMPORT Frames_in_Tick_Uebersetzung(long long x)
{
	return[DasSpurfenster uebersetze_Frames_in_Tick : x];
};

int DLLIMPORT y_Uebersetzung(int y)
{
	[DasSpurfenster uebersetze_Y : y] ;
	return SpurYPos;
};

void DLLIMPORT MIDIPartmenue_rufen(int x, int y)
{
	POINT p = { x + [[DasSpurfenster GetDisplayviereck]Left], y + [[DasSpurfenster GetDisplayviereck]Top] };
	ClientToScreen([DasSpurfenster GetHandle], &p);
	MIDIPartmenue_des_Spurfensters_zeigen([DasSpurfenster GetHandle], p.x, p.y);
};

void DLLIMPORT Audiopartmenue_rufen(int x, int y)
{
	POINT p = { x + [[DasSpurfenster GetDisplayviereck]Left], y + [[DasSpurfenster GetDisplayviereck]Top] };
	ClientToScreen([DasSpurfenster GetHandle], &p);
	Audiopartmenue_des_Spurfensters_zeigen([DasSpurfenster GetHandle], p.x, p.y);
};

int DLLIMPORT Quanttick_des_Spurfensters(int t)
{
	return[DasSpurfenster Quanttick:t];
};

int DLLIMPORT Quanttick_des_Spurfensters_aufgerundet(int t)
{
	return[DasSpurfenster Quanttick_aufgerundet:t];
};

int DLLIMPORT Schnappwert_des_Spurfensters()
{
	return[DasSpurfenster Schnappwert];
};

int DLLIMPORT Controllertyp_des_Spurfensters()
{
	return[DasSpurfenster Zeichenevent];
};

void DLLIMPORT Spurliste_schaltet_Aufnahmemodus_um(int Spurnummer)
{
	[[DasSpurfenster ermittle_Spurliste]Aufnahmemodus_umschalten:Spurnummer];
};

void DLLIMPORT Spurliste_schaltet_Aufnahmemodus_ein(int Spurnummer)
{
	[[DasSpurfenster ermittle_Spurliste]Aufnahmemodus_einschalten:Spurnummer];
};

void DLLIMPORT Spurliste_schaltet_Aufnahmemodus_aus(int Spurnummer)
{
	[[DasSpurfenster ermittle_Spurliste]Aufnahmemodus_ausschalten:Spurnummer];
};

void DLLIMPORT Spurliste_schaltet_Mutestatus_ein(int Spurnummer)
{
	[[DasSpurfenster ermittle_Spurliste]Mutestatus_einschalten:Spurnummer];
};

void DLLIMPORT Spurliste_schaltet_Mutestatus_aus(int Spurnummer)
{
	[[DasSpurfenster ermittle_Spurliste]Mutestatus_ausschalten:Spurnummer];
};

void DLLIMPORT Spurliste_schaltet_Solostatus_aus(int Spurnummer)
{
	[[DasSpurfenster ermittle_Spurliste]Solostatus_ausschalten:Spurnummer];
};

*/























