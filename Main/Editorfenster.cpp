// -----------------------------------------------------------
//
// 
//				Editorfenster.cpp
// 
// 
// -----------------------------------------------------------

#include "Editorfenster.h"

Menueknopf::Menueknopf()
{
	MeinDisplay = new Display();
}

Menueknopf::~Menueknopf()
{
	delete MeinDisplay;
}

void Menueknopf::neue_Grenzen(RectF* r)
{
	MeinDisplay->neue_Grenzen(r);
}

void Menueknopf::zeichnen(Graphics* graphics, const WCHAR* c)
{
	RectF* r =  MeinDisplay->ermittle_Grenzen();
	SolidBrush  hintergrundBrush(MeinDisplay->ermittle_Hintergrundfarbe());
	SolidBrush  textBrush(MeinDisplay->ermittle_Textfarbe());

	FontFamily  fontFamily(L"Times New Roman");
	Font        font(&fontFamily, NORMALER_FONT, FontStyleRegular, UnitPixel);

	SolidBrush  brush(MeinDisplay->ermittle_Linienfarbe());
	Pen			linienPen(MeinDisplay->ermittle_Linienfarbe());

	RectF r2 = { r->GetLeft() + 2, r->GetTop() + 2, r->Width - 2, r->Height - 2};
	graphics->FillRectangle(&hintergrundBrush, r2);

	StringFormat format;
	format.SetAlignment(StringAlignmentCenter);
	format.SetLineAlignment(StringAlignmentCenter);
	graphics->DrawString(c, 4, &font, r2, &format, &textBrush);

	graphics->DrawRectangle(&linienPen, r2);
}

/*

// Menueknopf.m

#include "Menueknopf.h"
#include "../../C/Grafik/Fonts.h"

@implementation Menueknopf : Child_Window
- (id) init: (HDC) dspdc
	{
		if (!(self = [super init])) return nil;
		[self obj_create: &MeinDisplay: "Display"];
		[MeinDisplay init: dspdc];
		return self;
	};
- (void) neue_Grenzen: (RECT*) r0 { [MeinDisplay neue_Grenzen: r0]; };
- (void) zeichnen: (const char*) c
	{
		RECT* r = [MeinDisplay ermittle_Grenzen];
		//[MeinDC FillRect: r: [Hintergrund Brush]];
		RECT r2 = { r->left + 2, r->top + 2, r->right - 2, r->bottom - 2 };
		[[MeinDisplay DerDC] FillRect: &r2: [[MeinDisplay Fuellung] Brush]];
		[[MeinDisplay DerDC] SelectObject: KleinerFont()];
		[[MeinDisplay DerDC] SetTextColor: [[MeinDisplay Text] Color]];
		[[MeinDisplay DerDC] DrawText: c: &r2: DT_CENTER | DT_VCENTER | DT_SINGLELINE];
		[[MeinDisplay DerDC] FrameRect: &r2: [[MeinDisplay Linien] Brush]];
	};
- (void) OnLeftDown
	{
		[self OnRightDown];
	};
@end

@implementation Menueanzeige : Child_Window
- (id) init: (HDC) dspdc
	{
		if (!(self = [super init])) return nil;
		[self obj_create: &MeinDisplay: "Display"];
		[MeinDisplay init: dspdc];
		return self;
	};
- (void) neue_Grenzen: (RECT*) r0 { [MeinDisplay neue_Grenzen: r0]; };
- (void) zeichnen: (const char*) c
	{
		RECT* r = [MeinDisplay ermittle_Grenzen];
		//[MeinDC FillRect: r: [Hintergrund Brush]];
		RECT r2 = { r->left + 2, r->top + 2, r->right - 2, r->bottom - 2 };
		[[MeinDisplay DerDC] FillRect: &r2: [[MeinDisplay Hintergrund] Brush]];
		[[MeinDisplay DerDC] SelectObject: KleinerFont()];
		[[MeinDisplay DerDC] SetTextColor: [[MeinDisplay Text] Color]];
		[[MeinDisplay DerDC] DrawText: c: &r2: DT_CENTER | DT_VCENTER | DT_SINGLELINE];
		[[MeinDisplay DerDC] FrameRect: &r2: [[MeinDisplay Linien] Brush]];
		RECT r3 = { r2.left + 2, r2.top + 2, r2.right - 2, r2.bottom - 2 };
		[[MeinDisplay DerDC] FrameRect: &r3: [[MeinDisplay Linien] Brush]];
	};
@end

*/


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
-(void)RefreshLeisten
{
	assert(MeineMsecleiste);
	[MeineMsecleiste zeichnen] ;
	[MeineTaktleiste zeichnen] ;
	[self UpdateLeisten] ;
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



