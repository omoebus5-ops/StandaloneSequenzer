// Listenfenster.cpp

#include <assert.h>
#include <windows.h>
#include "winuser.h"

#include "../../DieMappe/StandaloneApp/Resource.h"

#include "Listenfenster.h"

extern void alle_Sequenzerfenster_neuzeichnen();

void Tickanzeige::planen()
{
	assert(MeineGrenzen->Width() > 0);
	float h = MeineGrenzen->Height();
	RectF* r = MeineGrenzen->GetRect();
	const int Breite_Rand = 20;
	Tickviereck.SetRect(r->GetLeft() + Breite_Rand, r->GetTop(), r->GetRight() - Breite_Rand, r->GetBottom());
	Plusviereck.SetRect(r->GetRight() - Breite_Rand, r->GetTop(), r->GetRight(), r->GetTop() + h / 2);
	Plusplusviereck.SetRect(r->GetRight() - Breite_Rand, r->GetTop() + h / 2, r->GetRight(), r->GetBottom());
	Minusviereck.SetRect(r->GetLeft(), r->GetTop(), r->GetLeft() + Breite_Rand, r->GetTop() + h / 2);
	Minusminusviereck.SetRect(r->GetLeft(), r->GetTop() + h / 2, r->GetLeft() + Breite_Rand, r->GetBottom());

	// Tickviereck.reduzieren_um(2);
}

void Tickanzeige::zeichnen(Graphics* graphics)
{
	Tick = MeinListenfenster->Einfuegetick;
	if (Tick != alter_Tick)
	{
		Pen	linienPen(this->ermittle_Linienfarbe());
		SolidBrush hintergrundBrush(this->ermittle_Hintergrundfarbe());

		alter_Tick = Tick;

		graphics->FillRectangle(&hintergrundBrush, *Tickviereck.GetRect());
		graphics->DrawRectangle(&linienPen, *Tickviereck.GetRect());

		RectF r0 = *Tickviereck.GetRect();
		r0.Inflate((float) - 2, (float) -2);
		graphics->DrawRectangle(&linienPen, r0);

		FontFamily  fontFamily(L"Arial");
		Font        font1(&fontFamily, NORMALER_FONT, FontStyleRegular, UnitPixel);
		Font        font2(&fontFamily, SEHR_KLEINER_FONT, FontStyleRegular, UnitPixel);

		SolidBrush textBrush(this->ermittle_Positionsfarbe());

		StringFormat format;
		format.SetAlignment(StringAlignmentCenter);
		format.SetLineAlignment(StringAlignmentCenter);

		const WCHAR* cc1 = MeinListenfenster->erzeuge_Taktstring(Tick);
		graphics->DrawString(cc1, (int) wcslen(cc1), &font1, *Tickviereck.GetRect(), &format, &textBrush);

		graphics->DrawRectangle(&linienPen, *Plusviereck.GetRect());
		const WCHAR* cc2 = L"T+";
		graphics->DrawString(cc2, (int) wcslen(cc2), &font2, *Plusviereck.GetRect(), &format, &textBrush);

		graphics->DrawRectangle(&linienPen, *Plusplusviereck.GetRect());
		const WCHAR* cc3 = L"Q+";
		graphics->DrawString(cc3, (int) wcslen(cc3), &font2, *Plusplusviereck.GetRect(), &format, &textBrush);

		graphics->DrawRectangle(&linienPen, *Minusviereck.GetRect());
		const WCHAR* cc4 = L"T-";
		graphics->DrawString(cc4, (int) wcslen(cc4), &font2, *Minusviereck.GetRect(), &format, &textBrush);

		graphics->DrawRectangle(&linienPen, *Minusminusviereck.GetRect());
		const WCHAR* cc5 = L"Q-";
		graphics->DrawString(cc5, (int) wcslen(cc5), &font2, *Minusminusviereck.GetRect(), &format, &textBrush);
	}
}

