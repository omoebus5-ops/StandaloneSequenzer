/* Ausgabe.c */

#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <assert.h>

#include "Macros.h"
#include "Strukturen.h"
#include "Typen.h"

#include "MIDI-Empfaenger.h"
#include "Ports.h"
#include "Eingabe.h"
#include "Ausgabe.h"
#include "Warteschlange.h"

void installiere_MIDIAusgabe()
{
    Warteschlangenstart();
};

void deinstalliere_MIDIAusgabe()
{
    Warteschlangenstopp();
};

static DWORD letzte_verschickte_MIDIBotschaft = 0;
static int   letzter_benutzter_MIDIPort = 0;

MIDIBotschaftMitZeitangabe Protokoll[0x100];
int ProtokollSchreibindex = 0;

MIDIBotschaftMitZeitangabe mnull;

void /*DLLIMPORT*/ initialisiere_Protokoll()
{
    mnull.Port = -1;
    Protokoll[0] = mnull;	
};

MIDIBotschaftMitZeitangabe* /*DLLIMPORT*/ Protokoll_auslesen(int* lpi)
{
    int i = *lpi;
    if (Protokoll[i].Port < 0) return 0;
    int oi = i;
    i += 1;
    i &= 0xFF;
    *lpi = i;
    return &Protokoll[oi];
};

void MIDIEvent_an_Aussenwelt(int Botschaft, int Port) // Aufrufe aus der Warteschlange
{
    if ((Port < 0) || (Port >= MAXPORTS)) return;
    if (MIDIOutDevice[Port] < 0) return;
    if (!MIDIOutHandle[Port]) return;
    if ((Botschaft & 0xF0) != 0xF0) 
    // MMC-Botschaften werden nicht gemerkt
	{
		letzte_verschickte_MIDIBotschaft = Botschaft;
		letzter_benutzter_MIDIPort = Port;
		MIDIBotschaftMitZeitangabe mmz;
		
		mmz.Port = Port;
		mmz.Botschaft = Botschaft;
		mmz.Sequenzerzeit = 0;
		mmz.Systemzeit = timeGetTime();
		Protokoll[ProtokollSchreibindex++] = mmz;
		ProtokollSchreibindex &= 0xFF;
		Protokoll[ProtokollSchreibindex] = mnull;
	}
    midiOutShortMsg(MIDIOutHandle[Port], Botschaft);
    return;
};

/*DLLIMPORT*/ DWORD zuletzt_verschickte_MIDIBotschaft() { return letzte_verschickte_MIDIBotschaft; };
/*DLLIMPORT*/ int   zuletzt_benutzter_MIDIPort() { return letzter_benutzter_MIDIPort; };

//static unsigned char SysexPuffer[1024];
//static unsigned char SysexFlag = 0;
static MIDIHDR midiHdr;

void SysExBotschaft_an_Aussenwelt(char* Zeiger, int Laenge, int Port) // Aufrufe aus der Warteschlange
{
    if ((Port < 0) || (Port >= MAXPORTS)) return;

    if (MIDIOutDevice[Port] < 0) return;

    if (!MIDIOutHandle[Port]) return;
    
    midiHdr.lpData = Zeiger; 
    midiHdr.dwBufferLength = Laenge;
    midiHdr.dwFlags = 0;

    if (!midiOutPrepareHeader(MIDIOutHandle[Port], &midiHdr, sizeof(MIDIHDR)))
    {
        midiOutLongMsg(MIDIOutHandle[Port], &midiHdr, sizeof(MIDIHDR));
    }
    while (MIDIERR_STILLPLAYING == midiOutUnprepareHeader
            (
                    MIDIOutHandle[Port], 
                    &midiHdr, 
                    sizeof(MIDIHDR))
            ) {}
}

/* **************************************************************************** */

