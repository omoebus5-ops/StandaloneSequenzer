/* MIDI.cpp */

#pragma comment(lib, "winmm.lib")

#include <iostream>

#include <assert.h>
#include <stdio.h>
#include <windows.h>

#include "Macros.h"
#include "Strukturen.h"

#include "Ports.h"
#include "Eingabe.h"
#include "SysEx.h"
#include "Warteschlange.h"

#define MIDIPORTLOG

/* **************************************************************************** */

static DWORD   letzte_empfangene_MIDIBotschaft = 0;
static DWORD   letzte_MIDIBotschaft_wann_empfangen = 0;

DWORD ermittle_letzte_empfangene_MIDIBotschaft() { return letzte_empfangene_MIDIBotschaft; };

/* **************************************************************************** */

static LPMIDIOUTCAPS _lpmidioutcaps; LPMIDIINCAPS _lpmidiincaps;
static TCHAR midiincaps[64];
static TCHAR midioutcaps[64];

int /*DLLIMPORT*/ ermittle_Anzahl_MIDIInGeraete()       { return midiInGetNumDevs(); }
int /*DLLIMPORT*/ ermittle_Anzahl_MIDIOutGeraete()      { return midiOutGetNumDevs(); }

TCHAR* /*DLLIMPORT*/ ermittle_MIDIInGeraetenamen(int n)
{
    _lpmidiincaps = (LPMIDIINCAPS) midiincaps;      
    ZeroMemory(_lpmidiincaps, 64);
    midiInGetDevCaps(n, _lpmidiincaps, sizeof(MIDIINCAPS));
    return _lpmidiincaps->szPname;
};

TCHAR* /*DLLIMPORT*/ ermittle_MIDIOutGeraetenamen(int n)
{
    _lpmidioutcaps = (LPMIDIOUTCAPS) midioutcaps;   
    ZeroMemory(_lpmidioutcaps, 64);
    midiOutGetDevCaps(n, _lpmidioutcaps, sizeof(MIDIOUTCAPS));
    return _lpmidioutcaps->szPname;
};

static int suche_MIDIInGeraet(TCHAR* c)
{
    _lpmidiincaps = (LPMIDIINCAPS) midiincaps;  
    int n = midiInGetNumDevs();
    int a = 0;
    while (a < n)
    { 
        ZeroMemory(_lpmidiincaps, 64);
        midiInGetDevCaps(a, _lpmidiincaps, sizeof(MIDIINCAPS));
        if (!wcscmp(c, _lpmidiincaps->szPname)) return a;
        a++;
    }
    return -1;
};

static int suche_MIDIOutGeraet(TCHAR* c)
{
    _lpmidioutcaps = (LPMIDIOUTCAPS) midioutcaps;  
    int n = midiOutGetNumDevs();
    int a = 0;
    while (a < n)
    { 
        ZeroMemory(_lpmidioutcaps, 64);
        midiOutGetDevCaps(a, _lpmidioutcaps, sizeof(MIDIOUTCAPS));
        if (!wcscmp(c, _lpmidioutcaps->szPname)) return a;
        a++;
    }
    return -1;
};

/* **************************************************************************** */

MIDIDeviceNamen mididevicenams;

void /*DLLIMPORT*/ setze_MIDIInDeviceNamen(TCHAR* c, int i)
{ 
	TCHAR* c_i = &(mididevicenams.in[i][0]);
	memset(c_i, 0, 64);
	wcsncpy_s(c_i, 64, c, 64);
};

void /*DLLIMPORT*/ setze_MIDIOutDeviceNamen(TCHAR* c, int i) 
{ 
	TCHAR* c_o = &(mididevicenams.out[i][0]);
	memset(c_o, 0, 64);
    wcsncpy_s(c_o, 64, c, 64);
};

void /*DLLIMPORT*/ ermittle_MIDIInDeviceNamen(TCHAR* c, int i) 
{ 
	memset(c, 0, 64);
    wcsncpy_s(c, 64, &(mididevicenams.in[i][0]), 64);
};