void Tickanzeige::Maus_unten_links(int x, int y)
{
	x += (int) MeineGrenzen->Left();
	y += (int) MeineGrenzen->Top();
	if (Plusviereck.innerhalb(x, y))
	{
		MeinListenfenster->setze_Einfuegetick(1 + MeinListenfenster->Einfuegetick);
	}
	else if (Plusplusviereck.innerhalb(x, y))
	{
		MeinListenfenster->setze_Einfuegetick((TICKBASIS / 8) + MeinListenfenster->Einfuegetick);
	}
	else if (Minusviereck.innerhalb(x, y))
	{
		MeinListenfenster->setze_Einfuegetick(maximum(0, MeinListenfenster->Einfuegetick - 1));
	}
	else if (Minusminusviereck.innerhalb(x, y))
	{
		MeinListenfenster->setze_Einfuegetick(maximum(0, MeinListenfenster->Einfuegetick - (TICKBASIS / 8)));
	}
}

Listenwerkzeuge::Listenwerkzeuge(HINSTANCE hInstance)
{
	this->Anzahl_Knoepfe = 5;
	s.cx = 40; s.cy = 26;

	BMPHandles[0] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP9));  // Schrittpfeil_unten
	BMPHandles[1] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP10)); // Schrittpfeil_oben
	BMPHandles[2] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP11)); // Liste_einfuegen
	BMPHandles[3] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP12)); // Liste_loeschen
	BMPHandles[4] = LoadBitmapW(hInstance, MAKEINTRESOURCE(IDB_BITMAP13)); // Eventfilter

	assert(BMPHandles[0]);
}
Listenwerkzeuge::~Listenwerkzeuge()
{
}

int Listenwerkzeuge::Maus_unten_links(int x)
{
	return xrel(x) / Kastenbreite;
};

Listenfenster::Listenfenster(HINSTANCE hInstance)
{
	MeineWerkzeuge = new Listenwerkzeuge(hInstance);
	MeinDisplay = new Listendisplay();
	DieTickanzeige = new Tickanzeige(this);
	DieTypauswahl = new Menueknopf();

	this->SetOrigin(100, 100);
	SIZE s1 = { 600, 200 };
	this->SetSize(&s1);

	HMENU TypauswahlMenu = CreatePopupMenu();
	// InsertMenuItem(TypauswahlMenu, 0, TRUE, 0); // Icon + Text (optional)
	AppendMenuA(TypauswahlMenu, MF_STRING, 0, "Note");
	AppendMenuA(TypauswahlMenu, MF_STRING, 1, "Key Pressure");
	AppendMenuA(TypauswahlMenu, MF_STRING, 2, "Controller");

	this->SetPopupBar(TypauswahlMenu);

	this->Iteratoren_erzeugen();
	Taktstring = new WCHAR[64];
}

Listenfenster::~Listenfenster()
{
	delete Taktstring;
	this->Iteratoren_zerstoeren();

	if (MeineWerkzeuge) delete MeineWerkzeuge;
	if (MeinDisplay) delete MeinDisplay;
	if (DieTickanzeige) delete DieTickanzeige;
	if (DieTypauswahl) delete DieTypauswahl;
}

void Listenfenster::Iteratoren_erzeugen()
{
	Taktiterator = neue_Taktiteration(0);
}

void Listenfenster::Iteratoren_zerstoeren()
{
	Taktiteration_beendet(Taktiterator);
}

const WCHAR* Listenfenster::erzeuge_Taktstring(int Tick)
{
	Taktzaehler* ti = this->Taktiterator;
	assert(ti);
	Taktiteration_auf_Tick(ti, Tick);
	int tz = aktuelle_Taktzeit(ti);
	int tn = aktuelle_Taktnummer(ti);

	assert(Taktstring);
	neuer_Seqtickname(Tick - tz);
	const WCHAR* tickstr = Seqtickname.c_str();
	swprintf_s(Taktstring, 64, L"%d %s", tn, tickstr);
	return Taktstring;
}

