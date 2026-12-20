// -----------------------------------------------------------
//
// 
//				Editorfenster.cpp
// 
// 
// -----------------------------------------------------------

#include <assert.h>
#include <windows.h>

#include "../MIDI/Macros.h"

#include "Editorfenster.h"

/*
* 
#include "Editorfenster.h"
#include "../../C/Dateien/Dateien.h"
#include "../../C-Includes/Menu-Defs.h"
#include "Taktleiste.h"

RECT Msecleistenrect = { 0, 0, 0, 0 };
RECT Taktleistenrect = { 0, 0, 0, 0 };

@implementation Msecrahmen : Child_Window
- (int)wm_command : (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	//printf("wm_command: startet %x ...\n", w);
	switch (w)
	{
	case LOK_LINKS:
		Kommando_an_Msecleiste_senden(0, letzte_Mausposition.x, 0);
		break;
	case LOK_RECHTS:
		Kommando_an_Msecleiste_senden(1, letzte_Mausposition.x, 0);
		break;
	case LOK_LOESCHEN:
		Kommando_an_Msecleiste_senden(2, 0, 0);
		break;
	}
	return 0;
};
-(void)OnLeftDown
{
	//printf("Msecrahmen: OnLeftDown: startet ...\n");
	Kommando_an_Msecleiste_senden(3, letzte_Mausposition.x, 0);
};
-(void)OnRightDown
{
	//printf("Msecrahmen: OnRightDown: startet ..%d  %d.\n", Width, Height);
	[super OnRightDown] ;
};
@end

@implementation Taktrahmen : Child_Window
- (int)wm_command : (HWND)h : (UINT)m : (WPARAM)w : (LPARAM)l
{
	//printf("wm_command: startet %x ...\n", w);
	switch (w)
	{
	case LOK_LINKS:
		Kommando_an_Taktleiste_senden(0, letzte_Mausposition.x, 0);
		break;
	case LOK_RECHTS:
		Kommando_an_Taktleiste_senden(1, letzte_Mausposition.x, 0);
		break;
	case LOK_LOESCHEN:
		Kommando_an_Taktleiste_senden(4, 0, 0);
		break;
	case LOK_TAKT:
		Kommando_an_Taktleiste_senden(3, letzte_Mausposition.x, 0);
		break;
	case NEUES_TEMPO:
		Kommando_an_Taktleiste_senden(NEUES_TEMPO, letzte_Mausposition.x, 0);
		break;
	case NEUES_METRUM:
		Kommando_an_Taktleiste_senden(NEUES_METRUM, letzte_Mausposition.x, 0);
		break;
	case NEUE_TONART:
		Kommando_an_Taktleiste_senden(NEUE_TONART, letzte_Mausposition.x, 0);
		break;
	}
	return 0;
};
-(void)OnLeftDown
{
	//printf("Msecrahmen: OnLeftDown: startet ...\n");
	Kommando_an_Taktleiste_senden(5, letzte_Mausposition.x, 0);
};
@end

@implementation Absolutrahmenfenster : Kinderrahmenfenster
- (void)On_Init
{
	[super On_Init] ;
	Class class;
	class = (Class)objc_getClass("Viereck");
	Msecrect = (id)class_createInstance(class, 0);

	[self obj_create : &MeinMsecrahmen : "Msecrahmen"] ;
	[MeinMsecrahmen init] ;
	[MeinMsecrahmen Start : self] ;

	[MeinMsecrahmen SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "MAUSMENUE_DER_ZEITLEISTEN")] ;
};
-(void)zeigen
{
	[super zeigen] ;
	[MeinMsecrahmen Show : SW_SHOWNORMAL] ;
};
-(void)verstecken
{
	[super verstecken] ;
	[MeinMsecrahmen Show : SW_HIDE] ;
};
-(void)UpdateLeiste
{
	HWND phwnd = [Parent GetHandle];
	assert(Msecleistenrect.right);
	InvalidateRect(phwnd, &Msecleistenrect, 0);
};
-(void)RefreshLeiste
{
	assert(MeineMsecleiste);
	[MeineMsecleiste zeichnen] ;
	[self UpdateLeiste] ;
};
-(Viereck*)GetDisplayviereck { return nil; };
-(void)Zeitleiste_ausschalten
{
	RECT r = { 0, 0, 0, 0 };
	[Msecrect SetRect : &r] ;
	[MeineMsecleiste neue_Grenzen : [Msecrect GetRect] ] ;
	{
		SIZE sz = { [Msecrect Width] ,[Msecrect Height] };
		[MeinMsecrahmen SetSize : &sz] ;
		if ([MeinMsecrahmen GetHandle])[MeinMsecrahmen Move : [Msecrect Left] : [Msecrect Top] : sz.cx : sz.cy];
		//[Msecrect ausdrucken];
		//printf("Msecrahmen:  ..%d  %d.\n", [MeinMsecrahmen GetWidth], [MeinMsecrahmen GetHeight]);
	}
}
- (void)Zeitleiste_neu_begrenzen
{
	Viereck* dspvrk = [self GetDisplayviereck];
	if (!dspvrk) { [self Zeitleiste_ausschalten] ; return; };
	Msecleistenrect.left = [dspvrk Left];
	Msecleistenrect.top = DisplayOrigin.y + Werkzeuge_Hoehe;
	Msecleistenrect.right = DisplayOrigin.x + Width;
	Msecleistenrect.bottom = DisplayOrigin.y + Werkzeuge_Hoehe + ZEITLEISTEHOEHE;
	assert(Msecrect);
	assert(MeineMsecleiste);
	[Msecrect SetRect : &Msecleistenrect] ;
	[MeineMsecleiste neue_Grenzen : [Msecrect GetRect] ] ;
	[Msecrect verschirme : [Parent GetHandle] ] ;
	[Msecrect entschirme : hWnd] ;
	{
		SIZE sz = { [Msecrect Width] ,[Msecrect Height] };
		[MeinMsecrahmen SetSize : &sz] ;
		if ([MeinMsecrahmen GetHandle])[MeinMsecrahmen Move : [Msecrect Left] : [Msecrect Top] : sz.cx : sz.cy];
	}
};
@end
*/
/*
void Taktrahmenfenster::zeichne_Leisten(Graphics* graphics)
{
	assert(MeineTaktleiste);
	MeineTaktleiste->zeichnen(graphics);
}
*/
/*
-(void)RefreshLeisten
{
	assert(MeineMsecleiste);
	[MeineMsecleiste zeichnen] ;
	[MeineTaktleiste zeichnen] ;
	[self UpdateLeisten] ;
};



@implementation Taktrahmenfenster : Kinderrahmenfenster
- (void)On_Init
{
	[super On_Init] ;
	Class class;
	class = (Class)objc_getClass("Viereck");
	Msecrect = (id)class_createInstance(class, 0);
	Taktrect = (id)class_createInstance(class, 0);

	[self obj_create : &MeinMsecrahmen : "Msecrahmen"] ;
	[self obj_create : &MeinTaktrahmen : "Taktrahmen"] ;
	[MeinMsecrahmen init] ;
	[MeinTaktrahmen init] ;
	[MeinMsecrahmen Start : self] ;
	[MeinTaktrahmen Start : self] ;

	[MeinMsecrahmen SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "MAUSMENUE_DER_ZEITLEISTEN")] ;
	[MeinTaktrahmen SetPopupBar : LoadMenu(GetModuleHandle("Leinwand"), "MAUSMENUE_DER_TAKTLEISTEN")] ;
};
-(void)zeigen
{
	[super zeigen] ;
	[MeinMsecrahmen Show : SW_SHOWNORMAL] ;
	[MeinTaktrahmen Show : SW_SHOWNORMAL] ;
};
-(void)verstecken
{
	[super verstecken] ;
	[MeinMsecrahmen Show : SW_HIDE] ;
	[MeinTaktrahmen Show : SW_HIDE] ;
};
-(void)UpdateLeisten
{
	HWND phwnd = [Parent GetHandle];
	assert(Msecleistenrect.right);
	InvalidateRect(phwnd, &Msecleistenrect, 0);
	assert(Taktleistenrect.right);
	InvalidateRect(phwnd, &Taktleistenrect, 0);
};
-(Viereck*)GetDisplayviereck { return nil; };
-(void)Zeitleisten_ausschalten
{
	RECT r = { 0, 0, 0, 0 };
	[Msecrect SetRect : &r] ;
	[MeineMsecleiste neue_Grenzen : [Msecrect GetRect] ] ;
	{
		SIZE sz = { [Msecrect Width] ,[Msecrect Height] };
		[MeinMsecrahmen SetSize : &sz] ;
		if ([MeinMsecrahmen GetHandle])[MeinMsecrahmen Move : [Msecrect Left] : [Msecrect Top] : sz.cx : sz.cy];
		//[Msecrect ausdrucken];
		//printf("Msecrahmen:  ..%d  %d.\n", [MeinMsecrahmen GetWidth], [MeinMsecrahmen GetHeight]);
	}
	[Taktrect SetRect : &r] ;
	[MeineTaktleiste neue_Grenzen : [Taktrect GetRect] ] ;
	{
		SIZE sz = { [Taktrect Width] ,[Taktrect Height] };
		[MeinTaktrahmen SetSize : &sz] ;
		if ([MeinTaktrahmen GetHandle])[MeinTaktrahmen Move : [Taktrect Left] : [Taktrect Top] : sz.cx : sz.cy];
	}
};
-(void)Zeitleisten_neu_begrenzen
{
	Viereck* dspvrk = [self GetDisplayviereck];
	if (!dspvrk) { [self Zeitleisten_ausschalten] ; return; };
	Msecleistenrect.left = [dspvrk Left];
	Msecleistenrect.top = DisplayOrigin.y + Werkzeuge_Hoehe;
	Msecleistenrect.right = DisplayOrigin.x + Width;
	Msecleistenrect.bottom = DisplayOrigin.y + Werkzeuge_Hoehe + ZEITLEISTEHOEHE;
	[Msecrect SetRect : &Msecleistenrect] ;
	assert(Msecrect);
	assert(MeineMsecleiste);
	[MeineMsecleiste neue_Grenzen : [Msecrect GetRect] ] ;
	[Msecrect verschirme : [Parent GetHandle] ] ;
	[Msecrect entschirme : hWnd] ;
	{
		SIZE sz = { [Msecrect Width] ,[Msecrect Height] };
		[MeinMsecrahmen SetSize : &sz] ;
		if ([MeinMsecrahmen GetHandle])[MeinMsecrahmen Move : [Msecrect Left] : [Msecrect Top] : sz.cx : sz.cy];
	}
	Taktleistenrect.left = [dspvrk Left];
	Taktleistenrect.top = DisplayOrigin.y + Werkzeuge_Hoehe + ZEITLEISTEHOEHE;
	Taktleistenrect.right = DisplayOrigin.x + Width;
	Taktleistenrect.bottom = DisplayOrigin.y + Werkzeuge_Hoehe + ZEITLEISTEHOEHE + TAKTLEISTEHOEHE;
	[Taktrect SetRect : &Taktleistenrect] ;
	[MeineTaktleiste neue_Grenzen : [Taktrect GetRect] ] ;
	[Taktrect verschirme : [Parent GetHandle] ] ;
	[Taktrect entschirme : hWnd] ;
	{
		SIZE sz = { [Taktrect Width] ,[Taktrect Height] };
		[MeinTaktrahmen SetSize : &sz] ;
		if ([MeinTaktrahmen GetHandle])[MeinTaktrahmen Move : [Taktrect Left] : [Taktrect Top] : sz.cx : sz.cy];
	}
};
@end

@implementation Mehrspureditor : Taktrahmenfenster
- (void)zeichne_Titel
{
	/ char Titeltext[64];
	const char* Dateiname = ermittle_Dateititel();
	snprintf(Titeltext, 64, "[%s]", Dateiname);
	SetWindowText(hWnd, Titeltext); /
};
@end

@implementation Einzelspureditor : Taktrahmenfenster
- (void)zeichne_Titel
{
	/ char Titeltext[64];
	const char* Spurnamen = ermittle_Spurnamen(exportiere_aktuelle_Spur());
	int s = strlen(Spurnamen);
	int dargestellte_Spur = ermittle_aktuelle_Spur();
	if (s > 0 && s < 60)
	{
		snprintf(Titeltext, 64, "Track %d (%s)", dargestellte_Spur + 1, Spurnamen);
	}
	else
	{
		snprintf(Titeltext, 64, "Track %d", dargestellte_Spur + 1);
	}
	SetWindowText(hWnd, Titeltext); /
};
@end

void Notendialog_abfragen();

/ @implementation Noteneditor : STObject
- (id) init: (Window*) w
	{
		//if (!(self = [super init])) return nil;
		Class class = (Class) objc_getClass("NotenDialog");
		assert(class);
		DerNotenDialog = (id) class_createInstance(class, 0);
		assert(DerNotenDialog);
		[DerNotenDialog initialisieren_und_verknuepfen: w];
		return self;
	};
- (void) Start: (Window*) w
	{
		//GUIAktion_setzen(GUIAktion_Notendialog_abfragen, Notendialog_abfragen);
		[DerNotenDialog Start: w];
	};
- (void) zeigen: (int) Zeit: (DecodierteBotschaft) d: (int) Info
	{
		alte_Taste = d.Val1;
		alter_Kanal = d.Kanal;
		assert((alter_Kanal & 0x0F) == alter_Kanal);
		[DerNotenDialog zeigen: Zeit: d.Kanal: d.Val1: d.Val2: Info & 0x7FFF: (Info >> 16)];
	};
- (void) abfragen
	{
		Undostufe_anlegen("Edit Note");
		int z  = [DerNotenDialog abfragen: 0];
		// int d1 = 0x90 | w1 | (w2 << 8) | (w3 << 16);
		int d = 0x90 | (alte_Taste << 8) | alter_Kanal;
		int neuer_Kanal = [DerNotenDialog abfragen: 1];
		int neue_Taste = [DerNotenDialog abfragen: 2];
		int neue_Velo = [DerNotenDialog abfragen: 3];
		int neue_Laenge = [DerNotenDialog abfragen: 4];
		//int neue_Flags = ([DerNotenDialog abfragen: 5] & 0x3) | (([DerNotenDialog abfragen: 6] & 0x3) << 2) | (([DerNotenDialog abfragen: 7] & 0x3) << 4);
		int neue_Flags = ([DerNotenDialog abfragen: 5] & 0x3) | (([DerNotenDialog abfragen: 6] & 0x3) << 2);
		//printf("Note edieren mit neuer Taste %d\n", neue_Taste);
		eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
		Note_aktualisieren(z, d, neue_Taste, neuer_Kanal, neue_Velo, neue_Laenge, neue_Flags);
		// Ereignis_loeschen(z, d2);
		// Ereignis_einfuegen(z, d1, (ln & 0x7FFF) | (flags << 16));
		alle_Sequenzerfenster_neuzeichnen(1);
	};
@end /

@implementation Noteneditor : STObject
- (id)init : (Display*)d
{
	//if (!(self = [super init])) return nil;
	Class class = (Class)objc_getClass("NotenDialog");
	assert(class);
	DerNotenDialog = (id)class_createInstance(class, 0);
	assert(DerNotenDialog);
	[DerNotenDialog initialisieren_und_verknuepfen : d] ;
	return self;
};
/  - (void) Start: (Window*) w
	{
		//GUIAktion_setzen(GUIAktion_Notendialog_abfragen, Notendialog_abfragen);
		[DerNotenDialog Start: w];
	};  /
-(void)zeigen: (int)Zeit : (DecodierteBotschaft)d : (int)Info
{
	// alte_Taste = d.Val1;
	// alter_Kanal = d.Kanal;
	// assert((alter_Kanal & 0x0F) == alter_Kanal);
	// [DerNotenDialog zeigen: Zeit: d.Kanal: d.Val1: d.Val2: Info & 0x7FFF: (Info >> 16)];
};
-(void)abfragen
{
	/ 		Undostufe_anlegen("Edit Note");
			int z  = [DerNotenDialog abfragen: 0];
			// int d1 = 0x90 | w1 | (w2 << 8) | (w3 << 16);
			int d = 0x90 | (alte_Taste << 8) | alter_Kanal;
			int neuer_Kanal = [DerNotenDialog abfragen: 1];
			int neue_Taste = [DerNotenDialog abfragen: 2];
			int neue_Velo = [DerNotenDialog abfragen: 3];
			int neue_Laenge = [DerNotenDialog abfragen: 4];
			//int neue_Flags = ([DerNotenDialog abfragen: 5] & 0x3) | (([DerNotenDialog abfragen: 6] & 0x3) << 2) | (([DerNotenDialog abfragen: 7] & 0x3) << 4);
			int neue_Flags = ([DerNotenDialog abfragen: 5] & 0x3) | (([DerNotenDialog abfragen: 6] & 0x3) << 2);
			//printf("Note edieren mit neuer Taste %d\n", neue_Taste);
			eventuellen_Spiegelpart_realisieren(ermittle_aktuelle_Spur(), z);
			Note_aktualisieren(z, d, neue_Taste, neuer_Kanal, neue_Velo, neue_Laenge, neue_Flags);
			// Ereignis_loeschen(z, d2);
			// Ereignis_einfuegen(z, d1, (ln & 0x7FFF) | (flags << 16));
			alle_Sequenzerfenster_neuzeichnen(1); /
};
@end

/ ******************************************************************************* /

/ @implementation Linealist : STObject
- (id) init
	{
		[self obj_create: &Fokusrect: "Viereck"];
		return self;
	};
- (void) LinealStartzeit: (int) i { LinealStartzeit = i; }
- (void) LinealStoppzeit: (int) i { LinealStoppzeit = i; }
- (void) LinealStartwert: (int) i { LinealStartwert = i; }
- (void) LinealStoppwert: (int) i { LinealStoppwert = i; }
- (void) Rahmen_starten: (int) x: (int) y
	{
		Kastenzug = YES;
		[Fokusrect EraseRect];
		LinealX = x;
		LinealY = y;
		LinealStartzeit = LinealStoppzeit = 0;
	};
- (BOOL) Rahmen_veraendern: (int) x: (int) y: (RECT*) r
	{
		if (!(Kastenzug)) return NO;
		r->left = minimum(x, LinealX);
		r->top = minimum(y, LinealY);
		r->right = maximum(x, LinealX);
		r->bottom = maximum(y, LinealY);
		// if (x < LinealX)
		// {
			// r->left = x; r->top = y; r->right = LinealX; r->bottom = LinealY;
		// }
		// else
		// {
			// r->left = LinealX; r->top = LinealY; r->right = x; r->bottom = y;
		// }

		return YES;
	};
- (void) Rahmen_zeichnen: (WinDC*) SeinDC: (RECT*) r
	{
		//printf("%ld %ld %ld %ld\n", r->left, r->top, r->right, r->bottom);
		if (LinealStartzeit < LinealStoppzeit)
		{
			[SeinDC SetROP: R2_XORPEN];
			if ([Fokusrect Width])
			{
				[SeinDC MoveTo: [Fokusrect Left]: [Fokusrect Top]];
				[SeinDC LineTo: [Fokusrect Left]: [Fokusrect Bottom]];
				[SeinDC LineTo: [Fokusrect Right]: [Fokusrect Bottom]];
				[SeinDC LineTo: [Fokusrect Right]: [Fokusrect Top]];
				[SeinDC LineTo: [Fokusrect Left]: [Fokusrect Top]];
			}
			[Fokusrect SetRect: r->left: r->top: r->right: r->bottom];
			[SeinDC MoveTo: [Fokusrect Left]: [Fokusrect Top]];
			[SeinDC LineTo: [Fokusrect Left]: [Fokusrect Bottom]];
			[SeinDC LineTo: [Fokusrect Right]: [Fokusrect Bottom]];
			[SeinDC LineTo: [Fokusrect Right]: [Fokusrect Top]];
			[SeinDC LineTo: [Fokusrect Left]: [Fokusrect Top]];
			[SeinDC SetROP: R2_COPYPEN];
		}
	};
- (BOOL) Rahmen_abfragen: (Linealkasten*) lk
	{
		if (!(Kastenzug)) return NO;
		Kastenzug = NO;
		if (LinealStartzeit < LinealStoppzeit) { lk->sz1 = LinealStartzeit; lk->sz2 = LinealStoppzeit; } else { lk->sz2 = LinealStartzeit; lk->sz1 = LinealStoppzeit; }
		if (LinealStartwert < LinealStoppwert) { lk->sw1 = LinealStartwert; lk->sw2 = LinealStoppwert; } else { lk->sw2 = LinealStartwert; lk->sw1 = LinealStoppwert; }
		return YES;
	};
@end /

@implementation Linealist : STObject
- (id)init
{
	[self obj_create : &Fokusrect : "Viereck"] ;
	return self;
};
-(void)LinealStartzeit: (int)i { LinealStartzeit = i; }
- (void)LinealStoppzeit : (int)i { LinealStoppzeit = i; }
- (void)LinealStartwert : (int)i { LinealStartwert = i; }
- (void)LinealStoppwert : (int)i { LinealStoppwert = i; }
- (void)Rahmen_starten : (int)x : (int)y
{
	Kastenzug = YES;
	[Fokusrect EraseRect] ;
	LinealX = x;
	LinealY = y;
	LinealStartzeit = LinealStoppzeit = 0;
};
-(BOOL)Rahmen_veraendern: (int)x : (int)y : (RECT*)r
{
	if (!(Kastenzug)) return NO;
	r->left = minimum(x, LinealX);
	r->top = minimum(y, LinealY);
	r->right = maximum(x, LinealX);
	r->bottom = maximum(y, LinealY);
	// if (x < LinealX)
	// {
		// r->left = x; r->top = y; r->right = LinealX; r->bottom = LinealY;
	// }
	// else
	// {
		// r->left = LinealX; r->top = LinealY; r->right = x; r->bottom = y;
	// }

	return YES;
};
-(void)Rahmen_zeichnen: (WinDC*)SeinDC : (RECT*)r : (RECT*)grenzen
{
	//printf("%ld %ld %ld %ld\n", r->left, r->top, r->right, r->bottom);
	if (LinealStartzeit < LinealStoppzeit)
	{
		[SeinDC SetROP : R2_XORPEN] ;
		if ([Fokusrect Width])
		{
			[SeinDC MoveTo : grenzen->left + [Fokusrect Left] : grenzen->top + [Fokusrect Top]] ;
			[SeinDC LineTo : grenzen->left + [Fokusrect Left] : grenzen->top + [Fokusrect Bottom]] ;
			[SeinDC LineTo : grenzen->left + [Fokusrect Right] : grenzen->top + [Fokusrect Bottom]] ;
			[SeinDC LineTo : grenzen->left + [Fokusrect Right] : grenzen->top + [Fokusrect Top]] ;
			[SeinDC LineTo : grenzen->left + [Fokusrect Left] : grenzen->top + [Fokusrect Top]] ;
		}
		[Fokusrect SetRect : r->left : r->top : r->right : r->bottom];
		[SeinDC MoveTo : grenzen->left + [Fokusrect Left] : grenzen->top + [Fokusrect Top]] ;
		[SeinDC LineTo : grenzen->left + [Fokusrect Left] : grenzen->top + [Fokusrect Bottom]] ;
		[SeinDC LineTo : grenzen->left + [Fokusrect Right] : grenzen->top + [Fokusrect Bottom]] ;
		[SeinDC LineTo : grenzen->left + [Fokusrect Right] : grenzen->top + [Fokusrect Top]] ;
		[SeinDC LineTo : grenzen->left + [Fokusrect Left] : grenzen->top + [Fokusrect Top]] ;
		[SeinDC SetROP : R2_COPYPEN] ;
	}
};
-(BOOL)Rahmen_abfragen: (Linealkasten*)lk
{
	if (!(Kastenzug)) return NO;
	Kastenzug = NO;
	if (LinealStartzeit < LinealStoppzeit) { lk->sz1 = LinealStartzeit; lk->sz2 = LinealStoppzeit; }
	else { lk->sz2 = LinealStartzeit; lk->sz1 = LinealStoppzeit; }
	if (LinealStartwert < LinealStoppwert) { lk->sw1 = LinealStartwert; lk->sw2 = LinealStoppwert; }
	else { lk->sw2 = LinealStartwert; lk->sw1 = LinealStoppwert; }
	return YES;
};
@end
*/

