// Listendisplay.cpp

#include "Listendisplay.h"

void Listendisplay::zeichne_Hintergrund(Graphics* graphics)
{
	Pen			linienPen(this->ermittle_Linienfarbe());
	SolidBrush  hintergrundBrush(this->ermittle_Hintergrundfarbe());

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
	// ::FillRect(memDC, &k, Fuellung->Brush());

	graphics->DrawRectangle(&linienPen, *ermittle_Grenzen());
	// ::FrameRect(memDC, &k, lhb);

	// [MeinDC FillRect : [MeineGrenzen GetRect] : [Hintergrund Brush] ] ;
	// [MeinDC FrameRect : [MeineGrenzen GetRect] : [Linien Brush] ] ;
}

void Listendisplay::nach_Iteratorstand_aktualisieren(Graphics* graphics, MIDIIterator* Iterator)
{
	this->drucke_Ueberschrift(graphics);
	this->loeschen();
	int Zeile = Schreibindex = 0;
	ALE* a = MIDIIteration_aktueller_Eintrag(Iterator);
	while ((a != NULL) && (Zeile < Zeilenanzahl))
	{
		//#ifdef LISTENDISPLAYLOG
		//printf("Zeile = %d, %x\n", Zeile, (int) a->Botschaft);
		//#endif
		
		bool selektiert = ermittle_ALE_Selektion(a);
		int y = Zeile * Zeilenhoehe + UEBERSCHRIFT;

		/*
		if (selektiert)
		{
			[self drucke_Hervorhebung : y] ;
		}
		if (Zeile == Auditionszeile)
		{
			[self drucke_Auditionsrahmen : y] ;
		}
		*/

		DecodierteBotschaft d;
		decodiere_Botschaft(a->__members._botschaft, &d);
		assert(d.Status >= 0 && d.Status < 256);

		/*
		if ([DasListenfenster ungefiltert : d.Status])
		{
		*/
			int Zeit = ermittle_ALE_Zeit(a);
			int Info = ermittle_ALE_Info(a);
			char Spiegelstatus = ermittle_ALE_Spiegelstatus(a);
			this->drucke_Eintrag(graphics, Zeit, Info, &d,  (int) MeineGrenzen->Top() + y, Spiegelstatus);
			this->eintragen(Zeit, Info, &d);
			Zeile++;
		/*
		}
		*/

		a = MIDIIteration_naechster_Eintrag(Iterator);
	}

	/*
	Starttick = [self Zeit_des_ersten_Eintrags];
	Endtick = (a == NULL) ? LONG_MAX : ermittle_ALE_Zeit(a);

	if ([DasListenfenster Einfuegetick] < Starttick || [DasListenfenster Einfuegetick] >= Endtick)
	{
		[DasListenfenster neuer_Einfuegetick : Starttick] ;
	}
	*/
}

void Listendisplay::auf_Starteintrag_aktualisieren(Graphics* graphics)
{
#ifdef LISTENDISPLAYLOG
	printf("[Listendisplay aktualisieren mit Starteintrag %d ...]\n", Starteintrag);
#endif
	MIDIIterator* Iterator = neue_MIDIIteration(dargestellte_Spur);
	setze_MIDISuchbereich(Iterator, 0, LONG_MAX);
	ALE* a = MIDIIteration_nter_Eintrag(Iterator, Starteintrag);
	if (a)
	{
		int Zeit = ermittle_ALE_Zeit(a);
		Starttick = Positionstick = Zeit;
		MIDIIteration_setze_auf_Index(Iterator, Starteintrag);
		this->nach_Iteratorstand_aktualisieren(graphics, Iterator);
		a = MIDIIteration_aktueller_Eintrag(Iterator);
		if (a) Endtick = Zeit;
	}
	MIDIIteration_beendet(Iterator);
}


void Listendisplay::zeichnen(Graphics* graphics)
{
	zeichne_Hintergrund(graphics);
	auf_Starteintrag_aktualisieren(graphics);
}

