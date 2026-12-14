#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <assert.h>

// #include "../Includes/Macros.h"
#include "Typen.h"
#include "Warteschlange.h"
#include "Ausgabe.h"

#undef WARTESCHLANGENLOG

static BOOL Warteschlange_installiert = FALSE;
static BOOL WartenschlangenStreamer_aktiv = FALSE;

static WarteschlangenEintrag Warteschlange[0x800];
// Warteschlange für an die Hardware auszugebende MIDI-Events

static volatile int Warteschlange_Schreibindex = 0, Warteschlange_Leseindex = 0;       
//static DWORD WarteschlangenEventID = 0;

static CRITICAL_SECTION MIDIAusgabe_Mutex;

static void BeginneMIDIAusgabezugriff()
{
	assert(Warteschlange_installiert);
    EnterCriticalSection(&MIDIAusgabe_Mutex);
}

static void BeendeMIDIAusgabezugriff()
{
    LeaveCriticalSection(&MIDIAusgabe_Mutex);
}

void Kurzbotschaft_in_Warteschlange_eintragen(int Botschaft, int Port)
{
	#ifdef WARTESCHLANGENLOG
	printf("Kurzbotschaft..............\n");
	#endif
	if (!Warteschlange_installiert) return;
    BeginneMIDIAusgabezugriff();
    Warteschlange[Warteschlange_Schreibindex].Botschaft = Botschaft;
    Warteschlange[Warteschlange_Schreibindex].Laenge = 0;
    Warteschlange[Warteschlange_Schreibindex++].Port = Port;
    Warteschlange_Schreibindex &= 0x7FF;
    BeendeMIDIAusgabezugriff();
}

Sendeaktion /*DLLIMPORT*/ ermittle_Sendeaktion() { return Kurzbotschaft_in_Warteschlange_eintragen; }

/*DLLIMPORT*/ void MIDIBotschaft_direkt_senden(int Botschaft, int Port)
{
	Kurzbotschaft_in_Warteschlange_eintragen(Botschaft, Port);
}

void Langbotschaft_in_Warteschlange_eintragen(char* Zeiger, int Laenge, int Port)
{
	#ifdef WARTESCHLANGENLOG
	printf("Langbotschaft..............\n");
	#endif
	if (!Warteschlange_installiert) return;
    BeginneMIDIAusgabezugriff();
    Warteschlange[Warteschlange_Schreibindex].Zeiger = Zeiger;
    Warteschlange[Warteschlange_Schreibindex].Laenge = Laenge;
    Warteschlange[Warteschlange_Schreibindex++].Port = Port;
    Warteschlange_Schreibindex &= 0x7FF;
    BeendeMIDIAusgabezugriff();
}

/*DLLIMPORT*/ Paketsendeaktion ermittle_Paketsendeaktion() { return Langbotschaft_in_Warteschlange_eintragen; }

/*DLLIMPORT*/ void MIDIPaket_direkt_senden(char* Zeiger, int Laenge, int Port)
{
	Langbotschaft_in_Warteschlange_eintragen(Zeiger, Laenge, Port);
}

DWORD streamerThreadFunc(LPDWORD was_schert_es_mich)
{
    for (; WartenschlangenStreamer_aktiv;)
    {
    	Sleep(1);
    	
    	if (!Warteschlange_installiert) continue;
    	
		BeginneMIDIAusgabezugriff();
		/*  Das ist notwendig, da 'Schreibindex' in zwei Schritten 
		 *  (inkrementieren und maskieren) erhöht wird 
		 */
		int idx = Warteschlange_Schreibindex;
		BeendeMIDIAusgabezugriff();
	
		while (Warteschlange_Leseindex != idx)
		{
			if (!Warteschlange[Warteschlange_Leseindex].Laenge)
			{
				WarteschlangenEintrag m = Warteschlange[Warteschlange_Leseindex];
				MIDIEvent_an_Aussenwelt(m.Botschaft, m.Port);
				//printf("+%x+%x ", m.Botschaft, m.Port);
			}
			else
			{
				WarteschlangenEintrag m = Warteschlange[Warteschlange_Leseindex];
				SysExBotschaft_an_Aussenwelt(m.Zeiger, m.Laenge, m.Port);
			}
			Warteschlange_Leseindex++; Warteschlange_Leseindex &= 0x7FF;
		}
		//WarteschlangenEventID = timeSetEvent(4, 1, WarteschlangenCallback, 0, TIME_ONESHOT);
    }
    return 0; /* never returns */
};

static DWORD dwThreadId, dwThrdParam = 1; 
static HANDLE hThread;

static void StarteWarteschlangenStreamer()
{
    if (!WartenschlangenStreamer_aktiv)
    {
        hThread = CreateThread
            (
                NULL,                        /* no security attributes                  */
                0,                           /* use default stack size                  */
                (LPTHREAD_START_ROUTINE) streamerThreadFunc, /* thread function         */
                &dwThrdParam,                /* argument to thread function             */
                0,                           /* use default creation flags              */
                &dwThreadId
            );                               /* returns the thread identifier           */
        if (hThread) SetThreadPriority(hThread, THREAD_PRIORITY_HIGHEST);
        WartenschlangenStreamer_aktiv = TRUE;
    }
};

void installiere_Warteschlange()
{
	if (Warteschlange_installiert) return;
	#ifdef WARTESCHLANGENLOG
	printf("Installiere Warteschlange..............\n");
	#endif
    InitializeCriticalSection(&MIDIAusgabe_Mutex);
    Warteschlange_installiert = TRUE;
};

void deinstalliere_Warteschlange()
{
	if (!Warteschlange_installiert) return;
	#ifdef WARTESCHLANGENLOG
	printf("Deinstalliere Warteschlange..............\n");
	#endif
    DeleteCriticalSection(&MIDIAusgabe_Mutex);
    Warteschlange_installiert = FALSE;
};

void Warteschlangenstart()
{
	if (!(Warteschlange_installiert)) installiere_Warteschlange();
    Warteschlange_Leseindex = 0; Warteschlange_Schreibindex = 0;
    StarteWarteschlangenStreamer();
    //timeBeginPeriod(1);
    //WarteschlangenEventID = timeSetEvent(4, 1, WarteschlangenCallback, 0, TIME_ONESHOT);
}

void Warteschlangenstopp()
{
	WartenschlangenStreamer_aktiv = FALSE;
	Sleep(100);
    //timeKillEvent(WarteschlangenEventID); Sleep(50);
	if (Warteschlange_installiert) deinstalliere_Warteschlange();
};

void /*DLLIMPORT*/ starte_Warteschlange() { Warteschlangenstart(); };
void /*DLLIMPORT*/ stoppe_Warteschlange() { Warteschlangenstopp(); };












