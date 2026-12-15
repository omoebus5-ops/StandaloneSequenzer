// ALE-Liste.cpp

#include "ALE-Liste.h"

ALEListe::ALEListe()
{
	this->Zeilenhoehe = 17;
	this->loeschen();
}

Color ALEListe::ermittle_Trennerfarbe() 
{
	return Color(255, 0xC0, 0xC0, 0xC0);
}

Color ALEListe::ermittle_Statusfarbe(int s)
{
	switch (s)
	{
	case 0x51: return Color(255, 255, 127, 127); break; // WEISSROT
	case 0x58: return Color(255, 255, 127, 255); break; // WEISSMAGENTA
	case 0x90: return Color(255, 255, 180, 0);   break; // ORANGE
	default: return Color(255, 0xC0, 0xC0, 0xC0);
	}
	return Color(255, 0xC0, 0xC0, 0xC0);
}
/*
-- : Statusfarbe(Status -- ColorObj)
--WHITE swap
-- dup $7F > over $F0 < and IF $F0 and THEN
	-- CASE
	-- StatMarker		OF drop FARBEMARKER		ENDOF
	-- StatLyrics		OF drop FARBELYRICS		ENDOF
	-- StatKeySignat	OF drop LTCYAN			ENDOF
	-- StatKeyOff 		OF drop LEICHTORANGE 	ENDOF
	-- StatKeyOn  		OF drop ORANGE 			ENDOF
	-- StatProgram 	OF drop WEISSGRUEN 		ENDOF
	-- StatControl 	OF drop WEISSBLAU 		ENDOF
	-- StatPitch		OF drop ETWASHELLERGELB	ENDOF
	-- StatSongSelect	OF drop HELLGELB		ENDOF
	-- StatStartPlay	OF drop HELLGELB		ENDOF
	-- StatStopPlay	OF drop HELLGELB		ENDOF
	-- StatChnPressure OF drop HELLWEINROT		ENDOF
	-- StatKeyPressure OF drop HELLWEINROT		ENDOF
	-- ENDCASE
	--;
	*/

void ALEListe::planen()
{
	int u = (int) MeineGrenzen->Width() / 17;
	Portspalte = (int) MeineGrenzen->Left();
	Zeitspalte = Portspalte + u;
	Statusspalte = Portspalte + u * 4;
	Kanalspalte = Portspalte + u * 8;
	Val1spalte = Portspalte + u * 9;
	Val2spalte = Portspalte + u * 13;
	Laengenspalte = Portspalte + u * 14;
	Zeilenanzahl = ((int) MeineGrenzen->Height() - UEBERSCHRIFT) / Zeilenhoehe;
	Schreibindex = 0;
};

void ALEListe::loeschen() 
{
	memset(Zeitgedaechtnis, 0, 400); memset(Botschaftsgedaechtnis, 0, 400); memset(Infogedaechtnis, 0, 400);
}