void /*DLLIMPORT*/ ermittle_MIDIOutDeviceNamen(TCHAR* c, int i)
{
	memset(c, 0, 64);
    wcsncpy_s(c, 64, &(mididevicenams.out[i][0]), 64);
};

/* **************************************************************************** */

int MIDIOutDevice[MAXPORTS] = { KEINDEVICE, KEINDEVICE, KEINDEVICE, KEINDEVICE };

int /*DLLIMPORT*/ ermittle_MIDIOutDevice(int n) { return MIDIOutDevice[n]; };

HMIDIOUT MIDIOutHandle[MAXPORTS] = { NULL, NULL, NULL, NULL };

BOOL MIDIOutDevice_schon_in_Gebrauch(int n)
{
    if (n < 0) return FALSE;
    if (n == MIDIOutDevice[0] || n == MIDIOutDevice[1] || 
        n == MIDIOutDevice[2] || n == MIDIOutDevice[3]) return TRUE;
    return FALSE;
}

BOOL /*DLLIMPORT*/ oeffne_MIDIOutPort(int n)
{
    std::cout << "oeffne_MIDIOutPort " << n << " ..." << std::endl;
    std::cout << "MIDIOutDevice = " << MIDIOutDevice[n] << std::endl;

    if (MIDIOutDevice[n] == KEINDEVICE) return TRUE;
    if (MIDIOutDevice[n] < 0) return FALSE;

    const TCHAR* c = ermittle_MIDIOutGeraetenamen(MIDIOutDevice[n]);
    std::wcout << c << std::endl;

    MMRESULT mmrs = midiOutOpen
        (
            &MIDIOutHandle[n], 
            MIDIOutDevice[n], 0, 0, CALLBACK_NULL
        );

    std::cout << "Zurueckgegeben mit " << mmrs << " !" << std::endl;

    if (mmrs != MMSYSERR_NOERROR)
    {
        if (mmrs == MMSYSERR_ERROR)
        {
            MESSAGE(L"MMSYSERR_ERROR");
        }
        else if (mmrs == MIDIERR_NODEVICE)
        {
            MESSAGE(L"MIDIERR_NODEVICE");
        }
        else if (mmrs == MMSYSERR_ALLOCATED)
        {
            MESSAGE(L"MMSYSERR_ALLOCATED");
        }
        else if (mmrs == MMSYSERR_BADDEVICEID)
        {
            MESSAGE(L"MMSYSERR_BADDEVICEID");
        }
        else if (mmrs == MMSYSERR_INVALPARAM)
        {
            MESSAGE(L"MMSYSERR_INVALPARAM");
        }
        else if (mmrs == MMSYSERR_NOMEM)
        {
            MESSAGE(L"Unable to open this device for MIDI Out (MMSYSERR_NOMEM)");
        }

        std::cout << "Abgebrochen mit " << mmrs << " !" << std::endl;

        MIDIOutDevice[n] = KEINDEVICE;
        ZeroMemory(mididevicenams.out[n], 64);
        return FALSE;
    }

    std::cout << "MIDIOutDevice = " << MIDIOutDevice[n] << std::endl;

    _lpmidioutcaps = (LPMIDIOUTCAPS) midioutcaps;   
    ZeroMemory(_lpmidioutcaps, 64);
    midiOutGetDevCaps(MIDIOutDevice[n], _lpmidioutcaps, sizeof(MIDIOUTCAPS));
    wcsncpy_s(mididevicenams.out[n], 64, _lpmidioutcaps->szPname, 64);
    #ifdef MIDIPORTLOG
    std::wcout << "MIDIOutDevice als '" << mididevicenams.out[n] << "' vermerkt" << std::endl;
    #endif

    return TRUE;
}

