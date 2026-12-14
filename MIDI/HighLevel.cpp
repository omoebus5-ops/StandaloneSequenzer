/* HighLevel.cpp */

#include <stdio.h>
#include <windows.h>

#include "Chronist.h"

static void ausfuehren(const Systemtickprozess a)
{
    if (a) a(ermittle_Globalchronisten());
};

volatile long long letzter_Zyklus = 0LL;

long long /*DLLIMPORT*/ ermittle_letzten_IRZyklus() { return letzter_Zyklus; }

DWORD kontrolleThreadFunc(LPDWORD dummy) 
{
    volatile long long check = 0LL;
    for (;;)
    {
    	if (letzter_Zyklus < 0LL) break;
        Sleep(1000);
        if (letzter_Zyklus == check)
        {
            // MESSAGE("System tick is stuck !!!!"); // !!!!!!!!!!!!!!!
            Sleep(10000);
            exit(1);
            check = 0LL;
        }
        if (letzter_Zyklus >= 0LL) check = letzter_Zyklus;
        Sleep(1000);
    }
    return 0;
};

static BOOL Kontrolle_aktiv = FALSE;
static DWORD dwThreadId, dwThrdParam = 1; 
static HANDLE hThread;

void StarteKontrolle()
{
    if (!Kontrolle_aktiv)
    {
        hThread = CreateThread
            (
                NULL,                        /* no security attributes                  */
                0,                           /* use default stack size                  */
                (LPTHREAD_START_ROUTINE) kontrolleThreadFunc, /* thread function        */
                &dwThrdParam,                /* argument to thread function             */
                0,                           /* use default creation flags              */
                &dwThreadId
            );                               /* returns the thread identifier           */
        if (hThread) SetThreadPriority(hThread, THREAD_PRIORITY_NORMAL);
        Kontrolle_aktiv = TRUE;
    }
};

static BOOL Tick_laeuft = FALSE;
static volatile DWORD Systemtickzeit = 0;

Systemtickprozess Systemtickprozesse[4] = { NULL, NULL, NULL, NULL };

void /*DLLIMPORT*/ setze_Systemtickprozess(int i, Systemtickprozess a)
{
    Systemtickprozesse[i] = a;
};

volatile static BOOL SystemtickThread_installiert = FALSE;
volatile static BOOL SystemtickThread_aktiv = FALSE;

DWORD systemtickThreadFunc(LPDWORD was_schert_es_mich)
{
    for (; SystemtickThread_aktiv;)
    {
    	if (!SystemtickThread_installiert) { letzter_Zyklus++; continue; }

    	ausfuehren(Systemtickprozesse[0]);
		ausfuehren(Systemtickprozesse[1]);
		ausfuehren(Systemtickprozesse[2]);
		ausfuehren(Systemtickprozesse[3]);
		letzter_Zyklus++;

		Sleep(0);
    }
    return 0; /* never returns */
};

static DWORD dwSysThreadId, dwSysThrdParam = 1; 
static HANDLE hSysThread;

static void StarteSystemtickthread()
{
    if (!SystemtickThread_aktiv)
    {
        SystemtickThread_aktiv = TRUE;
        hSysThread = CreateThread(
                NULL,                        /* no security attributes                  */
                0,                           /* use default stack size                  */
                (LPTHREAD_START_ROUTINE) systemtickThreadFunc, /* thread function       */
                &dwSysThrdParam,             /* argument to thread function             */
                0,                           /* use default creation flags              */
                &dwSysThreadId
            );                               /* returns the thread identifier           */
        if (hSysThread) SetThreadPriority(hSysThread, THREAD_PRIORITY_TIME_CRITICAL);
    }
};

static float Frames_pro_Millisekunde;

float ermittle_Frames_pro_Millisekunde() { return Frames_pro_Millisekunde; };

int /*DLLIMPORT*/ Tickstart(int sr)
{
    Frames_pro_Millisekunde = (float) sr / 1000.0f;
	
    if (Tick_laeuft) 
    { 
        // MESSAGE("System tick is already running!"); 
        return 0; 
    }
    Systemtickzeit = 0;  
    StarteSystemtickthread();
    SystemtickThread_installiert = TRUE;
    Tick_laeuft = TRUE;
    letzter_Zyklus = 0LL;
    StarteKontrolle();  
    return -1;
};
            
int /*DLLIMPORT*/ Tickstopp()
{
    if (!Tick_laeuft) return 0;
    Kontrolle_aktiv = FALSE;
    SystemtickThread_aktiv = FALSE;
    Sleep(10);
    SystemtickThread_installiert = FALSE;
    Tick_laeuft = FALSE;
    letzter_Zyklus = -1000LL;
    return -1;
};

