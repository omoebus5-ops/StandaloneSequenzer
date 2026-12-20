// -----------------------------------------------------------
//
// 
//				Pianofenster.cpp
// 
// 
// -----------------------------------------------------------

#include "Pianofenster.h"

Pianofenster::Pianofenster(HINSTANCE hInstance)
{
	MeineWerkzeuge = new Pianoeditorauswahl(hInstance);
	DieMausmodiwahl = new Pianomausmodifenster();
	MeinDisplay = new Pianodisplay();
}

Pianofenster::~Pianofenster()
{
	if (MeineWerkzeuge) delete MeineWerkzeuge;
	if (DieMausmodiwahl) delete DieMausmodiwahl;
	if (MeinDisplay) delete MeinDisplay;
}

void Pianofenster::On_Init()
{
	__super::On_Init();
	DieMausmodiwahl->StarteMitHandle(hWnd);
}

void Pianofenster::Display_anpassen(RECT* r)
{
	Display::neue_Grenzen(r);
	
	int Werkzeuge_Hoehe = 44;

	int ww = (int) (MeineGrenzen->Width() / 2);
	int wwm = Width - ww;

	int x0 = (int) MeineGrenzen->Left();
	int y0 = (int) MeineGrenzen->Top();

	RECT r0 = { x0, y0, x0 + ww, y0 + Werkzeuge_Hoehe };
	Werkzeugkasten.SetRect(&r0);
	MeineWerkzeuge->neue_Grenzen(Werkzeugkasten.GetRect());

	RECT r1a = { r0.right, y0, r0.right + wwm / 4, y0 + Werkzeuge_Hoehe };
	Mausmodikasten.SetRect(&r1a);
	DieMausmodiwahl->neue_Grenzen(Mausmodikasten.GetRect());
	// Mausmodikasten.verschirme(this->getParentHandle());
	// Mausmodikasten.entschirme(hWnd);
	SIZE sz = { (int) Mausmodikasten.Width(), (int) Mausmodikasten.Height() };
	DieMausmodiwahl->SetSize(&sz);
	if (DieMausmodiwahl->getHandle())
	{
		DieMausmodiwahl->Move((int) Mausmodikasten.Left(), (int) Mausmodikasten.Top(), sz.cx, sz.cy);
	}

	int dy0 = Werkzeuge_Hoehe; // +ZEITLEISTEHOEHE; // + TAKTLEISTEHOEHE;
	int dy1 = dy0 + y0;

	Displayviereck.SetRect(x0, dy1, x0 + (int) (MeineGrenzen->Width()), y0 + (int) (MeineGrenzen->Height()));
	MeinDisplay->neue_Grenzen(Displayviereck.GetRect());
	// [Displayviereck verschirme : [Parent GetHandle] ] ;
	// [Displayviereck entschirme : hWnd] ;

}