void ALEListe::drucke_Ueberschrift(Graphics* graphics)
{
	SolidBrush  hintergrundBrush(this->ermittle_Hintergrundfarbe());

	graphics->FillRectangle(&hintergrundBrush, *ermittle_Grenzen());

	FontFamily  fontFamily(L"Arial");
	Font        font(&fontFamily, NORMALER_FONT, FontStyleRegular, UnitPixel);

	SolidBrush brush(ermittle_Trennerfarbe());

	PointF  p1((float) Zeitspalte, (float) (MeineGrenzen->Top() + 3));
	graphics->DrawString(L"Time", -1, &font, p1, &brush);

	PointF p2((float) Statusspalte, (float) (MeineGrenzen->Top() + 3));
	graphics->DrawString(L"Status", -1, &font, p2, &brush);

	PointF p3((float) Kanalspalte, (float) (MeineGrenzen->Top() + 3));
	graphics->DrawString(L"Chan", -1, &font, p3, &brush);

	PointF p4((float) Val1spalte, (float) (MeineGrenzen->Top() + 3));
	graphics->DrawString(L"Val1", -1, &font, p4, &brush);

	PointF p5((float) Val2spalte, (float) (MeineGrenzen->Top() + 3));
	graphics->DrawString(L"Val2", -1, &font, p5, &brush);

	if (KeyOn_ist_Note)
	{
		PointF p6((float) Laengenspalte, (float) (MeineGrenzen->Top() + 3));
		graphics->DrawString(L"Length", -1, &font, p6, &brush);
	}

	Pen pen(ermittle_Trennerfarbe());
	graphics->DrawLine(&pen, MeineGrenzen->Left(), MeineGrenzen->Top() + 18, MeineGrenzen->Right(), MeineGrenzen->Top() + 18);

	/*
	[MeinDC FillRect : [Fensterviereck GetRect] : [Hintergrund Brush] ] ;
	[MeinDC SetTextColor : [Trennerfarbe Color] ] ;
	[MeinDC TextOut : Zeitspalte: [MeineGrenzen Top] + 3 : "Time"] ;
	if (Echtzeit)[MeinDC TextOut : Portspalte: [MeineGrenzen Top] + 3 : "Port"];
	[MeinDC TextOut : Statusspalte: [MeineGrenzen Top] + 3 : "Status"] ;
	[MeinDC TextOut : Kanalspalte: [MeineGrenzen Top] + 3 : "Chan"] ;
	[MeinDC TextOut : Val1spalte: [MeineGrenzen Top] + 3 : "Val1"] ;
	[MeinDC TextOut : Val2spalte: [MeineGrenzen Top] + 3 : "Val2"] ;
	if (KeyOn_ist_Note)[MeinDC TextOut : Laengenspalte: [MeineGrenzen Top] + 3 : "Length"];
	*/
}

const WCHAR* ALEListe::Zeitstring(int Zeit) { return Msecname(Zeit); }

void ALEListe::drucke_Eintrag(Graphics * graphics, int Zeit, int Info, DecodierteBotschaft* d, int Ursprung, char Spiegelstatus)
{
	SolidBrush  brush(ermittle_Statusfarbe(d->Status));

	FontFamily  fontFamily(L"Arial");
	Font        font(&fontFamily, NORMALER_FONT, FontStyleRegular, UnitPixel);

	/*
	COLORREF Farbe = Statusfarbe(d->Status);
	if (Spiegelstatus) { Farbe = Eingrauung(Farbe); }
	[MeinDC SetTextColor : Farbe] ;

	if (Echtzeit)
	{
		[MeinDC TextOut : Portspalte: Ursprung: Portname(0)] ;
		if (EingabeStartzeit < 0) EingabeStartzeit = Zeit;
		Zeit -= EingabeStartzeit;
	}
	else
	{
	*/
		PointF p1((float) Zeitspalte, (float) Ursprung);
		graphics->DrawString(this->Zeitstring(Zeit), -1, &font, p1, &brush);
		/*
	}
	*/

	if (KeyOn_ist_Note && d->Status == 0x90)
	{
		PointF p2((float) Statusspalte, (float) Ursprung);
		graphics->DrawString(L"Note", -1, &font, p2, &brush);
		PointF p3((float) Laengenspalte, (float) Ursprung);
		neuer_Seqtickname(Info & SHRT_MAX);
		graphics->DrawString(Seqtickname.c_str(), -1, &font, p3, &brush);
	}
	else
	{		
		PointF p2((float) Statusspalte, (float) Ursprung);
		graphics->DrawString(ermittle_Statusnamen(d->Status).c_str(), -1, &font, p2, &brush);
	}

	if ((d->Status > 0x7F) && (d->Status < 0xF0))
	{
		PointF p2((float) Kanalspalte, (float) Ursprung);
		graphics->DrawString(ermittle_Kanalnamen(d->Kanal).c_str(), -1, &font, p2, &brush);
		if ((d->Status > 0x7F) && (d->Status < 0xB0))
		{
			PointF p3((float) Val1spalte, (float)Ursprung);
			graphics->DrawString(ermittle_Tonnamen(d->Val1, false).c_str(), -1, &font, p3, &brush);
			PointF p4((float) Val2spalte, (float)Ursprung);
			graphics->DrawString(ermittle_Zahlnamen(d->Val2).c_str(), -1, &font, p4, &brush);
		}
	}
	/*
	if (d->Status >= StatText && d->Status <= StatCuePoint)
	{
		[MeinDC TextOut : Val1spalte: Ursprung: DerParthandler->ALENamen(DerParthandler->Fokusspurnummer()) + Info] ;
	}

	if (d->Status == 0xB0)
	{
		[MeinDC TextOut : Val1spalte: Ursprung: ControllernameKurz(d->Val1)] ;
		[MeinDC TextOut : Val2spalte: Ursprung: Zahlname(d->Val2)] ;
	}
	else if (d->Status == 0xC0)
	{
		[MeinDC TextOut : Val1spalte: Ursprung: Programmname(d->Val1)] ;
	}
	else if (d->Status == 0xD0)
	{
		[MeinDC TextOut : Val1spalte: Ursprung: Zahlname(d->Val1)] ;
	}
	else if (d->Status == 0xE0)
	{
		int w = (int)(10000 * (((d->Val1 | (d->Val2 << 7)) - 0x2000) / 8192.0f));
		[MeinDC TextOut : Val1spalte: Ursprung: Pitchbendname(w)] ;
	}
	*/
	if (d->Status == 0x51)
	{
		{
			PointF pointF((float) Val1spalte, (float) Ursprung);
			graphics->DrawString(ermittle_Temponamen(Info).c_str(), -1, &font, pointF, &brush);
		}
		// [MeinDC TextOut : Val1spalte: Ursprung: Temponame(Info)] ;
	}
	else if (d->Status == 0x58)
	{
		{
			PointF pointF((float) Val1spalte, (float) Ursprung);
			graphics->DrawString(ermittle_Taktartnamen(Info).c_str(), -1, &font, pointF, &brush);
		}
		// [MeinDC TextOut : Val1spalte: Ursprung: Taktartinfoname(Info)] ;
	}
	/*
	else if (d->Status == 0x59)
	{
		[MeinDC TextOut : Val1spalte: Ursprung: Tonartname_nach_Code(Info)] ;
	}
	*/
}

