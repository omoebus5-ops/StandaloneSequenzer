/* Eingabe.c */

#include "Eingabe.h"

#include <assert.h>
#include <stdio.h>

#include "Macros.h"

#include "ALE.h"
// #include "../bibliothekMIDIDaten/ALE-Funcs.h"

#include "Chronist.h"

//#include "../Sequenzer/Playback.h"

// #include "../../../Defines/Defines.def"

// #define EINGABEDEBUG
// #define THRUDEBUG

static MIDICallback DerMIDICallback = nullptr;

void setze_MIDICallback(MIDICallback callback) { DerMIDICallback = callback; }

BOOL nimmt_auf = TRUE;
BOOL Thrumodus = TRUE;

char ermittle_Thrumodus() { return (char) Thrumodus; };
void Thrumodus_umschalten() {Thrumodus = !Thrumodus; };

char bin_am_aufnehmen() { return (char) nimmt_auf; };
void Aufnahmemodus_anschalten() { nimmt_auf = TRUE; };
void Aufnahmemodus_abschalten() { nimmt_auf = FALSE; };

static int SyncTyp; // 0 = kein Sync, 1 = MIDI Clock, 2 = MQF

static int letzter_empfangener_MMC_Befehl = 0;
static int letzter_empfangener_SPP = 0;

static DWORD   letzter_empfangener_MTC_Frame = 0;
static int     aktuelles_MTC_Frame_Format = 0;
static double  letzter_empfangener_MTC_FullFrame = -1.0;

CRITICAL_SECTION MIDIIn_Mutex;
AtomicRingBuffer<MIDIBotschaftMitZeitangabe> MIDIInPuffer(GROESSEMIDIINPUFFER);
// int MIDIIn_PufferIndex = 0;

MIDI_Eingabeleser::MIDI_Eingabeleser()
{
	/*
	if (!MIDIInPuffer)
	{
		MESSAGE(L"MIDI-Buffer not yet installed!");
		assert(MIDIInPuffer);
	}
	Leseindex = MIDIIn_PufferIndex;
	*/
}
MIDI_Eingabeleser::~MIDI_Eingabeleser()
{
}

bool MIDI_Eingabeleser::auslesen(MIDIBotschaftMitZeitangabe& target)
{
	return MIDIInPuffer.pop(target);
	/*
	if (Leseindex != MIDIIn_PufferIndex)
	{
		unsigned int Botschaft = MIDIInPuffer[Leseindex].Botschaft;
		if (Botschaft == 0) return 0;
		if (Leseindex < GROESSEMIDIINPUFFER) 
		{
			Leseindex++;
		}       
		else
		{
			Leseindex = 0;
		}
		return Botschaft;
	}
	return 0;
	*/
}

typedef struct
{
	signed char Port;
	unsigned char Status;
	signed char Kanal;
	signed char Val1;
	signed char Val2;
	int Bedeutung;
} Fernsteuertaste;

#define NUM_REMOTEFUNCS 8

static int Fernsteuerport = 3;

Fernsteuertaste FST[NUM_REMOTEFUNCS];

void initialisiere_Fernsteuerung()
{
	int i;
	for (i = 0; i < NUM_REMOTEFUNCS; i++)
	{
		FST[i].Port = Fernsteuerport;
		FST[i].Status = 0xB0;
		FST[i].Kanal = 0;
	}

	FST[0].Val1 = 0x29;
	FST[0].Val2 = 0x7F;
	FST[0].Bedeutung = REMOTE_START;
	FST[1].Val1 = 0x2A;
	FST[1].Val2 = 0x7F;
	FST[1].Bedeutung = REMOTE_STOPP;
	FST[2].Val1 = 0x2D;
	FST[2].Val2 = 0x7F;
	FST[2].Bedeutung = REMOTE_RECRD;
};

#define NUM_TRANSFUNCS 8

typedef struct
{
	signed char Port;
	unsigned char Status;
	signed char Kanal;
	signed char Val1;
	int Referenzspur;
	unsigned char nStatus;
	signed char nVal1;
} Botschaftsuebersetzung;

Botschaftsuebersetzung BUS[NUM_TRANSFUNCS];

