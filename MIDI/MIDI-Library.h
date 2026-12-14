#pragma once

#define WIN32_LEAN_AND_MEAN             // Selten verwendete Komponenten aus Windows-Headern ausschließen

#include "Ausgabe.h"
#include "Protokoll.h"
#include "Warteschlange.h"

/* in 'MIDI.cpp' */

int ermittle_Anzahl_MIDIInGeraete();
int ermittle_Anzahl_MIDIOutGeraete();

TCHAR* ermittle_MIDIInGeraetenamen(int);
TCHAR* ermittle_MIDIOutGeraetenamen(int);

void setze_MIDIInDeviceNamen(TCHAR*, int);
void setze_MIDIOutDeviceNamen(TCHAR*, int);

void ermittle_MIDIInDeviceNamen(TCHAR*, int);
void ermittle_MIDIOutDeviceNamen(TCHAR*, int);

int ermittle_MIDIInDevice(int);
int ermittle_MIDIOutDevice(int);

BOOL oeffne_MIDIOutPort(int);
BOOL schliesse_MIDIOutPort(int);

void setze_MIDIInDevice(int, int);
void setze_MIDIOutDevice(int, int);

void installiere_Portsystem();
void deinstalliere_Portsystem();

void setze_MIDIInDevice(int, int);
void setze_MIDIOutDevice(int, int);

/* in 'Eingabe.cpp' */

void installiere_MIDIEingabe();
void deinstalliere_MIDIEingabe();

/* in 'Ausgabe.cpp' */

void installiere_MIDIAusgabe();
void deinstalliere_MIDIAusgabe();

/*

#include "Ausgabe.h"
#include "Warteschlange.h"
#include "../../../C-Includes/Typen.h"

char MIDI_System_wurde_installiert(void);

void installiere_MIDISystem(void);
void deinstalliere_MIDISystem(void);
void oeffne_alle_MIDIPorts(void);
void schliesse_alle_MIDIPorts(void);

Sendeaktion ermittle_Sendeaktion(void);
Paketsendeaktion ermittle_Paketsendeaktion(void);

// in 'Eingabe.c'
char ermittle_Thrumodus(void);
void Thrumodus_umschalten(void);

// in 'MIDI.c'
int ermittle_Anzahl_MIDIInGeraete(void);
int ermittle_Anzahl_MIDIOutGeraete(void);
const char* ermittle_MIDIInGeraetenamen(int n);
const char* ermittle_MIDIOutGeraetenamen(int n);
int ermittle_MIDIInDevice(int n);
int ermittle_MIDIOutDevice(int n);

// in 'Zeit.c'
void MMCAktivitaet_umschalten(int p);
void MTCAktivitaet_umschalten(int p);
int MMC_aktiv(int p);
int MTC_aktiv(int p);

*/