void ALEListe::vorruecken()
{
	int i;
	for (i = 0; i < Zeilenanzahl - 1; i++)
	{
		Zeitgedaechtnis[i] = Zeitgedaechtnis[i + 1];
		Botschaftsgedaechtnis[i] = Botschaftsgedaechtnis[i + 1];
		Infogedaechtnis[i] = Infogedaechtnis[i + 1];
	}
}

void ALEListe::eintragen(int Zeit, int Info, DecodierteBotschaft* d)
{
	if (Schreibindex > Zeilenanzahl) Schreibindex = Zeilenanzahl;
	if (Schreibindex == Zeilenanzahl)
	{
		this->vorruecken();
		Schreibindex--;
	}
	Zeitgedaechtnis[Schreibindex] = Zeit;
	Infogedaechtnis[Schreibindex] = Info;
	Botschaftsgedaechtnis[Schreibindex] = *d;
	Schreibindex++;
}


/*

// ALE-Liste.m

#include <limits.h>

#include "ALE-Liste.h"
#include "../../C/GUI/Namen.h"
#include "../../C/Grafik/Fonts.h"
#include "../../C/Grafik/Farbwerte.h"
#include "../../C-Includes/Macros.h"
#include "../../Defines/Defines.def"
#include "Listenfenster.h"
#include "Spurliste.h"

extern Listenfenster* DasListenfenster;
extern Parthandler* DerParthandler;

@implementation MIDIListe : Display
- (id)init : (HDC)dc
{
	if (!(self = [super init : dc])) return nil;

	Class class;

	class = (Class)objc_getClass("Viereck");
	Markierung = (id)class_createInstance(class, 0);
	[Markierung init] ;

	class = (Class)objc_getClass("ColorObject");
	Markerfarbe = (id)class_createInstance(class, 0);
	Trennerfarbe = (id)class_createInstance(class, 0);
	HintergrundMarkiert = (id)class_createInstance(class, 0);
	Cursorfarbe = (id)class_createInstance(class, 0);
	Auditionsfarbe = (id)class_createInstance(class, 0);

	[Markerfarbe 			init] ; [Markerfarbe 			NewColor : ist_Farbe("ZEITCURSOR")] ;
	[Trennerfarbe 			init] ; [Trennerfarbe 			NewColor : ist_Farbe("HELLGRAU")] ;
	[HintergrundMarkiert 	init] ; [HintergrundMarkiert 	NewColor : ist_Farbe("KAUMMEHRGRUEN")] ;
	[Cursorfarbe 			init] ; [Cursorfarbe 			NewColor : ist_Farbe("HELLGRUEN")] ;
	[Auditionsfarbe 		init] ; [Auditionsfarbe 		NewColor : ist_Farbe("HELLROT")] ;

	Echtzeit = YES;
	EingabeStartzeit = -1;
	return self;
};
-(int)Zeilenanzahl { return Zeilenanzahl; };
-(int)suche_Index: (int)Zeit
{
	int i;
	for (i = 0; i < Zeilenanzahl; i++)
	{
		if (Zeit <= Zeitgedaechtnis[i]) return i;
	}
	return -1;
};
-(void)Dreieck: (int)x1 : (int)y1 : (int)x2 : (int)y2
{
	[MeinDC SelectObject : [Markerfarbe Pen] ] ;
	[MeinDC MoveTo : x1: y1] ;
	[MeinDC LineTo : x1: y2] ;
	[MeinDC LineTo : x2: ((y2 - y1) >> 1) + y1] ;
	[MeinDC LineTo : x1: y1] ;
};
-(void)drucke_Zeitmarker: (int)Zeit : (int)Ursprung
{
	int idx = [self suche_Index : Zeit];
	if (idx < 0) return;
	[Markierung SetRect : [MeineGrenzen Left] + 1 : [MeineGrenzen Top] + Ursprung : Zeitspalte - 1 : [MeineGrenzen Top] + (Zeilenanzahl * Zeilenhoehe) + Ursprung] ;
	[MeinDC	FillRect : [Markierung GetRect] : [Hintergrund Brush] ] ;
	int y0 = [MeineGrenzen Top] + (idx * Zeilenhoehe) + Ursprung;
	[self Dreieck : Zeitspalte - 12 : y0 : Zeitspalte - 7 : y0 + Zeilenhoehe / 2 + 2] ;
	InvalidateRect(HauptfensterHandle(), [Markierung GetRect], 0);
};
-(void)drucke_Hervorhebung: (int)Ursprung
{
	RECT r = { Statusspalte,[MeineGrenzen Top] + Ursprung,[MeineGrenzen Right],[MeineGrenzen Top] + Ursprung + Zeilenhoehe };
	[MeinDC FillRect : &r : [HintergrundMarkiert Brush] ] ;
};
-(void)drucke_Auditionsrahmen: (int)Ursprung
{
	RECT r = { Statusspalte,[MeineGrenzen Top] + Ursprung,[MeineGrenzen Right],[MeineGrenzen Top] + Ursprung + Zeilenhoehe };
	[MeinDC FrameRect : &r : [Auditionsfarbe Brush] ] ;
};
-(int)Zeit_des_ersten_Eintrags
{
	if (Schreibindex < 1) return 0;
	return Zeitgedaechtnis[0];
};
-(int)Zeit_des_letzten_Eintrags
{
	if (Schreibindex < 1) return 0;
	return Zeitgedaechtnis[Schreibindex - 1];
};

-(void)drucke_Liste
{
	[MeinDC SelectObject : NormalerFont()] ;
	int i;
	for (i = 0; i < Schreibindex; i++)
	{
		[self drucke_Eintrag : Zeitgedaechtnis[i] : Infogedaechtnis[i] : &Botschaftsgedaechtnis[i] : [MeineGrenzen Top] + Zeilenhoehe * i + UEBERSCHRIFT : 0] ;
	}
};
-(void)zeichnen
{
	[self drucke_Ueberschrift] ;
	[self drucke_Liste] ;
	///------------------------[self Paint];
};

@end


*/
