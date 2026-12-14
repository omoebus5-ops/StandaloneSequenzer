#pragma once

#include "../MIDI/Macros.h"

#include "Generator.h"
#include "MIDI-Iteratoren.h"

/*
NOTENEREIGNIS* erzeuge_ein_Notenereignis();
ARRAYDATEN* erzeuge_Arraydaten();
MIDIPART* erzeuge_MIDIPart();
MIDISPUR* erzeuge_MIDISpur();
ENSEMBLE* erzeuge_MIDIEnsemble();
MIDIDATENGENERATOR* erzeuge_MIDIDatengenerator();
*/

void __cdecl installiere_MIDIDaten();
void __cdecl deinstalliere_MIDIDaten();

void __cdecl MIDIDaten_Test();

static void decodiere_Botschaft(int Botschaft, DecodierteBotschaft* d)
{
	d->Botschaft = Botschaft & 0xFF7F7FFF;
	d->Kanal = -1;
	d->Status = Botschaft & 0xFF;
	if ((d->Status > 0x7F) && (d->Status < 0xF0)) { d->Kanal = d->Status & 0x0F; d->Status &= 0xF0; }
	d->Val1 = (Botschaft & 0x00007F00) >> 8;
	d->Val2 = (Botschaft & 0x007F0000) >> 16;
	d->Val3 = (Botschaft & 0xFF000000) >> 24;
	d->selektiert = ((Botschaft & 0x00008000) || (Botschaft & 0x00800000));
}

static inline int ermittle_ALE_Zeit(ALE* a)
{
	if (!a) return -1; 
	return a->__members._zeit;
}

static inline int ermittle_ALE_Info(ALE* a)
{
	if (!a) return -1;
	return a->__members._aux & 0x7FFFFFFF;
}

static inline int ermittle_ALE_Selektion(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->__members._botschaft, &d);
	return d.selektiert;
}

static inline char ermittle_ALE_Spiegelstatus(ALE* a)
{
	if (!a) return -1;
	return ((a->__members._aux & 0x80000000) != 0);
}


/*

void decodiere_Botschaft(int Botschaft, DecodierteBotschaft* d);
int codiere_Botschaft(int Status, int Kanal, int Val1, int Val2);

int ALEs_abzaehlen(ALE*, int, char*);
void suche_ALE_Ton(ALE* a, int Laenge, int Zeit, int Taste, int* z, DecodierteBotschaft* b, int* i);
int suche_naechsten_ALE_Ton(ALE* a, int Laenge, int Zeit);


int ermittle_ALE_Kanal(ALE* a);
int ermittle_ALE_KanalEnc(ALE* a);

int ermittle_ALE_Status(ALE* a);
int ermittle_ALE_Val1(ALE* a);
int ermittle_ALE_Val2(ALE* a);
int ermittle_ALE_Val3(ALE* a);
int ermittle_ALE_Laenge(ALE* a);
*/

MIDIIterator* neue_MIDIIteration(int);
void setze_MIDISuchbereich(MIDIIterator*, int, int);
ALE* MIDIIteration_nter_Eintrag(MIDIIterator*, int);
void MIDIIteration_setze_auf_Index(MIDIIterator*, int);
ALE* MIDIIteration_aktueller_Eintrag(MIDIIterator*);
ALE* MIDIIteration_naechster_Eintrag(MIDIIterator*);
void MIDIIteration_beendet(MIDIIterator*);

Taktzaehler* neue_Taktiteration(int);
void Taktiteration_beendet(Taktzaehler*);
void Taktiteration_auf_Tick(Taktzaehler*, int);
int aktuelle_Taktzeit(Taktzaehler*);
int naechste_Taktzeit(Taktzaehler*);
int aktuelle_Taktnummer(Taktzaehler*);

void Ereignis_einfuegen(int, int, int);