void Listenfenster::positioniere_Display()
{
	RectF r0 = *ermittle_Grenzen();
	float dym = (float) WerkzeugHoehe;
	RectF obereHaelfte = { r0.X, r0.Y, r0.Width, r0.Height - dym };
	RectF untereHaelfteLinks = { r0.X, r0.Y + r0.Height - dym, (float) Tickanzeigenbreite - 2, dym };
	RectF untereHaelfteMitte = { (float) Tickanzeigenbreite + 2, untereHaelfteLinks.GetTop(), obereHaelfte.Width - (Typauswahlbreite + 2) - (Tickanzeigenbreite + 2), dym};
	RectF untereHaelfteRechts = { untereHaelfteMitte.GetRight() + 2, untereHaelfteMitte.GetTop(), (float) Typauswahlbreite - 2, untereHaelfteMitte.Height };
	Displayviereck.SetRect(&obereHaelfte);
	Tickanzeigeviereck.SetRect(&untereHaelfteLinks);
	Werkzeugviereck.SetRect(&untereHaelfteMitte);
	Typauswahlviereck.SetRect(&untereHaelfteRechts);

	MeineWerkzeuge->neue_Grenzen(Werkzeugviereck.GetRect());
	MeineWerkzeuge->planen();

	DieTickanzeige->neue_Grenzen(Tickanzeigeviereck.GetRect());
	DieTickanzeige->planen();

	MeinDisplay->neue_Grenzen(Displayviereck.GetRect());
	MeinDisplay->planen();

	DieTypauswahl->neue_Grenzen(Typauswahlviereck.GetRect());

	/*
	int dy1 = dym + DisplayOrigin.y;
	[Displayviereck SetRect : DisplayOrigin.x : dy1 : DisplayOrigin.x + Width : DisplayOrigin.y + Height] ;
	if ([MeinDisplay ermittle_Grenzen])
	{
		[MeinDisplay neue_Grenzen : [Displayviereck GetRect] ] ;
		[MeinDisplay planen] ;
	}
	[Displayviereck verschirme : [Parent GetHandle] ] ;
	[Displayviereck entschirme : hWnd] ;
	*/
};

void Listenfenster::Display_anpassen(RECT* r)
{
	Display::neue_Grenzen(r);
	this->positioniere_Display();
}

void Listenfenster::planen()
{
	MeineWerkzeuge->planen();
	MeinDisplay->planen();
}

void Listenfenster::zeichnen()
{
	Graphics graphics(memDC);
	MeineWerkzeuge->zeichnen(&graphics);
	MeinDisplay->zeichnen(&graphics);
	DieTickanzeige->zeichnen(&graphics);	
	DieTypauswahl->zeichnen(&graphics, L"Note");
}

void Listenfenster::Standardereignis_erzeugen()
{ 
	Ereignis_einfuegen(Einfuegetick, 0x403C90, TICKBASIS);
	alle_Sequenzerfenster_neuzeichnen();
}

/*
	elif e == 32: # SPURBEFEHL_EREIGNIS_EINFUEGEN
		zeit = a
		#print "einfuegen"
		tick = libMIDI.Partfokussierung_aufheben()
		wenn_noetig_abschalten()
		libMIDI.Ereignis_einfuegen(zeit, b, c)
		libMIDI.Part_fokussieren(tick)
		libMIDI.generiere_MasterALE()
		libSeq.Daten_aller_Spuren_ueberspielen()
		wenn_noetig_anschalten()
		libLeinwand.Hauptfenster_neuzeichnen()
*/