void an_Warteschlange_schicken(DWORD Botschaft, int Port)
{
    if ((Port >= 0) && (Port < MAXPORTS))
    {
        Kurzbotschaft_in_Warteschlange_eintragen(Botschaft, Port);
    }
    /*
	else if (Port < 0)
	{
        //
        int Kanal = -1 - Port;
        if (pRTAS_Empfaenger[Kanal]) in_MIDIEmpfaenger_einlesen(pRTAS_Empfaenger[Kanal], Botschaft, -1.0f);
        //
	}
    */
};

/* **************************************************************************** */

void KeyOn_auf_Port_ausgeben(int Port, int Kanal, unsigned char Taste, unsigned char Vel)
{
    DWORD Botschaft = StatKeyOn | Taste << 8 | Vel << 16;
    if (Kanal >= 0) Botschaft = (Botschaft & 0xFFFFFFF0) | Kanal;
    if (Port >= 0)
    {
        MIDIIn_Puffer_beschreiben(Botschaft, -1, NICHT_GESTIMMT);
        an_Warteschlange_schicken(Botschaft, Port);
    }
    else
    {
        /*
        int Kanal = -1 - Port;
        MIDIIn_Puffer_beschreiben(Botschaft, -1, NICHT_GESTIMMT);
        if (pRTAS_Empfaenger[Kanal]) in_MIDIEmpfaenger_einlesen(pRTAS_Empfaenger[Kanal], Botschaft, NICHT_GESTIMMT);
        */
    }
};

void /*DLLIMPORT*/ KeyOn_direkt_ausgeben(MIDIEmpfaenger* m, unsigned char Taste, unsigned char Kanal, unsigned char Vel, unsigned char SAEncode, float Stimmung)
{
    DWORD Botschaft = StatKeyOn | Kanal | Taste << 8 | Vel << 16 | SAEncode << 24;
    MIDIIn_Puffer_beschreiben(Botschaft, -1, Stimmung);
    in_MIDIEmpfaenger_einlesen(m, Botschaft, Stimmung);
};

void KeyOff_auf_Port_ausgeben(int Port, int Kanal, unsigned char Taste, unsigned char Offvel)
{
	//printf("KeyOff ausgeben mit saencode=%x\n", 0);
    DWORD Botschaft = StatKeyOff | Taste << 8 | Offvel << 16;
    if (Kanal >= 0) Botschaft = (Botschaft & 0xFFFFFFF0) | Kanal;
    if (Port >= 0)
    {
        MIDIIn_Puffer_beschreiben(Botschaft, -1, NICHT_GESTIMMT);
        an_Warteschlange_schicken(Botschaft, Port);
    }
    else
    {
        /*
        int Kanal = -1 - Port;
        MIDIIn_Puffer_beschreiben(Botschaft, -1, NICHT_GESTIMMT);
        if (pRTAS_Empfaenger[Kanal]) in_MIDIEmpfaenger_einlesen(pRTAS_Empfaenger[Kanal], Botschaft, NICHT_GESTIMMT);
        */
    }
};

void /*DLLIMPORT*/ KeyOff_direkt_ausgeben(MIDIEmpfaenger* m, unsigned char Taste, unsigned char Kanal, unsigned char Offvel, unsigned char SAEncode)
{
    DWORD Botschaft = StatKeyOff | Kanal | Taste << 8 | Offvel << 16 | SAEncode << 24;
    MIDIIn_Puffer_beschreiben(Botschaft, -1, NICHT_GESTIMMT);
    in_MIDIEmpfaenger_einlesen(m, Botschaft, NICHT_GESTIMMT);
};

void /*DLLIMPORT*/ Controller_direkt_ausgeben(MIDIEmpfaenger* m, unsigned char Typ, unsigned char Wert)
{
    DWORD Botschaft = StatControl | Typ << 8 | Wert << 16;
    MIDIIn_Puffer_beschreiben(Botschaft, -1, NICHT_GESTIMMT);
    in_MIDIEmpfaenger_einlesen(m, Botschaft, NICHT_GESTIMMT);
};

/* **************************************************************************** */