void initialisiere_Botschaftsuebersetzung()
{
	int i;
	for (i = 0; i < NUM_TRANSFUNCS; i++)
	{
		BUS[i].Port = Fernsteuerport;
		BUS[i].Status = 0xB0;
		BUS[i].Kanal = 0;
		BUS[i].Val1 = i;
		BUS[i].nStatus = 0xB0;
		BUS[i].nVal1 = 0x07;
		BUS[i].Referenzspur = i;
	}
};

long int* Remotetafel = NULL;

void /*DLLIMPORT*/ installiere_Remotetafel(long int* a)
{
	Remotetafel = a;
};

BOOL MIDIEingabe_ist_installiert = FALSE;

void installiere_MIDIEingabe()
{
	if (MIDIEingabe_ist_installiert == TRUE) return;

	InitializeCriticalSection(&MIDIIn_Mutex);
	// MIDIInPuffer = (MIDIBotschaftMitZeitangabe*) malloc(GROESSEMIDIINPUFFER * sizeof(MIDIBotschaftMitZeitangabe));
	// MIDIIn_PufferIndex = 0;
	initialisiere_Fernsteuerung();
	initialisiere_Botschaftsuebersetzung();

	ermittle_Globalchronisten()->MTC_Echtzeituhr_in_Millisekunden = 0.0f;

	MIDIEingabe_ist_installiert = TRUE;
}

void deinstalliere_MIDIEingabe()
{
	if (MIDIEingabe_ist_installiert == FALSE) return;

	// free(MIDIInPuffer);
	DeleteCriticalSection(&MIDIIn_Mutex);

	MIDIEingabe_ist_installiert = FALSE;
}

void setze_MTCEchtzeitUhr(int Stunden, int Minuten, int Sekunden, int Frames)
{
    double ff = 0.0;
    switch (aktuelles_MTC_Frame_Format)
    {
        case 0: ff = (1000.0 / 24.0); break;
        case 1: ff = (1000.0 / 25.0); break;
        case 2: ff = (1000.0 / 30.0); break;
        case 3: ff = (1000.0 / 30.0); break;
    }
    double d = 
        Frames * ff +
        Sekunden * 1000.0 +
        Minuten * (60.0 * 1000.0) +
        Stunden * (60.0 * 60.0 * 1000.0);
		ermittle_Globalchronisten()->MTC_Echtzeituhr_in_Millisekunden = maximum(0.0f, d);
};

void MIDIIn_Puffer_beschreiben(const DWORD Botschaft, int Port, float Stimmung)
{
	#ifdef EINGABEDEBUG
	printf("MIDIIn_Puffer_beschreiben\n");
	#endif
	// if (!MIDIInPuffer) return;

	if (!(bin_am_aufnehmen())) return;
	EnterCriticalSection(&MIDIIn_Mutex);
				
	DWORD b = Botschaft;
	if (Botschaft == 0) 
	{
		LeaveCriticalSection(&MIDIIn_Mutex);
		return;
	}
		
	if ((Botschaft & 0xF0) == 0x90 && (Botschaft && 0x7F0000) == 0)
	{
		b &= 0xFFFFFF0F;
		b |= 0x00000080;
	}

	MIDIInPuffer.push({Port, b, 0, 0, 0});
	// MIDIInPuffer[MIDIIn_PufferIndex].Port = Port;
	// MIDIInPuffer[MIDIIn_PufferIndex].Botschaft = b;
	// MIDIInPuffer[MIDIIn_PufferIndex].Sequenzerzeit = 0; // seq.Sequenzeruhr_in_Ticks;
	
	// MESSAGE(L"Writing MIDI-Message ...");
	/*
	if (MIDIIn_PufferIndex < GROESSEMIDIINPUFFER) 
	{
		MIDIIn_PufferIndex++;
	}       
	else
	{
		MIDIIn_PufferIndex = 0;
	}
	*/	
	#ifdef EINGABEDEBUG
	printf("MIDIIn_Pufferindex wurde erhoeht\n");
	#endif
		
	LeaveCriticalSection(&MIDIIn_Mutex);
}

