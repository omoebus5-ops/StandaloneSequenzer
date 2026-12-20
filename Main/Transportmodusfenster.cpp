/* Transportmodusfenster.cpp */

// Transportknopffenster.m

#include <assert.h>

#include "Transportmodusfenster.h"

/*
#include "../C/GUI/Tips.h"
#include "../C-Includes/Menu-Defs.h"
#include "../C-Includes/Typen.h"

extern Sequenzerhandler* DerSequenzerhandler;
extern void Kommando_an_Hauptfenster(int w);
*/

Transportmodus1::Transportmodus1(Rahmeninterface* dasInterface)
{
	this->Anzahl_Knoepfe = 3;
	this->vertikal = true;

	BMPHandles[0] = dasInterface->holeBMP(BMP_MAST);
	BMPHandles[1] = dasInterface->holeBMP(BMP_LOOP);
	BMPHandles[2] = dasInterface->holeBMP(BMP_METR);

	assert(BMPHandles[0]);
}
Transportmodus1::~Transportmodus1()
{
}

/*
@implementation Transportmodus1 : Auswahlfenster
- (id)init : (HDC)dc : (Pythonruf)r
{
	if (!(self = [super init : dc])) return nil;

	DerPythonruf = r;

	self->Anzahl_Knoepfe = 3;
	s.cx = 40; s.cy = 30;
	BMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "BMAST");
	BMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "BLOOP");
	BMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "BMET");
	// BMPHandles[3] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT1");
	// BMPHandles[4] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT2");
	altBMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "BMASTM");
	altBMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "BLOOPM");
	altBMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "BMETM");
	// altBMPHandles[3] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT1_M");
	// altBMPHandles[4] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT2_M");
	disBMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "BLOOPD");
	int i; for (i = 0; i < 3; i++) Tiptexte[i] = Luatipp(i, "Transportmodusfenstertipp");
	vertikal = YES;

	[self anschalten : 0] ;
	[self anschalten : 1] ;

	return self;
};

-(void)Metronomumschaltung
{
	DerPythonruf(PYTH_HAUPTMENUE, PYTH_METRONOMAKTIVITAET_UMSCHALTEN, 0, 0);
	[self umschalten : 2] ; [self zeichnen] ;
};
-(void)Tempomasterumschaltung
{
	if (DerSequenzerhandler->folgt_Tempomaster())
	{
		DerSequenzerhandler->Tempomaster_ausschalten();
		[self ausschalten : 0] ; [self zeichnen] ;
	}
	else
	{
		DerSequenzerhandler->Tempomaster_einschalten();
		[self anschalten : 0] ; [self zeichnen] ;
	}
};
-(void)Schleifenumschaltung
{
	if (DerSequenzerhandler->spielt_in_Schleife())
	{
		DerSequenzerhandler->Schleife_ausschalten();
		[self ausschalten : 1] ; [self zeichnen] ;
	}
	else
	{
		DerSequenzerhandler->Schleife_einschalten();
		[self anschalten : 1] ; [self zeichnen] ;
	}
};
-(void)OnLeftDown: (int)y
{
	int w = y / Kastenhoehe;
	switch (w)
	{
	case 0: Kommando_an_Hauptfenster(MASTERTOGG); break;
	case 1: Kommando_an_Hauptfenster(LOOPTOGG); break;
	case 2: Kommando_an_Hauptfenster(CLICKTOGG); break;
	};
};
@end

@implementation Transportmodus2 : Auswahlfenster
- (id)init : (HDC)dc : (Pythonruf)r
{
	if (!(self = [super init : dc])) return nil;

	DerPythonruf = r;

	self->Anzahl_Knoepfe = 3;
	s.cx = 40; s.cy = 30;
	BMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "TAP");
	BMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT1");
	BMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT2");
	altBMPHandles[0] = LoadBitmap(GetModuleHandle("Leinwand"), "TAP_M");
	altBMPHandles[1] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT1_M");
	altBMPHandles[2] = LoadBitmap(GetModuleHandle("Leinwand"), "TRANSPORT2_M");
	vertikal = YES;

	return self;
};
-(void)Taptempoumschaltung
{
	/* if (DerSequenzerhandler->folgt_Tempomaster())
	{
		DerSequenzerhandler->Tempomaster_ausschalten();
		[self ausschalten: 0]; [self zeichnen];
	}
	else
	{ 
	//
	// DerSequenzerhandler->Tempomaster_einschalten();
	// [self anschalten : 0]; [self zeichnen] ;
	// 
	}
};
-(void)Punchinumschaltung
{
	// if (DerSequenzerhandler->folgt_Tempomaster())
	// {
	// 	DerSequenzerhandler->Tempomaster_ausschalten();
	// 	[self ausschalten: 0]; [self zeichnen];
	// }
	// else
	// { 
	// DerSequenzerhandler->Tempomaster_einschalten();
	// [self anschalten : 1]; [self zeichnen] ;
	//  }
};
-(void)Punchoutumschaltung
{
	// if (DerSequenzerhandler->folgt_Tempomaster())
	// {
	// 	DerSequenzerhandler->Tempomaster_ausschalten();
	// 	[self ausschalten: 0]; [self zeichnen];
	// }
	// else
	// { 
	// DerSequenzerhandler->Tempomaster_einschalten();
	// [self anschalten : 2]; [self zeichnen] ;
	//  }
};
-(void)OnLeftDown: (int)y
{
	int w = y / Kastenhoehe;
	switch (w)
	{
	case 0: Kommando_an_Hauptfenster(TAPTOGG); break;
	case 1: Kommando_an_Hauptfenster(TRANS1TOGG); break;
	case 2: Kommando_an_Hauptfenster(TRANS2TOGG); break;
	};
};
@end

*/



