/*
// Zeitleiste.m

#include "Zeitleiste.h"

@implementation Zeitleiste : Display
- (id)init : (HDC)dc
{
	if (!(self = [super init : dc])) return nil;
	[self color_create : &Rahmenfarbe : "ZEITRAHMEN"] ;
	return self;
};
// - (void) MaxSize: (WINSIZE*) s { s->w = 1280; s->h = 120; };
@end
*/

/*
// Msecleiste.m

#include "Msecleiste.h"
#include "../../C/Grafik/Farbwerte.h"
#include "../../C/Grafik/Fonts.h"
// #include "../../C/Grafik/Grafikfunktionen.h"
#include "../../C/GUI/Namen.h"
#include "../../C-Includes/Macros.h"
// #include "../../C/GUI/Tips.h"

#undef MSECLOG

@implementation Msecleiste : Zeitleiste
- (id)init : (HDC)dc : (HWND)hWnd
{
	if (!(self = [super init : dc])) return nil;

	Class class = (Class)objc_getClass("Markierer");
	MeinMarkierer = (id)class_createInstance(class, 0);
	[MeinMarkierer init : ist_Farbe("HELLGRUEN") : hWnd] ;
	Frameabstand = 4000;
	[Fuellung NewColor : ist_Farbe("KAUMMEHRGRUEN")] ;
	letzter_Mausframe = 0LL;
	//Tiptext = Luatipp(0, "Msecleistentipp");
	return self;
};
-(void)verknuepfen: (Absolutzeitfenster*)r0
{
	self->r = r0;
	[r0 setze_Msecleiste : self] ;
};
-(void)zeichne_Rahmen
{
#ifdef MSECLOG
	printf("<Msecleiste> zeichne Rahmen auf %d %d ...\n", [MeineGrenzen Left], [MeineGrenzen Top]);
#endif
	[MeinDC FillRect : [MeineGrenzen GetRect] : [Hintergrund Brush] ];
	[MeinDC FrameRect : [MeineGrenzen GetRect] : [Rahmenfarbe Brush] ] ;
};
-(void)plane_Strich: (int)f
{
	vorletzter_Strich = letzter_Strich; letzter_Strich = f;
};
-(void)plane_Frame: (int)f
{
	vorletzter_Frame = letzter_Frame; letzter_Frame = f;
};
-(BOOL)plane_Beschriftung
{
	if ((letzter_Strich >= 0) && (vorletzter_Strich >= 0))
	{
		const char* c = Msecname([r Frame_zu_Msec : vorletzter_Frame]);
		SIZE s; [MeinDC GetTextExtent : c: &s] ;
		int w = s.cx + 8;
		return (w < (letzter_Strich - vorletzter_Strich));
	}
	else
	{
		return YES;
	}
};
-(BOOL)zeichne_Beschriftung
{
	if ((letzter_Strich >= 0) && (vorletzter_Strich >= 0))
	{
		//  4 letzter_Strich height: self 2/ SetRect: Textviereck
		const char* c = Msecname((int)[r Frame_zu_Msec : vorletzter_Frame]);
		[MeinDC TextOut : [MeineGrenzen Left] + vorletzter_Strich + 4 : [MeineGrenzen Top] + [MeineGrenzen Height] / 2 : c] ;
		return YES;
	}
	return NO;
};
-(void)plane_Markierungen
{
	Frameabstand = maximum(1000, Frameabstand / 2);
	BOOL alles_hat_gepasst;
	do
	{
		alles_hat_gepasst = YES;
		letzter_Frame = letzter_Strich = -1;
		int f1 = [r ermittle_Startframe];
		int f2 = [r ermittle_Stoppframe];
		int fx = ((f1 / Frameabstand) + 1) * Frameabstand;
		do
		{
			[self plane_Frame : fx] ;
			[self plane_Strich : [r Frame_zu_Pixel : fx] ] ;
			if (![self plane_Beschriftung])
			{
				alles_hat_gepasst = NO;
				Frameabstand *= 2;
				break;
			}
			else
			{
				fx += Frameabstand;
			}
		} while (fx < f2);
	} while (!alles_hat_gepasst);
};
-(void)zeichne_Strich: (int)x
{
	[self plane_Strich : x] ;
	[MeinDC MoveTo : [MeineGrenzen Left] + x : [MeineGrenzen Top] + [MeineGrenzen Height] - 1] ;
	[MeinDC LineTo : [MeineGrenzen Left] + x : [MeineGrenzen Top] + [MeineGrenzen Height] - Strichlaenge] ;
};
-(void)zeichne_Markierungen
{
	letzter_Frame = letzter_Strich = -1;
	int f1 = [r ermittle_Startframe];
	int f2 = [r ermittle_Stoppframe];
	int fx = ((f1 / Frameabstand) + 1) * Frameabstand;
	do
	{
		[self plane_Frame : fx] ;
		[self zeichne_Strich : [r Frame_zu_Pixel : fx] ] ;
		[self zeichne_Beschriftung] ;
		fx += Frameabstand;
	} while (fx < f2);
};
-(void)zeichne_Lokatoren
{
	long long l1 = [r ermittle_Lokatorstart];
	long long l2 = [r ermittle_Lokatorstopp];
	if (l1 != l2)
	{
		int sx1 = [r Frame_zu_Pixel : l1];
		int sx2 = [r Frame_zu_Pixel : l2];
#ifdef MSECLOG
		printf("<Msecleiste> zeichne Lokatoren auf %d %d %d %d ...\n", [MeineGrenzen Left] + sx1, [MeineGrenzen Top] + 1, [MeineGrenzen Left] + sx2, [MeineGrenzen Bottom] - 1);
#endif
		RECT r0 = { [MeineGrenzen Left] + sx1,[MeineGrenzen Top] + 1,[MeineGrenzen Left] + sx2,[MeineGrenzen Bottom] - 1 };
		[MeinDC FillRect : &r0 : [Fuellung Brush] ] ;
	}
};
-(void)zeichnen
{
	[MeinDC SelectObject : KleinerFont()] ;
	[MeinDC SelectObject : [Rahmenfarbe Pen] ] ;
	[MeinDC SetTextColor : [Text Color] ] ;
	Strichlaenge = [MeineGrenzen Height] / 3;
	[MeinMarkierer auf_0] ;
	// MeinReferenzfenster 0= abort" Audiofenster nicht gesetzt"
	[self zeichne_Rahmen] ;
	// [ Msecleistenlog ] [IF] cr ." <Msecleiste> zeichne Lokatoren ..." [THEN]
	[self zeichne_Lokatoren] ;
	// [ Msecleistenlog ] [IF] cr ." <Msecleiste> plane Markierungen ..." [THEN]
	[self plane_Markierungen] ;
#ifdef MSECLOG
	printf("<Msecleiste> zeichne Markierungen ...\n");
#endif
	[self zeichne_Markierungen];
#ifdef MSECLOG
	printf("<Msecleiste> Msec-Leiste fertig ...\n");
#endif
};
-(void)zeichne_Framemarkierung: (long long)s
{
	int sx = [r Frame_zu_Pixel : s];
	[MeinMarkierer zeichne : MeineGrenzen: MeinDC: sx] ;
};
// :M zeichne_Lokatoren:
	// depth >r
	// ermittle_Lokatorstart: [ MeinReferenzfenster ] ermittle_Lokatorstopp: [ MeinReferenzfenster ] 4dup d<>
	// IF
		// Frame_zu_Pixel: [ MeinReferenzfenster ] 1- -rot Frame_zu_Pixel: [ MeinReferenzfenster ] 1+ swap
		// ( x1 x2 -- ) 1 swap height: self 1- SetRect: Rahmenviereck
		// KAUMMEHRGRUEN Rahmenviereck FillRect: MeinDC
	// ELSE
		// 4drop
	// THEN
	// depth r> <> abort" Stack unbalanciert in 'zeichne_Lokatoren: Msecleiste' "
// ;M
-(void)OnLeftDown
{
	///long long l1 = [r Pixel_zu_Frame: letzte_Mausposition.x];
	///[r Frameposition_versetzen: l1];		
};
-(void)linken_Lokator_setzen: (int)x
{
	// Zeichnungsmutex Mutex_betreten drop
	[r setze_Lokatorstart : [r Pixel_zu_Frame : x] ] ;
	// Zeichnungsmutex Mutex_verlassen drop
	[self zeichnen] ;
};
-(void)rechten_Lokator_setzen: (int)x
{
	// Zeichnungsmutex Mutex_betreten drop
	[r setze_Lokatorstopp : [r Pixel_zu_Frame : x] ] ;
	// Zeichnungsmutex Mutex_verlassen drop
	[self zeichnen] ;
};
-(void)Lokatoren_nach_vorne
{
	long long l1 = [r ermittle_Lokatorstart];
	long long l2 = [r ermittle_Lokatorstopp];
	if (l2 > l1)
	{
		long long diff = l2 - l1;
		if (l1 > diff)
		{
			[r setze_Lokatorstart : l1 - diff] ;
			[r setze_Lokatorstopp : l1] ;
		}
	}
	[self zeichnen] ;
};
-(void)Lokatoren_nach_hinten
{
	long long l1 = [r ermittle_Lokatorstart];
	long long l2 = [r ermittle_Lokatorstopp];
	if (l2 > l1)
	{
		long long diff = l2 - l1;
		[r setze_Lokatorstopp : l2 + diff] ;
		[r setze_Lokatorstart : l2] ;
	}
	[self zeichnen] ;
};
-(void)OnRightDown
{
	///letzter_Mausframe = [r Pixel_zu_Frame: letzte_Mausposition.x];
	///[super OnRightDown];
};
-(int)Kommando: (int)n : (int)par1 : (int)par2
{
	switch (n)
	{
	case 0: // case LOK_LINKS:  
		[self linken_Lokator_setzen : par1] ;
		break;
	case 1: // case LOK_RECHTS: 
		[self rechten_Lokator_setzen : par1] ;
		break;
	case 2:
		[r loesche_Lokatoren] ;
		[self zeichnen] ;
		break;
	case 3:
#ifdef MSECLOG
		printf("<Msecleiste> Frameposition versetzen ...\n");
#endif
		assert(r);
		[r Frameposition_versetzen : [r Pixel_zu_Frame : par1] ] ;
#ifdef MSECLOG
		printf("<Msecleiste> Frameposition versetzt ...\n");
#endif
	}
	return 0;
};
@end

Msecleiste* MeineMsecleiste = NULL;

int DLLIMPORT neue_Msecleiste(HDC dc, HWND hWnd)
{
	Class class = (Class)objc_getClass("Msecleiste");
	MeineMsecleiste = (id)class_createInstance(class, 0);
	assert(MeineMsecleiste);
	[MeineMsecleiste init : dc: hWnd] ;
	return -1;
};

int DLLIMPORT neue_Grenzen_fuer_Msecleiste(RECT* r)
{
	[MeineMsecleiste neue_Grenzen : r] ;
	return -1;
};

int DLLIMPORT zeichne_Msecleiste()
{
	[MeineMsecleiste zeichnen] ;
	return -1;
};

int DLLIMPORT neue_Verknuepfung_fuer_Msecleiste(Absolutzeitfenster* r0)
{
	assert(MeineMsecleiste);
	[MeineMsecleiste verknuepfen : r0] ;
	return -1;
};

int Kommando_an_Msecleiste_senden(int n, int par1, int par2)
{
	assert(MeineMsecleiste);
	return[MeineMsecleiste Kommando : n: par1: par2];
};

int DLLIMPORT Kommando_an_Msecleiste(int n, int par1, int par2)
{
	assert(MeineMsecleiste);
	return[MeineMsecleiste Kommando : n: par1: par2];
};

*/