BOOL pruefe_auf_MTCFrame(unsigned char* Zeiger, int Laenge)
{
    if (Laenge < 10) return FALSE;
    
    unsigned char* Zeiger2 = Zeiger;
    
    if (SyncTyp == 2 && *Zeiger2++ == 0xF0)
    {
        if (*Zeiger2++ == 0x7F)
        {
            Zeiger2++; // SysEx-Kanal ignorieren
            if (*Zeiger2++ == 0x01)
            {
                if (*Zeiger2++ == 0x01)
                {
                    aktuelles_MTC_Frame_Format = (*Zeiger2 & 0x60) >> 5;
                    int Stunden     = *Zeiger2++ & 0x1F;
                    int Minuten     = *Zeiger2++;
                    int Sekunden    = *Zeiger2++;
                    int Frames      = *Zeiger2;
                    setze_MTCEchtzeitUhr(Stunden, Minuten, Sekunden, Frames);
                    letzter_empfangener_MTC_FullFrame = ermittle_Globalchronisten()->MTC_Echtzeituhr_in_Millisekunden;
                    return TRUE;
                }
            }
        }
    }  
    return FALSE;
};

static void MIDIClock_weiterschalten()
{
};

static int Thruport = 0;
static int Thrukanal = 0;

void /*DLLIMPORT*/ setze_Thruport(int k) { Thruport = k; };
int /*DLLIMPORT*/ ermittle_Thruport() { return Thruport; };
void /*DLLIMPORT*/ setze_Thrukanal(int k) { Thrukanal = k; };
int /*DLLIMPORT*/ ermittle_Thrukanal() { return Thrukanal; };

static void Remotebefehl_senden(int Index)
{
	assert(Remotetafel);
	long int* t = &Remotetafel[Index];
	InterlockedIncrement(t);
};

static int pruefe_auf_Fernsteuerung(DWORD Botschaft, int Port)
{
	int Erfolg = 0;
    unsigned char Status = Botschaft & 0xF0;
	signed char Kanal = Botschaft & 0xF;
	unsigned char Val1 = (unsigned char) ((Botschaft & 0x7F00) >> 8);
	unsigned char Val2 = (unsigned char) ((Botschaft & 0x7F0000) >> 16);
	int i;
	for (i = 0; i < 3; i++)
	{
		if (Port == FST[i].Port)
		{
			if (Status == FST[i].Status)
			{
				if (Kanal == FST[i].Kanal)
				{
					if (Val1 == FST[i].Val1)
					{
						if (Val2 == FST[i].Val2)
						{
							Remotebefehl_senden(FST[i].Bedeutung);
							Erfolg = 1;
						}
					}
				}
			}
		}
	}
	return Erfolg;
};

static void uebersetze_Botschaft(DWORD Botschaft, int Port, DWORD* Uebersetzung, signed char* Inport, signed char* Outport)
{ 
	*Uebersetzung = 0;
    unsigned char Status = Botschaft & 0xF0;
	signed char Kanal = Botschaft & 0xF;
	unsigned char Val1 = (unsigned char) ((Botschaft & 0x7F00) >> 8);
	unsigned char Val2 = (unsigned char) ((Botschaft & 0x7F0000) >> 16);
	int i;
	for (i = 0; i < NUM_TRANSFUNCS; i++)
	{
		if (Port == BUS[i].Port)
		{
			if (Status == BUS[i].Status)
			{
				if (Kanal == BUS[i].Kanal)
				{
					if (Val1 == BUS[i].Val1)
					{
						/* gehört hier nicht hin! 
						*Inport = pp.Inport[BUS[i].Referenzspur];
						if (*Inport < 0) *Inport = BUS[i].Port;
						*Outport = pp.Port[BUS[i].Referenzspur];
						signed char Neukanal = pp.Inkanal[BUS[i].Referenzspur];
						if (Neukanal < 0) Neukanal = Kanal;
						*Uebersetzung = BUS[i].nStatus | Neukanal | (BUS[i].nVal1 << 8) | (Val2 << 16);
						*/
					}
				}
			}
		}
	}
};

void MIDIBotschaft_aufzeichnen(DWORD Botschaft, int Port)
{
    if ((Botschaft & 0xF0) != 0xF0)
    {
        if (bin_am_aufnehmen())
        {
            MIDIIn_Puffer_beschreiben(Botschaft, Port, NICHT_GESTIMMT);
        }
    }
};