/*
- (void)Standardereignis_erzeugen
{
	int Typ = [DieTypauswahl Einfuegetyp];
	switch (Typ)
	{
	case 0: 	Spurbefehl(Einfuegetick, 0x404090, TICKBASIS, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 1: 	Spurbefehl(Einfuegetick, 0x4040A0, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 2: 	Spurbefehl(Einfuegetick, 0x7F07B0, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 3: 	Spurbefehl(Einfuegetick, 0x0000C0, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 4: 	Spurbefehl(Einfuegetick, 0x0040D0, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 5: 	Spurbefehl(Einfuegetick, 0x4000E0, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 6: 	Spurbefehl(Einfuegetick, 0x000051, 120000, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 7: 	Spurbefehl(Einfuegetick, 0x000058, 0x0402, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 8: 	Spurbefehl(Einfuegetick, 0x000059, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN); break;
	case 9:		Spurbefehl(Einfuegetick, StatText, (int)"***", 0, SPURBEFEHL_TEXTEREIGNIS_EINFUEGEN); break;
	case 10:	Spurbefehl(Einfuegetick, StatLyrics, (int)"***", 0, SPURBEFEHL_TEXTEREIGNIS_EINFUEGEN); break;
	case 11:	Spurbefehl(Einfuegetick, StatMarker, (int)"***", 0, SPURBEFEHL_TEXTEREIGNIS_EINFUEGEN); break;
	}
	/ alle_Sequenzerfenster_neuzeichnen(1); /
};
*/

void Listenfenster::On_Paint(HDC dc)
{
	this->zeichnen();
	__super::On_Paint(dc);
}

void Listenfenster::OnLeftDown()
{
	if (Tickanzeigeviereck.innerhalb(letzte_Mausposition.x, letzte_Mausposition.y))
	{
		int x = (int) (letzte_Mausposition.x - Tickanzeigeviereck.Left());
		int y = (int) (letzte_Mausposition.y - Tickanzeigeviereck.Top());
		DieTickanzeige->Maus_unten_links(x, y);
		// InvalidateRect(HauptfensterHandle(), [DieTickanzeige ermittle_Grenzen], 0);
		this->Paint();
		return;
	}

	if (Displayviereck.innerhalb(letzte_Mausposition.x, letzte_Mausposition.y))
	{
		// MeinDisplay->Maus_unten_links(letzte_Mausposition.x - (int) Displayviereck.Left(), letzte_Mausposition.y - (int) Displayviereck.Top());
	}

	int w = MeineWerkzeuge->Maus_unten_links(letzte_Mausposition.x);
	switch (w)
	{
	case 2: Standardereignis_erzeugen(); break;
		// case 0: this->Playaktion(); break;
		// case 1: [self Stoppaktion] ; break;
		// case 2: [self Fortsetzaktion] ; break;
		// case 3: [self Aufnahmeaktion] ; break;
	}
}

void Listenfenster::OnRightDown()
{
	MeinDisplay->Maus_unten_rechts(getParentHandle(), letzte_Mausposition.x, letzte_Mausposition.y);
}

/*

	-(void)OnLeftDown
	{
		if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[MeinDisplay OnLeftDown : letzte_Mausposition.x - [Displayviereck Left] : letzte_Mausposition.y - [Displayviereck Top]] ;
			InvalidateRect(HauptfensterHandle(), [MeinDisplay ermittle_Grenzen], 0);
		}
		if ([Tickanzeigeviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[DieTickanzeige OnLeftDown : letzte_Mausposition.x - [Tickanzeigeviereck Left] : letzte_Mausposition.y - [Tickanzeigeviereck Top]] ;
			InvalidateRect(HauptfensterHandle(), [DieTickanzeige ermittle_Grenzen], 0);
		}
		if ([Werkzeugviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[MeineWerkzeuge OnLeftDown : letzte_Mausposition.x - [Werkzeugviereck Left]] ;
		}
		if ([Typauswahlviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[DieTypauswahl OnLeftDown : letzte_Mausposition.x - [Typauswahlviereck Left]] ;
		}
		if ([Typfilterviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[DasTypfilter OnLeftDown : letzte_Mausposition.x - [Typauswahlviereck Left]] ;
		}
	};

*/