/*
#include <limits.h>

#include "Listendisplay.h"
//#include "Listenfenster.h"
#include "../../C/Grafik/Fonts.h"
#include "../../C/GUI/Werte.h"
//#include "../../C/MIDIDaten/MIDIDaten-Lib.h"
#include "../../C/ALE/ALE-Funcs.h"
//#include "../../C/Rahmen/Rahmen.h"
#include "../../C/GUI/Tips.h"
//#include "../../C/Sequenzer/Seq-Lib.h"
#include "Listenfenster.h"
#include "Spurliste.h"

extern Listenfenster* DasListenfenster;
extern Parthandler* DerParthandler;

#include "Iteratoren-Lib.h"
int* ermittle_ALEZeiger(int n);
int ermittle_ALELaenge(int n);

typedef int (CALLBACK* Befehlscallback) (int, int, int, int, int);
extern Befehlscallback Spurbefehl;

#undef LISTENDISPLAYLOG

@implementation Texteingabe
- (void)setze_Edittext: (const char*)t
{
	if (strlen(t) < 128) snprintf(Edittext, 128, "%s", t);
};
-(char*)Anfangstext { return Edittext; };
-(const char*)Fenstertext { return[self Anfangstext]; };
-(void)setze_Status: (int)n { Status = n; };
-(int)wm_command: (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	//printf("%d %d %d %d ----------------------------------\n", (int) h,(int) m,(int) w,(int) l);
	switch (m)
	{
	case WM_INITDIALOG:
		SetDlgItemText(hWnd, 100, Edittext);
		return 0;

	case WM_COMMAND:
		switch (w)
		{
		case IDOK:
			GetDlgItemText(hWnd, 100, Edittext, sizeof(Edittext));
			if (strlen(Edittext) > 0)
			{
				Spurbefehl([DasListenfenster Einfuegetick], Status, (int)Edittext, 0, SPURBEFEHL_TEXTEREIGNIS_EINFUEGEN);
			}
		case IDCANCEL: [self Close] ; break;
		}
		return -1;
	}
	return 0;
};
@end

@implementation Listendisplay : MIDIListe
- (id)init : (HDC)dc
{
	if (!(self = [super init : dc])) return nil;
	Echtzeit = NO;

	Class class;

	class = (Class)objc_getClass("TimeSigDialog");
	assert(class);
	DerTimeSigDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("KeySigDialog");
	assert(class);
	DerKeySigDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("TempoDialog");
	assert(class);
	DerTempoDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("TastendruckDialog");
	assert(class);
	DerTastendruckDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("ControllerDialog");
	assert(class);
	DerControllerDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("ProgrammDialog");
	assert(class);
	DerProgrammDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("KanaldruckDialog");
	assert(class);
	DerKanaldruckDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("PitchbendDialog");
	assert(class);
	DerPitchbendDialog = (id)class_createInstance(class, 0);

	class = (Class)objc_getClass("NotenDialog");
	assert(class);
	DerNotenDialog = (id)class_createInstance(class, 0);
	assert(DerNotenDialog);

	[DerTimeSigDialog initialisieren_und_verknuepfen : self] ;
	[DerKeySigDialog initialisieren_und_verknuepfen : self] ;
	[DerTempoDialog initialisieren_und_verknuepfen : self] ;
	[DerTastendruckDialog initialisieren_und_verknuepfen : self] ;
	[DerControllerDialog initialisieren_und_verknuepfen : self] ;
	[DerProgrammDialog initialisieren_und_verknuepfen : self] ;
	[DerKanaldruckDialog initialisieren_und_verknuepfen : self] ;
	[DerPitchbendDialog initialisieren_und_verknuepfen : self] ;
	[DerNotenDialog initialisieren_und_verknuepfen : self] ;

	[self obj_create : &DieTexteingabe : "Texteingabe"] ;
	[DieTexteingabe verknuepfen : DasListenfenster] ;

	///------------------------[self zuruecksetzen];

	KeyOn_ist_Note = YES;
	Zeit_in_Ticks = YES;
	Auditionszeile = 0;

	//Tiptext = Luatipp(0, "Listendisplaytipp");

	return self;
};
-(void)Iteratoren_erzeugen
{
	Mseciterator = neue_Millisekundeniteration(0);
};
-(void)Iteratoren_zerstoeren
{
	Millisekundeniteration_beendet(Mseciterator);
};
-(void)zuruecksetzen
{
	///dargestellte_Spur = -1;
};
/*- (const char*) Zeitstring: (int) Zeit
	{
		if (Zeit_in_Ticks)
		{
			Listenfenster* lf = (Listenfenster*) Parent;
			return [lf Taktstring: Zeit];
		}
		else return [super Zeitstring: Tick_zu_Msec(Mseciterator, Zeit)];
	};
- (int) Einfuegetick
	{
		Listenfenster* lf = (Listenfenster*) Parent;
		return [lf Einfuegetick];
	};*/