void Modulation_ausgeben(unsigned char Wert, int Instrument)
{
        // #ifdef STYLESYSTEM
        // if (Wert == ModStatus[Instrument]) return;
        // ModStatus[Instrument] = Wert;
        // #endif // STYLESYSTEM
        
        // unsigned char Kanal = (unsigned char) (Instrument % 16);
        // unsigned char Port  = (unsigned char) (Instrument / 16);
        
        // MIDIBotschaft_ausgeben(StatControl | Kanal | 0x01 << 8 | Wert << 16, Port);
};

void Chorus_ausgeben(int Wert, int Kanal, int Port)
{
	if (Kanal >= 0) an_Warteschlange_schicken(StatControl | Kanal | 93 << 8 | Wert << 16, Port);
}

void Reverb_ausgeben(int Wert, int Kanal, int Port)
{
	if (Kanal >= 0) an_Warteschlange_schicken(StatControl | Kanal | 91 << 8 | Wert << 16, Port);
};

void PBR_ausgeben(int Wert, int Kanal, int Port)
{
	// RPN ausgeben ....
    an_Warteschlange_schicken(StatControl | Kanal | 101 << 8 | 0      << 16, Port);
    an_Warteschlange_schicken(StatControl | Kanal | 100 << 8 | 0      << 16, Port);
	// Data Entry MSB ....
    an_Warteschlange_schicken(StatControl | Kanal | 6   << 8 | Wert   << 16, Port);
    an_Warteschlange_schicken(StatControl | Kanal | 38  << 8 | 0      << 16, Port);
};

typedef struct 
{
	unsigned char status;
	double msec;
	int clipnummer;
} MMCVerfolger;

static MMCVerfolger MMCVerfolgung[MAXSPUREN];

void initialisiere_MMCVerfolgung()
{
	int i;
	for (i = 0; i < MAXSPUREN; i++)
	{
		MMCVerfolgung[i].status = 0;
		MMCVerfolgung[i].msec = 0.0f;
		MMCVerfolgung[i].clipnummer = -1;
	}
};

void setze_MMCVerfolgung(unsigned char Status, int Clipnummer, double Msec, int Spur)
{
	assert(Spur >= 0 && Spur < MAXSPUREN);
	MMCVerfolgung[Spur].status = Status;
	MMCVerfolgung[Spur].msec = Msec;
	MMCVerfolgung[Spur].clipnummer = Clipnummer;
};

static void MMC_absenden(DWORD Botschaft, int Spur, int Clipnummer)
{
	// if (Botschaft == StatContPlay)
	// {
		// if (pIACP_Empfaenger[Spur] && wird_abgespielt(Spur) && Clipnummer >= 0)
		// {
			// MIDIEmpfaenger_uebernimmt_Clipnummer(pIACP_Empfaenger[Spur], Clipnummer);
			// in_MIDIEmpfaenger_ohne_Stimmung_einlesen(pIACP_Empfaenger[Spur], Botschaft);
		// }
	// }
};

void verfolgte_MMCs_ausgeben(double Ausgabezeit)
{
	int j;
    for (j = 0; j < MAXSPUREN; j++)
    {
    	if (MMCVerfolgung[j].status == StatStartPlay)
    	{
    		if (Ausgabezeit > MMCVerfolgung[j].msec && MMCVerfolgung[j].clipnummer >= 0) 
    		{	
    			MMC_absenden(StatContPlay, j, MMCVerfolgung[j].clipnummer);
    			//MMC_ContPlay_ausgeben(j, Ausgabezeit - MMCVerfolgung[j].msec);
    		}
    	}
    }
};

/* **************************************************************************** */

Paketsendeaktion Paket_extern_verschicken = NULL;

void /*DLLIMPORT*/ setze_Paketsendeaktion(Paketsendeaktion a)
{
    Paket_extern_verschicken = a;
}

void SysExBotschaft_absenden(char* Zeiger, int Laenge, int Port)
{
    if (Port < MAXPORTS)
    {
       if (Paket_extern_verschicken) Paket_extern_verschicken(Zeiger, Laenge, Port);
    }
};
