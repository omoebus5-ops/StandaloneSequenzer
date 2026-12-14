#ifndef EINGABE_H
#define EINGABE_H

#include <windows.h>

#include "Strukturen.h"
#include "Typen.h"
#include "Utilities.h"

#define NICHT_GESTIMMT -1.0f
#define GLEICHTEMPERIERT 0.0f

#define GROESSEMIDIINPUFFER 10000

class MIDI_Eingabeleser
{
public:
	MIDI_Eingabeleser();
	virtual ~MIDI_Eingabeleser();
	bool auslesen(MIDIBotschaftMitZeitangabe&);
};

typedef void (CALLBACK *MIDICallback) (DWORD);

extern void setze_MIDICallback(MIDICallback);

// #include "../Playback.h"
// extern PlaybackParameter pp;

void installiere_MIDIEingabe(void);
void deinstalliere_MIDIEingabe(void);

/*
void Aufnahmemodus_anschalten(void);
void Aufnahmemodus_abschalten(void);

void setze_MTCEchtzeitUhr(int Stunden, int Minuten, int Sekunden, int Frames);
*/
BOOL pruefe_auf_MTCFrame(unsigned char* Zeiger, int Laenge);
/*
void MIDIBotschaft_aufzeichnen(DWORD Botschaft, int Port);


extern MIDIBotschaftMitZeitangabe* MIDIInPuffer;
extern int MIDIIn_PufferIndex;	
*/
void MIDIIn_Puffer_beschreiben(const DWORD Botschaft, int Port, float Stimmung);
void MIDIBotschaft_entgegennehmen(DWORD Botschaft, int Port);
/*
char bin_am_aufnehmen(void);
void MIDIIn_auf_Null(void);

void initialisiere_Fernsteuerung();
void initialisiere_Botschaftsuebersetzung();
*/


// ______________________________________________________________________________________________


typedef struct
{
	int letzter_empfangener_Deltaframe;
	int letztes_empfangenes_Eventflag;
	int letzte_empfangene_Notenlaenge;
	int letzter_empfangener_Notenoffset;
	int letztes_empfangenes_Ereignis;
} VSTMIDIInfo;

/*
#define MAXNUMVSTEVENTS 512

class VSTEventHandler
	{
		public:
		VSTEventHandler();
		virtual ~VSTEventHandler();
		
		void lese_Events(VstEvents*);
		VstIntPtr* schreibe_Events();
		
		protected:
		int Anzahl_zuletzt_empfangener_Ereignisse;
		VSTMIDIInfo zuletzt_empfangene_MIDIInfo;
		
		int Anzahl_schon_geschriebener_Ereignisse;
		
		VstEvents* AusgabeVSTMIDIEvents;
		
		private:
		MIDI_Eingabeleser* MeinEingabeleser;
		
		VstIntPtr VstEventListe[MAXNUMVSTEVENTS];
		VstMidiEvent VstMidiEvents[MAXNUMVSTEVENTS];
	};
*/
#endif /* EINGABE_H */