BOOL /*DLLIMPORT*/ schliesse_MIDIOutPort(int n)
{
    if (MIDIOutDevice[n] < 0) return FALSE;
    midiOutReset(MIDIOutHandle[n]);
    MMRESULT mmrs = midiOutClose(MIDIOutHandle[n]); 
    MIDIOutHandle[n] = NULL;
    
    if (mmrs) 
    {
        MIDIOutDevice[n] = KEINDEVICE;
        ZeroMemory(mididevicenams.out[n], 64);
        return FALSE;
    }
    
    return TRUE;
}

void /*DLLIMPORT*/ setze_MIDIOutDevice(int portnum, int devicenum)
{
    std::cout << "setze_MIDIOutDevice " << portnum << " auf " << devicenum << " ..." << std::endl;
   
    if (!(MIDIOutDevice_schon_in_Gebrauch(devicenum)))
	{
		schliesse_MIDIOutPort(portnum);
		MIDIOutDevice[portnum] = devicenum;
		if (!(oeffne_MIDIOutPort(portnum)))
        { 
            MESSAGE(L"Unable to open this device for MIDI Out");
        }
	}
}

BOOL MIDIOutDevice_angeschlossen(int i) { return (MIDIOutDevice[i] >= 0); }

/* **************************************************************************** */

int MIDIInDevice[MAXPORTS] = { KEINDEVICE, KEINDEVICE, KEINDEVICE, KEINDEVICE };

int /*DLLIMPORT*/ ermittle_MIDIInDevice(int n) { return MIDIInDevice[n]; };

HMIDIIN MIDIInHandle[MAXPORTS] = { NULL, NULL, NULL, NULL };   

BOOL MIDIInDevice_schon_in_Gebrauch(int n)
{
    if (n < 0) return FALSE;
    if (n == MIDIInDevice[0] || n == MIDIInDevice[1] || 
        n == MIDIInDevice[2] || n == MIDIInDevice[3]) return TRUE;
    return FALSE;
};

static MIDIHDR midiHdr;

static CRITICAL_SECTION MIDIInputHandler_Mutex;

static BOOL Loopback_wird_vermutet = FALSE;

void CALLBACK MidiInputHandler
    (
        HMIDIIN hMidiin,
        WORD wMsg,
        DWORD dwInstance,
        DWORD dwParam1,
        DWORD dwParam2
    )
{
    if (wMsg == MIM_DATA)
    {
        DWORD Empfangszeit = timeGetTime(); /// !!!!!!!!
        DWORD Zeitdifferenz = Empfangszeit - letzte_MIDIBotschaft_wann_empfangen;

        if (Zeitdifferenz > 0 && Zeitdifferenz < 10 && dwParam1 == letzte_empfangene_MIDIBotschaft)
        {
            Loopback_wird_vermutet = TRUE;
            #ifdef MIDIPORTLOG
            printf("MasterBlocker gesetzt, weil Loopback vermutet wird\n");
            #endif
            return;
        }

        if ((dwParam1 & 0xF0) != 0xF0) 
        {
            letzte_empfangene_MIDIBotschaft = dwParam1;
            letzte_MIDIBotschaft_wann_empfangen = Empfangszeit;
        }
    }       

    EnterCriticalSection(&MIDIInputHandler_Mutex);

    switch (wMsg)
    {
        case MIM_DATA:
        {
            int inport = -1;
            if (hMidiin == MIDIInHandle[0] && MIDIInDevice[0] != KEINDEVICE)
            {
               inport = 0; 
            }
            else if (hMidiin == MIDIInHandle[1] && MIDIInDevice[1] != KEINDEVICE)
            {
               inport = 1; 
            }
            else if (hMidiin == MIDIInHandle[2] && MIDIInDevice[2] != KEINDEVICE)
            {
               inport = 2; 
            }
            else if (hMidiin == MIDIInHandle[3] && MIDIInDevice[3] != KEINDEVICE)
            {
               inport = 3; 
            }
            // MESSAGE(L"Receiving MIDI-Message ...");
            MIDIBotschaft_entgegennehmen(dwParam1, inport);
        }
        break;

        case MIM_ERROR:
        // !!!!!!!!!!!!!!!!!!!!!!!!!!
        break;
    }       
    
    LeaveCriticalSection(&MIDIInputHandler_Mutex);
}