/*

// Taktleiste.m

#include "Taktleiste.h"
#include "../../C/Grafik/Farbwerte.h"
#include "../../C/Grafik/Fonts.h"
#include "../../C/Grafik/Grafikfunktionen.h"
#include "../../C-Includes/Menu-Defs.h"
#include "../../C-Includes/Macros.h"
#include "../../C/GUI/Werte.h"
///#include "../../C/GUI/Tips.h"
#include "../Hauptfenster.h"

typedef int (CALLBACK* Befehlscallback) (int, int, int, int, int);
extern Befehlscallback Spurbefehl;

*/

Taktleiste::Taktleiste(Taktzeitdisplay* t)
{
	DasDisplay = t;
}

Taktleiste::~Taktleiste() {};

/*
* 
@implementation Taktleiste : Zeitleiste
- (id)init : (HDC)dc
{
	if (!(self = [super init : dc])) return nil;

	valide_Bitmap = NO;

	[Linien NewColor : ist_Farbe("HELLGRUEN")] ;
	[Fuellung NewColor : ist_Farbe("KAUMMEHRGRUEN")] ;

	Class class;

	const char* cln = "Viereck";
	[self obj_create : &Taktviereck : cln] ;
	[self obj_create : &Taktwechselviereck : cln] ;

	class = (Class)objc_getClass("TimeSigDialog");
	assert(class);
	DerTimeSigDialog = (id)class_createInstance(class, 0);
	[DerTimeSigDialog initialisieren_und_verknuepfen : self] ;

	class = (Class)objc_getClass("KeySigDialog");
	DerKeySigDialog = (id)class_createInstance(class, 0);
	[DerKeySigDialog initialisieren_und_verknuepfen : self] ;

	class = (Class)objc_getClass("TempoDialog");
	DerTempoDialog = (id)class_createInstance(class, 0);
	[DerTempoDialog initialisieren_und_verknuepfen : self] ;

	// Tiptext = Luatipp(0, "Taktleistentipp");

	return self;
};
-(void)verknuepfen: (Taktzeitfenster*)r0
{
	self->r = r0;
	[r0 setze_Taktleiste : self] ;
};
-(void)On_Init
{
	// [super On_Init];
	// assert(hWnd);
	// [DerTimeSigDialog     	Start: self];
	// [DerKeySigDialog      	Start: self];
	// [DerTempoDialog       	Start: self];
};
*/