/*
-(void)setze_Positionstick: (int)t { Positionstick = t; };
-(void)setze_Startzeile: (int)neue_Zeile
{
	Startzeile = neue_Zeile;
#ifdef LISTENDISPLAYLOG
	printf("[neue Startzeile des Listendisplays: %d ...]\n", neue_Zeile);
#endif
	///dargestellte_Spur = 0;//ermittle_aktuelle_Spur();
	///------------------------generiere_ALE(dargestellte_Spur);
	void* Iterator = neue_MIDIIteration(dargestellte_Spur);
	setze_MIDISuchbereich(Iterator, 0, LONG_MAX);
	ALE* a = MIDIIteration_nter_Eintrag(Iterator, neue_Zeile);
	if (a)
	{
#ifdef LISTENDISPLAYLOG
		printf("ALE-Eintrag Nr. %d auf Zeile %d gefunden\n", neue_Zeile, neue_Zeile);
#endif
		Starteintrag = neue_Zeile;
		int Zeit = ermittle_ALE_Zeit(a);
		Starttick = Positionstick = Zeit;
#ifdef LISTENDISPLAYLOG
		printf("neuer Positionstick = %d ...\n", Positionstick);
#endif
	}
	MIDIIteration_beendet(Iterator);
};
-(int)ermittle_Startzeile { return Startzeile; };

- (void)auf_Positionstick_aktualisieren
{
	[MeinDC SelectObject : NormalerFont()] ;
	[MeinDC	FillRect : [MeineGrenzen GetRect] : [Hintergrund Brush] ] ;
#ifdef LISTENDISPLAYLOG
	//printf("[Listendisplay aktualisieren mit Positionstick %d und Starttick %d ...]\n", Positionstick, Starttick);
#endif
	if ((Positionstick < Starttick) || (Positionstick > Endtick) || (dargestellte_Spur != 0))
	{
		///dargestellte_Spur = 0;//ermittle_aktuelle_Spur();
		Starttick = Positionstick;
*/
/*
		void* Iterator = neue_MIDIIteration(dargestellte_Spur);
		setze_MIDISuchbereich(Iterator, Starttick, LONG_MAX);
		ALE* a = MIDIIteration_erster_Eintrag(Iterator);
		Starteintrag = MIDIIteration_aktueller_Index(Iterator);
		if (a)
		{
			[self nach_Iteratorstand_aktualisieren : Iterator] ;
		}
		MIDIIteration_beendet(Iterator);
		[DasListenfenster setze_Startzeile : Starteintrag] ;
	}
	[self drucke_Zeitmarker : Positionstick: UEBERSCHRIFT + 2] ;
	InvalidateRect(HauptfensterHandle(), [MeineGrenzen GetRect], 1);
};
-(void)zeichnen
{
	[MeinDC SelectObject : NormalerFont()] ;
	[self zuruecksetzen] ;
	[self auf_Starteintrag_aktualisieren] ;
};
- (void)zeichne_Vordergrund: (int)Spur
{
	dargestellte_Spur = Spur;
	[self zeichnen] ;
}
- (void)OnLeftDown : (int)x : (int)y
{
	geklickter_Index = maxmin(0, 99, (y - UEBERSCHRIFT) / Zeilenhoehe);
	gezogen = NO;
};
-(void)OnLeftUp: (int)x : (int)y
{
	if (!gezogen)
	{
		int idx = geklickter_Index;
#ifdef LISTENDISPLAYLOG
		printf("geklicker Index = %d ................\n", geklickter_Index);
#endif
		if (x > Statusspalte)
		{
			int erg = Spurbefehl(Zeitgedaechtnis[idx], Botschaftsgedaechtnis[idx].Botschaft, 0, 0, SPURBEFEHL_EREIGNIS_UMSCHALTEN);
			if (erg)
			{
				[DasListenfenster RefreshAll] ;
			}
		}
		else
		{
			[DasListenfenster neuer_Einfuegetick : Zeitgedaechtnis[idx]] ;
		}
	}
};
-(void)OnRightDown: (int)x : (int)y
{
	geklickter_Index = maxmin(0, 99, (y - UEBERSCHRIFT) / Zeilenhoehe);
	int Zeit = Zeitgedaechtnis[geklickter_Index];
	int Info = Infogedaechtnis[geklickter_Index];
#ifdef LISTENDISPLAYLOG
	printf("geklicker Index = %d, Zeit = %d ................\n", geklickter_Index, Zeit);
#endif
	[DasListenfenster setze_Einfuegetick : Zeit];
	DecodierteBotschaft d = Botschaftsgedaechtnis[geklickter_Index];
	alte_Botschaft = (int)d.Botschaft;
	int w;
	switch (d.Status)
	{
	case 0x01:
		[DieTexteingabe setze_Edittext : DerParthandler->ALENamen(DerParthandler->Fokusspurnummer()) + Info] ;
		[DieTexteingabe setze_Status : 0x01] ;
		[DieTexteingabe Start : DasListenfenster] ;
		break;
	case 0x05:
		[DieTexteingabe setze_Edittext : DerParthandler->ALENamen(DerParthandler->Fokusspurnummer()) + Info] ;
		[DieTexteingabe setze_Status : 0x05] ;
		[DieTexteingabe Start : DasListenfenster] ;
		break;
	case 0x06:
		[DieTexteingabe setze_Edittext : DerParthandler->ALENamen(DerParthandler->Fokusspurnummer()) + Info] ;
		[DieTexteingabe setze_Status : 0x06] ;
		[DieTexteingabe Start : DasListenfenster] ;
		break;
	case 0x90:
		[DerNotenDialog initialisieren : d.Kanal : d.Val1 : d.Val2 : Info & 0x7FFF : Info] ;
		[DerNotenDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerNotenDialog zeigen] ;
		break;
	case 0xA0:
		[DerTastendruckDialog initialisieren : d.Kanal : d.Val1 : d.Val2] ;
		[DerTastendruckDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerTastendruckDialog zeigen] ;
		break;
	case 0xB0:
		[DerControllerDialog initialisieren : d.Kanal : d.Val1 : d.Val2] ;
		[DerControllerDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerControllerDialog zeigen] ;
		break;
	case 0xC0:
		[DerProgrammDialog initialisieren : d.Kanal : d.Val1] ;
		[DerProgrammDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerProgrammDialog zeigen] ;
		break;
	case 0xD0:
		[DerKanaldruckDialog initialisieren : d.Kanal : d.Val1] ;
		[DerKanaldruckDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerKanaldruckDialog zeigen] ;
		break;
	case 0xE0:
		w = (int)(10000 * (((d.Val1 | (d.Val2 << 7)) - 0x2000) / 8192.0f));
		[DerPitchbendDialog initialisieren : d.Kanal : w] ;
		[DerPitchbendDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerPitchbendDialog zeigen] ;
		break;
	case 0x51:
		[DerTempoDialog initialisieren : Info] ;
		[DerTempoDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerTempoDialog zeigen] ;
		break;
	case 0x58:
		[DerTimeSigDialog initialisieren : ((Info >> 8) - 1) & 0xF : (Info - 1) & 0xF] ;
		[DerTimeSigDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerTimeSigDialog zeigen] ;
		break;
	case 0x59:
		w = Info & SHRT_MAX;
		[DerKeySigDialog initialisieren : TonartCodeZuIndex(w)] ;
		[DerKeySigDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerKeySigDialog zeigen] ;
		break;
	}
};
*/
/*- (int) wm_command: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l
	{
		int z, w1, w2, w3;
		DWORD d;
		switch (l)
		{
			case 0x58:
			z  = [DerTimeSigDialog abfragen: 0];
			w1 = [DerTimeSigDialog abfragen: 1];
			w2 = [DerTimeSigDialog abfragen: 2];
			d = ((w1 + 1) << 8) | (w2 + 1);
			eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
			Ereignis_einfuegen(z, 0x58, d);
			alle_Sequenzerfenster_neuzeichnen(1);
			break;
		}
		return 0;
	};*/