void SysexLesen_auf_Null()
{
    SysexLeseindex = 0;
}

void SysexSchreiben_auf_Null()
{
    SysexSchreibindex = 0;
}

void MIDIEingabe_auf_Null()
{
    SysexLesen_auf_Null();
    SysexSchreiben_auf_Null();
}

BOOL oeffne_MIDIInPort(UINT n)
{
    if (n > 0)
    {
        if (!(MIDIInHandle[n - 1])) return oeffne_MIDIInPort(n - 1);
    }

    if (n < MAXPORTS)
    {
        if (MIDIInDevice[n] >= 0)
        {
            MIDIEingabe_auf_Null();
            MIDIInHandle[n] = NULL;
            MMRESULT mmrs = midiInOpen(&MIDIInHandle[n], MIDIInDevice[n], (long long unsigned int) MidiInputHandler, 0, CALLBACK_FUNCTION);

            if (mmrs) 
            {
                MIDIInDevice[n] = KEINDEVICE;
                ZeroMemory(mididevicenams.in[n], 64);
                return FALSE;
            }
        
            if (n == 0)
            {
                midiHdr.lpData = (char*) &SysexPuffer[0];
                midiHdr.dwBufferLength = sizeof(SysexPuffer);
                midiHdr.dwFlags = 0;
                SysexFlag = 0;

                if (!midiInPrepareHeader(MIDIInHandle[n], &midiHdr, sizeof(MIDIHDR)))
                {
                    midiInAddBuffer(MIDIInHandle[n], &midiHdr, sizeof(MIDIHDR));
                }
            }

            midiInStart(MIDIInHandle[n]);
            _lpmidiincaps = (LPMIDIINCAPS) midiincaps;
            ZeroMemory(_lpmidiincaps, 64);
            midiInGetDevCaps(MIDIInDevice[n], _lpmidiincaps, sizeof(MIDIINCAPS));
            wcsncpy_s(mididevicenams.in[n], 64, _lpmidiincaps->szPname, 64);
        }
    }
    return TRUE;
}

BOOL schliesse_MIDIInPort(int n)
{
    if (MIDIInDevice[n] >= 0)
    {
        SysexFlag |= 0x80;      
        midiInReset(MIDIInHandle[n]);
        midiInStop(MIDIInHandle[n]);
        midiInUnprepareHeader(MIDIInHandle[n], &midiHdr, sizeof(MIDIHDR));
        SysexLesen_auf_Null();
        MMRESULT mmrs = midiInClose(MIDIInHandle[n]); 

        if (mmrs) 
        {
            MIDIInDevice[n] = KEINDEVICE;
            ZeroMemory(mididevicenams.in[n], 64);
            #ifdef MIDIPORTLOG
            std::cout << "MIDIIn-Port " << n << " erfolgreich geschlossen" << std::endl;
            #endif // MIDIPORTLOG       
            return FALSE;
        }
        
        MIDIInHandle[n] = NULL;
    }
    
    return TRUE;
}

void /*DLLIMPORT*/ setze_MIDIInDevice(int portnum, int devicenum)
{
    // MESSAGE(L"Setting MIDIInDevice ...");
    if (!(MIDIInDevice_schon_in_Gebrauch(devicenum)))
	{
        // MESSAGE(L"Closing MIDIInPort ...");
        schliesse_MIDIInPort(portnum);
		MIDIInDevice[portnum] = devicenum;
        // MESSAGE(L"Opening MIDIInPort ...");
#ifdef MIDIPORTLOG
        printf("versuche, In-Port #%d zu oeffnen\n", portnum);
#endif
        if (!(oeffne_MIDIInPort(portnum)))
        { 
            MIDIInDevice[portnum] = KEINDEVICE;
            MESSAGE(L"Unable to open this device for MIDI In");
        }
	}
};

