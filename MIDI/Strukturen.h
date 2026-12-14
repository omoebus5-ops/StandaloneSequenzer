#pragma once
/* Strukturen.h */

#include <windows.h>

typedef struct
{
	volatile int		Differenz_zu_letztem_Systemtick;
	volatile double 	Millisekunden_seit_Sequenzerstart;
	volatile int 		Frames_im_letzten_Audiotick;

	volatile double  	Sequenzerstart_in_Millisekunden; // ??

	volatile double  	MIDIClock_Sequenzeruhr_in_Ticks;
	volatile double  	MIDIClock_Sequenzeruhr_in_Millisekunden;
	volatile double  	Multimedia_Echtzeituhr_in_Millisekunden;
	volatile long long  Multimedia_Echtzeituhr_in_Frames;
	volatile double  	Audio_Echtzeituhr_in_Millisekunden;
	volatile long long  Audio_Echtzeituhr_in_Frames;
	volatile double  	MTC_Echtzeituhr_in_Ticks;
	volatile double  	MTC_Echtzeituhr_in_Millisekunden; // gesetzt von 'setze_MTCEchtzeitUhr'
} Chronist;

typedef struct
{
	TCHAR in[10][64];
	TCHAR out[10][64];
} MIDIDeviceNamen;

typedef struct
{
	int in[10];
	int out[10];
} MIDIDeviceNums;

typedef struct
{
	int   	Port;
	DWORD 	Botschaft;
	DWORD 	Systemzeit;
	int   	Sequenzerzeit;
	int		Stimmung;
} MIDIBotschaftMitZeitangabe;

typedef struct
{
	DWORD d;
	float f;
} MIDIBotschaftMitStimmung;

typedef struct
{
	MIDIBotschaftMitStimmung MIDIPuffer[0x100];
	int MIDISchreibzeiger;
	int MIDILesezeiger;
	Chronist* Zeit;
	int Clipnummer;
} MIDIEmpfaenger;

/*

typedef struct
{
	double Tempo;
	double Samplerate;
	double Sampleposition;
	int Numerator;
	int Denominator;
	double PPQPosition;
	int Anzahl_zuletzt_empfangener_Ereignisse;
	int letzter_empfangener_Deltaframe;
	int letztes_empfangenes_Eventflag;
	int letzte_empfangene_Notenlaenge;
	int letzter_empfangener_Notenoffset;
	int letztes_empfangenes_Ereignis;
} Sequenzerinfo;


*/