/*
-(void)einen_Eintrag_aufwaerts
{
	if (Auditionszeile < 1) { Auditionszeile = 0; return; }
	Auditionszeile--;
	//int Zeit = Zeitgedaechtnis[Auditionszeile];
	//int Info = Infogedaechtnis[Auditionszeile];
	DecodierteBotschaft d = Botschaftsgedaechtnis[Auditionszeile];
	///------------------------Botschaft_abfertigen(ermittle_aktuelle_Spur(), 0, d.Status, d.Kanal, d.Val1, d.Val2, d.Val3, 0, -1.0f);
	if (d.Status == 0x90)
	{
		Sleep(100);
		///------------------------Botschaft_abfertigen(ermittle_aktuelle_Spur(), 0, 0x80, d.Kanal, d.Val1, d.Val2, d.Val3, 0, -1.0f);
	}
	[self zeichnen] ;
};
-(void)einen_Eintrag_abwaerts
{
	if (Auditionszeile > Zeilenanzahl - 2) { Auditionszeile = Zeilenanzahl - 1; return; }
	Auditionszeile++;
	//int Zeit = Zeitgedaechtnis[Auditionszeile];
	//int Info = Infogedaechtnis[Auditionszeile];
	DecodierteBotschaft d = Botschaftsgedaechtnis[Auditionszeile];
	///------------------------Botschaft_abfertigen(ermittle_aktuelle_Spur(), 0, d.Status, d.Kanal, d.Val1, d.Val2, d.Val3, 0, -1.0f);
	if (d.Status == 0x90)
	{
		Sleep(100);
		///------------------------Botschaft_abfertigen(ermittle_aktuelle_Spur(), 0, 0x80, d.Kanal, d.Val1, d.Val2, d.Val3, 0, -1.0f);
	}
	[self zeichnen] ;
};
-(Geoinfo*)ermittle_vertikale_Geoinfo: (void*)DasFilter
{
	MeinGeoinfo.im_Fenster = [MeineGrenzen Height] / Zeilenhoehe;
	MeinGeoinfo.gesamt = 20 + ALEs_abzaehlen((ALE*)ermittle_ALEZeiger(dargestellte_Spur), ermittle_ALELaenge(dargestellte_Spur), (char*)DasFilter);
	return &MeinGeoinfo;
};
-(void)kommandiere: (int)p1 : (int)p2 : (int)p3 : (int)p4
{
	int w1, w2, w3, neuer_Kanal, neue_Taste, neue_Velo, neue_Laenge, neue_Flags, neue_Botschaft, neue_Info;
	switch (p4)
	{
	case 0x51:
		w1 = [DerTempoDialog abfragen : 1];
		Spurbefehl([DasListenfenster Einfuegetick], 0x51, w1, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0x59:
		w1 = [DerKeySigDialog abfragen : 1];
		Spurbefehl([DasListenfenster Einfuegetick], 0x59, TonartIndexZuCode(w1), 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0x90:
		w1 = alte_Botschaft;
		neuer_Kanal = [DerNotenDialog abfragen : 1];
		neue_Taste = [DerNotenDialog abfragen : 2];
		neue_Velo = [DerNotenDialog abfragen : 3];
		neue_Laenge = [DerNotenDialog abfragen : 4];
		//int neue_Flags = ([DerNotenDialog abfragen: 5] & 0x3) | (([DerNotenDialog abfragen: 6] & 0x3) << 2) | (([DerNotenDialog abfragen: 7] & 0x3) << 4);
		neue_Flags = ([DerNotenDialog abfragen : 5] & 0x3) | (([DerNotenDialog abfragen : 6] & 0x3) << 2);
		neue_Botschaft = neuer_Kanal | (neue_Taste << 8) | (neue_Velo << 16);
		neue_Info = neue_Laenge | (neue_Flags << 16);
		//printf("Note edieren mit neuer Taste %d\n", neue_Taste);
		///eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		///Note_aktualisieren(z, w1, neue_Taste, neuer_Kanal, neue_Velo, neue_Laenge, neue_Flags);
		Spurbefehl([DasListenfenster Einfuegetick], alte_Botschaft, neue_Botschaft, neue_Info, SPURBEFEHL_NOTE_AKTUALISIEREN);
		break;
	case 0xA0:
		w1 = [DerTastendruckDialog abfragen : 1];
		w2 = [DerTastendruckDialog abfragen : 2];
		w3 = [DerTastendruckDialog abfragen : 3];
		neue_Botschaft = 0xA0 | w1 | (w2 << 8) | (w3 << 16);
		///eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		///Ereignis_einfuegen(z, d, 0);
		///alle_Sequenzerfenster_neuzeichnen(1);
		Spurbefehl([DasListenfenster Einfuegetick], neue_Botschaft, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0xB0:
		w1 = [DerControllerDialog abfragen : 1];
		w2 = [DerControllerDialog abfragen : 2];
		w3 = [DerControllerDialog abfragen : 3];
		neue_Botschaft = 0xB0 | w1 | (w2 << 8) | (w3 << 16);
		///eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		///Ereignis_einfuegen(z, d, 0);
		///alle_Sequenzerfenster_neuzeichnen(1);
		Spurbefehl([DasListenfenster Einfuegetick], neue_Botschaft, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0xC0:
		w1 = [DerProgrammDialog abfragen : 1];
		w2 = [DerProgrammDialog abfragen : 2];
		neue_Botschaft = 0xC0 | w1 | (w2 << 8);
		///eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		///Ereignis_einfuegen(z, d, 0);
		///alle_Sequenzerfenster_neuzeichnen(1);
		Spurbefehl([DasListenfenster Einfuegetick], neue_Botschaft, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0xD0:
		w1 = [DerKanaldruckDialog abfragen : 1];
		w2 = [DerKanaldruckDialog abfragen : 2];
		neue_Botschaft = 0xD0 | w1 | (w2 << 8);
		///eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		///Ereignis_einfuegen(z, d, 0);
		///alle_Sequenzerfenster_neuzeichnen(1);
		Spurbefehl([DasListenfenster Einfuegetick], neue_Botschaft, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0xE0:
		w1 = [DerPitchbendDialog abfragen : 1];
		w2 = [DerPitchbendDialog abfragen : 2];
		w3 = (int)(0x2000 + (8192.0f * (w2 / 10000.0f)));
		w2 = w3 & 0x7F;
		w3 = w3 >> 7;
		neue_Botschaft = 0xE0 | w1 | (w2 << 8) | (w3 << 16);
		///eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		///Ereignis_einfuegen(z, d, 0);
		///alle_Sequenzerfenster_neuzeichnen(1);
		Spurbefehl([DasListenfenster Einfuegetick], neue_Botschaft, 0, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	}
};
@end

Listendisplay* MeinListendisplay;

int DLLIMPORT neuer_Listeneditor(HDC dc)
{
	Class class = (Class)objc_getClass("Listendisplay");
	MeinListendisplay = (id)class_createInstance(class, 0);
	assert(MeinListendisplay);
	[MeinListendisplay init : dc] ;
	[MeinListendisplay Iteratoren_erzeugen] ;
	return -1;
};

int DLLIMPORT neue_Grenzen_fuer_Listeneditor(RECT* r)
{
	assert(MeinListendisplay);
	[MeinListendisplay neue_Grenzen : r] ;
	[MeinListendisplay planen] ;
	return -1;
};

int DLLIMPORT Listeneditor_zeichnet_Vordergrund(int Spur)
{
	[MeinListendisplay zeichne_Vordergrund : Spur] ;
	return -1;
};

int DLLIMPORT Listeneditor_zeichnet_Hintergrund()
{
	[MeinListendisplay zeichne_Hintergrund] ;
	return -1;
};

Geoinfo* DLLIMPORT Listeneditor_ermittelt_vertikale_Geoinfo(void* DasFilter)
{
	assert(MeinListendisplay);
	return[MeinListendisplay ermittle_vertikale_Geoinfo : DasFilter];
};
/*
int DLLIMPORT neue_Startzeile_fuer_Listeneditor(int n)
{
	assert(MeinListendisplay);
	[MeinListendisplay setze_Startzeile: n];
	return -1;
};
*/