/* **************************************************************************** */

static MIDIDeviceNums mididevicenums;

void /*DLLIMPORT*/ setze_MIDIInDeviceNum(int n, int dnum)
{
	mididevicenums.in[dnum] = n;
};

void /*DLLIMPORT*/ setze_MIDIOutDeviceNum(int n, int dnum)
{
	mididevicenums.out[dnum] = n;
};

int /*DLLIMPORT*/ ermittle_MIDIInDeviceNum(int dnum)
{
	return mididevicenums.in[dnum];
};

int /*DLLIMPORT*/ ermittle_MIDIOutDeviceNum(int dnum)
{
	return mididevicenums.out[dnum];
};

void oeffne_alle_MIDIPorts()
{
    int i;
    for (i = 0; i < MAXPORTS; i++)
    {
        #ifdef MIDIPORTLOG
        printf("versuche, In-Port #%d zu oeffnen\n", i);
        #endif

        {
            TCHAR* ci = mididevicenams.in[i];
            size_t l = wcslen(ci);
            if (l > 0 && l < 32)
            {
                int num = suche_MIDIInGeraet(ci);
                // #ifdef MIDIPORTLOG
                // std::cout << "angeforderter In-Port = " << ci << " (gefunden = " << num << ")" << std::endl;
                // #endif
                if (num >= 0)
                {
                    if (!MIDIInDevice_schon_in_Gebrauch(num)) MIDIInDevice[i] = num;
                }
            }
        }

        if (MIDIInDevice[i] != KEINDEVICE)
        {
            if (!(oeffne_MIDIInPort(i)))
            {
                MESSAGE(L"Unable to open a MIDI In device");
            }
        }

        #ifdef MIDIPORTLOG
        printf("versuche, Out-Port #%d zu oeffnen\n", i);
        #endif

        {
            TCHAR* co = mididevicenams.out[i];
            size_t l = wcslen(co);
            if (l > 0 && l < 32)
            {
                int num = suche_MIDIOutGeraet(co);
                // #ifdef MIDIPORTLOG
                // printf("angeforderter Out-Port = %s (gefunden = %d)\n", co, num);
                // #endif
                if (num >= 0)
                {
                    if (!MIDIOutDevice_schon_in_Gebrauch(num)) MIDIOutDevice[i] = num;
                }
            }
        }

        if (MIDIOutDevice[i] != KEINDEVICE)
        {
            if (!(oeffne_MIDIOutPort(i)))
            {
                MESSAGE(L"Unable to open a MIDI Out device");
            }
        }

        #ifdef MIDIPORTLOG
        printf("Out-Port #%d bearbeitet\n", i);
        #endif
    }
};

void schliesse_alle_MIDIPorts()
{
    int i;
    for (i = 0; i < MAXPORTS; i++)
    {
#ifdef MIDIPORTLOG
        printf("versuche, In-Port #%d zu schliessen\n", i);
#endif
        if (!(schliesse_MIDIInPort(i)))
        {
            MIDIInDevice[i] = KEINDEVICE;
            // MESSAGE("Unable to close a MIDI In device");
        }
#ifdef MIDIPORTLOG
        printf("versuche, Out-Port #%d zu schliessen\n", i);
#endif
        if (!(schliesse_MIDIOutPort(i)))
        {
            MIDIOutDevice[i] = KEINDEVICE;
            // MESSAGE("Unable to close a MIDI Out device");
        }
    }
};

void /*DLLIMPORT*/ installiere_Portsystem()
{
    InitializeCriticalSection(&MIDIInputHandler_Mutex);
    oeffne_alle_MIDIPorts();
}

void /*DLLIMPORT*/ deinstalliere_Portsystem()
{
    schliesse_alle_MIDIPorts();
    DeleteCriticalSection(&MIDIInputHandler_Mutex);
};










