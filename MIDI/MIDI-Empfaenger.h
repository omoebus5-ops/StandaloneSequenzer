#ifndef MIDIEMPFAENGER_H
#define MIDIEMPFAENGER_H

#include <stdio.h>
#include <windows.h>

// #include "../../C-Includes/Macros.h"
#include "Strukturen.h"

static inline void MIDIEmpfaenger_initialisieren(MIDIEmpfaenger* m, Chronist* z);
static inline void MIDIEmpfaenger_initialisieren(MIDIEmpfaenger* m, Chronist* z)
{
    int i;
    for (i = 0; i < 0x100; i++) 
    {
        m->MIDIPuffer[i].d = 0;
        m->MIDIPuffer[i].f = -1.0f;
    }
    m->Zeit = z;
    m->MIDILesezeiger = m->MIDISchreibzeiger = 0;
    m->Clipnummer = -1;
};

static inline void in_MIDIEmpfaenger_einlesen(MIDIEmpfaenger* m, DWORD Botschaft, float f);
static inline void in_MIDIEmpfaenger_einlesen(MIDIEmpfaenger* m, DWORD Botschaft, float f)
{
    m->MIDIPuffer[m->MIDISchreibzeiger].d = 0;
    m->MIDIPuffer[m->MIDISchreibzeiger].f = -1.0f;
    m->MIDIPuffer[(m->MIDISchreibzeiger + 1) & 0xFF].d = 0;
    m->MIDIPuffer[(m->MIDISchreibzeiger + 1) & 0xFF].f = -1.0f;
    m->MIDIPuffer[m->MIDISchreibzeiger].d = Botschaft;
    m->MIDIPuffer[m->MIDISchreibzeiger].f = f;
    m->MIDISchreibzeiger++;
    m->MIDISchreibzeiger &= 0xFF;
};

static inline void in_MIDIEmpfaenger_ohne_Stimmung_einlesen(MIDIEmpfaenger* m, DWORD Botschaft);
static inline void in_MIDIEmpfaenger_ohne_Stimmung_einlesen(MIDIEmpfaenger* m, DWORD Botschaft)
{
    m->MIDIPuffer[m->MIDISchreibzeiger].d = 0;
    m->MIDIPuffer[(m->MIDISchreibzeiger + 1) & 0xFF].d = 0;
    m->MIDIPuffer[m->MIDISchreibzeiger++].d = Botschaft;
    m->MIDISchreibzeiger &= 0xFF;
};

static inline void aus_MIDIEmpfaenger_auslesen(MIDIEmpfaenger* m, DWORD* d, float* f);
static inline void aus_MIDIEmpfaenger_auslesen(MIDIEmpfaenger* m, DWORD* d, float* f)
{
    *d = 0; *f = -1.0f;
    if (m->MIDILesezeiger == m->MIDISchreibzeiger) return;
    *d = m->MIDIPuffer[m->MIDILesezeiger].d;
    *f = m->MIDIPuffer[m->MIDILesezeiger].f;
    m->MIDILesezeiger++;
    m->MIDILesezeiger &= 0xFF;
};

static inline void MIDIEmpfaenger_uebernimmt_Clipnummer(MIDIEmpfaenger* m, int i)
{
    m->Clipnummer = i;
};

#endif /* MIDIEMPFAENGER_H */