/*
{
	if (Width > 0)
	{

		//[Werkzeugkasten ausdrucken];
		[MeineWerkzeuge neue_Grenzen : [Werkzeugkasten GetRect] ] ;
		[MeineWerkzeuge planen] ;
		//[Listenviereck ausdrucken];
		[Werkzeugkasten verschirme : [Parent GetHandle] ] ;
		//[Listenviereck ausdrucken];
		[Werkzeugkasten entschirme : hWnd] ;

		[Mausmodikasten verschirme : [Parent GetHandle] ] ;
		[Mausmodikasten entschirme : hWnd] ;
		{
			SIZE sz = { [Mausmodikasten Width] ,[Mausmodikasten Height] };
			[DieMausmodiwahl SetSize : &sz] ;
			if ([DieMausmodiwahl GetHandle])[DieMausmodiwahl Move : [Mausmodikasten Left] : [Mausmodikasten Top] : sz.cx : sz.cy];
		}
		RECT r1b = { r1a.right, DisplayOrigin.y, r1a.right + wwm / 4, DisplayOrigin.y + Werkzeuge_Hoehe };
		[Aufloesungskasten SetRect : &r1b] ;
		[DieAufloesungswahl neue_Grenzen : [Aufloesungskasten GetRect] ] ;
		[Aufloesungskasten verschirme : [Parent GetHandle] ] ;
		[Aufloesungskasten entschirme : hWnd] ;
		{
			SIZE sz = { [Aufloesungskasten Width] ,[Aufloesungskasten Height] };
			[DieAufloesungswahl SetSize : &sz] ;
			if ([DieAufloesungswahl GetHandle])[DieAufloesungswahl Move : [Aufloesungskasten Left] : [Aufloesungskasten Top] : sz.cx : sz.cy];
		}
		RECT r1c = { r1b.right, DisplayOrigin.y, r1b.right + wwm / 4, DisplayOrigin.y + Werkzeuge_Hoehe };
		[Laengenkasten SetRect : &r1c] ;
		[DieLaengenwahl neue_Grenzen : [Laengenkasten GetRect] ] ;
		[Laengenkasten verschirme : [Parent GetHandle] ] ;
		[Laengenkasten entschirme : hWnd] ;
		{
			SIZE sz = { [Laengenkasten Width] ,[Laengenkasten Height] };
			[DieLaengenwahl SetSize : &sz] ;
			if ([DieLaengenwahl GetHandle])[DieLaengenwahl Move : [Laengenkasten Left] : [Laengenkasten Top] : sz.cx : sz.cy];
		}

		RECT r05 = { r1c.right, r1c.top, DisplayOrigin.x + Width, r1c.bottom };
		[Maustonhoehenviereck SetRect : &r05] ;
		[DieMaustonhoehen neue_Grenzen : [Maustonhoehenviereck GetRect] ] ;
		[Maustonhoehenviereck verschirme : [Parent GetHandle] ] ;
		[Maustonhoehenviereck entschirme : hWnd] ;
		{
			SIZE sz = { [Maustonhoehenviereck Width] ,[Maustonhoehenviereck Height] };
			[DieMaustonhoehen SetSize : &sz] ;
			if ([DieMaustonhoehen GetHandle])[DieMaustonhoehen Move : [Maustonhoehenviereck Left] : [Maustonhoehenviereck Top] : sz.cx : sz.cy];
		}

		int dym = Werkzeuge_Hoehe + ZEITLEISTEHOEHE + TAKTLEISTEHOEHE;
		int dy1 = dym + DisplayOrigin.y;

		[Displayviereck SetRect : DisplayOrigin.x : dy1 : DisplayOrigin.x + Width : DisplayOrigin.y + Height] ;
		[MeinDisplay neue_Grenzen : [Displayviereck GetRect] ] ;
		[Displayviereck verschirme : [Parent GetHandle] ] ;
		[Displayviereck entschirme : hWnd] ;

#ifdef PIANOFENSTERLOG
		printf("Pianofenster: Zeitleisten neu begrenzen...\n");
#endif
		if (Msecrect)[self Zeitleisten_neu_begrenzen];
	}
};
*/

void Pianofenster::planen()
{
	MeineWerkzeuge->planen();
}

	/*
#ifdef PIANOFENSTERLOG
	printf("Pianofenster: plane Display...\n");
#endif
	//[MeinDisplay planen];
	//[MeineMsecleiste planen];
	//[MeineTaktleiste planen];
#ifdef PIANOFENSTERLOG
	printf("Pianofenster: plane Mausmodiwahl ...\n");
#endif
	//[DieMausmodiwahl planen];
	//[DieAufloesungswahl planen];
	//[DieLaengenwahl planen];
	// selektierte_Spur ermittle_Spurlaenge TICKBASIS / width: Fensterviereck ZeiteinheitenProPixel * TICKBASIS /
	// setze_Geometrie: MeinHscroller

	//[DerVScroller setze_Geometrie: [self GetHeight] / Zeilenhoehe: 127];
	[self Fensterbalken_einstellen];
	*/

void Pianofenster::zeichnen()
{
	Graphics graphics(memDC);
	MeineWerkzeuge->zeichnen(&graphics);
	DieMausmodiwahl->zeichnen(&graphics);
	MeinDisplay->zeichne_Hintergrund(&graphics);
	MeinDisplay->zeichne_Vordergrund(&graphics);
}

/*
- (void)zeichnen
{
	[self Mutex_betreten] ;

	[self Schieber_anpassen] ;

	[MeineWerkzeuge zeichnen] ;
	[DieMausmodiwahl zeichnen] ;
	[DieAufloesungswahl zeichnen] ;
	[DieLaengenwahl zeichnen] ;
	[DieMaustonhoehen zeichnen] ;
	[MeinDisplay zeichne_Hintergrund] ;
	[self RefreshLeisten] ;
	[MeinDisplay zeichne_Vordergrund] ;
	[self zeichne_Partgrenzen] ;
	[self Mutex_verlassen] ;
};
*/