void Taktleiste::neue_Grenzen(RectF* r)
{
	__super::neue_Grenzen(r);

	RectF r0 = *r;
	// r0.Width -= 1;
	r0.Height = r->Height / 2;
	Taktviereck.SetRect(&r0);

	RectF r1 = *r;
	r1.Y += r0.Height;
	// r1.Width -= 1;
	r1.Height = r->Height / 2;
	Taktwechselviereck.SetRect(&r1);
}

void Taktleiste::zeichne_Rahmen(Graphics* graphics)
{
	Pen LinienPen(Rahmenfarbe);
	graphics->DrawRectangle(&LinienPen, *Taktviereck.GetRect());
	graphics->DrawRectangle(&LinienPen, *Taktwechselviereck.GetRect());
}

void Taktleiste::zeichne_Hauptstrich(Graphics* graphics, int x)
{
	DasDisplay->zeichne_Taktstrich(graphics, x);
}

void Taktleiste::zeichne_Nebenstrich(Graphics* graphics, int x)
{
	DasDisplay->zeichne_Schlagstrich(graphics, x);
}

void Taktleiste::zeichne_Taktstriche(Graphics* graphics)
{
	DasDisplay->auf_Tick(DasDisplay->ermittle_Starttick());
	int x1 = -1;
	int ax = x1;
	x1 = DasDisplay->Tick_zu_Pixel(DasDisplay->aktuelle_Taktzeit());
	while (ax < MeineGrenzen->Width())
	{
		int Zeit = DasDisplay->aktuelle_Taktzeit();
		if (Zeit > 0 && x1 < (int) MeineGrenzen->Width()) this->zeichne_Hauptstrich(graphics, (int) MeineGrenzen->Left() + x1);
		int nSchlaege = DasDisplay->Schlaege_pro_Takt();
		int nTicks = DasDisplay->Ticks_pro_Schlag();
		int i;
		for (i = 1; i < nSchlaege; i++)
		{
			Zeit += nTicks;
			int x2 = DasDisplay->Tick_zu_Pixel(Zeit);
			x2 = minimum(x2, (int) MeineGrenzen->Width());
			if (Zeit > 0 && x2 < (int) MeineGrenzen->Width()) this->zeichne_Nebenstrich(graphics, (int) MeineGrenzen->Left() + x2);
		}
		DasDisplay->naechster_Takt();
		ax = x1;
		x1 = DasDisplay->Tick_zu_Pixel(DasDisplay->aktuelle_Taktzeit());
	}
}

/*

-(void)zeichne_Hauptkugel: (int)x
{
	int xx = [Taktviereck Left] + x;
	[MeinDC MoveTo : xx: [Taktviereck Bottom] - 1] ;
	[MeinDC LineTo : xx: [Taktviereck Bottom] - Strichlaenge] ;
	//[r zeichne_Taktstrich: x];
	[MeinDC SelectObject : [Fuellung Pen] ] ;
	[MeinDC Circle : xx: [Taktwechselviereck Bottom] - 7 : 6] ;
	[MeinDC SelectObject : [Rahmenfarbe Pen] ] ;
}

-(void)zeichne_Nebenkugel: (int)x
{
	int xx = [Taktviereck Left] + x;
	[MeinDC MoveTo : xx: [Taktviereck Bottom] - 1] ;
	[MeinDC LineTo : xx: [Taktviereck Bottom] - Strichlaenge] ;
	//[r zeichne_Schlagstrich: x];
	[MeinDC SelectObject : [Fuellung Pen] ] ;
	[MeinDC Circle : xx: [Taktwechselviereck Bottom] - 5 : 4] ;
	[MeinDC SelectObject : [Rahmenfarbe Pen] ] ;
};
// :M zeichnen:
	// -9999 to letzter_Taktwechselvermerk
	// height: Taktviereck 3 / to Strichlaenge
	// false to valide_Bitmap
// ;M

// create Taktziffer 12 allot
// Rectangle Textviereck

	// 4 to Strichlaenge

// :M plane_Strich: ( x -- )
	// letzter_Strich to vorletzter_Strich to letzter_Strich
// ;M

// :M zeichne_Strich: ( x -- )
	// dup plane_Strich: self
	// ORANGE LineColor: MeinDC
	// height: Taktviereck 2dup ( -- x y x y ) Strichlaenge - moveto: MeinDC lineto: MeinDC
// ;M
-(void)zeichne_Taktwechselvermerk: (int)numden : (int)x
{
	//printf("Taktwechsel ------> %d/%d\n", numden >> 8, 1 << (numden & 0xFF));
	if (x > (letzter_Taktwechselvermerk + 25))
	{
		letzter_Taktwechselvermerk = x;
		char c[32];
		//printf("Taktwechsel ------> %d/%d\n", numden >> 8, 1 << (numden & 0xFF));
		snprintf(c, 32, "%d/%d", numden >> 8, 1 << (numden & 0xFF));
		[MeinDC SelectObject : EtwasGroessererFont()] ;
		[MeinDC TextOut : [Taktwechselviereck Left] + maximum(2, x) : [Taktwechselviereck Top] + 2 : c] ;
		[MeinDC SelectObject : KleinerFont()] ;
	}
};

*/

void Taktleiste::zeichne_Markierungen(Graphics* graphics)
{
	FontFamily  fontFamily(L"Arial");
	Font        font(&fontFamily, KLEINER_FONT, FontStyleRegular, UnitPixel);

	SolidBrush brush(ermittle_Textfarbe());

	WCHAR c[8];
	DasDisplay->auf_Tick(DasDisplay->ermittle_Starttick());
	int x1 = -1;
	int ax = x1;
	x1 = DasDisplay->Tick_zu_Pixel(DasDisplay->aktuelle_Taktzeit());
	while (ax < MeineGrenzen->Width())
	{
		x1 = minimum(x1, (int) MeineGrenzen->Width());
		if (ax > 0)
		{
			swprintf(c, 8, L"%d", DasDisplay->aktuelle_Taktnummer() - 1);
			// SIZE s; 
			// HDC currentDC = graphics->GetHDC();
			// ::GetTextExtentPoint32W(currentDC, c, 8, &s);
			// int w = s.cx + 8;
			// if (w < (x1 - ax))
			// {
				PointF p0(Taktviereck.Left() + ax + 4, Taktviereck.Top() + Taktviereck.Height() / 3);
				graphics->DrawString(c, -1, &font, p0, &brush);
				// ::TextOutA(thisDC, (int) , (int) Taktviereck.Top() + (int) Taktviereck.Height() / 3, c, 8);
			// }
		}
		DasDisplay->naechster_Takt();
		ax = x1;
		x1 = DasDisplay->Tick_zu_Pixel(DasDisplay->aktuelle_Taktzeit());
	}
}

/*

-(void)zeichne_Markierungen
{
	char c[8];
	[r auf_Tick : [r ermittle_Starttick] ] ;
	int x1 = -1;
	int ax = x1;
	x1 = [r Tick_zu_Pixel : [r aktuelle_Taktzeit] ];
	Anzahl_Hauptkugeln = 0;
	Anzahl_Nebenkugeln = 0;
	BOOL keine_Hauptkugeln = NO;
	BOOL keine_Nebenkugeln = NO;
	while (ax < [MeineGrenzen Width])
	{
		int numden = [r letzter_Taktwechsel];
		if (numden)
		{
			[self zeichne_Taktwechselvermerk : numden: x1] ;
		}
		x1 = minimum(x1, [MeineGrenzen Width]);
		if (ax > 0)
		{
			snprintf(c, 8, "%d", [r aktuelle_Taktnummer] - 1);
			SIZE s; [MeinDC GetTextExtent : c: &s] ;
			int w = s.cx + 8;
			if (w < (x1 - ax))
			{
				[MeinDC TextOut : [Taktviereck Left] + ax + 4 : [Taktviereck Top] + [Taktviereck Height] / 3 : c] ;
			}
		}
		int Zeit = [r aktuelle_Taktzeit];
		if (!keine_Hauptkugeln && Zeit > 0 && x1 < [MeineGrenzen Width] && Anzahl_Hauptkugeln < MAXKUGELN)
		{
			Hkx[Anzahl_Hauptkugeln++] = x1;
			if (Anzahl_Hauptkugeln > 1)
			{
				if ((Hkx[Anzahl_Hauptkugeln - 1] - Hkx[Anzahl_Hauptkugeln - 2]) < 20)
				{
					keine_Hauptkugeln = YES;
				}
			}
			//[self zeichne_Hauptkugel: x1];
		}
		int nSchlaege = [r Schlaege_pro_Takt];
		int nTicks = [r Ticks_pro_Schlag];
		int i;
		for (i = 1; i < nSchlaege; i++)
		{
			Zeit += nTicks;
			int x2 = [r Tick_zu_Pixel : Zeit];
			x2 = minimum(x2, [MeineGrenzen Width]);
			if (!keine_Nebenkugeln && Zeit > 0 && x2 < [MeineGrenzen Width] && Anzahl_Nebenkugeln < MAXKUGELN)
			{
				Nkx[Anzahl_Nebenkugeln++] = x2;
				if (Anzahl_Nebenkugeln > 1)
				{
					if ((Nkx[Anzahl_Nebenkugeln - 1] - Nkx[Anzahl_Nebenkugeln - 2]) < 20)
					{
						keine_Nebenkugeln = YES;
					}
				}
				//[self zeichne_Nebenkugel: x2];
			}
		}
		[r naechster_Takt];
		ax = x1;
		x1 = [r Tick_zu_Pixel : [r aktuelle_Taktzeit] ];
	}
	if (keine_Hauptkugeln)
	{
		Anzahl_Hauptkugeln = 0;
	}
	else
	{
		int i;
		for (i = 0; i < Anzahl_Hauptkugeln; i++)
		{
			[self zeichne_Hauptkugel : Hkx[i]] ;
		}
	}
	if (keine_Nebenkugeln)
	{
		Anzahl_Nebenkugeln = 0;
	}
	else
	{
		int i;
		for (i = 0; i < Anzahl_Nebenkugeln; i++)
		{
			[self zeichne_Nebenkugel : Nkx[i]] ;
		}
	}
};
*/