void MIDIBotschaft_entgegennehmen(DWORD Botschaft, int Port) 
// das ist der Einsprung für den "MidiInputHandler"-Callback in "Midi.cpp"
{
	#ifdef EINGABEDEBUG
	printf("MIDIBotschaft_entgegennehmen\n");
	#endif
		
	if (DerMIDICallback) 
	{		
		#ifdef EINGABEDEBUG
		printf("rufe Callback ...\n");
		#endif
		DerMIDICallback(Botschaft);
		#ifdef EINGABEDEBUG
		printf("Callback ist zurueck ...\n");
		#endif
		return;
	}
	// printf("pruefe Fernsteuerung...\n");

	int Status = Botschaft & 0xFF;
	
	if (SyncTyp == 1)
	{
		if (Status == StatMidiClock)
		{
			/*
			if (der_Sequenzer_laeuft()) 
			{
				MIDIClock_weiterschalten(); tut nichts !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
			}
			*/
		}
		else if ((Status == StatStartPlay) || (Status == StatContPlay) || (Status == StatStopPlay))
		{
			letzter_empfangener_MMC_Befehl = Status;
		}
		else if (Status == StatSongPtr)
		{
			letzter_empfangener_MMC_Befehl = Status;
			letzter_empfangener_SPP = 6 * (TICKBASIS / 24) * (Botschaft & 0x7F00) >> 8 | (Botschaft & 0x7F0000) >> 9;
		}
		else letzter_empfangener_MMC_Befehl = 0;
		}
	else if (SyncTyp == 2)
	{
		if (Status == StatMQF)
		{
			int Index = (Botschaft & 0xF000) >> 12;
			switch (Index)
			{
				case 0: letzter_empfangener_MTC_Frame = (Botschaft & 0xF00) >> 8;       break;
				case 1: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00) >> 4;                               break;
				case 2: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00);                                    break;
				case 3: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00) << 4;                               break;
				case 4: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00) << 8;                               break;
				case 5: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00) << 12;                              break;
				case 6: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00) << 16;                              break;
				case 7: letzter_empfangener_MTC_Frame |= 
								(Botschaft & 0xF00) << 20;                              break;
			}

			if (Index == 7)
			{
				aktuelles_MTC_Frame_Format = 
						(letzter_empfangener_MTC_Frame & 0x60000000) >> 29;
				int Frames              = (letzter_empfangener_MTC_Frame & 0xFF);
				int Sekunden    = (letzter_empfangener_MTC_Frame & 0xFF00) >> 8;
				int Minuten     = (letzter_empfangener_MTC_Frame & 0xFF0000) >> 16;
				int Stunden     = (letzter_empfangener_MTC_Frame & 0x1F000000) >> 24;
				setze_MTCEchtzeitUhr(Stunden, Minuten, Sekunden, Frames);
			}
		}
	}
		
	#ifdef EINGABEDEBUG
	printf("weiterbearbeiten ...\n");
	#endif

	if ((Botschaft & 0xF0) != 0xF0)
	{
		signed char Inport, Outport;
		Inport = Outport = 0;
		MIDIIn_Puffer_beschreiben(Botschaft, Inport, GLEICHTEMPERIERT);
		
		if (!pruefe_auf_Fernsteuerung(Botschaft, Port))
		{
			DWORD uebersetzte_Botschaft;
			uebersetze_Botschaft(Botschaft, Port, &uebersetzte_Botschaft, &Inport, &Outport);
			if (uebersetzte_Botschaft != 0)
			{	
				// printf("uebersetzt zu: %x %d %d \n", (unsigned int) uebersetzte_Botschaft, Inport, Outport);
				if (bin_am_aufnehmen())
				{
					MIDIIn_Puffer_beschreiben(uebersetzte_Botschaft, Inport, NICHT_GESTIMMT);
				}
				
				if (Outport < 0)
				{
					/* gehört nicht hierhin ! 
					int rtasport = -1 - Outport;	
					if (pRTAS_Empfaenger[rtasport]) 
					{ 
						in_MIDIEmpfaenger_einlesen(pRTAS_Empfaenger[rtasport], uebersetzte_Botschaft, -1.0f); 
					}
					*/
				}
				else
				{
					/* gehört hier auch nicht hin !
					absenden(uebersetzte_Botschaft & 0x007F7FFF, 0);
					*/
				}
				return;
			}
				
			if (bin_am_aufnehmen())
			{
				MIDIIn_Puffer_beschreiben(Botschaft, Port, NICHT_GESTIMMT);
			}
				
			if (Thrumodus)
			{
				/*
				if (Port < 0)
				{ 
					// gehört nicht hierhin !
					if (!(pRTAS_Empfaenger[Thruport])) return;
					if (Thrukanal >= 0) Botschaft = (Botschaft & 0xFFFFFFF0) | Thrukanal;
					//
				}
				else if (Port >= 0 && Port < ANZAHLNORMALEPORTS)
				{
					// gehört nicht hierhin !
					Botschaft_auf_Playbackspuren_ausgeben(Botschaft, Port, -1.0f);
					//
				}
				*/
			}
		} 
	}
}