/*
* 
* 
* 
* 
// Listenfenster.m

#include "Listenfenster.h"
//#include "../../C/MIDIDaten/MIDIDaten-Lib.h"
#include "../../C/ALE/ALE-Funcs.h"
#include "../../C-Includes/Macros.h"
#include "../../C/Grafik/Fonts.h"
//#include "../../C/Rahmen/Rahmen.h"
//#include "../../C/GUI/Tips.h"
#include "../Hauptfenster.h"
#include "Iteratoren-Lib.h"

typedef int (CALLBACK *Befehlscallback) (int, int, int, int, int);
extern Befehlscallback Spurbefehl;

#undef LISTENFENSTERLOG

Listenfenster* DasListenfenster;

@implementation Tickanzeige : Display
- (id) init
	{
		if (!(self = [super init])) return nil;

		Class class;

		class = (Class) objc_getClass("Viereck");
		Tickviereck 		= (id) class_createInstance(class, 0);
		Plusviereck 		= (id) class_createInstance(class, 0);
		Plusplusviereck 	= (id) class_createInstance(class, 0);
		Minusviereck 		= (id) class_createInstance(class, 0);
		Minusminusviereck 	= (id) class_createInstance(class, 0);

		[Tickviereck 		init];
		[Plusviereck 		init];
		[Plusplusviereck 	init];
		[Minusviereck 		init];
		[Minusminusviereck 	init];

		//Tiptext = Luatipp(0, "Tickanzeigetipp");

		[self zuruecksetzen];

		return self;
	};
- (void) MaxSize: (SIZE*) s
	{
		/Listenfenster* lf = (Listenfenster*) Parent;
		WINSIZE s2;
		[lf MaxSize: &s2];
		s->cx = (s2.w / 2) / 3;
		s->cy = [lf Werkzeuge_Hoehe];/
	};
	-(void)zuruecksetzen
	{
		alter_Tick = -9999;
	};
	-(int)wm_timer: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
	{
		//[self planen_und_zeichnen];
		return 0;
	};
	-(void)OnLeftUp
	{
	};
	@end

		@implementation Listenfenster : Kinderrahmenfenster
		- (id)init : (Pythonruf)r
	{
		if (!(self = [super init])) return nil;

		DerPythonruf = r;

		Class class;
		class = (Class)objc_getClass("Listendisplay");
		MeinDisplay = (id)class_createInstance(class, 0);
		assert(MeinDisplay);

		const char* cln = "Viereck";
		[self obj_create : &Werkzeugviereck : cln] ;
		[self obj_create : &Tickanzeigeviereck : cln] ;
		[self obj_create : &Displayviereck : cln] ;
		[self obj_create : &Typauswahlviereck : cln] ;
		[self obj_create : &Typfilterviereck : cln] ;

		class = (Class)objc_getClass("Listenanimator");
		MeinAnimator = (id)class_createInstance(class, 0);
		[MeinAnimator init : MeinDisplay: DerPythonruf] ;

		int i; for (i = 0; i < 256; i++) DasFilter[i] = NO;

		return self;
	};
	// - (HICON) DefaultIcon
		// { 
			// return LoadIcon(GetModuleHandle(NULL), "A"); 
		// };
	-(void*)Taktiterator { return Taktiterator; };
	-(void)On_Init
	{
		[super On_Init] ;
		//self->Werkzeuge_Hoehe = 146;
		assert(hWnd); // Child-Windows können ohne Handle des Parent nicht erzeugt werden

		[self Iteratoren_erzeugen] ;

		[self obj_create : &MeineWerkzeuge : "Listeneditorauswahl"] ;
		[MeineWerkzeuge init : HauptfensterDCHandle() : DerPythonruf] ;

#ifdef LISTENFENSTERLOG
		printf("starte Typfilterdisplay...\n");
#endif
		[self obj_create : &DieTypauswahl : "Einfuegetypauswahl"];
		[DieTypauswahl init : HauptfensterDCHandle()] ;
		[self obj_create : &DasTypfilter : "Typfilterauswahl"] ;
		[DasTypfilter init : HauptfensterDCHandle()] ;

#ifdef LISTENFENSTERLOG
		printf("starte Listenfensterdisplay...\n");
#endif
		[MeinDisplay init : HauptfensterDCHandle()];
		[MeinDisplay Iteratoren_erzeugen] ;
#ifdef LISTENFENSTERLOG
		printf("starte Tickanzeige...\n");
#endif
		[self obj_create : &DieTickanzeige : "Tickanzeige"];
		[DieTickanzeige init : HauptfensterDCHandle()] ;
	};
	-(void)On_Done
	{
		[super On_Done] ;
		[self Iteratoren_zerstoeren] ;
		[MeinDisplay Iteratoren_zerstoeren] ;
	};
	-(int)WindowStyle { return[super WindowStyle] | WS_VSCROLL /| WS_THICKFRAME/; };
	-(void)MinSize: (SIZE*)s { s->cx = 700; s->cy = 500; };
	-(void)MaxSize: (SIZE*)s { s->cx = 1280; s->cy = 1048; };
	-(void)StartSize: (SIZE*)s {};
	-(void)setze_Startzeile: (int)y
	{
		[super setze_Startzeile : y] ;
		[MeinDisplay setze_Startzeile : y] ;
	};
	-(void)bemesse_Subfenster
	{
		RECT r0 = { DisplayOrigin.x + Width / 2 / 3, DisplayOrigin.y, DisplayOrigin.x + Width / 2, DisplayOrigin.y + Werkzeuge_Hoehe };
		[Werkzeugviereck SetRect : &r0] ;
		//[Werkzeugkasten ausdrucken];
		[MeineWerkzeuge neue_Grenzen : [Werkzeugviereck GetRect] ] ;
		[MeineWerkzeuge planen] ;
		[Werkzeugviereck verschirme : [Parent GetHandle] ] ;
		[Werkzeugviereck entschirme : hWnd] ;
		RECT r1a = { r0.right, DisplayOrigin.y, DisplayOrigin.x + Width, DisplayOrigin.y + Werkzeuge_Hoehe / 2 };
		RECT r1b = { r0.right, r1a.bottom, DisplayOrigin.x + Width, DisplayOrigin.y + Werkzeuge_Hoehe };

		[Typauswahlviereck SetRect : &r1a] ;
		[DieTypauswahl neue_Grenzen : [Typauswahlviereck GetRect] ] ;
		[DieTypauswahl planen] ;
		[Typauswahlviereck verschirme : [Parent GetHandle] ] ;
		[Typauswahlviereck entschirme : hWnd] ;

		[Typfilterviereck SetRect : &r1b] ;
		[DasTypfilter neue_Grenzen : [Typfilterviereck GetRect] ] ;
		[DasTypfilter planen] ;
		[Typfilterviereck verschirme : [Parent GetHandle] ] ;
		[Typfilterviereck entschirme : hWnd] ;

		RECT r0a = { DisplayOrigin.x, r0.top + 2, r0.left, r0.bottom - 2 };
		[Tickanzeigeviereck SetRect : &r0a] ;
		[DieTickanzeige neue_Grenzen : [Tickanzeigeviereck GetRect] ] ;
		[DieTickanzeige planen] ;
		[Tickanzeigeviereck verschirme : [Parent GetHandle] ] ;
		[Tickanzeigeviereck entschirme : hWnd] ;
		/*assert(Width > 0);
		SIZE s = { Width / 2, Werkzeuge_Hoehe };
		s.cy = Werkzeuge_Hoehe / 2;
		[DieTypauswahl  SetSize: &s];
		[DasTypfilter   SetSize: &s];
		[Werkzeugviereck SetRect: s.cx / 3: 0: s.w: Werkzeuge_Hoehe];
		WINSIZE s2 = { [Werkzeugviereck Width], Werkzeuge_Hoehe };
		[MeineWerkzeuge SetSize: &s2];
		[Tickanzeigeviereck SetRect: 0: 0: s.cx / 3: Werkzeuge_Hoehe];
		WINSIZE s3 = { [Tickanzeigeviereck Width], Werkzeuge_Hoehe };
		assert([Tickanzeigeviereck Width] > 0);
		[DieTickanzeige SetSize: &s3];
		assert([DieTickanzeige GetWidth] > 0);
		[MeineWerkzeuge planen];
		[DieTypauswahl  planen];
		[DasTypfilter   planen];/
	};
	-(void)positioniere_Subfenster
	{
		/[MeineWerkzeuge Move: [Werkzeugviereck Left]: [Werkzeugviereck Top]: [Werkzeugviereck Width]: [Werkzeugviereck Height]];
		[DieTickanzeige Move: [Tickanzeigeviereck Left]: [Tickanzeigeviereck Top]: [Tickanzeigeviereck Width]: [Tickanzeigeviereck Height]];
		[DieTypauswahl	Move: Width / 2: 0: Width / 2: Werkzeuge_Hoehe / 2];
		[DasTypfilter   Move: Width / 2: Werkzeuge_Hoehe / 2: Width / 2: Werkzeuge_Hoehe / 2];
		[MeinDisplay    Move: DisplayOrigin.x: DisplayOrigin.y: DisplaySize.w: DisplaySize.h];/
	};
	-(const char*)WindowTitle { return "List Editor"; };
	-(void)planen
	{
		[MeinDisplay planen] ;
		[DieTickanzeige planen] ;
	};
	-(void)On_Size: (int)w
	{
		if (Width > 0)
		{
#ifdef LISTENFENSTERLOG
			printf("On Size: Listenfenster...\n");
#endif
			[self positioniere_Display];
			[self bemesse_Subfenster] ;
			/[self positioniere_Subfenster];
			[self planen];
			[self zeichnen];/
		}
	};
	-(void)RefreshAll
	{
		int sel = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
		ALE* alez = (ALE*)DerPythonruf(PYTH_GLOBAL, PYTH_ERMITTLE_ALEZEIGER, sel, 0);
		int alel = DerPythonruf(PYTH_GLOBAL, PYTH_ERMITTLE_ALELAENGE, sel, 0);
		int Gesamtlaenge_ALEListe = ALEs_abzaehlen(alez, alel, (char*)DasFilter);
		[DerVScroller setze_Geometrie : [MeinDisplay Zeilenanzahl] : Gesamtlaenge_ALEListe] ;
		int pos = [MeinDisplay ermittle_Startzeile];
		[DerVScroller setze_Position : pos] ;
		[self setze_Startzeile : pos] ;
		[self Fensterbalken_einstellen] ;

		[MeinDisplay zeichne_Hintergrund] ;
		[MeinDisplay zeichne_Vordergrund : sel] ;
		InvalidateRect([Parent GetHandle], [MeinDisplay ermittle_Grenzen], 0);
	};
	-(void) zeichnen
	{
		[MeinDisplay zeichne_Hintergrund] ;
		int sel = DerPythonruf(PYTH_GLOBAL, PYTH_SELSPUR, 0, 0);
		[MeinDisplay zeichne_Vordergrund : sel] ;
		ALE* alez = (ALE*)DerPythonruf(PYTH_GLOBAL, PYTH_ERMITTLE_ALEZEIGER, sel, 0);
		int alel = DerPythonruf(PYTH_GLOBAL, PYTH_ERMITTLE_ALELAENGE, sel, 0);
		int Gesamtlaenge_ALEListe = ALEs_abzaehlen(alez, alel, (char*)DasFilter);
#ifdef LISTENFENSTERLOG
		printf("zeichne Listenfenster mit Zeilenanzahl %d bei Gesamtlaenge %d ...\n", [MeinDisplay Zeilenanzahl], Gesamtlaenge_ALEListe);
#endif
		[DerVScroller setze_Geometrie : [MeinDisplay Zeilenanzahl] : Gesamtlaenge_ALEListe];
		[self Fensterbalken_einstellen] ;

		[MeineWerkzeuge zeichnen] ;
		[DieTickanzeige zeichnen] ;
		[DieTypauswahl zeichnen] ;
		[DasTypfilter zeichnen] ;
		/[self zeichne_Titel];
		[self RefreshAll];/
	};
	-(void)Start: (Window*)p
	{
#ifdef LISTENFENSTERLOG
		printf("starte Listenfenster...\n");
#endif
		[super Start : p];
#ifdef LISTENFENSTERLOG
		printf("Listenfenster gestartet...\n");
#endif
	};
	-(int)Einfuegetick { return Einfuegetick; };
	-(void)setze_Einfuegetick: (int)n { Einfuegetick = n; };
	-(void)neuer_Einfuegetick: (int)n
	{
		[self setze_Einfuegetick : n] ;
		[DieTickanzeige zeichnen] ;

	};
	-(BOOL)ungefiltert: (int)Status { return (DasFilter[Status] == 0); };
	-(void)im_Filter_umschalten: (int)Typ
	{
		switch (Typ)
		{
		case 0: 	DasFilter[0x90] = !DasFilter[0x90];	break;
		case 1: 	DasFilter[0xA0] = !DasFilter[0xA0];	break;
		case 2: 	DasFilter[0xB0] = !DasFilter[0xB0];	break;
		case 3: 	DasFilter[0xC0] = !DasFilter[0xC0];	break;
		case 4: 	DasFilter[0xD0] = !DasFilter[0xD0];	break;
		case 5: 	DasFilter[0xE0] = !DasFilter[0xE0];	break;
		case 6: 	DasFilter[0x51] = !DasFilter[0x51];	break;
		case 7: 	DasFilter[0x58] = !DasFilter[0x58];	break;
		case 8: 	DasFilter[0x59] = !DasFilter[0x59];	break;
		case 9:		DasFilter[0x01] = !DasFilter[0x01];	break;
		case 10:	DasFilter[0x05] = !DasFilter[0x05];	break;
		case 11:	DasFilter[0x06] = !DasFilter[0x06];	break;
		}
		DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
	};
	-(void)im_Filter_ausschalten: (int)Typ
	{
		switch (Typ)
		{
		case 0: 	DasFilter[0x90] = NO;	break;
		case 1: 	DasFilter[0xA0] = NO;	break;
		case 2: 	DasFilter[0xB0] = NO;	break;
		case 3: 	DasFilter[0xC0] = NO;	break;
		case 4: 	DasFilter[0xD0] = NO;	break;
		case 5: 	DasFilter[0xE0] = NO;	break;
		case 6: 	DasFilter[0x51] = NO;	break;
		case 7: 	DasFilter[0x58] = NO;	break;
		case 8: 	DasFilter[0x59] = NO;	break;
		case 9:		DasFilter[0x01] = NO;	break;
		case 10:	DasFilter[0x05] = NO;	break;
		case 11:	DasFilter[0x06] = NO;	break;
		}
		[DasTypfilter zuruecksetzen : Typ] ;
		DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
	};
	-(void)OnTimer
	{
		[MeinAnimator OnTimer] ;
	};
	/- (void) einen_Eintrag_aufwaerts { [MeinDisplay einen_Eintrag_aufwaerts]; };
	- (void) einen_Eintrag_abwaerts { [MeinDisplay einen_Eintrag_abwaerts]; };/
	-(void)Positionsdarstellung_aktualisieren { [MeinAnimator Darstellung_aktualisieren : YES] ; };
	*/
	/*
	-(void)OnLeftUp
	{
		if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[MeinDisplay OnLeftUp : letzte_Mausposition.x - [Displayviereck Left] : letzte_Mausposition.y - [Displayviereck Top]] ;
			//[self RefreshAll];
			DerPythonruf(PYTH_GLOBAL, PYTH_NEUZEICHNEN, 0, 0);
		}
	};
	-(void)OnRightDown
	{
		if ([Displayviereck innerhalb : letzte_Mausposition.x : letzte_Mausposition.y])
		{
			[MeinDisplay OnRightDown : letzte_Mausposition.x - [Displayviereck Left] : letzte_Mausposition.y - [Displayviereck Top]] ;
		}
	};
	@end


*/