void Taktleiste::zeichnen(Graphics* graphics)
{
	/*
	Pen			linienPen(ermittle_Linienfarbe());
	SolidBrush  hintergrundBrush(ermittle_Hintergrundfarbe());

	graphics->FillRectangle(&hintergrundBrush, *ermittle_Grenzen());
	graphics->DrawRectangle(&linienPen, *ermittle_Grenzen());
	*/

	zeichne_Rahmen(graphics);
}

/*
-(void)zeichnen
{
	[MeinDC SelectObject : KleinerFont()] ;
	[MeinDC SelectObject : [Rahmenfarbe Pen] ] ;
	[MeinDC SetTextColor : [Text Color] ] ;
	Strichlaenge = [MeineGrenzen Height] / 3;
	valide_Bitmap = NO;
	[self zeichne_Rahmen] ;
	letzte_Markierung = letzter_Taktwechselvermerk = -9999;
	[self zeichne_Markierungen] ;
	//[self Paint];
	//[r Paint];
};
-(void)loesche_Positionsmarkierung
{
	if (valide_Bitmap)
	{
		RECT rr = { letzte_Markierung - 50, 0, letzte_Markierung + 50,[MeineGrenzen Height] };
		hole_Schirm_zurueck([MeinDC GetHandle], &rr, hdcMem, hbm);
	}
};
-(void)zeichne_Positionsmarkierung: (int)d
{
	int	sx = [r Tick_zu_Pixel : d];
	if (sx >= 0 && sx < [MeineGrenzen Width])
	{
		[self loesche_Positionsmarkierung] ;
		letzte_Markierung = sx;
		RECT rr = { letzte_Markierung - 50, 0, letzte_Markierung + 50,[MeineGrenzen Height] };
		rette_Schirm([MeinDC GetHandle], &rr, &hdcMem, &hbm);
		valide_Bitmap = YES;
		[MeinDC LineColor : Linien] ;
		[MeinDC MoveTo : sx - 40 : 5] ;
		[MeinDC LineTo : sx + 40 : 5] ;
		[MeinDC LineTo : sx: [MeineGrenzen Height] - 5] ;
		[MeinDC LineTo : sx - 40 : 5] ;
		// valide_Bitmap
		// IF
				// letzte_Markierung 50 - 0 100 height: Taktviereck self hbm hdcMem paste-bitmap
		// THEN
		// dup to letzte_Markierung

		// letzte_Markierung 50 - 0 100 height: Taktviereck self  hbm hdcMem copy-bitmap

		// true to valide_Bitmap

		// LTGREEN LineColor: MeinDC
		// dup 40 - 5 moveto: MeinDC
		// dup 40 + 5 lineto: MeinDC
		// dup height: Taktviereck 5 - lineto: MeinDC
		// 40 - 5 lineto: MeinDC
		// Paint: self
	}
};
// - (void) OnLeftDown
	// {
		// if (letzte_Mausposition.y < [Taktviereck Bottom])
		// {
			// long long ll = [r Pixel_zu_Frame: letzte_Mausposition.x];
			// long long llq = [r quantisiere_Frameposition: ll];
			// [r Frameposition_versetzen: llq];
		// }
		// else if (Anzahl_Nebenkugeln > 0)
		// {
			// int t = [r Pixel_zu_Tick: letzte_Mausposition.x];
			// //printf("\nKlick auf Tick %d\n", t);
			// [r auf_Tick: t];
			// int letzter_Taktbeginn = [r aktuelle_Taktzeit]; 
			// //[r naechster_Takt];
			// //int naechster_Taktbeginn = [r aktuelle_Taktzeit];
			// 
			// int tps = [r Ticks_pro_Schlag];
			// int Differenz_zu_letztem_Takt = abs(t - letzter_Taktbeginn);
			// //int Differenz_zu_naechstem_Takt = abs(naechster_Taktbeginn - t);
			// int Schlagindex = Differenz_zu_letztem_Takt / tps;
			// int Differenz_zu_letztem_Einschnitt = t - (letzter_Taktbeginn + Schlagindex * tps);
			// int Differenz_zu_naechstem_Einschnitt = (letzter_Taktbeginn + (Schlagindex + 1) * tps) - t;
// 
			// if (Differenz_zu_letztem_Einschnitt < Differenz_zu_naechstem_Einschnitt)
			// {
				// //if (Schlagindex == 0) vorigen_Takt_strecken(t);
				// ///else/// vorigen_Schlag_strecken(t);
			// }
			// else
			// {
				// //if (Schlagindex >= [r Schlaege_pro_Takt] - 1) naechsten_Takt_strecken(t);
				// ///else/// naechsten_Schlag_strecken(t);
			// }
			// alle_Sequenzerfenster_neuzeichnen(1);
		// }
	// };
-(void)linken_Lokator_setzen: (int)x
{
	// Zeichnungsmutex Mutex_betreten drop
	[r setze_Lokatorstart : [r Tick_zu_Frame : [r quantisiere_Tickposition : [r Pixel_zu_Tick : x] ] ] ] ;
	// Zeichnungsmutex Mutex_verlassen drop
	[r Zeitleisten_neuzeichnen] ;
};
-(void)rechten_Lokator_setzen: (int)x
{
	// Zeichnungsmutex Mutex_betreten drop
	[r setze_Lokatorstopp : [r Tick_zu_Frame : [r quantisiere_Tickposition : [r Pixel_zu_Tick : x] ] ] ] ;
	// Zeichnungsmutex Mutex_verlassen drop
	[r Zeitleisten_neuzeichnen] ;
};
-(void)Position_merken: (int)x
{
	long long ll = [r Pixel_zu_Frame : x];
	letzter_Mausframe = [r quantisiere_Frameposition : ll];
	int t = [r Pixel_zu_Tick : x];
	//printf("Position_merken --- x = %d t = %d\n", x, t);
	letzter_Maustick = [r quantisiere_Tickposition : t];
};
// - (int) MaximaleSpurlaenge
	// {
		// int Gesamtzeilen = ermittle_Spuranzahl();
		// int maxSpurlaenge = TICKBASIS * 4;
		// int i;
		// for (i = 0; i < Gesamtzeilen; i++) maxSpurlaenge = maximum(maxSpurlaenge, ermittle_Spurlaenge(i));
		// return maxSpurlaenge;
	// };
// - (void) Taktversetzung: (int) Polaritaet
	// {
		// long long f1 = [r ermittle_Lokatorstart];
		// long long f2 = [r ermittle_Lokatorstopp];
		// int t1 = [r Frame_zu_Tick: f1]; 
		// int t2 = [r Frame_zu_Tick: f2]; 
		// generiere_ALE(0);
		// void* Taktiterator = neue_Taktiteration(0);
		// Taktiteration_auf_Tick(Taktiterator, t1 + 25); 
		// // uebersetzter Wert koennte ungenau sein 
		// // 480 pro Viertel !!!!!!!!!!?????????????????????
		// // 120 pro Sechszehntel 
		// // kleinstmoeglicher Takt = 1/16
		// t1 = aktuelle_Taktzeit(Taktiterator);
		// int tpt = aktuelle_TicksProTakt(Taktiterator);
		// t2 = t1 + tpt;
		// Taktiteration_beendet(Taktiterator);
		// if (Polaritaet < 0)
		// {
			// t2 = maximum(0, t1);
			// t1 = maximum(0, t1 - tpt);
		// }
		// else
		// {
			// t1 = maximum(0, t2);
			// t2 = maximum(0, t2 + tpt);
		// }
		// if (t1 >= t2) return;
		// [r loesche_Lokatoren];
		// [r setze_Lokatorstopp: [r Tick_zu_Frame: t1]]; 
		// [r setze_Lokatorstart: [r Tick_zu_Frame: t2]];
		// [r Zeitleisten_neuzeichnen];
	// };

-(int)Kommando: (int)n : (int)par1 : (int)par2
{
	// - (int) wm_command: (HWND) h: (UINT) m: (WPARAM) w: (LPARAM) l
		// {
			// int z, w1, w2;
			// DWORD d;
			// else if (l == 0x58)
			// {
				// z  = [DerTimeSigDialog abfragen: 0];
				// w1 = [DerTimeSigDialog abfragen: 1];
				// w2 = [DerTimeSigDialog abfragen: 2];
				// d = ((w1 + 1) << 8) | (w2 + 1);
				// Ereignis_einfuegen(z, 0x58, d);
				// alle_Sequenzerfenster_neuzeichnen(1);
			// }
	switch (n)
	{
	case 0: // case LOK_LINKS:  
		[self linken_Lokator_setzen : par1] ;
		break;
	case 1: // case LOK_RECHTS: 
		[self rechten_Lokator_setzen : par1] ;
		break;
	case 2: //LOK_ALLES:
		[r setze_Lokatorstart : 0LL] ;
		[r setze_Lokatorstopp : [r Pixel_zu_Frame : [r Tick_zu_Pixel : par1] ] ] ;
		[r Zeitleisten_neuzeichnen] ;
		break;
	case 3: // case LOK_TAKT:
		// generiere_ALE(0);
		// void* Taktiterator = neue_Taktiteration(0);
		[r auf_Tick : [r Pixel_zu_Tick : par1] ] ;
		int z0 = [r aktuelle_Taktzeit];
		// z0 = maximum(0, z0); 
		int z1 = [r naechste_Taktzeit];
		// Taktiteration_beendet(Taktiterator);
		[r loesche_Lokatoren] ;
		[r setze_Lokatorstopp : [r Tick_zu_Frame : z1] ] ;
		[r setze_Lokatorstart : [r Tick_zu_Frame : z0] ] ;
		[r Zeitleisten_neuzeichnen] ;
		break;
		// case LOK_VORIGER_TAKT:
		// [self Taktversetzung: -1]; 
		// break;
		// case LOK_NAECHSTER_TAKT:
		// [self Taktversetzung: 1]; 
		// break;
	case 4:
		[r loesche_Lokatoren] ;
		[r Zeitleisten_neuzeichnen] ;
		break;
	case NEUES_TEMPO:
		[self Position_merken : par1] ;
		[DerTempoDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerTempoDialog zeigen] ;//: letzter_Maustick: 120000];
		break;
	case NEUES_METRUM:
		[self Position_merken : par1] ;
		[DerTimeSigDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerTimeSigDialog zeigen] ;//: letzter_Maustick: 3: 1];
		break;
	case NEUE_TONART:
		[self Position_merken : par1] ;
		[DerKeySigDialog StarteMitHandle : HauptfensterHandle()] ;
		[DerKeySigDialog zeigen] ;//: letzter_Maustick: 0]; 
		break;
	case 5:
		[r Frameposition_versetzen : [r Tick_zu_Frame : [r quantisiere_Tickposition : [r Pixel_zu_Tick : par1] ] ] ] ;
		break;
	}
	// }
	return 0;
};

*/

void Taktleiste::kommandiere(int p1, int p2, int p3, int p4)
{
	/*
	int w1, w2;
	switch (p4)
	{
	case 0x51:
		w1 = [DerTempoDialog abfragen : 1];
		Spurbefehl(letzter_Maustick, 0x51, w1, 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0x58:
		w1 = 1 + [DerTimeSigDialog abfragen : 1];
		w2 = 1 + [DerTimeSigDialog abfragen : 2];
		Spurbefehl(letzter_Maustick, 0x58, w2 | (w1 << 8), 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	case 0x59:
		w1 = [DerKeySigDialog abfragen : 1];
		Spurbefehl(letzter_Maustick, 0x59, TonartIndexZuCode(w1), 0, SPURBEFEHL_EREIGNIS_EINFUEGEN);
		break;
	}
	*/
}