void Pianofenster::On_Paint(HDC dc)
{
	this->zeichnen();
	__super::On_Paint(dc);
}

void Pianofenster::OnLeftDown()
{
	__super::OnLeftDown();
	MESSAGE(L"MIDI-Buffer not yet installed!");
}

int Pianofenster::WindowStyle()
{
	return __super::WindowStyle() | WS_VSCROLL | WS_HSCROLL;
};


/*

// Pianofenster.m

#include "Pianofenster.h"
#include "../../C-Includes/Menu-Defs.h"
#include "../../C/ALE/ALE-Funcs.h"
#include "../../C/GUI/Werte.h"
#include "../../C-Includes/Macros.h"
#include "Quant-Dialog.h"

//#include "Iteratoren-Lib.h"??
int* ermittle_ALEZeiger(int n);
int ermittle_ALELaenge(int n);

extern Parthandler* DerParthandler;

#define RandLR 10 
#define Pianozeitleiste_Hoehe 30
#define Pianotaktleiste_Hoehe 70

#undef PIANOFENSTERLOG

int qQuant = -1;
int qBereich = -1;
int qAttraktion = -1;
int qSwing = -1;

typedef int (CALLBACK* Befehlscallback) (int, int, int, int, int);
extern Befehlscallback Spurbefehl;

static void Pianofenster_quantisiert(int m)
{
	if (qQuant >= 0) Spurbefehl(Quantwert(qQuant), qBereich, qAttraktion, qSwing, SPURBEFEHL_NOTEON_QUANT);
};

@implementation Pianofenster : Einzelspureditor
- (id)init : (Pythonruf)r
{
	if (!(self = [super init])) return nil;

	DerPythonruf = r;

	Mausmodus = SMAUSMOD;
	Snap = SNAP_8;
	Einfuegelaenge = SNAP_8;
	Zeilenhoehe = 10;
	autoscroll = YES;
	// kann eigentlich immer drinbleiben
	Einfuegetick = 0;

	return self;
};
-(void)On_Init
{
#ifdef PIANOFENSTERLOG
	printf("Pianofenster startet seine Subfenster...\n");
#endif

	[super On_Init];
	assert(hWnd); // Child-Windows können ohne Handle des Parent nicht erzeugt werden
	/// 		#ifdef Spurfensterlog
			printf("Pianofenster startet seine Subfenster...\n");
			#endif
	///
	Class class;
	class = (Class)objc_getClass("Viereck");
	Displayviereck = (id)class_createInstance(class, 0);
	Werkzeugkasten = (id)class_createInstance(class, 0);
	Mausmodikasten = (id)class_createInstance(class, 0);
	Aufloesungskasten = (id)class_createInstance(class, 0);
	Laengenkasten = (id)class_createInstance(class, 0);
	Maustonhoehenviereck = (id)class_createInstance(class, 0);

	[self obj_create : &MeineWerkzeuge : "Pianoeditorauswahl"] ;
	[MeineWerkzeuge init : HauptfensterDCHandle() : DerPythonruf] ;

	[self obj_create : &DieMausmodiwahl : "Pianomausmodifenster"] ;
	[DieMausmodiwahl init : HauptfensterDCHandle()] ;
	[DieMausmodiwahl Start : self] ;
	[self obj_create : &DieAufloesungswahl : "Pianoaufloesungsfenster"] ;
	[DieAufloesungswahl init : HauptfensterDCHandle()] ;
	[DieAufloesungswahl Start : self] ;
	[self obj_create : &DieLaengenwahl : "Pianolaengenfenster"] ;
	[DieLaengenwahl init : HauptfensterDCHandle()] ;
	[DieLaengenwahl Start : self] ;

	[self obj_create : &DieMaustonhoehen : "Pianomaustonhoehenfenster"] ;
	[DieMaustonhoehen init : HauptfensterDCHandle()] ;
	[DieMaustonhoehen Start : self] ;

	[self obj_create : &MeinDisplay : "Pianodisplay"] ;
	[MeinDisplay init : HauptfensterDCHandle() : DerPythonruf] ;
	[MeinDisplay Iteratoren_erzeugen] ;

	[DieMausmodiwahl SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "MAUSMODUSMENUE_PIANO")] ;
	[DieAufloesungswahl SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "SNAPMENUE")] ;
	[DieLaengenwahl SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "LAENGENMENUE")] ;
#ifdef PIANOFENSTERLOG
	printf("Pianofenster hat sich initialisiert...\n");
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
-(int)Einfuegetick { return Einfuegetick; };
-(void)setze_Startspalte: (int)n
{
	[super setze_Startspalte : n] ;
	[MeinDisplay setze_Starttick : n * TICKBASIS] ;
};
-(void)setze_Startzeile: (int)n
{
	[super setze_Startzeile : n] ;
	[MeinDisplay setze_Startzeile : n] ;
};
-(int)Startzeile { return Startzeile; };
-(int)Zeilenhoehe { return Zeilenhoehe; };
-(int)Mausmodus { return Mausmodus; };
-(int)Snap { return Snap; };
-(int)Einfuegelaenge { return Einfuegelaenge; };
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
-(void)setze_Einfuegelaenge: (int)w
{
	Einfuegelaenge = w;
	[DieLaengenwahl zeichnen] ;
	[Laengenkasten verschirme : hWnd] ;
	[Laengenkasten entschirme : [Parent GetHandle] ] ;
	InvalidateRect([Parent GetHandle], [Laengenkasten GetRect], 0);
	[Laengenkasten verschirme : [Parent GetHandle] ] ;
	[Laengenkasten entschirme : hWnd] ;
};
-(int)ermittle_Laengenticks { return Schnappwert(Einfuegelaenge); };
-(void)MinSize: (SIZE*)s { s->cx = 700; s->cy = 200; }; // ????
-(void)MaxSize: (SIZE*)s { s->cx = 1280; s->cy = 1048; }; // ????
-(void)StartSize: (SIZE*)s { [super StartSize : s] ; };
-(void)zeichne_Partgrenzen
{
	void* EifPart = DerParthandler->Fokuspart();
	assert(EifPart);
	int Farbwahl = 0;
	int selspur = DerParthandler->Fokusspurnummer();
	while (EifPart)
	{
		int Partstoppzeit, Partstartzeit;
		DerParthandler->Partgrenzen(EifPart, &Partstartzeit, &Partstoppzeit);
		[MeinDisplay zeichne_Einschnitt : Partstartzeit: Farbwahl] ;
		[MeinDisplay zeichne_Einschnitt : Partstoppzeit: Farbwahl++] ;
		EifPart = DerParthandler->naechster_Part(EifPart, selspur);
	}
};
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
	[self Schieber_anpassen] ;

	[MeinDisplay zeichne_Hintergrund] ;
	[MeinDisplay zeichne_Vordergrund] ;
	[self zeichne_Partgrenzen] ;
	InvalidateRect([Parent GetHandle], [MeinDisplay ermittle_Grenzen], 0);
	[self RefreshLeisten] ;
};
-(void)positioniere_Subfenster
{
};
-(int)aktualisieren: (int)Position : (int)laueft_die_Wiedergabe
{
	return[MeinDisplay aktualisieren : Position: laueft_die_Wiedergabe];
};
-(void)neue_Tonhoehenmaus: (int)y
{
	char c[64];
	int w = y;
	[MeinDisplay uebersetze_Y : c: &w] ;
	[DieMaustonhoehen zeichne_Text : c] ;
	[Maustonhoehenviereck verschirme : hWnd] ;
	[Maustonhoehenviereck entschirme : [Parent GetHandle] ] ;
	InvalidateRect([Parent GetHandle], [Maustonhoehenviereck GetRect], 0);
	[Maustonhoehenviereck verschirme : [Parent GetHandle] ] ;
	[Maustonhoehenviereck entschirme : hWnd] ;
};
-(void)Start: (Window*)p
{
#ifdef PIANOFENSTERLOG
	printf("Pianofenster: startet...\n");
#endif
	[super Start : p];
#ifdef PIANOFENSTERLOG
	printf("Pianofenster: ist gestartet...\n");
#endif
};
-(void)zeichne_Einfuegemarkierung
{
	[MeineTaktleiste zeichne_Positionsmarkierung : Einfuegetick] ;
};
-(void)loesche_Positionsmarkierung
{
	[MeineTaktleiste loesche_Positionsmarkierung] ;
};
-(void)setze_Positionstick: (int)t
{
	[MeineTaktleiste zeichne_Positionsmarkierung : t] ;
};
-(void)verschiebe_Starttick: (int)t
{
	[DerHScroller HPosition : t / TICKBASIS] ;
	[MeinDisplay setze_Starttick : [DerHScroller ermittle_Position] * TICKBASIS] ;
	[self RefreshAll] ;
	[MeineTaktleiste zeichne_Positionsmarkierung : t] ;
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
	[MeinDisplay vertikal_hineinzoomen] ;
	[self Fensterbalken_einstellen] ;
	DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
};
-(void)vertikal_hinauszoomen
{
	[MeinDisplay vertikal_hinauszoomen] ;
	[self Fensterbalken_einstellen] ;
	DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
};
-(void)Autoscroll
{
	if (!autoscroll) return;
	int tempSpur = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
	int tempKanal = DerPythonruf(PYTH_PPARAMS, PYTH_OUTKANAL, tempSpur, 0);
	BOOL Trommelkanalmodus = ermittle_Trommelkanalmodus();
	if (Trommelkanalmodus && tempKanal == 9)
	{
		DrummapIterator* DerDrummapIterator = [MeinDisplay ermittle_Iterator];
		assert(DerDrummapIterator);
		[DerDrummapIterator aktualisieren] ;
		int numTasten = [DerDrummapIterator ermittle_numTasten];
		Startzeile = 0;
		int Zentralzeile = numTasten >> 1;
		int Zeilen_pro_Schirm = [Displayviereck Height] / Zeilenhoehe;
		int neue_Startzeile = maximum(0, Zentralzeile - (Zeilen_pro_Schirm / 2));
		[self setze_Startzeile : neue_Startzeile] ;
	}
	else
	{
		int Startzeit = [MeinDisplay Pixel_zu_Tick : [MeinDisplay ermittle_Starttick] ];
		int as = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
		int Ton = suche_naechsten_ALE_Ton((ALE*)ermittle_ALEZeiger(as), ermittle_ALELaenge(as), Startzeit);
		if (Ton < 0) Ton = 64;
		Startzeile = 0;
		int Zentralzeile = ((127 - Ton) - Startzeile);
		int Zeilen_pro_Schirm = [Displayviereck Height] / Zeilenhoehe;
		int neue_Startzeile = maximum(0, Zentralzeile - (Zeilen_pro_Schirm / 2));
		[self setze_Startzeile : neue_Startzeile] ;
	}
	[self planen] ;
	[self zeichnen] ;
};

// void Pianofenster::Fokus()
// {
	// if (Umblaettermodus) return;
	// BeginneMIDIDatenzugriff();
	// MIDISpur* ms            = GlobalesMIDIEnsemble->ermittle_Spur(selektierte_Spur);
	// MIDISubspur* mss        = ms->ermittle_Subspur(ermittle_aktiven_Lokatorkontext());
	// for (int i = 0; i < mss->ermittle_Anzahl_Eintraege(); i++)
	// {
		// MIDIEintrag* nme = mss->ermittle_Eintrag(i);
		// if (nme && nme->ist_selektiert())
		// {
			// Startzeile = 0;
			// int Zentralzeile = Taste_zu_Zeile(nme->ermittle_Val1());
			// int Anfangszeile = maximum(0, (int) Zentralzeile - (int) (Zeilen_pro_Schirm / 2));
			// Startzeile       = Anfangszeile;
			// Startzeit        = maximum(0, nme->ermittle_Zeit() - TICKBASIS);
			// Fenster_einstellen();
			// zeichne();
			// VorlageCanvasfenster::alles_neuzeichnen();
			// break;
		// }
	// }
	// BeendeMIDIDatenzugriff();
// }
-(int)wm_timer: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	if ([self ist_sichtbar])[MeinAnimator OnTimer];
	return 0;
};
-(int)Quanttick: (int)t
{
	return quantisiere(Schnappwert([self Snap]), t + 1);
};
-(int)Quanttick_aufgerundet: (int)t
{
	return quantisiere_aufgerundet(Schnappwert([self Snap]), t + 1);
};
-(void)Darstellungsmodus_umschalten: (BOOL)b
{
	//[MeinDisplay Darstellungsmodus_umschalten: b];
};
-(void)zeichne_Taktstriche
{
	[MeineTaktleiste zeichne_Taktstriche] ;
};
-(void)Positionsdarstellung_aktualisieren { [MeinAnimator Darstellung_aktualisieren] ; };
-(void)OnLeftDown
{
	if ([Werkzeugkasten innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		[MeineWerkzeuge OnLeftDown : letzte_Mausposition.x - [Werkzeugkasten Left]] ;
	}

	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		//[Displayviereck ausdrucken];
///             [self uebersetze_X: letzte_Mausposition.x - [Displayviereck Left]];
			[self uebersetze_Y: letzte_Mausposition.y - [Displayviereck Top]];
			if (SpurXPos >= 0 && SpurYPos >= 0)
			{
				DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR_AENDERN, SpurYPos, 0);
				Spurbefehl(0, 0, SpurYPos, SpurXPos, SPURBEFEHL_ARRANGEUR_RUFEN);
			} ///
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnLeftDown : [Parent GetHandle] : &p] ;
	}
};
-(void)OnLeftUp
{
	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnLeftUp : [Parent GetHandle] : &p] ;
		DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
		InvalidateRect([Parent GetHandle], [MeinDisplay ermittle_Grenzen], 0);
	}
};
-(void)OnMove
{
	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		// printf("Pianofenster: OnMove");
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnMove : [Parent GetHandle] : &p] ;
		InvalidateRect([Parent GetHandle], [MeinDisplay ermittle_Grenzen], 0);
		// printf("...\n");
	}
};
-(void)OnRightDown
{
	if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
	{
		POINT p = { letzte_Mausposition.x - [Displayviereck Left], letzte_Mausposition.y - [Displayviereck Top] };
		[MeinDisplay OnRightDown : [Parent GetHandle] : &p] ;
	}
};
-(void)OnHover: (int)x : (int)y
{
	if ([Displayviereck innerhalb : x: y])
	{
		POINT p = { x - [Displayviereck Left], y - [Displayviereck Top] };
		[MeinDisplay OnHover : p.x : p.y] ;
	}
};
-(int)wm_command: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	{
		switch (w)
		{
		case 0x100:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_SELEKTIEREN);
			//[self zeichnen];
			//[self RefreshAll];
			break;
		case 0x101:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_TASTEN_DESELEKTIEREN);
			//[self zeichnen];
			//[self RefreshAll];
			break;
		case 0x102:
			editiere_Quantwerte(MeinDisplay, hWnd, &qQuant, &qBereich, &qAttraktion, &qSwing);
			break;
		case 0x103:
			if (qQuant < 0) editiere_Quantwerte(MeinDisplay, hWnd, &qQuant, &qBereich, &qAttraktion, &qSwing);
			Pianofenster_quantisiert(0);
			break;
		case 0x104:
			if (qQuant < 0) editiere_Quantwerte(MeinDisplay, hWnd, &qQuant, &qBereich, &qAttraktion, &qSwing);
			Pianofenster_quantisiert(1);
			break;
		case 0x107:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_FREEZE_QUANT);
			break;
		case 0x108:
			Spurbefehl(0, 0, 0, 0, SPURBEFEHL_UNDO_QUANT);
			break;
		}
	}
	return 0;
};
@end

extern Pianofenster* DasPianofenster;

int DLLIMPORT Mausmodus_des_Pianofensters()
{
	int mm = [DasPianofenster Mausmodus];
	switch (mm)
	{
	case SMAUSMOD: return MAUSMODUS_SEL;
	case DMAUSMOD: return MAUSMODUS_DUP;
	case HMAUSMOD: return MAUSMODUS_SHIFT;
	case PMAUSMOD: return MAUSMODUS_SPALTEN;
	case WMAUSMOD: return MAUSMODUS_ZEICHNEN;
	case EMAUSMOD: return MAUSMODUS_LOESCHEN;
	case ZMAUSMOD: return MAUSMODUS_ZIEHEN;
	}
	return -1;
};

int DLLIMPORT Quanttick_des_Pianofensters(int t)
{
	return[DasPianofenster Quanttick : t];
};

int DLLIMPORT Quanttick_des_Pianofensters_aufgerundet(int t)
{
	return[DasPianofenster Quanttick_aufgerundet : t];
};

int DLLIMPORT Laengenticks_des_Pianofensters()
{
	return[DasPianofenster ermittle_Laengenticks];
};

void DLLIMPORT Pianomenue_rufen(int x, int y)
{
	POINT p = { x + [[DasPianofenster GetDisplayviereck]Left], y + [[DasPianofenster GetDisplayviereck]Top] };
	ClientToScreen([DasPianofenster GetHandle], &p);
	Menue_des_Pianofensters_zeigen([DasPianofenster GetHandle], p.x, p.y);
};

*/