void MIDIIn_auf_Null()
{
	// MIDIIn_PufferIndex = 0;
};
	
/*
#define MAXVSTMIDIEVENTS 20

VSTEventHandler::VSTEventHandler() :
	Anzahl_zuletzt_empfangener_Ereignisse(0),
	MeinEingabeleser(nullptr)
	{
		MeinEingabeleser = new MIDI_Eingabeleser();
	}
VSTEventHandler::~VSTEventHandler()
	{
		delete MeinEingabeleser;
	}
	
extern const char* Modulname();

void VSTEventHandler::lese_Events(VstEvents* events)
{
	if (events)
	{
		#ifdef EINGABEDEBUG
		printf("<%s> VSTEventHandler::lese_Events ...\n", Modulname());
		#endif
		Anzahl_zuletzt_empfangener_Ereignisse = events->numEvents;
		int gelesene_Ereignisse = 0;
		int idx = 0;
		while (gelesene_Ereignisse < Anzahl_zuletzt_empfangener_Ereignisse)
		{
			VstEvent* event = events->events[idx++];
			if (event)
			{
				VstInt32 type = event->type;
				if (type == 1)
				{
					#ifdef EINGABEDEBUG
					printf("Es ist ein VSTMIDIEvent!\n");
					#endif
					VstMidiEvent* midi_event = (VstMidiEvent*) event;
					
					char* pMidiData = (char*) &midi_event->deltaFrames;

					char byte1 = *pMidiData; pMidiData++;
					char byte2 = *pMidiData; pMidiData++;
					char byte3 = *pMidiData; pMidiData++;
					char byte4 = *pMidiData; pMidiData++;
					
					VstInt32 DeltaFrames = (((int) byte1) & 0xFF) |  ((((int) byte2) & 0xFF) << 8) | ((((int) byte3) & 0xFF) << 16) | ((((int) byte4) & 0xFF) << 24);
					zuletzt_empfangene_MIDIInfo.letzter_empfangener_Deltaframe = DeltaFrames;
					
					char byte5 = *pMidiData; pMidiData++;
					char byte6 = *pMidiData; pMidiData++;
					char byte7 = *pMidiData; pMidiData++;		
					char byte8 = *pMidiData; pMidiData++;
					
					VstInt32 EventFlags = (((int) byte5) & 0xFF) |  ((((int) byte6) & 0xFF) << 8) | ((((int) byte7) & 0xFF) << 16) | ((((int) byte8) & 0xFF) << 24);
					zuletzt_empfangene_MIDIInfo.letztes_empfangenes_Eventflag = EventFlags;	
					
					char byte9 = *pMidiData; pMidiData++;	
					char byte10 = *pMidiData; pMidiData++;		
					char byte11 = *pMidiData; pMidiData++;
					char byte12 = *pMidiData; pMidiData++;
					
					VstInt32 NoteLength = (((int) byte9) & 0xFF) |  ((((int) byte10) & 0xFF) << 8) | ((((int) byte11) & 0xFF) << 16) | ((((int) byte12) & 0xFF) << 24);
					zuletzt_empfangene_MIDIInfo.letzte_empfangene_Notenlaenge = NoteLength; 
					
					char byte13 = *pMidiData; pMidiData++;
					char byte14 = *pMidiData; pMidiData++;
					char byte15 = *pMidiData; pMidiData++;
					char byte16 = *pMidiData; pMidiData++;
					
					VstInt32 NoteOffset = (((int) byte13) & 0xFF) |  ((((int) byte14) & 0xFF) << 8) | ((((int) byte15) & 0xFF) << 16) | ((((int) byte16) & 0xFF) << 24);
					zuletzt_empfangene_MIDIInfo.letzter_empfangener_Notenoffset = NoteOffset;
										
					char byte17 = *pMidiData; pMidiData++;
					char byte18 = *pMidiData; pMidiData++;
					char byte19 = *pMidiData; pMidiData++;
					// char byte20 = *pMidiData; pMidiData++;
					
					unsigned int Message = (((int) byte17) & 0xFF) |  ((((int) byte18) & 0xFF) << 8) | ((((int) byte19) & 0xFF) << 16);
					zuletzt_empfangene_MIDIInfo.letztes_empfangenes_Ereignis = Message;
					
					#ifdef EINGABEDEBUG
					printf("<%s> VSTEventHandler: rufe 'MIDIBotschaft_entgegennehmen' ...\n", Modulname());
					#endif
					MIDIBotschaft_entgegennehmen(Message, 0);
					#ifdef EINGABEDEBUG
					printf("<%s> VSTEventHandler: 'MIDIBotschaft_entgegennehmen' ist zurueck ...\n", Modulname());
					#endif
				}
			}
			gelesene_Ereignisse++;
		}
	}
	#ifdef EINGABEDEBUG
	printf("<%s> VSTEventHandler: keine Events mehr ...\n", Modulname());
	#endif
}

// #define CALLBACKTRACE

VstIntPtr* VSTEventHandler::schreibe_Events()
	{
		#ifdef CALLBACKTRACE
		printf("a");
		#endif
		assert(MeinEingabeleser);
		#ifdef CALLBACKTRACE
		printf("b");
		#endif
		
		Anzahl_schon_geschriebener_Ereignisse = 0;
			
		#ifdef CALLBACKTRACE
		printf("c");
		#endif
		unsigned int Botschaft = MeinEingabeleser->auslesen();
		while (Botschaft > 0)
		{
			#ifdef EINGABEDEBUG
			printf("<%s> schreibe Botschaft %x als VSTMIDIEvent ...\n", Modulname(), Botschaft);
			#endif
			DecodierteBotschaft d;
			#ifdef CALLBACKTRACE
			printf("d");
			#endif
			decodiere_Botschaft(Botschaft, &d);
			if (d.Status != 0xFF)
			{
				// eintragen(0, 0, &d);
				// Eintraege_veraendert = true;
			}
			
			ZeroMemory((void*) &VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse], sizeof(VstMidiEvent));
			
			VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].type                  	= kVstMidiType;
			VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].byteSize              	= sizeof(VstMidiEvent);
			VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].flags 					= kVstMidiEventIsRealtime;
			// VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].deltaFrames           	= Framedifferenz;
			
			VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].midiData[0]           	= d.Status;
			VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].midiData[1]           	= d.Val1;
			VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse].midiData[2]           	= d.Val2;
			
			// VstEventListe[0] = Anzahl_schon_geschriebener_Ereignisse;
			// VstEventListe[1] = 0; 
			VstEventListe[Anzahl_schon_geschriebener_Ereignisse + 2] = (VstIntPtr) &VstMidiEvents[Anzahl_schon_geschriebener_Ereignisse];
						
			#ifdef CALLBACKTRACE
			printf("h");
			#endif
			Anzahl_schon_geschriebener_Ereignisse++;
			#ifdef CALLBACKTRACE
			printf("i");
			#endif
			
			Botschaft = MeinEingabeleser->auslesen();
		}
		
		VstEventListe[0] = Anzahl_schon_geschriebener_Ereignisse;
		VstEventListe[1] = 0; 
					
		if (Anzahl_schon_geschriebener_Ereignisse > 0) return VstEventListe;
		return nullptr;
	}

	*/