/*

Taktleiste* MeineTaktleiste = NULL;

int DLLIMPORT neue_Taktleiste(HDC dc)
{
	Class class = (Class)objc_getClass("Taktleiste");
	MeineTaktleiste = (id)class_createInstance(class, 0);
	assert(MeineTaktleiste);
	[MeineTaktleiste init : dc] ;
	return -1;
};

int DLLIMPORT neue_Grenzen_fuer_Taktleiste(RECT* r)
{
	[MeineTaktleiste neue_Grenzen : r] ;
	return -1;
};

int DLLIMPORT zeichne_Taktleiste()
{
	[MeineTaktleiste zeichnen] ;
	return -1;
};

Taktleiste* DLLIMPORT ermittle_Taktleistendisplay()
{
	assert(MeineTaktleiste);
	return MeineTaktleiste;
};

int DLLIMPORT neue_Verknuepfung_fuer_Taktleiste(Taktzeitfenster* r0)
{
	assert(MeineTaktleiste);
	[MeineTaktleiste verknuepfen : r0] ;
	return -1;
};

int Kommando_an_Taktleiste_senden(int n, int par1, int par2)
{
	assert(MeineTaktleiste);
	return[MeineTaktleiste Kommando : n: par1: par2];
};

int DLLIMPORT Kommando_an_Taktleiste(int n, int par1, int par2)
{
	assert(MeineTaktleiste);
	return[MeineTaktleiste Kommando : n: par1: par2];
};

*/

/*

// Absolutzeitfenster.m

#include "Absolutzeitfenster.h"
//#include "../../Cpp/Audiodaten/Audiodaten-Lib.h"
#include "../../C-Includes/Macros.h"

#undef ABSOLOG

extern Audiodatenhandler* DerAudiodatenhandler;

@implementation Absolutzeitfenster : Display
- (id) init: (HDC) dc
	{
		if (!(self = [super init: dc])) return nil;

		[self color_create: &lminCol: "MEHRBLAU"];
		[self color_create: &lmaxCol: "HELLBLAU"];
		[self color_create: &lavgCol: "GELB"];
		[self color_create: &rminCol: "MEHRGRUEN"];
		[self color_create: &rmaxCol: "HELLGRUEN"];
		[self color_create: &ravgCol: "MAGENTA"];

		Startframe = 0LL;
		Schrittweite = 256;
		Audiodatenobjekt = (DATAHANDLE) 0LL;
		sr_khz = 44.1f;
		yLMin = 100000;
		yLMax = -100000;
		yLAvg = 0;
		yRMin = 100000;
		yRMax = -100000;
		yRAvg = 0;
		X_Start = 0;
		X_Ende = 0;
		return self;
	};
- (void) setze_Audiodatenobjekt: (DATAHANDLE) v
	{
		Audiodatenobjekt = v;
		if (Audiodatenobjekt) sr_khz = DerAudiodatenhandler->ermittle_Samplerate(Audiodatenobjekt) / 1000.0f;
	};
- (DATAHANDLE) ermittle_Audiodatenobjekt
	{
		return Audiodatenobjekt;
	};
- (long long) ermittle_Startframe
	{
		return Startframe;
	};
- (void) setze_Startframe: (long long) s
	{
		Startframe = s;
	};
- (int) ermittle_Schrittweite
	{
		return Schrittweite;
	};
- (int) durch_Schrittweite: (long long) s
	{
		return (int) (s / Schrittweite);
	};
- (long long) ermittle_Frames_im_Fenster
	{
		return (long long) Schrittweite * (long long) [MeineGrenzen Width];
	};
- (long long) ermittle_Stoppframe
	{
		return Startframe + [self ermittle_Frames_im_Fenster];
	};
- (int) Frame_zu_Pixel: (long long) s
	{
		return (int) ((s - Startframe) / Schrittweite);
	};
- (long long) Pixel_zu_Frame: (int) i
	{
		return Startframe + ((long long) Schrittweite * (long long) i);
	};
- (void) Frameposition_versetzen: (long long) s
	{
	};
- (double) Frame_zu_Msec: (long long) s
	{
		return ((double) s / sr_khz);
	};
- (long long) Msec_zu_Frame: (double) d
	{
		return (long long) (d * sr_khz);
	};
- (void) setze_Lokatorstart: (long long) s {};
- (void) setze_Lokatorstopp: (long long) s {};
- (void) loesche_Lokatoren {};
- (long long) ermittle_Lokatorstart { return 0LL; };
- (long long) ermittle_Lokatorstopp { return 0LL; };
//
// :M ermittle_Selektionsstart: ( -- d ) 0 0 ;M
// :M ermittle_Selektionsende:  ( -- d ) 0 0 ;M
//
///- (void) Datenauslesung_starten: (SamplelesungOffline*) slo: (long long) Start
	{
		if (slo)
		{
			slo->starten(Start);
		}
	};
- (void) Daten_auslesen: (SamplelesungOffline*) slo
	{
		slo->auslesen(Samples);
	}; ///
-(void)drucke_Samples: (short*)shortSamples : (int)numSamples : (int)xoff : (int)yoff
{
	int readpos = 0;
	// [self Datenauslesung_starten: slo: Start]; 
	[MeinDC SetROP : R2_MERGEPEN] ;
	int x_Pixel;
#ifdef ABSOLOG
	printf("Sampledruck startet bei %f <%d %d %d %f>\n", (float)Start, X_Start, X_Ende, Y_Mitte, VZoom);
#endif
	for (x_Pixel = X_Start; x_Pixel < X_Ende; x_Pixel++)
	{
		yLMin = 100000;
		yLMax = -100000;
		yLAvg = 0;
		yRMin = 100000;
		yRMax = -100000;
		yRAvg = 0;

		long long Frame_dieses_Pixels = [self Pixel_zu_Frame : x_Pixel];
		long long Frame_des_naechsten_Pixels = [self Pixel_zu_Frame : x_Pixel + 1];
		// //assert(Frame_dieses_Pixels < Frame_des_naechsten_Pixels);
		int numFramesProPixel = (int)(Frame_des_naechsten_Pixels - Frame_dieses_Pixels);
		int numFrames;
		for (numFrames = numFramesProPixel; numFrames > 0; numFrames--)
		{
			// [self Daten_auslesen: slo];
			if (readpos < numSamples)
			{
				Samples[0] = shortSamples[readpos++];
			}
			if (readpos < numSamples)
			{
				Samples[1] = shortSamples[readpos++];
			}
			int l = (int)(Samples[0] * VZoom);
			yLMin = minimum(yLMin, l);
			yLMax = maximum(yLMax, l);
			yLAvg += l;
			int r = (int)(Samples[1] * VZoom);
			yRMin = minimum(yRMin, r);
			yRMax = maximum(yRMax, r);
			yRAvg += r;
			// //numFramesProPixel++;
		}

#ifdef ABSOLOG
		//printf("%d Frames wurden zusammengefasst\n", numFramesProPixel);
#endif

		if (numFramesProPixel > 0)
		{
			yLAvg /= numFramesProPixel;
			yRAvg /= numFramesProPixel;

			int xpp = x_Pixel + xoff;
			int ypp = Y_Mitte + yoff;

			[MeinDC LineColor : lminCol] ;
			[MeinDC MoveTo : xpp: ypp] ;
			[MeinDC LineTo : xpp: ypp + yLMin] ;

			[MeinDC LineColor : lmaxCol] ;
			[MeinDC MoveTo : xpp: ypp] ;
			[MeinDC LineTo : xpp: ypp + yLMax] ;

			[MeinDC LineColor : lavgCol] ;
			[MeinDC MoveTo : xpp: ypp] ;
			[MeinDC LineTo : xpp: ypp + yLAvg] ;

			[MeinDC LineColor : rminCol] ;
			[MeinDC MoveTo : xpp: ypp] ;
			[MeinDC LineTo : xpp: ypp + yRMin] ;

			[MeinDC LineColor : rmaxCol] ;
			[MeinDC MoveTo : xpp: ypp] ;
			[MeinDC LineTo : xpp: ypp + yRMax] ;

			[MeinDC LineColor : ravgCol] ;
			[MeinDC MoveTo : xpp: ypp] ;
			[MeinDC LineTo : xpp: ypp + yRAvg] ;
		}
	}
	[MeinDC SetROP : R2_COPYPEN] ;
};
-(int)X_Start { return X_Start; };
-(int)X_Ende { return X_Ende; };
-(void)setze_Msecleiste: (Msecleiste*)m { MeineMsecleiste = m; };
@end

*/

/*

// Markierer.m

#include <windows.h>

#include "Markierer.h"
#include "../../C/Grafik/Grafikfunktionen.h"

@implementation Markierer : Object
- (id)init : (COLORREF)col : (HWND)hWnd
{
	ParentHwnd = hWnd;
	//if (!(self = [super init])) return nil;
	Class class = (Class)objc_getClass("ColorObject");
	Linien = (id)class_createInstance(class, 0);
	[Linien init] ; [Linien NewColor : col] ;
	valide_Bitmap = NO;
	Xbreite = 50;
	Yhoehe = -1;
	letzte_Markierung = 0;
	return self;
};
-(void)setze_Hoehe: (int)h { Yhoehe = h; };
-(void)auf_0
{
	valide_Bitmap = NO;
};
-(void)zeichne: (Viereck*)v : (WinDC*)Dc : (int)sx
{
	if (sx > -1 && sx < [v Width])
	{
		int yh2 = (Yhoehe < 0 ? [v Height] : Yhoehe);
		int xoff = [v Left];
		int yoff = [v Top];
		if (valide_Bitmap)
		{
			RECT rr = { xoff + letzte_Markierung - Xbreite, yoff + 0, xoff + letzte_Markierung + Xbreite, yoff + yh2 };
			hole_Schirm_zurueck([Dc GetHandle], &rr, hdcMem, hbm);
			InvalidateRect(ParentHwnd, &rr, 0);
		}
		letzte_Markierung = sx;
		RECT rr = { xoff + letzte_Markierung - Xbreite, yoff + 0, xoff + letzte_Markierung + Xbreite, yoff + yh2 };
		rette_Schirm([Dc GetHandle], &rr, &hdcMem, &hbm);
		InvalidateRect(ParentHwnd, &rr, 0);
		// [Win InvalidateRect: NO: &rr];
		valide_Bitmap = YES;
		[Dc LineColor : Linien] ;
		int xb2 = (Xbreite / 5) * 3;
		[Dc MoveTo : xoff + sx - xb2 : yoff + 5] ;
		[Dc LineTo : xoff + sx + xb2 : yoff + 5] ;
		[Dc LineTo : xoff + sx : yoff + yh2 - 5] ;
		[Dc LineTo : xoff + sx - xb2 : yoff + 5] ;
		RECT rr2 = { sx - xb2, 5, sx + xb2, yh2 - 5 };
		InvalidateRect(ParentHwnd, &rr2, 0);
	}
};
@end

@implementation Quadmarkierer : Markierer
- (id)init : (COLORREF*)col : (HWND)hWnd
{
	ParentHwnd = hWnd;
	//if (!(self = [super init])) return nil;
	Class class = (Class)objc_getClass("ColorObject");
	QuadLinien[0] = (id)class_createInstance(class, 0);
	[QuadLinien[0] init] ; [QuadLinien[0] NewColor:col[0]] ;
	QuadLinien[1] = (id)class_createInstance(class, 0);
	[QuadLinien[1] init] ; [QuadLinien[1] NewColor:col[1]] ;
	QuadLinien[2] = (id)class_createInstance(class, 0);
	[QuadLinien[2] init] ; [QuadLinien[2] NewColor:col[2]] ;
	QuadLinien[3] = (id)class_createInstance(class, 0);
	[QuadLinien[3] init] ; [QuadLinien[3] NewColor:col[3]] ;
	valide_Bitmap = NO;
	Xbreite = 60;
	Yhoehe = -1;
	letzte_Markierung = 0;
	return self;
};
-(void)zeichne: (Viereck*)v : (WinDC*)Dc : (RECT*)r : (int)idx
{
	int sx = r->left;
	if (sx > -1 && sx < [v Width])
	{
		int yh2 = (Yhoehe < 0 ? [v Height] : Yhoehe);
		int xoff = [v Left];
		int yoff = [v Top];
		int Xbreite2 = Xbreite << 1;
		if (valide_Bitmap)
		{
			RECT rr = { xoff + letzte_Markierung, yoff + 0, xoff + letzte_Markierung + Xbreite2, yoff + yh2 };
			hole_Schirm_zurueck([Dc GetHandle], &rr, hdcMem, hbm);
			InvalidateRect(ParentHwnd, &rr, 0);
		}
		letzte_Markierung = sx;
		RECT rr = { xoff + letzte_Markierung, yoff + 0, xoff + letzte_Markierung + Xbreite2, yoff + yh2 };
		rette_Schirm([Dc GetHandle], &rr, &hdcMem, &hbm);
		InvalidateRect(ParentHwnd, &rr, 0);
		int left = xoff + sx + 5;
		int right = xoff + r->right - 5;
		int top = yoff + 5;
		int bottom = yoff + yh2 - 7;
		valide_Bitmap = YES;
		[Dc LineColor : QuadLinien[idx]] ;
		int i;
		for (i = 0; i < 7; i++)
		{
			[Dc MoveTo : left: top] ;
			[Dc LineTo : right: top] ;
			[Dc LineTo : right: bottom] ;
			[Dc LineTo : left: bottom] ;
			[Dc LineTo : left: top] ;
			left += 2;
			right -= 2;
			top += 2;
			bottom -= 2;
		}
		RECT rr2 = { letzte_Markierung, 5, letzte_Markierung + Xbreite2, yh2 - 5 };
		InvalidateRect(ParentHwnd, &rr2, 0);
	}
};
@end

*/

Taktzeitdisplay::Taktzeitdisplay()
{
	this->Iteratoren_erzeugen();
	MeineTaktleiste = new Taktleiste(this);
}

Taktzeitdisplay::~Taktzeitdisplay()
{
	delete MeineTaktleiste;
	this->Iteratoren_zerstoeren();
}

Color Taktzeitdisplay::ermittle_Taktfarbe()		{ return Taktfarbe; };
Color Taktzeitdisplay::ermittle_Schlagfarbe()	{ return Schlagfarbe; };

int  Taktzeitdisplay::ermittle_Starttick() { return Starttick; };
void Taktzeitdisplay::setze_Starttick(int t) { Starttick = t; };
int  Taktzeitdisplay::ermittle_Stopptick() { return (int) (Starttick + MeineGrenzen->Width() * TicksProPixel); };

int  Taktzeitdisplay::Tick_zu_Pixel(int t) { return (t - Starttick) / TicksProPixel; };
int  Taktzeitdisplay::Pixel_zu_Tick(int p) { return (p * TicksProPixel) + Starttick; };

void Taktzeitdisplay::auf_Tick(int t)		{ Taktiteration_auf_Tick(Taktiterator, t); };
int  Taktzeitdisplay::aktuelle_Taktzeit()	{ return ::aktuelle_Taktzeit(Taktiterator); };
int  Taktzeitdisplay::naechste_Taktzeit()	{ return ::naechste_Taktzeit(Taktiterator); };
int  Taktzeitdisplay::Schlaege_pro_Takt()	{ return SchlaegeProTakt(Taktiterator); };
int  Taktzeitdisplay::Ticks_pro_Schlag()	{ return TicksProSchlag(Taktiterator); };
int  Taktzeitdisplay::aktuelle_Taktnummer() { return ::aktuelle_Taktnummer(Taktiterator); };
int  Taktzeitdisplay::letzter_Taktwechsel() { return ::letzter_Taktwechsel(Taktiterator); };
void Taktzeitdisplay::naechster_Takt()		{ Taktiteration_naechster_Takt(Taktiterator); };

void Taktzeitdisplay::Iteratoren_erzeugen()
{
	Millisekundeniterator = neue_Millisekundeniteration(0);
	Taktiterator = neue_Taktiteration(0);
}

void Taktzeitdisplay::Iteratoren_zerstoeren()
{
	Millisekundeniteration_beendet(Millisekundeniterator);
	Taktiteration_beendet(Taktiterator);
}

void Taktzeitdisplay::zeichnen(Graphics* graphics)
{
	assert(MeineTaktleiste);
	MeineTaktleiste->zeichnen(graphics);
}

/*
// Taktzeitfenster.m

#include "Taktzeitfenster.h"

#include "../../C/Grafik/Farbwerte.h"

#include "../../C-Includes/ALE.h"

/// in 'MIDI-Iteratoren.cpp' ///
void* neue_MIDIIteration(int);
void 			MIDIIteration_beendet(void*);
void 			setze_MIDISuchbereich(void*, int, int);
void 			MIDIIteration_setze_auf_Index(void*, int);
ALE* MIDIIteration_erster_Eintrag(void*);
ALE* MIDIIteration_aktueller_Eintrag(void*);
ALE* MIDIIteration_naechster_Eintrag(void*);
ALE* MIDIIteration_nter_Eintrag(void*, int);
int 			MIDIIteration_aktueller_Index(void*);

void* neue_Taktiteration(int);
void 			Taktiteration_beendet(void*);
void 			Taktiteration_auf_Tick(void*, int);
int 			aktuelle_Taktzeit(void*);
int 			naechste_Taktzeit(void*);
int 			SchlaegeProTakt(void*);
int 			TicksProSchlag(void*);
int 			aktuelle_TicksProTakt(void*);
int 			aktuelle_Taktnummer(void*);
int 			letzter_Taktwechsel(void*);
void 			Taktiteration_naechster_Takt(void*);

void* neue_Millisekundeniteration(int);
void 			Millisekundeniteration_beendet(void* a);
int 			Msec_zu_Tick(void* a, double);
double 			Tick_zu_Msec(void* a, int);

@implementation Taktzeitfenster : Absolutzeitfenster
- (id)init : (HDC)dc
{
	if (!(self = [super init : dc])) return nil;

	Class class = (Class)objc_getClass("ColorObject");
	Taktfarbe = (id)class_createInstance(class, 0);
	Schlagfarbe = (id)class_createInstance(class, 0);

	[Taktfarbe init] ; [Taktfarbe NewColor : [self ermittle_Taktfarbe] ] ;
	[Schlagfarbe init] ; [Schlagfarbe NewDottedColor : [self ermittle_Schlagfarbe] ] ;

	TicksProPixel = 10;
	return self;
};
-(int)Msec_zu_Tick: (double)m
{
	assert(Millisekundeniterator);
	return Msec_zu_Tick(Millisekundeniterator, m);
};
-(double)Tick_zu_Msec: (int)t
{
	assert(Millisekundeniterator);
	return Tick_zu_Msec(Millisekundeniterator, t);
};
-(int)Frame_zu_Pixel: (long long)f
{
	return[self Tick_zu_Pixel : [self Msec_zu_Tick : [self Frame_zu_Msec : f] ] ];
};
-(long long)Pixel_zu_Frame: (int)p
{
	return[self Msec_zu_Frame : [self Tick_zu_Msec : [self Pixel_zu_Tick : p] ] ];
};
-(int)Frame_zu_Tick: (long long)f
{
	return[self Msec_zu_Tick : [self Frame_zu_Msec : f] ];
};
-(long long)Tick_zu_Frame: (int)t
{
	return[self Msec_zu_Frame : [self Tick_zu_Msec : t] ];
};
-(long long)ermittle_Startframe
{
	return[self Msec_zu_Frame : [self Tick_zu_Msec : [self ermittle_Starttick] ] ];
};
-(long long)ermittle_Stoppframe
{
	return[self Msec_zu_Frame : [self Tick_zu_Msec : [self ermittle_Stopptick] ] ];
};
-(long long)quantisiere_Frameposition: (long long)ll { return ll; };
-(int)quantisiere_Tickposition: (int)t
{
	Taktiteration_auf_Tick(Taktiterator, t);
	int at = aktuelle_Taktzeit(Taktiterator);
	int nt = naechste_Taktzeit(Taktiterator);
	return (t - at) <= (nt - t) ? at : nt;
};
-(void)Zeitleisten_neuzeichnen {};
-(void)setze_Taktleiste: (Taktleiste*)m { MeineTaktleiste = m; };
@end

// :M Pixel_zu_Frame: ( n -- d ) Pixel_zu_Tick: self Tick_zu_Msec: self *Samplerate ;M


// :M letzter_Taktwechsel:		Taktiterator call letzter_Taktwechsel ;M

*/

/*

// MIDI-Editor-Dialoge.m

#include "MIDI-Editor-Dialoge.h"
#include "../../C-Includes/Param-Defs.h"
#include "../../C-Includes/Stringfunktionen.h"

*/

// aus 'Pseudopluginpanel' .......... 
int  TempoPanel::ermittle_Parameteranzahl() { return 1; };
int  TempoPanel::ermittle_Zeilenanzahl() { return 1; };
int  TempoPanel::ermittle_alten_Wert(int)
{
	return BPM;
}
void TempoPanel::setze_neuen_Wert(int, int x)
{
	BPM = x;
}
void TempoPanel::setze_Defaultwert(int)
{
	BPM = 120000;
}

/*

@implementation TempoPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Tempo", 0, 40000, 260000, " bpm", 3, 1, 1, PK_NORMAL, 0 }; p[0] = p0x;
		return self;
	};
- (void) initialisieren: (int) Tempo
	{
		BPM = Tempo;
	};
- (void) auslesen: (int*) w
	{
		*w = BPM;
	};
@end


*/

// aus 'RemoteDialog' .......... 
int TempoDialog::abfragen(int i) { return 0; }; // !!!!!
void TempoDialog::anrufen() {};
void TempoDialog::anwenden(bool) {};

/*

@implementation TempoDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Tempo ..."; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		[self obj_create: &DasTempoPanel: "TempoPanel"];
		[self SetPanel:	DasTempoPanel];
		[DasTempoPanel initialisieren: 120000];
		return [self init];
	};
- (void) initialisieren: (int) Tempo
	{
		[DasTempoPanel initialisieren: Tempo];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		return [DasTempoPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0x51];
	};
- (void) auslesen: (int*) w
	{
		[DasTempoPanel auslesen: w];
	};
@end

TempoDialog* DerTempoDialog = NULL;

void DLLIMPORT editiere_Tempowerte(Display <Kommandant>* d, HWND hWnd, int* w)
{
	if (!DerTempoDialog)
	{
		Class class = (Class) objc_getClass("TempoDialog");
		assert(class);
		DerTempoDialog = (id) class_createInstance(class, 0);
		assert(DerTempoDialog);
		[DerTempoDialog initialisieren_und_verknuepfen: d];
		[DerTempoDialog StarteMitHandle: hWnd];
	}
	[DerTempoDialog zeigen];
	[DerTempoDialog auslesen: w];
};
@implementation TimeSigPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Nominator",   0, 0, 15, " ", 0, 1, 1, PK_NOM, 0 }; p[0] = p0x;
		Param p1x = { "Denominator", 0, 0, 3,  " ", 0, 1, 1, PK_DEN, 0 }; p[1] = p1x;
		return self;
	};

*/

// aus 'Pseudopluginpanel' .......... 
int  TimeSigPanel::ermittle_Parameteranzahl() { return 2; }
int  TimeSigPanel::ermittle_Zeilenanzahl() { return 1; }
int  TimeSigPanel::ermittle_alten_Wert(int n)
{
	switch (n)
	{
	case 0: return Nominator;
	default: return Denominator;
	}
}
void TimeSigPanel::setze_neuen_Wert(int n, int x)
{
	switch (n)
	{
	case 0: Nominator = x; break;
	default: Denominator = x;
	}
}
void TimeSigPanel::setze_Defaultwert(int n)
{
	switch (n)
	{
	case 0: Nominator = 1; break;
	default: Denominator = 1;
	}
}

/*

- (void) initialisieren: (int) nom: (int) den
	{
		Nominator = nom; Denominator = den;
	};
@end

*/

// aus 'RemoteDialog' .......... 
int TimeSigDialog::abfragen(int i) { return 0; }; // !!!!!
void TimeSigDialog::anrufen() {};
void TimeSigDialog::anwenden(bool) {};

void TimeSigDialog::initialisieren_und_verknuepfen(Kommandant* k)
{
	__super::initialisieren_und_verknuepfen(k);
	DasTimeSigPanel = new TimeSigPanel();
	this->SetPanel(DasTimeSigPanel);
	// return self;
};


/*

@implementation TimeSigDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Time Signature"; };
- (void) initialisieren: (int) nom: (int) den
	{
		[DasTimeSigPanel initialisieren: nom: den];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasTimeSigPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0x58];
	};
@end

*/

// aus 'Pseudopluginpanel' ..........
int  KeySigPanel::ermittle_Parameteranzahl() { return 1; }
int  KeySigPanel::ermittle_Zeilenanzahl() { return 1; }
int  KeySigPanel::ermittle_alten_Wert(int)
{
	return Wert;
}
void KeySigPanel::setze_neuen_Wert(int, int x)
{
	Wert = x;
}
void KeySigPanel::setze_Defaultwert(int)
{
	Wert = 0;
}

/*

@implementation KeySigPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Key", 0, 0, 29, " ", 0, 1, 1, PK_KEY, 0 }; p[0] = p0x;
		return self;
	};
- (void) initialisieren: (int) w
	{
		Wert = w;
	};
@end

@implementation KeySigDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Key Signature"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("KeySigPanel");
		DasKeySigPanel = (id) class_createInstance(class, 0);
		[DasKeySigPanel init];
		[self SetPanel:	DasKeySigPanel];
		return self;
	};
- (void) initialisieren: (int) w
	{
		[DasKeySigPanel initialisieren: w];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasKeySigPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0x59];
	};
@end

@implementation NotenPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Channel",  	0, 0, 15,  	" ", 0, 1, 1, PK_KANAL, 0 }; p[0] = p0x;
		Param p1x = { "Key",      	0, 0, 127, 	" ", 0, 1, 1, PK_TASTE, 0 }; p[1] = p1x;
		Param p2x = { "Velocity", 	0, 1, 127, 	" ", 0, 1, 1, 0,        0 }; p[2] = p2x;
		Param p3x = { "Length",   	0, 0, 0x7FFF, " ", 0, 1, 1, PK_TICK,  0 }; p[3] = p3x;
		Param p4x = { "Staff", 0, 0, 2, " ", 0, 1, 1, PK_STAFF,  0 }; p[4] = p4x;
		Param p5x = { "Voice", 0, 0, 2, " ", 0, 1, 1, PK_STAFF,  0 }; p[5] = p5x;
		//Param p6x = { "Accidental", 0, 0, 2, " ", 0, 1, 1, PK_ACC,  0 }; p[6] = p6x;
		return self;
	};
- (int) ermittle_Zeilenanzahl { return 1; };
- (void) initialisieren: (int) k: (int) t: (int) v: (int) l: (int) f;
	{
		Kanal = k; Ton = t; Velo = maximum(1, v); Laenge = l;
		Systemhinweis = f & 0x03;
		Stimmenhinweis = (f >> 2) & 0x03;
		//Vorzeichenhinweis = (f >> 4) & 0x03;
	};
- (int) ermittle_Parameteranzahl { return 6; };
- (int) ermittle_AlterWert: (int) n
	{
		switch (n)
		{
			//case 6: return Vorzeichenhinweis;
			case 5: return Stimmenhinweis;
			case 4: return Systemhinweis;
			case 3: return Laenge;
			case 2: return Velo;
			case 1: return Ton;
			default: return Kanal;
		}
	};
- (void) setze_NeuerWert: (int) n: (int) x;
	{
		switch (n)
		{
			case 5: Stimmenhinweis = x; break;
			case 4: Systemhinweis = x; break;
			case 3: Laenge = x; break;
			case 2: Velo = maximum(1, x); break;
			case 1: Ton = x; break;
			default: Kanal = x;
		}
	};
- (void) setze_Defaultwert: (int) n;
	{
		switch (n)
		{
			case 5: Stimmenhinweis = 0; break;
			case 4: Systemhinweis = 0; break;
			case 3: Laenge = 64; break;
			case 2: Velo = 1; break;
			case 1: Ton = 64; break;
			default: Kanal = 0;
		}
	};
@end

@implementation NotenDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Note"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("NotenPanel");
		DasNotenPanel = (id) class_createInstance(class, 0);
		[DasNotenPanel init];
		[self SetPanel:	DasNotenPanel];
		return self;
	};
- (void) initialisieren: (int) k: (int) t: (int) v: (int) l: (int) f;
	{
		[DasNotenPanel initialisieren: k: t: v: l: f];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasNotenPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0x90];
	};
@end

@implementation TastendruckPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Channel", 0, 0, 15,  " ", 0, 1, 1, PK_KANAL, 0 }; p[0] = p0x;
		Param p1x = { "Key",     0, 0, 127, " ", 0, 1, 1, PK_TASTE, 0 }; p[1] = p1x;
		Param p2x = { "Value",   0, 0, 127, " ", 0, 1, 1, 0,        0 }; p[2] = p2x;
		return self;
	};
- (int) ermittle_Zeilenanzahl { return 1; };
- (void) initialisieren: (int) k: (int) t: (int) v;
{
	Kanal = k; Ton = t; Val = v;
};
- (int) ermittle_Parameteranzahl { return 3; };
- (int) ermittle_AlterWert: (int) n
{
	switch (n)
	{
		case 2: return Val;
		case 1: return Ton;
		default: return Kanal;
	}
};
- (void) setze_NeuerWert: (int) n: (int) x;
{
	switch (n)
	{
		case 2: Val = x; break;
		case 1: Ton = x; break;
		default: Kanal = x;
	}
};
- (void) setze_Defaultwert: (int) n;
	{
		switch (n)
		{
			case 2: Val = 0; break;
			case 1: Ton = 0; break;
			default: Kanal = 0;
		}
	};
@end

@implementation TastendruckDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Key Pressure"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("TastendruckPanel");
		DasTastendruckPanel = (id) class_createInstance(class, 0);
		[DasTastendruckPanel init];
		[self SetPanel:	DasTastendruckPanel];
		return self;
	};

- (void) initialisieren: (int) k: (int) t: (int) v
	{
		[DasTastendruckPanel initialisieren: k: t: v];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasTastendruckPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0xA0];
	};
@end

@implementation ControllerPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Channel", 0, 0, 15,  " ", 0, 1, 1, PK_KANAL,   0 }; p[0] = p0x;
		Param p1x = { "Type",    0, 0, 127, " ", 0, 1, 1, PK_CONTROL, 0 }; p[1] = p1x;
		Param p2x = { "Value",   0, 0, 127, " ", 0, 1, 1, 0,          0 }; p[2] = p2x;
		return self;
	};
- (int) ermittle_Zeilenanzahl { return 1; };
- (void) initialisieren: (int) k: (int) t: (int) v;
{
	Kanal = k; Typ = t; Val = v;
};
- (int) ermittle_Parameteranzahl { return 3; };
- (int) ermittle_AlterWert: (int) n
{
	switch (n)
	{
		case 2: return Val;
		case 1: return Typ;
		default: return Kanal;
	}
};
- (void) setze_NeuerWert: (int) n: (int) x;
{
	switch (n)
	{
		case 2: Val = x; break;
		case 1: Typ = x; break;
		default: Kanal = x;
	}
};
- (void) setze_Defaultwert: (int) n;
	{
		switch (n)
		{
			case 2: Val = 0; break;
			case 1: Typ = 0; break;
			default: Kanal = 0;
		}
	};
@end

@implementation ControllerDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Controller"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("ControllerPanel");
		DasControllerPanel = (id) class_createInstance(class, 0);
		[DasControllerPanel init];
		[self SetPanel:	DasControllerPanel];

		return self;
	};
- (void) initialisieren: (int) k: (int) t: (int) v
	{
		[DasControllerPanel initialisieren: k: t: v];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasControllerPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0xB0];
	};
@end

@implementation ProgrammPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Channel", 0, 0, 15,  " ", 0, 1, 1, PK_KANAL,    0 }; p[0] = p0x;
		Param p1x = { "Program", 0, 0, 127, " ", 0, 1, 1, PK_PROGRAM , 0 }; p[1] = p1x;
		return self;
	};
- (int) ermittle_Zeilenanzahl { return 1; };
- (void) initialisieren: (int) k: (int) v;
	{
		Kanal = k; Val = v;
	};
- (int) ermittle_Parameteranzahl { return 2; };
- (int) ermittle_AlterWert: (int) n
{
	switch (n)
	{
		case 1: return Val;
		default: return Kanal;
	}
};
- (void) setze_NeuerWert: (int) n: (int) x;
{
	switch (n)
	{
		case 1: Val = x; break;
		default: Kanal = x;
	}
};
- (void) setze_Defaultwert: (int) n;
	{
		switch (n)
		{
			case 1: Val = 0; break;
			default: Kanal = 0;
		}
	};
@end

@implementation ProgrammDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Program Change"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("ProgrammPanel");
		DasProgrammPanel = (id) class_createInstance(class, 0);
		[DasProgrammPanel init];
		[self SetPanel:	DasProgrammPanel];
		return self;
	};
- (void) initialisieren: (int) k: (int) v;
	{
		[DasProgrammPanel initialisieren: k: v];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasProgrammPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0xC0];
	};
@end

@implementation KanaldruckPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Channel", 0, 0, 15,  " ", 0, 1, 1, PK_KANAL,    0 }; p[0] = p0x;
		Param p1x = { "Value", 0, 0, 127, " ", 0, 1, 1, 0, 0 }; p[1] = p1x;
		return self;
	};
- (int) ermittle_Zeilenanzahl { return 1; };
- (void) initialisieren: (int) k: (int) v;
{
	Kanal = k; Val = v;
};
- (int) ermittle_Parameteranzahl { return 2; };
- (int) ermittle_AlterWert: (int) n
{
	switch (n)
	{
		case 1: return Val;
		default: return Kanal;
	}
};
- (void) setze_NeuerWert: (int) n: (int) x;
{
	switch (n)
	{
		case 1: Val = x; break;
		default: Kanal = x;
	}
};
- (void) setze_Defaultwert: (int) n;
	{
		switch (n)
		{
			case 1: Val = 0; break;
			default: Kanal = 0;
		}
	};
@end

@implementation KanaldruckDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Channel Pressure"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("KanaldruckPanel");
		DasKanaldruckPanel = (id) class_createInstance(class, 0);
		[DasKanaldruckPanel init];
		[self SetPanel:	DasKanaldruckPanel];

		return self;
	};
- (void) initialisieren: (int) k: (int) v
	{
		[DasKanaldruckPanel initialisieren: k: v];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasKanaldruckPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0xD0];
	};
@end

@implementation PitchbendPanel : VorlagePanel
- (id) init
	{
		if (!(self = [super init])) return nil;
		Param p0x = { "Channel", 0, 0, 15,  " ", 0, 1, 1, PK_KANAL,    0 }; p[0] = p0x;
		Param p1x = { "Value", 0, -10000, 10000, " ", 4, 1, 1, 0, 0 }; p[1] = p1x;
		return self;
	};
- (int) ermittle_Zeilenanzahl { return 1; };
- (void) initialisieren: (int) k: (int) v;
{
	Kanal = k; Val = v;
};
- (int) ermittle_Parameteranzahl { return 2; };
- (int) ermittle_AlterWert: (int) n
{
	switch (n)
	{
		case 1: return Val;
		default: return Kanal;
	}
};
- (void) setze_NeuerWert: (int) n: (int) x;
{
	switch (n)
	{
		case 1: Val = x; break;
		default: Kanal = x;
	}
};
- (void) setze_Defaultwert: (int) n;
	{
		switch (n)
		{
			case 1: Val = 0; break;
			default: Kanal = 0;
		}
	};
@end

@implementation PitchbendDialog : Vorlage2WegeDialogMitPanel
- (const char*) WindowTitle { return "Edit Pitch Bend"; };
- (id) initialisieren_und_verknuepfen: (Display <Kommandant>*) d
	{
		if (!(self = [super initialisieren_und_verknuepfen: d])) return nil;
		Class class = (Class) objc_getClass("PitchbendPanel");
		DasPitchbendPanel = (id) class_createInstance(class, 0);
		[DasPitchbendPanel init];
		[self SetPanel:	DasPitchbendPanel];

		return self;
	};
- (void) initialisieren: (int) k: (int) v
	{
		[DasPitchbendPanel initialisieren: k: v];
	};
- (void) zeigen
	{
		[super zeigen];
	};
- (void) anwenden: (BOOL) b {};
- (int) abfragen: (int) i
	{
		if (i < 1) return 0;
		return [DasPitchbendPanel ermittle_AlterWert: i - 1];
	};
- (void) anrufen
	{
		[DerRufer kommandiere: 0: 0: 0: 0xE0];
	};
@end


*/


