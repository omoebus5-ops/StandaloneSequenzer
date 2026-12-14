// MIDIDaten-Generator.cpp

#include <cassert>
#include <cstdio>

#include "Generator.h"

#include "../MIDI/MIDI-Library.h"

static MIDIDATENGENERATOR* DieMIDIDaten;

static CRITICAL_SECTION MIDIDatenMutex;

void /*DLLIMPORT*/ installiere_MIDIDaten()
{
	// printf("Na denn, sagte der Eiffelturm ...\n");
	InitializeCriticalSection(&MIDIDatenMutex);
	DieMIDIDaten = new MIDIDATENGENERATOR();
	DieMIDIDaten->generiere_ale();
};

void /*DLLIMPORT*/ deinstalliere_MIDIDaten()
{
	// printf("Das war's, sagte der Eiffelturm ...\n");
	delete DieMIDIDaten;
	DeleteCriticalSection(&MIDIDatenMutex);
};

void /*DLLIMPORT*/ Ereignis_einfuegen(int Zeit, int Botschaft, int Info)
{
	ENSEMBLE* e = DieMIDIDaten->ermittle_ensemble();
	assert(e);
	e->ereignis_einfuegen(0 /* !!!!!!!! */, Zeit, Botschaft, Info);
	DieMIDIDaten->generiere_ale();

	// DieMIDIDaten->ereignis_einfuegen(Zeit, Botschaft, Info); !!!!!!!!!!!!!!!!!!!
	//printf("Ereignis_einfuegen --- Zeit = %d\n", Zeit);
	/*EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_ereignis_einfuegen(eiffel_ensemble, letzte_Spurfokusnummer, Zeit, Botschaft, Info);
	*/
}

void MIDIDaten_Test()
{
	/*
	EREIGNISEINFUEGER* e = DieMIDIDaten->einfueger_auswerfen();

	e->neue_note(122222, 1, 55, 23, 11, 500, 0);

	DieMIDIDaten->einfueger_abmelden();
	*/
	DieMIDIDaten->ausdrucken();

	std::cout << "------------- ALE original ------------------------ " << std::endl;

	DieMIDIDaten->generiere_ale();

	ALEs_ausdrucken();

	Ereignis_einfuegen(0, 0x404090, TICKBASIS);

	std::cout << "------------- ALE veraendert ------------------------ " << std::endl;

	ALEs_ausdrucken();

}

/*

#include "../../../Make/eiffel.h"

#include <wincon.h>
#include <windows.h>
#include <stdio.h>
#include <fcntl.h>
#include <io.h>
#include "assert.h"

#include "../../C-Includes/Macros.h"
#include "../../C-Includes/Typen.h"
#include "../../C-Includes/Stringfunktionen.h"
#include "MIDIDaten-Lib.h"

#undef MDLLOG

static int hConHandle;
static long lStdHandle;

int DLLIMPORT testEiffel()
{
	FILE* fp;
	hConHandle = (long)GetStdHandle(STD_OUTPUT_HANDLE);
	lStdHandle = _open_osfhandle(hConHandle, _O_TEXT);
	fp = _fdopen(lStdHandle, "w");
	*stdout = *fp;
	*stderr = *fp;
	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stderr, NULL, _IONBF, 0);
	return 6;
};

BOOL APIENTRY DllMain
(
	HINSTANCE hInst     / Library instance handle. /,
	DWORD reason        / Reason this function is being called. /,
	LPVOID reserved     / Not used. /
)
{
	switch (reason)
	{
	case DLL_PROCESS_ATTACH:
		AllocConsole();
		break;

	case DLL_PROCESS_DETACH:
		FreeConsole();
		break;

	case DLL_THREAD_ATTACH:
		break;

	case DLL_THREAD_DETACH:
		break;
	}

	Returns TRUE on success, FALSE on failure
	return TRUE;
};

void initialize_eiffel_runtime(int, char**);


int DLLIMPORT Eiffel_anmelden()
{
	printf("Na denn, sagte der Eiffelturm ...\n");
	InitializeCriticalSection(&EiffelMutex);
	/ Do here what you want to do before starting Eiffel code : /
	/ Must be called once before calling Eiffel code : /
	char c1[2];
	c1[0] = 0;
	c1[1] = 0;
	char* pc1 = &c1[0];
	//char** ppc1 = &pc1;
	initialize_eiffel_runtime(0, &pc1);
	eiffel_einrichten(eiffel_root_object);
	return -1;
};

int DLLIMPORT Eiffel_abmelden()
{
	//printf("Das war's, sagte der Eiffelturm ...\n");
	DeleteCriticalSection(&EiffelMutex);
	return -1;
};

void* DLLIMPORT Minimalarray_erzeugen()
{
	return eiffel_erzeuge_minimalarray(eiffel_root_object);
};

void* DLLIMPORT Array_fokussieren()
{
	return eiffel_array_fokussieren(eiffel_root_object);
};

void* DLLIMPORT ermittle_Fokusarray()
{
	return eiffel_ermittle_fokusarray(eiffel_root_object);
};

int DLLIMPORT Arrayfokussierung_aufheben()
{
	eiffel_arrayfokussierung_aufheben(eiffel_root_object);
	return -1;
};

/ --- Lesefunktionen --- /

int DLLIMPORT Arrayleser_Anzahl_Eintraege(void* eifobject)
{
	if (eifobject) return arrayleser_anzahl_eintraege(eifobject); else return 0;
};

void* DLLIMPORT Arrayleser_ermittle_Eintrag(void* eifobject, int i)
{
	if (eifobject) return arrayleser_ermittle_eintrag(eifobject, i); else return NULL;
};

int DLLIMPORT Midiereignis_ermittle_Zeit(void* eifobject)
{
	return midiereignis_ermittle_zeit(eifobject);
};

int DLLIMPORT Midiereignis_ermittle_Botschaft(void* eifobject)
{
	return midiereignis_ermittle_botschaft(eifobject);
};

int DLLIMPORT Midiereignis_ermittle_Info(void* eifobject)
{
	return midiereignis_ermittle_info(eifobject);
};

int DLLIMPORT Midiereignis_ermittle_Laenge(void* eifobject)
{
	return midiereignis_ermittle_laenge(eifobject);
};

int Spuranzahl()
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_ermittle_spuranzahl(eiffel_ensemble);
};

int DLLIMPORT ermittle_Spuranzahl()
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_ermittle_spuranzahl(eiffel_ensemble);
};

DLLIMPORT int ermittle_aktuelle_Spur()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_ermittle_aktuelle_spur(eiffel_ensemble);
};

DLLIMPORT int ermittle_Spurlaenge(int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_spurlaenge_ermitteln(eiffel_ensemble, n);
};

int DLLIMPORT ermittle_maximale_Spurlaenge()
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_maximale_spurlaenge_ermitteln(eiffel_ensemble);
};

DLLIMPORT void* exportiere_Spur(int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return (void*) eiffel_exportiere_spur(eiffel_ensemble, n);
};

DLLIMPORT void* exportiere_aktuelle_Spur()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return (void*) eiffel_exportiere_aktuelle_spur(eiffel_ensemble);
};

const char* Spurnamen(int i)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	if (i >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return "---";
	EIF_OBJ eiffel_spur = eiffel_ermittle_spur(eiffel_ensemble, i);
	EIF_OBJ eiffel_string = eiffel_ermittle_spurnamen(eiffel_spur);
	LeaveCriticalSection(&EiffelMutex);
	return string_to_external(eiffel_string);
};

void DLLIMPORT setze_Spurnamen(int n, char* c)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_setze_spurnamen(eiffel_ensemble, n, c);
};

const char* DLLIMPORT ermittle_Spurnamen(int i)
{
	return Spurnamen(i);
};

char DLLIMPORT enthaelt_Spur_Audio(int i)
{
	assert(i >= 0);
	return eiffel_enthaelt_spur_audio(eiffel_root_object, i);
};

int DLLIMPORT ermittle_Outport(int nSpur)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	if (nSpur >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return 0;
	return eiffel_ermittle_outport(eiffel_ensemble, nSpur);
};
int DLLIMPORT ermittle_Inport(int nSpur)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	if (nSpur >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return 0;
	return eiffel_ermittle_inport(eiffel_ensemble, nSpur);
};
void DLLIMPORT setze_Outport(int nSpur, int p)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	return eiffel_setze_outport(eiffel_ensemble, nSpur, p);
};
void DLLIMPORT setze_Inport(int nSpur, int p)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	return eiffel_setze_inport(eiffel_ensemble, nSpur, p);
};

int DLLIMPORT ermittle_Outkanal(int nSpur)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	if (nSpur >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return -1;
	return eiffel_ermittle_outkanal(eiffel_ensemble, nSpur);
};
int DLLIMPORT ermittle_Inkanal(int nSpur)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	if (nSpur >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return -1;
	return eiffel_ermittle_inkanal(eiffel_ensemble, nSpur);
};
void DLLIMPORT setze_Outkanal(int nSpur, int k)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	return eiffel_setze_outkanal(eiffel_ensemble, nSpur, k);
};
void DLLIMPORT setze_Inkanal(int nSpur, int k)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	return eiffel_setze_inkanal(eiffel_ensemble, nSpur, k);
};

static int letzte_Spurfokusnummer = 0;

void DLLIMPORT Spur_fokussieren(int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	n = maxmin(0, eiffel_ermittle_spuranzahl(eiffel_ensemble) - 1, n);
	letzte_Spurfokusnummer = n;
	eiffel_spur_fokussieren(eiffel_root_object, n);
};

int Fokusspurnummer()
{
	return letzte_Spurfokusnummer;
};

int DLLIMPORT ermittle_letzte_Spurfokusnummer()
{
	assert(letzte_Spurfokusnummer >= 0);
	return letzte_Spurfokusnummer;
};

void* Fokuspart()
{
	return (void*)eiffel_ermittle_fokuspart(eiffel_root_object);
};

void* DLLIMPORT ermittle_Fokuspart()
{
	return (void*)eiffel_ermittle_fokuspart(eiffel_root_object);
};

void* DLLIMPORT Part_fokussieren(int Tick)
{
	eiffel_part_fokussieren(eiffel_root_object, Tick);
	return (void*)eiffel_ermittle_fokuspart(eiffel_root_object);
};

int DLLIMPORT Partfokussierung_aufheben()
{
	return eiffel_partfokussierung_aufheben(eiffel_root_object);
};

int DLLIMPORT vorigen_Part_fokussieren(int mit_Spiegeln)
{
	return eiffel_vorigen_part_fokussieren(eiffel_root_object, mit_Spiegeln);
};

int DLLIMPORT naechsten_Part_fokussieren(int mit_Spiegeln)
{
	return eiffel_naechsten_part_fokussieren(eiffel_root_object, mit_Spiegeln);
};

void* DLLIMPORT suche_Part_1(int Tick, int Spur)
{
	return eiffel_suche_part_1(eiffel_root_object, Tick, Spur);
};

void* DLLIMPORT suche_Part_2(int Starttick, int Stopptick, int Spur)
{
	return eiffel_suche_part_2(eiffel_root_object, Starttick, Stopptick, Spur);
};

/*
DLLIMPORT int ermittle_Partanzahl(void* v)
{
	if (!v) return 0;
	EIF_OBJ eiffel_spur = (EIF_OBJ) v;
	assert(eiffel_spur);
	return eiffel_ermittle_partanzahl(eiffel_spur);
};

Parthandler DerParthandler;

void* erster_Part(int Spur)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	if (Spur >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return NULL;
	EIF_OBJ eiffel_spur = eiffel_ermittle_spur(eiffel_ensemble, Spur);
	EIF_OBJ eiffel_part = eiffel_suche_ersten_part(eiffel_spur);
	return (void*)eiffel_part;
};

void* naechster_Part(void* p, int Spur)
{
	assert(p);
	EIF_OBJ mp = (EIF_OBJ)p;
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	if (Spur >= eiffel_ermittle_spuranzahl(eiffel_ensemble)) return NULL;
	EIF_OBJ eiffel_spur = eiffel_ermittle_spur(eiffel_ensemble, Spur);
	EIF_OBJ eiffel_part = eiffel_suche_naechsten_part(eiffel_spur, mp);
	return (pEiffelPart)eiffel_part;
};

void Partgrenzen(void* v, int* lpStart, int* lpStopp)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		*lpStart = eiffel_ermittle_start(mp);
		*lpStopp = eiffel_ermittle_stopp(mp);
	}
};

int DLLIMPORT in_Partgrenzen(void* v, int tick)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		int Start = eiffel_ermittle_start(mp);
		if (tick < Start) return -2;
		int Stopp = eiffel_ermittle_stopp(mp);
		if (tick >= Stopp) return -1;
	}
	return 0;
};

const char* ermittle_Partnamen(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		return string_to_external(eiffel_ermittle_partnamen(mp));
	}
	return "--";
};

const char* DLLIMPORT ermittle_Partnamen_direkt(void* v)
{
	return ermittle_Partnamen(v);
};

void DLLIMPORT setze_Partnamen(void* v, char* c)
{
	if (c)
	{
		if (strlen(c))
		{
			EnterCriticalSection(&EiffelMutex);
			entferne_Pfad_und_Extension(c);
			EIF_OBJ p = (EIF_OBJ)v;
			eiffel_setze_partnamen(p, c);
			LeaveCriticalSection(&EiffelMutex);
		}
	}
};

void DLLIMPORT setze_Audiolink(void* v, int clip)
{
	//printf("setze Part '%s' auf Link %d\n", ermittle_Partnamen(v), clip);
	EIF_OBJ ap = (EIF_OBJ)v;
	if (clip >= 0 && ap) eiffel_setze_audiolink(ap, clip);
};

int ermittle_Audiolink(void* v)
{
	EIF_OBJ ap = (EIF_OBJ)v;
	if (ap)	return eiffel_ermittle_audiolink(ap);
	return -1;
};

int DLLIMPORT ermittle_Audiolink_des_Parts(void* v)
{
	EIF_OBJ ap = (EIF_OBJ)v;
	if (ap)	return eiffel_ermittle_audiolink(ap);
	return -1;
};

int DLLIMPORT besitzt_Part_einen_Audiolink(void* v)
{
	EIF_OBJ ap = (EIF_OBJ)v;
	if (ap)	return eiffel_ermittle_audiolink(ap) < 0 ? 0 : -1;
	return FALSE;
};

int DLLIMPORT ermittle_PPP(void* v, int n)
{
	return eiffel_ermittle_ppp(v, n);
};

void DLLIMPORT setze_PPP(void* v, int n, int w)
{
	return eiffel_setze_ppp(v, n, w);
};

void DLLIMPORT PPPs_einfrieren(void* v)
{
	return eiffel_ppps_einfrieren(v);
};

int DLLIMPORT ermittle_SPP(int s, int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	return eiffel_parameter_ermitteln(eiffel_ensemble, s, n);
};

void DLLIMPORT setze_SPP(int s, int n, int w)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	return eiffel_parameter_aendern(eiffel_ensemble, s, w, n);
};

char ist_Part_selektiert(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)	return eiffel_part_ist_selektiert(mp);
	return FALSE;
};

char ist_Part_fokussiert(void* v)
{
	return (v == (void*)eiffel_ermittle_fokuspart(eiffel_root_object));
};

char ist_Part_ein_Spiegel(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)	return eiffel_ist_ein_spiegel(mp);
	return FALSE;
};

void DLLIMPORT ermittle_Partgrenzen(void* v, int* lpStart, int* lpStopp)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		*lpStart = eiffel_ermittle_start(mp);
		*lpStopp = eiffel_ermittle_stopp(mp);
	}
	LeaveCriticalSection(&EiffelMutex);
};

int DLLIMPORT ermittle_Partstart(void* v)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp) return eiffel_ermittle_partstart(eiffel_ensemble, mp);
	return 0;
};

double ermittle_Partstart_in_Msec(void* v)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp) return eiffel_ermittle_partstart_in_msec(eiffel_ensemble, mp);
	return 0.0;
};

double ermittle_Partstopp_in_Msec(void* v)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp) return eiffel_ermittle_partstopp_in_msec(eiffel_ensemble, mp);
	return 0.0;
};

extern char* ermittle_ALENamen(int);

Parthandler* DLLIMPORT ermittle_Parthandler()
{
	DerParthandler.erster_Part = erster_Part;
	DerParthandler.naechster_Part = naechster_Part;
	DerParthandler.Partgrenzen = Partgrenzen;
	DerParthandler.ermittle_Partnamen = ermittle_Partnamen;
	DerParthandler.ermittle_Audiolink = ermittle_Audiolink;
	DerParthandler.ist_Part_selektiert = ist_Part_selektiert;
	DerParthandler.ist_Part_fokussiert = ist_Part_fokussiert;
	DerParthandler.ist_Part_ein_Spiegel = ist_Part_ein_Spiegel;
	DerParthandler.Spuranzahl = Spuranzahl;
	DerParthandler.Spurnamen = Spurnamen;
	DerParthandler.ALENamen = ermittle_ALENamen;
	DerParthandler.Fokusspurnummer = Fokusspurnummer;
	DerParthandler.ermittle_Partstart_in_Msec = ermittle_Partstart_in_Msec;
	DerParthandler.ermittle_Partstopp_in_Msec = ermittle_Partstopp_in_Msec;
	DerParthandler.Fokuspart = Fokuspart;
	return &DerParthandler;
};

void DLLIMPORT ermittle_Partgrenzen_in_Audioframes(void* v, long long* Framestart, long long* Framestopp, int Samplerate)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		double Partstart = ermittle_Partstart_in_Msec(mp);
		double Partstopp = ermittle_Partstopp_in_Msec(mp);
		//double Partdauer = Partstopp - Partstart;
		*Framestart = (long long)Partstart * ((float)Samplerate / 1000.0f);
		*Framestopp = (long long)Partstopp * ((float)Samplerate / 1000.0f);
	}
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Tasten_duplizieren(void* v, int zeitdiff, int tastendiff, int modus)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	eiffel_selektierte_tasten_duplizieren(mp, zeitdiff, tastendiff, modus);
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Tasten_veraendern(void* v, int laengendiff, int velodiff)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	eiffel_selektierte_tasten_veraendern(mp, laengendiff, velodiff);
	LeaveCriticalSection(&EiffelMutex);
};

/*
DLLIMPORT double ermittle_Partdauer_in_Msec(void* v)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ mp = (EIF_OBJ) v;
	if (mp) return eiffel_ermittle_partdauer_in_msec(eiffel_ensemble, mp);
	return 0.0;
};

DLLIMPORT int ermittle_Anzahl_Eintraege(void* v)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	assert(mp);
	return eiffel_ermittle_anzahl_eintraege(mp);
}

DLLIMPORT void* erster_Eintrag(void* v)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	assert(mp);
	EIF_OBJ eiffel_midieintrag = eiffel_suche_ersten_eintrag(mp);
	return (void*) eiffel_midieintrag;
}

DLLIMPORT void* naechster_Eintrag(void* v1, void* v2)
{
	EIF_OBJ mp = (EIF_OBJ) v1;
	EIF_OBJ me = (EIF_OBJ) v2;
	assert(mp);
	EIF_OBJ eiffel_midieintrag = eiffel_suche_naechsten_eintrag(mp, me);
	return (void*) eiffel_midieintrag;
}

DLLIMPORT short ermittle_Status(void* v)
{
	EIF_OBJ me = (EIF_OBJ) v;
	if (me) return eiffel_ermittle_status(me); else return -1;
}

Ensemblehandler DerEnsemblehandler;

/ --- Undo / Redo ---- /

void Undostufe_anlegen(char* opname)
{
	eiffel_undo_stufe_anlegen(eiffel_root_object, opname);
};

void Undo_ausfuehren()
{
	eiffel_undo_ausfuehren(eiffel_root_object);
	letzte_Spurfokusnummer = 0;
};

void Redo_ausfuehren()
{
	eiffel_redo_ausfuehren(eiffel_root_object);
};

const char* ermittle_letzten_Undonamen()
{
	EIF_OBJ eiffel_string = eiffel_ermittle_letzten_undo_namen(eiffel_root_object);
	return string_to_external(eiffel_string);
};

const char* ermittle_letzten_Redonamen()
{
	EIF_OBJ eiffel_string = eiffel_ermittle_letzten_redo_namen(eiffel_root_object);
	return string_to_external(eiffel_string);
};

Ensemblehandler* DLLIMPORT ermittle_Ensemblehandler()
{
	DerEnsemblehandler.ermittle_letzten_Undonamen = ermittle_letzten_Undonamen;
	DerEnsemblehandler.ermittle_letzten_Redonamen = ermittle_letzten_Redonamen;
	DerEnsemblehandler.Undostufe_anlegen = Undostufe_anlegen;
	DerEnsemblehandler.Undo_ausfuehren = Undo_ausfuehren;
	return &DerEnsemblehandler;
};

/ **************************************************************************** /

void DLLIMPORT alle_Ereignisse_selektieren(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	assert(mp);
	eiffel_alle_ereignisse_selektieren(mp);
};

void DLLIMPORT alle_Ereignisse_deselektieren(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	assert(mp);
	eiffel_alle_ereignisse_deselektieren(mp);
};

char DLLIMPORT Ereignis_umschalten(int spur, int tick, int botschaft)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_ereignis_umschalten(eiffel_ensemble, spur, tick, botschaft);
};

/ --- Nicht-destruktive Operationen ---- /

void* DLLIMPORT neuer_Part(int Spur, int Zeit)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_spur = eiffel_ermittle_spur(eiffel_ensemble, Spur);
	assert(eiffel_spur);
	return eiffel_neuer_part(eiffel_spur, eiffel_ensemble, Zeit, Zeit + TICKBASIS/, FALSE/);
};

char DLLIMPORT suche_nach_Taste_auf_Fokusspur(int Tick, int Ton)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, letzte_Spurfokusnummer);
	if (!eiffel_midispur) return FALSE;
	return eiffel_taste_existiert(eiffel_midispur, Tick, Ton);
};

DLLIMPORT char Taste_qua_Dauer_selektieren(int Spur, int Tick, int Ton)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, Spur);
	if (!eiffel_midispur) return FALSE;
	return eiffel_aktive_taste_selektieren(eiffel_midispur, Tick, Ton);
};

DLLIMPORT char Taste_qua_Starttick_selektieren(int Spur, int Tick, int Ton, char Kanal)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, Spur);
	if (!eiffel_midispur) return FALSE;
	return eiffel_taste_qua_starttick_selektieren(eiffel_midispur, Tick, Ton, Kanal);
};

int DLLIMPORT Note_selektieren(int Tick, int Ton)
{
	return eiffel_note_selektieren(eiffel_root_object, Tick, Ton);
};

DLLIMPORT char aktive_Taste_umschalten(int Spur, int Tick, int Ton)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, Spur);
	if (!eiffel_midispur) return FALSE;
	return eiffel_aktive_taste_umschalten(eiffel_midispur, Tick, Ton);
};

void Tastenquadrat_selektieren(int starttick, int stopptick, int startwert, int stoppwert)
{
	eiffel_tastenquadrat_selektieren(eiffel_root_object, starttick, stopptick, startwert, stoppwert);
}

typedef void (*Quadselektor) (int, int, int, int);

Quadselektor DLLIMPORT ermittle_Quadselektor()
{
	return Tastenquadrat_selektieren;
};

int DLLIMPORT Starttick_letzte_selektierte_Taste()
{
	return eiffel_starttick_letzte_selektierte_taste(eiffel_root_object);
};

int DLLIMPORT Stopptick_letzte_selektierte_Taste()
{
	return eiffel_stopptick_letzte_selektierte_taste(eiffel_root_object);
};

DLLIMPORT void Noten_deselektieren(int Spur)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, Spur);
	if (!eiffel_midispur) return;
	eiffel_noten_deselektieren(eiffel_midispur);
}

void DLLIMPORT Part_selektieren(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)	eiffel_part_selektieren(mp);
}

void DLLIMPORT alle_Parts_deselektieren()
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_parts_deselektieren(eiffel_ensemble);
};
/*
DLLIMPORT void Part_umschalten(void* v)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	if (mp)	eiffel_part_umschalten(mp);
}

void* DLLIMPORT neue_Midispur_anhaengen()
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	void* ns = (void*)eiffel_neue_midispur_anhaengen(eiffel_ensemble);
	LeaveCriticalSection(&EiffelMutex);
	return ns;
};

void* DLLIMPORT neue_Audiospur_anhaengen(int Partstart, int Clipnum, int Dummy)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	void* aus = (void*)eiffel_neue_audiospur_anhaengen(eiffel_ensemble, Partstart, Clipnum);
	LeaveCriticalSection(&EiffelMutex);
	return aus;
};

void DLLIMPORT Spur_verdoppeln(int n)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_spur_verdoppeln(eiffel_ensemble, n);
	LeaveCriticalSection(&EiffelMutex);
}

void DLLIMPORT Spur_loeschen(int n)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_spur_loeschen(eiffel_ensemble, n);
	LeaveCriticalSection(&EiffelMutex);
}

DLLIMPORT void vertausche_Spuren(int n1, int n2)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_vertausche_spuren(eiffel_ensemble, n1, n2);
}

int DLLIMPORT Quantenarbeit(int typ, int quantum, int bereich, int attraktion, int swing)
{
	EnterCriticalSection(&EiffelMutex);
	int erg = eiffel_quantenarbeit(eiffel_root_object, typ, quantum, bereich * 0.001f, attraktion * 0.001f, swing * 0.001f);
	LeaveCriticalSection(&EiffelMutex);
	return erg;
};

int DLLIMPORT Quantisierung(int tick, int quantum)
{
	if (quantum <= 1) return tick;
	EnterCriticalSection(&EiffelMutex);
	int erg = eiffel_quantisiere(eiffel_root_object, tick, quantum);
	LeaveCriticalSection(&EiffelMutex);
	return erg;
};

int Einfuegelaengenticks_ermitteln()
{
	return maxmin(10, 0x7FFF, 20);
};

DLLIMPORT void KeyOffs_quantisieren(int quantum, float bereich, float attraktion)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_key_offs_quantisieren(eiffel_ensemble, quantum, bereich, attraktion);
};

DLLIMPORT void Laengen_fixieren(int quantum)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_laengen_fixieren(eiffel_ensemble, quantum);
};

DLLIMPORT void Laengenlegato()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_laengen_legato(eiffel_ensemble);
};

void DLLIMPORT Quantisierung_einfrieren(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	assert(mp);
	eiffel_quantisierung_einfrieren(mp);
};

void DLLIMPORT Quantisierung_loeschen(void* v)
{
	EIF_OBJ mp = (EIF_OBJ)v;
	assert(mp);
	eiffel_quantisierung_loeschen(mp);
};

void Parameter_lokal_einfrieren()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_lokaler_parameterfrost(eiffel_ensemble);
};

void Parameter_global_einfrieren()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_globaler_parameterfrost(eiffel_ensemble);
};

/ --- Destruktive Operationen ---- /

void DLLIMPORT eventuellen_Spiegelpart_realisieren(int spur, int zeit)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_spiegelpart_realisieren(eiffel_ensemble, spur, zeit);
	eiffel_part_fokussieren(eiffel_root_object, zeit);
};

void DLLIMPORT Textereignis_einfuegen(int Zeit, DWORD Botschaft, char* Text)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_textereignis_einfuegen(eiffel_ensemble, letzte_Spurfokusnummer, Zeit, Botschaft, Text);
};

void Ereignis_loeschen(int zeit, int botschaft)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);ereignis_einfuegen
	eiffel_ereignis_auf_starttick_loeschen(eiffel_ensemble, zeit, botschaft);
}

int DLLIMPORT Taste_suchen_und_teilen(int Spur, int Zeit, int ton, int quantwert)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_taste_suchen_und_teilen(eiffel_ensemble, Spur, Zeit, ton, quantwert);
};

int DLLIMPORT Taste_suchen_und_anbinden(int Spur, int Zeit, int Ton, int Bereich)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_taste_suchen_und_anbinden(eiffel_ensemble, Spur, Zeit, Ton, Bereich);
};

DLLIMPORT char Taste_qua_Dauer_loeschen(int spur, int zeit, int taste)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_taste_qua_dauer_loeschen(eiffel_ensemble, spur, zeit, taste);
};

DLLIMPORT char Taste_qua_Starttick_loeschen(int spur, int zeit, int taste)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	return eiffel_taste_qua_starttick_loeschen(eiffel_ensemble, spur, zeit, taste);
};

/ ------- /

int die_Tickbasis_ermitteln() { return TICKBASIS; };

/ ------- /

Tastaturhandler* DerTastaturhandler = NULL;

int DLLIMPORT setze_Tastaturhandler(Tastaturhandler* m)
{
	DerTastaturhandler = m;
	return -1;
};

int einzelne_Taste_um_x_Stufen_erhoehen(int Taste, int nStufen, DWORD* saencode, float* stimmung)
{
	return DerTastaturhandler->Taste_um_x_Stufen_erhoehen(Taste, nStufen, saencode, stimmung);
};

int einzelne_Taste_um_x_Stufen_erniedrigen(int Taste, int nStufen, DWORD* saencode, float* stimmung)
{
	return DerTastaturhandler->Taste_um_x_Stufen_erniedrigen(Taste, nStufen, saencode, stimmung);
};

void einzelne_Taste_zu_Note_umdeuten(int t, int* nt, DWORD* saencode, float* stimmung)
{
	DerTastaturhandler->Taste_zu_Note_umdeuten(t, nt, saencode, stimmung);
};

int eine_Note_diatonisch_erhoehen(int t, float* stimmung)
{
	return DerTastaturhandler->Note_diatonisch_erhoehen(t, stimmung);
};

int eine_Note_diatonisch_erniedrigen(int t, float* stimmung)
{
	return DerTastaturhandler->Note_diatonisch_erniedrigen(t, stimmung);
};

int eine_Note_chromatisch_erhoehen(int t, float* stimmung)
{
	return DerTastaturhandler->Note_chromatisch_erhoehen(t, stimmung);
};

int eine_Note_chromatisch_erniedrigen(int t, float* stimmung)
{
	return DerTastaturhandler->Note_chromatisch_erniedrigen(t, stimmung);
};

int ermittle_Tastennummer_fuer_Note(int t)
{
	return DerTastaturhandler->Tastennummer_fuer_Note(t);
};

int ermittle_Stufennummer_fuer_Note(int t)
{
	return DerTastaturhandler->Stufennummer_fuer_Note(t);
};

int ermittle_Alterationsnummer_fuer_Note(int t)
{
	return DerTastaturhandler->Alterationsnummer_fuer_Note(t);
};

void DLLIMPORT selektierte_Noten_diatonisch_erhoehen(void* v)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		eiffel_noten_diatonisch_erhoehen(mp);
	}
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Noten_diatonisch_erniedrigen(void* v)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		eiffel_noten_diatonisch_erniedrigen(mp);
	}
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Noten_chromatisch_erhoehen(void* v)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		eiffel_noten_chromatisch_erhoehen(mp);
	}
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Noten_chromatisch_erniedrigen(void* v)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		eiffel_noten_chromatisch_erniedrigen(mp);
	}
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Tasten_stufenversetzt_verschieben(void* v, int zeitdiff, int stufendiff, int oktdiff)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		eiffel_tasten_versetzt_verschieben(mp, zeitdiff, stufendiff, oktdiff);

	}
	LeaveCriticalSection(&EiffelMutex);
};

void DLLIMPORT selektierte_Tasten_stufenversetzt_duplizieren(void* v, int zeitdiff, int stufendiff, int oktdiff)
{
	EnterCriticalSection(&EiffelMutex);
	EIF_OBJ mp = (EIF_OBJ)v;
	if (mp)
	{
		eiffel_tasten_versetzt_duplizieren(mp, zeitdiff, stufendiff, oktdiff);

	}
	LeaveCriticalSection(&EiffelMutex);
};

/ ---------------------------------------------------------------------------- /

void DLLIMPORT Note_aktualisieren(int zeit, DWORD alte_botschaft, DWORD neue_botschaft, DWORD neue_info)
{
	int neuer_kanal = neue_botschaft & 0x0F;
	int neue_taste = (neue_botschaft >> 8) & 0x7F;
	int neue_velo = (neue_botschaft >> 16) & 0x7F;
	int neue_laenge = neue_info & 0x7FFF;
	int neue_flags = (neue_info >> 16) & 0x7FFF;
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_spur = eiffel_ermittle_midispur(eiffel_ensemble, letzte_Spurfokusnummer);
	if (!eiffel_spur) return;
	eiffel_note_aktualisieren(eiffel_spur, zeit, alte_botschaft, neue_taste, neuer_kanal, neue_velo, neue_laenge, neue_flags);
};

void DLLIMPORT Notenflags_aktualisieren(int zeit, DWORD alte_botschaft, int neue_flags)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_ermittle_midispur(eiffel_ensemble, letzte_Spurfokusnummer);
	if (!eiffel_midispur) return;
	eiffel_notenflags_aktualisieren(eiffel_midispur, zeit, alte_botschaft, neue_flags);
};

void Selektierte_neu_beflaggen(int neue_flags)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_spur = eiffel_exportiere_spur(eiffel_ensemble, ermittle_aktuelle_Spur());
	if (!eiffel_spur) return;
	eiffel_neu_beflaggen(eiffel_spur, neue_flags);
};

void Selektierte_umdeuten()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_spur = eiffel_exportiere_spur(eiffel_ensemble, ermittle_aktuelle_Spur());
	if (!eiffel_spur) return;
	eiffel_umdeuten(eiffel_spur);
};

int DLLIMPORT Arrangierarbeit(int Tick, int Spur, int Aktion)
{
	EnterCriticalSection(&EiffelMutex);
	int erg = eiffel_arrangierarbeit(eiffel_root_object, Tick, Spur, Aktion);
	LeaveCriticalSection(&EiffelMutex);
	return erg;
};

int DLLIMPORT Notenarbeit(int Tick, int Ton, int Laenge, int Stimmung, int Aktion)
{
	EnterCriticalSection(&EiffelMutex);
	int erg = eiffel_notenarbeit(eiffel_root_object, Tick, Ton, Laenge, Stimmung, Aktion);
	LeaveCriticalSection(&EiffelMutex);
	return erg;
};

int DLLIMPORT Ereignisarbeit(int Tick, int Botschaft, int Info, int Stimmung, int Aktion)
{
	EnterCriticalSection(&EiffelMutex);
	int erg = eiffel_ereignisarbeit(eiffel_root_object, Tick, Botschaft, Info, Stimmung, Aktion);
	LeaveCriticalSection(&EiffelMutex);
	return erg;
};

/ ---------------------------------------------------------------------------- /

DLLIMPORT void Tempolinie(int spur, int starttick, int stopptick, int schritt, int startwert, int stoppwert)
{
	if (spur != 0) return;
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	float w1 = 10.0f + 350.f * (startwert / 127.0f);
	float w2 = 10.0f + 350.f * (stoppwert / 127.0f);
	eiffel_tempolinie(eiffel_ensemble, starttick, stopptick, schritt, w1, w2);
}

DLLIMPORT void Pitchbendlinie(int spur, int starttick, int stopptick, int schritt, int startwert, int stoppwert)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_pitchbendlinie(eiffel_ensemble, spur, starttick, stopptick, schritt, startwert, stoppwert);
}

DLLIMPORT void Chanpresslinie(int spur, int starttick, int stopptick, int schritt, int startwert, int stoppwert)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_chanpresslinie(eiffel_ensemble, spur, starttick, stopptick, schritt, startwert, stoppwert);
}

void DLLIMPORT Ereigniszeichnung(int typ, int tickschritt, int starttick, int stopptick, int startwert, int stoppwert)
{
	void* v = eiffel_ermittle_fokuspart(eiffel_root_object);
	if (!ist_Part_ein_Spiegel(v) && ermittle_Audiolink(v) < 0) eiffel_controllerlinie(v, typ, tickschritt, starttick, stopptick, startwert, stoppwert);
};

void DLLIMPORT selektierte_Ereignisse_entfernen()
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_selektierte_ereignisse_entfernen(eiffel_ensemble, letzte_Spurfokusnummer);
};

DLLIMPORT void Tempoloeschung(int spur, int starttick, int stopptick)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_tempoloeschung(eiffel_ensemble, spur, starttick, stopptick);
}

DLLIMPORT void Pitchbendloeschung(int spur, int starttick, int stopptick)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_pitchbendloeschung(eiffel_ensemble, spur, starttick, stopptick);
}

DLLIMPORT void Chanpressloeschung(int spur, int starttick, int stopptick)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_chanpressloeschung(eiffel_ensemble, spur, starttick, stopptick);
}

DLLIMPORT void Controllerloeschung(int typ, int spur, int starttick, int stopptick)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_controllerloeschung(eiffel_ensemble, spur, starttick, stopptick, typ);
};

DLLIMPORT void selektierte_Noten_entfernen()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_selektierte_noten_entfernen(eiffel_ensemble);
};

DLLIMPORT void selektierte_Controller_entfernen()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_selektierte_controller_entfernen(eiffel_ensemble);
};

DLLIMPORT void selektierte_Ereignisse_transformieren(int start, int stopp, void* ptr)
{
	if (start >= stopp) return;
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_spur = eiffel_exportiere_spur(eiffel_ensemble, ermittle_aktuelle_Spur());
	if (!eiffel_spur) return;
	eiffel_transformieren(eiffel_spur, start, stopp, ptr);
};

/ --- Parts ---- /

void DLLIMPORT neue_Partlaenge(int Spur, int Zeit, int Neuer_Stopp)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_part_neudimensionieren(eiffel_ensemble, Spur, Zeit, Neuer_Stopp);
};

void DLLIMPORT Part_wiederholen(int s, int z, int ne, int q)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_part_wiederholen(eiffel_ensemble, s, z, ne, q);
};

void DLLIMPORT Parts_verschieben(int Zeitdifferenz, int Spurdifferenz)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	eiffel_parts_verschieben(eiffel_ensemble, Zeitdifferenz, Spurdifferenz);
};

void DLLIMPORT Parts_duplizieren(int Zeitdifferenz, int Spurdifferenz)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	eiffel_parts_duplizieren(eiffel_ensemble, Zeitdifferenz, Spurdifferenz);
};

void DLLIMPORT selektierte_Parts_entfernen()
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_selektierte_parts_entfernen(eiffel_ensemble);
};
*/
/* **************************************************************************** */
/*
void /DLLIMPORT/ externes_MIDIArray_einfuegen(MIDIBotschaftMitZeitangabe* Array, int Arraylaenge, int Spurnummer)
{
	ENSEMBLE* ensemble = DieMIDIDaten.ermittle_ensemble();
	ensemble->externes_array_einfuegen(Array, Arraylaenge, Spurnummer);
};
*/
/* **************************************************************************** */
/*
void global_zerschneiden(int Zeit)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_global_zerschneiden(eiffel_ensemble, Zeit);
};

void global_wegschieben(int Start, int Stopp)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_global_wegschieben(eiffel_ensemble, Start, Stopp);
};

void global_verschieben(int Start, int Stopp, int Ziel)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_global_verschieben(eiffel_ensemble, Start, Stopp, Ziel);
};

void global_kopieren(int Start, int Stopp, int Ziel)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_global_kopieren(eiffel_ensemble, Start, Stopp, Ziel);
};

void global_loeschen(int Start, int Stopp)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_global_loeschen(eiffel_ensemble, Start, Stopp);
};

void DLLIMPORT lokal_zerschneiden(int Spur, int Zeit)
{
	EnterCriticalSection(&EiffelMutex);
	int Tick = eiffel_partfokussierung_aufheben(eiffel_root_object);
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	eiffel_lokal_zerschneiden(eiffel_ensemble, Spur, Zeit);
	eiffel_part_fokussieren(eiffel_root_object, maximum(0, Tick - 1));
	LeaveCriticalSection(&EiffelMutex);
};

void auf_Hauptspur_zusammenmischen()
{
	eiffel_mixdown(eiffel_root_object);
};

DLLIMPORT void Hauptspur_entmischen()
{
	eiffel_remix(eiffel_root_object);
};

/ **************************************************************************** /

void vorigen_Takt_strecken(int Zeit)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_vorigen_takt_strecken(eiffel_ensemble, Zeit);
};

void DLLIMPORT vorigen_Schlag_strecken(int Zeit)
{
	eiffel_vorigen_schlag_strecken(eiffel_root_object, Zeit);
};

void naechsten_Takt_strecken(int Zeit)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_naechsten_takt_strecken(eiffel_ensemble, Zeit);
};

void DLLIMPORT naechsten_Schlag_strecken(int Zeit)
{
	eiffel_naechsten_schlag_strecken(eiffel_root_object, Zeit);
};

void Antiueberlappung()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_antiueberlappung(eiffel_ensemble);
};

void Antidoppler()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_antidoppler(eiffel_ensemble);
};

/ --- Links ---- /

DLLIMPORT void setze_Audiolink(void* v, int n)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	if (mp) eiffel_setze_audiolink(mp, n);
};

DLLIMPORT void loesche_Audiolink_global(int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	eiffel_loesche_audiolink_global(eiffel_ensemble, n);
};

DLLIMPORT void* loesche_Audiolink(void* v)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	if (mp)
	{
		void* v = (void*) eiffel_ermittle_audiolink(mp);
		eiffel_loesche_audiolink(mp);
		return v;
	}
	return NULL;
};

void DLLIMPORT tausche_Audiolinks(int a, int n)
{
	/* 	EnterCriticalSection(&EiffelMutex);
		EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
		eiffel_tausche_audiolinks(eiffel_ensemble, a, n);
		eiffel_generiere_ale(eiffel_root_object);
		assert(ermittle_ALEZeiger(0));
		LeaveCriticalSection(&EiffelMutex); */ /*
};
/*
DLLIMPORT char Audiolink_auf_Spur(int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	return eiffel_audiolink_auf_spur(eiffel_ensemble, n);
};

DLLIMPORT char Audiolink_vorhanden(int n)
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	return eiffel_audiolink_vorhanden(eiffel_ensemble, n);
};

DLLIMPORT void setze_Midigenlink(void* v, int midigennum)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	if (mp) eiffel_setze_midigenlink(mp, midigennum);
};

DLLIMPORT int ermittle_Midigenlink(void* v)
{
	EIF_OBJ mp = (EIF_OBJ) v;
	if (mp) return eiffel_ermittle_midigenlink(mp);
	return -1;
};

// void* ermittle_neuen_Zeiger_auf_Audioclip(void*); // in AudioRAM.cpp
// int neuen_audiolink_ermitteln(int v)
// {
	// void* vv = ermittle_neuen_Zeiger_auf_Audioclip((void*) v);
	// #ifdef MDLLOG
	// printf("Zeiger %p wurde zurueckgegeben\n", vv);
	// #endif
	// return (int) (vv);
// };
// 
// void* existierenden_Audioclip_duplizieren(void*);
// int existierenden_audioclip_duplizieren(int a)
// {
	// return (int) existierenden_Audioclip_duplizieren((void*) a);
// };
// 
// void loesche_unverknuepfte_Audioclips(); // in AudioRAM.cpp
// void unverknuepfte_audioclips_loeschen()
// {
	// loesche_unverknuepfte_Audioclips();
// };

/ ************************************************************************ /

void generiere_ALE(int n, ALEInfo* alei)
{
	EnterCriticalSection(&EiffelMutex);
	memset(alei, 0, sizeof(ALEInfo));
	if (n < Spuranzahl())
	{
		eiffel_generiere_ale(eiffel_root_object);
		alei->Zeiger = (ALE*)ermittle_ALEZeiger(n);
		alei->Namen = ermittle_ALENamen(n);
		alei->Laenge = ermittle_ALELaenge(n);
	}
	else
	{
		alei->Zeiger = NULL;
		alei->Namen = NULL;
		alei->Laenge = 0;
	}
	LeaveCriticalSection(&EiffelMutex);
};

ALEGeneration DLLIMPORT ermittle_ALEGeneration() { return generiere_ALE; };

void DLLIMPORT generiere_MasterALE()
{
	EnterCriticalSection(&EiffelMutex);
	eiffel_generiere_ale(eiffel_root_object);
	assert(ermittle_ALEZeiger(0));
	LeaveCriticalSection(&EiffelMutex);
};

/ ************************************************************************ /

int DLLIMPORT Spurparameter_aendern(int Spur, int ID, int Wert)
{
	EIF_OBJ eiffel_ensemble = eiffel_ermittle_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	eiffel_parameter_aendern(eiffel_ensemble, Spur, (signed char)Wert, ID);
	return -1;
};

DLLIMPORT void selektierte_Noten_loeschen(int spur)
{
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_root_object, spur);
	if (!eiffel_midispur) return;
	eiffel_selektierte_noten_loeschen(eiffel_midispur);
}

DLLIMPORT void selektierte_Nichtnoten_loeschen(int spur)
{
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_root_object, spur);
	if (!eiffel_midispur) return;
	eiffel_selektierte_nichtnoten_loeschen(eiffel_midispur);
}

/ ------- /

char DLLIMPORT lade_MIDIDatei(char* c)
{
	return (char)eiffel_mididatei_laden(eiffel_root_object, c);
};

void DLLIMPORT speichere_MIDIDatei(char* c)
{
	eiffel_mididatei_speichern(eiffel_root_object, c);
};

int DLLIMPORT lade_Array(char* c)
{
	return eiffel_array_laden(eiffel_root_object, c);
};

int DLLIMPORT speichere_Array(char* c)
{
	return eiffel_array_speichern(eiffel_root_object, c);
};

char DLLIMPORT lade_Ensemble(char* c)
{
	return eiffel_ensemble_laden(eiffel_root_object, c);
};

void DLLIMPORT speichere_Ensemble(char* c)
{
#ifdef MDLLOG
	printf("versuche Datei '%s' zu speichern...\n", c);
#endif
	eiffel_ensemble_speichern(eiffel_root_object, c);
};

DLLIMPORT void neues_Ensemble_erzeugen()
{
	eiffel_neues_ensemble_erzeugen(eiffel_root_object);
};

DLLIMPORT char lade_aktuelle_Spur(char* c)
{
	#ifdef MDLLOG
	printf("versuche Datei '%s' zu laden...\n", c);
	#endif
	return (char) eiffel_aktuelle_spur_laden(eiffel_root_object, c);
};

DLLIMPORT void speichere_aktuelle_Spur(char* c)
{
	#ifdef MDLLOG
	printf("versuche Datei '%s' zu speichern...\n", c);
	#endif
	eiffel_aktuelle_spur_speichern(eiffel_root_object, c);
};

/ ----- TESTLAUF ----- /

#ifdef TESTLAEUFE

static char keine_Undos = 0;

#include "../Utils/Zufall.h"

static void Checks()
{
	eiffel_checks(eiffel_root_object);
};

static void Spur_ausdrucken()
{
	printf("\n----------------------------------------\n");
	void* eiffel_spur = exportiere_aktuelle_Spur();
	assert(eiffel_spur);
	eiffel_ausdrucken(eiffel_spur);
	printf("\n----------------------------------------\n");
	system("PAUSE");
};

static void aendere_aktuelle_Spur_test()
{
	int n = ermittle_Spuranzahl();
	n = Zufallswahl(n);
	printf("aendere aktuelle Spur auf %d\n", n);
	aendere_aktuelle_Spur(n);
};

static void global_zerschneiden_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	printf("global zerschneiden (extrem)\n");
	global_zerschneiden(a);
	Checks();
	if (!keine_Undos) Undo_ausfuehren();
};

static void global_zerschneiden_test_normal()
{
	printf("global zerschneiden (normal)\n");
	int a = 1000 + (Zufallszahl() >> 16);
	Note_einfuegen(a - 500, 0x205090, 480, -1.0f);
	Note_einfuegen(a, 0x205190, 480, -1.0f);
	Note_einfuegen(a + 500, 0x205290, 480, -1.0f);
	global_zerschneiden(a);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a - 500, 0x50, 0));
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x51, 0));
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + 500, 0x52, 0));
	Checks();
};

static void global_loeschen_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	int b = Zufallszahl();
	printf("global loeschen (extrem)\n");
	global_loeschen(a, b);
	Checks();
	if (!keine_Undos) Undo_ausfuehren();
};

static void global_loeschen_test_normal()
{
	printf("global loeschen (normal)\n");
	int a = 1000 + (Zufallszahl() >> 16);
	int b = 10 + (Zufallszahl() >> 24);
	Note_einfuegen(a - 500, 0x206090, 480, -1.0f);
	Note_einfuegen(a + b + 500, 0x206290, 480, -1.0f);
	global_loeschen(a, a + b);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a - 500, 0x60, 0));
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + 500, 0x62, 0));
	Checks();
};

static void global_wegschieben_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	int b = Zufallszahl();
	printf("global wegschieben (extrem)\n");
	global_wegschieben(a, b);
	Checks();
	if (!keine_Undos) Undo_ausfuehren();
};

static void global_wegschieben_test_normal()
{
	printf("global wegschieben (normal)\n");
	int a = 1000 + (Zufallszahl() >> 16);
	int b = 10 + (Zufallszahl() >> 24);
	Note_einfuegen(a - 500, 0x207090, 480, -1.0f);
	Note_einfuegen(a + 500, 0x207290, 480, -1.0f);
	global_wegschieben(a, a + b);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a - 500, 0x70, 0));
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + b + 500, 0x72, 0));
	Checks();
};

static void	global_kopieren_test_extrem()
{
	Undostufe_anlegen("Test");
	int Start = Zufallszahl();
	int Stopp = Zufallszahl();
	int Ziel = Zufallszahl();
	printf("global kopieren (extrem)\n");
	global_kopieren(Start, Stopp, Ziel);
	Checks();
	if (!keine_Undos) Undo_ausfuehren();
};

static void global_kopieren_test_normal()
{
	int a = 1000 + (Zufallszahl() >> 16);
	int b = 10 + (Zufallszahl() >> 24);
	int c = 10 + (Zufallszahl() >> 24);
	Note_einfuegen(a, 0x203390, 480, -1.0f);
	printf("Spur #%d: global kopieren (normal) von %d bis %d auf %d\n", ermittle_aktuelle_Spur(), a, a + b, a + b + c);
	global_kopieren(a, a + b, a + b + c);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x33, 0));
	if (!(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + b + c, 0x33, 0))) Spur_ausdrucken();
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + b + c, 0x33, 0));
	Checks();
	Note_einfuegen(a, 0x203590, 480, -1.0f);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x35, 0));
	printf("Spur #%d: global kopieren (normal) von %d bis %d auf %d\n", ermittle_aktuelle_Spur(), a, a + b, a - c);
	global_kopieren(a, a + b, a - c);
	if (!(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + b, 0x35, 0))) Spur_ausdrucken();
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + b, 0x35, 0));
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a - c, 0x35, 0));
	Checks();
};

static void	global_verschieben_test_extrem()
{
	Undostufe_anlegen("Test");
	int Start = Zufallszahl();
	int Stopp = Zufallszahl();
	int Ziel = Zufallszahl();
	printf("global verschieben (extrem)\n");
	global_verschieben(Start, Stopp, Ziel);
	Checks();
	if (!keine_Undos) Undo_ausfuehren();
};

static void global_verschieben_test_normal()
{
	int as = ermittle_aktuelle_Spur();
	int a = 1000 + (Zufallszahl() >> 16);
	int b = 10 + (Zufallszahl() >> 24);
	int c = 10 + (Zufallszahl() >> 24);
	Note_einfuegen(a, 0x204390, 480, -1.0f);
	assert(Taste_qua_Starttick_selektieren(as, a, 0x43, 0));
	printf("Spur #%d: global verschieben (normal) von %d bis %d auf %d\n", as, a, a + b, a + b + c);
	global_verschieben(a, a + b, a + b + c);
	assert(!(Taste_qua_Starttick_selektieren(as, a, 0x43, 0)));
	if (!(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a + b + c, 0x43, 0))) Spur_ausdrucken();
	assert(Taste_qua_Starttick_selektieren(as, a + b + c, 0x43, 0));
	Checks();
	Note_einfuegen(a, 0x204590, 480, -1.0f);
	global_verschieben(a, a + b, a - c);
	assert(!(Taste_qua_Starttick_selektieren(as, a, 0x45, 0)));
	assert(Taste_qua_Starttick_selektieren(as, a - c, 0x45, 0));
	Checks();
};

static void neue_Spur_anhaengen_test()
{
	printf("neue Spur anhaengen\n");
	neue_Spur_anhaengen();
};

static void Ereignis_einfuegen_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	int b = Zufallszahl();
	int c = Zufallszahl();
	printf("Ereignis einfuegen (extrem)\n");
	Ereignis_einfuegen(a, b, c);
	if (!keine_Undos) Undo_ausfuehren();
};

static void Note_einfuegen_test_extrem()
{
	Undostufe_anlegen("Test");
	printf("Noten einfuegen (extrem)\n");
	int a = Zufallszahl();
	int b = Zufallszahl();
	int c = Zufallszahl();
	Note_einfuegen(a, b, c, -1.0f);
	Checks();
	if (!keine_Undos) Undo_ausfuehren();
};

static void Note_einfuegen_test_normal()
{
	printf("Noten einfuegen (normal)\n");
	int a = Zufallszahl() >> 16;
	char Kanal = (Zufallszahl() >> 28) & 0x0F;
	int Ton = Zufallszahl() >> 26;
	int c = 480;
	Note_einfuegen(a, 0x90 | Kanal | (Ton << 8) | 0x00100000, c, -1.0f);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, Ton, Kanal));
	Checks();
};

void alle_Parts_deselektieren_test()
{
	printf("alle Parts deselektieren\n");
	alle_Parts_deselektieren();
};

static void Tempolinie_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	int b = Zufallszahl();
	int c = Zufallszahl();
	printf("Tempolinie (extrem)\n");
	Tempolinie(0, a, b, c, 1.0f, 0.0f);
	if (!keine_Undos) Undo_ausfuehren();
};

static void Pitchbendlinie_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	int b = Zufallszahl();
	int c = Zufallszahl();
	printf("Pitchbendlinie (extrem)\n");
	Pitchbendlinie(ermittle_aktuelle_Spur(), a, b, c, 127.0f, 0.0f);
	if (!keine_Undos) Undo_ausfuehren();
};

static void Pitchbendlinie_test_normal()
{
	int a = Zufallszahl() >> 16;
	int b = Zufallszahl() >> 16;
	int c = Zufallszahl() >> 28;
	printf("Pitchbendlinie (normal)\n");
	Pitchbendlinie(ermittle_aktuelle_Spur(), a, b, c, 127.0f, 0.0f);
};

static void Chanpresslinie_test_extrem()
{
	Undostufe_anlegen("Test");
	int a = Zufallszahl();
	int b = Zufallszahl();
	int c = Zufallszahl();
	printf("Chanpresslinie (extrem)\n");
	Chanpresslinie(ermittle_aktuelle_Spur(), a, b, c, 127.0f, 0.0f);
	if (!keine_Undos) Undo_ausfuehren();
};

static void Chanpresslinie_test_normal()
{
	int a = Zufallszahl() >> 16;
	int b = Zufallszahl() >> 16;
	int c = Zufallszahl() >> 28;
	printf("Chanpresslinie (normal)\n");
	Chanpresslinie(ermittle_aktuelle_Spur(), a, b, c, 127.0f, 0.0f);
};

static void Spur_verdoppeln_test()
{
	int n = ermittle_Spuranzahl();
	n = Zufallswahl(n);
	printf("verdopple aktuelle Spur\n");
	Spur_verdoppeln(n);
};

static void Spur_loeschen_test()
{
	int n = ermittle_Spuranzahl();
	n = Zufallswahl(n);
	printf("loesche aktuelle Spur\n");
	Spur_loeschen(n);
};

static void vorigen_Schlag_strecken_test()
{
	neue_Spur_anhaengen();
	int s = ermittle_Spuranzahl();
	assert(s > 1);
	aendere_aktuelle_Spur(s - 1);
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, ermittle_aktuelle_Spur());
	assert(eiffel_midispur);
	int a = minimum(1000, 10000 + (Zufallszahl() >> 20));
	eiffel_neuer_part(eiffel_midispur, eiffel_ensemble, a - 1000, a + 1000, TRUE);
	printf("strecke vorigen Schlag\n");
	vorigen_Schlag_strecken(a);
};

static void naechsten_Schlag_strecken_test()
{
	neue_Spur_anhaengen();
	int s = ermittle_Spuranzahl();
	assert(s > 1);
	aendere_aktuelle_Spur(s - 1);
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, ermittle_aktuelle_Spur());
	assert(eiffel_midispur);
	int a = minimum(1000, 10000 + (Zufallszahl() >> 20));
	eiffel_neuer_part(eiffel_midispur, eiffel_ensemble, a - 1000, a + 1000, TRUE);
	printf("strecke naechsten Schlag\n");
	naechsten_Schlag_strecken(a);
};

static void mixdown_test()
{
	neue_Spur_anhaengen();
	int s = ermittle_Spuranzahl();
	assert(s > 1);
	aendere_aktuelle_Spur(s - 1);
	int a = 1000 + (Zufallszahl() >> 16);
	Note_einfuegen(a, 0x402796, 480, -1.0f);
	printf("Mixdown (Testnote auf %d)\n", a);
	auf_Hauptspur_zusammenmischen();
	assert(ermittle_Spuranzahl() == 1);
	if (!(Taste_qua_Starttick_selektieren(0, a, 0x27, 6))) Spur_ausdrucken();
	assert(Taste_qua_Starttick_selektieren(0, a, 0x27, 6));
};

static void remix_test()
{
	//int alte_Spuranzahl = ermittle_Spuranzahl();
	aendere_aktuelle_Spur(0);
	int a = 1000 + (Zufallszahl() >> 16);
	Note_einfuegen(a, 0x402896, 480, -1.0f);
	Ereignis_einfuegen(a, 0x0059, 0);
	printf("Remix (Testnote auf %d)\n", a);
	Hauptspur_entmischen();
	int neue_Spuranzahl = ermittle_Spuranzahl();
	assert(neue_Spuranzahl == 17);
	assert(Ereignis_umschalten(a, 0x0059));
	aendere_aktuelle_Spur(1);
	assert(!(Ereignis_umschalten(a, 0x0059)));
	if ((Taste_qua_Starttick_selektieren(0, a, 0x28, 6))) Spur_ausdrucken();
	assert(!(Taste_qua_Starttick_selektieren(0, a, 0x28, 6)));
	if (!(Taste_qua_Starttick_selektieren(7, a, 0x28, 6)))
	{
		int i;
		for (i = 0; i < 17; i++)
		{
			aendere_aktuelle_Spur(i);
			Spur_ausdrucken();
		}
	}
	assert(Taste_qua_Starttick_selektieren(7, a, 0x28, 6));
};

static void Antiueberlappungstest()
{
	printf("Antiueberlappung\n");
	Antiueberlappung();
};

static void Antidopplertest()
{
	printf("Antidoppler\n");
	Antidoppler();
};

static void selektierte_Ereignisse_entfernen_test()
{
	printf("selektierte Ereignisse entfernen\n");
	int a = 1000 + (Zufallszahl() >> 16);
	Note_einfuegen(a, 0x205E90, 480, -1.0f);
	Ereignis_einfuegen(a, 0x0040D0, 0);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x5E, 0));
	assert(Ereignis_umschalten(a, 0x0040D0));
	selektierte_Ereignisse_entfernen();
	assert(!(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x5E, 0)));
	assert(!(Ereignis_umschalten(a, 0x0040D0)));
};

static void Noten_deselektieren_test()
{
	int a = 1000 + (Zufallszahl() >> 16);
	Note_einfuegen(a, 0x205D90, 480, -1.0f);
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x5D, 0));
	printf("Noten deselektieren\n");
	Noten_deselektieren(ermittle_aktuelle_Spur());
};

typedef struct
{
	int   	Port;
	DWORD 	Botschaft;
	DWORD 	Systemzeit;
	int   	Sequenzerzeit;
	int		Stimmung;
} MIDIBotschaftMitZeitangabe;
*/
/*
static void externes_MIDIArray_einfuegen_test()
{
	int a = 1000 + (rand() >> 16);
	assert(a >= 0);
	MIDIBotschaftMitZeitangabe mmz[3];
	mmz[0].Port = 0;
	mmz[0].Botschaft = 0x205D93;
	mmz[0].Systemzeit = 0;
	mmz[0].Sequenzerzeit = a;
	mmz[0].Stimmung = -1000;

	mmz[1].Port = 0;
	mmz[1].Botschaft = 0x205D83;
	mmz[1].Systemzeit = 0;
	mmz[1].Sequenzerzeit = a + 1000;
	mmz[1].Stimmung = -1000;

	mmz[2].Port = 0;
	mmz[2].Botschaft = 0x204D93;
	mmz[2].Systemzeit = 0;
	mmz[2].Sequenzerzeit = a;
	mmz[2].Stimmung = -1000;

	int i = 3;

	printf("externes MIDIArray einfuegen (Testnote auf %d)\n", a);
	externes_MIDIArray_einfuegen(mmz, i);
	//Spur_ausdrucken();
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x4D, 3));
	assert(Taste_qua_Starttick_selektieren(ermittle_aktuelle_Spur(), a, 0x5D, 3));
};
*/
/*
static void Part_wiederholen_test()
{
	EIF_OBJ eiffel_ensemble = eiffel_exportiere_ensemble(eiffel_root_object);
	assert(eiffel_ensemble);
	EIF_OBJ eiffel_midispur = eiffel_exportiere_spur(eiffel_ensemble, ermittle_aktuelle_Spur());
	assert(eiffel_midispur);
	int a = minimum(1000, 10000 + (Zufallszahl() >> 20));
	eiffel_neuer_part(eiffel_midispur, eiffel_ensemble, a - 1000, a + 1000, TRUE);
	printf("Part wiederholen\n");
	int b = 1000 + (Zufallszahl() >> 16);
	assert(b >= 0);
	int c = 480;
	Part_wiederholen(ermittle_aktuelle_Spur(), a, a + b, c);
};

static void vertausche_Spuren_test()
{
	neue_Spur_anhaengen();
	neue_Spur_anhaengen();
	int s = ermittle_Spuranzahl();
	assert(s > 1);
	int n1 = Zufallswahl(s - 1);
	int n2 = Zufallswahl(s - 1);
	printf("vertausche Spuren\n");
	vertausche_Spuren(n1, n2);
};

static void Noten_selektieren_test()
{
	int a = 1000 + (Zufallszahl() >> 16);
	int b = Zufallszahl() >> 16;
	int c = Zufallswahl(127);
	int d = Zufallswahl(127);
	printf("Noten selektieren\n");
	Noten_selektieren(ermittle_aktuelle_Spur(), a, a + b, c, d);
};

static void selektierte_Tasten_duplizieren_test()
{
	int a = 1000 + (Zufallszahl() >> 16);
	int b = Zufallszahl() >> 16;
	int c = Zufallswahl(127);
	int d = Zufallswahl(127);
	Noten_selektieren(ermittle_aktuelle_Spur(), a, a + b, c, d);
	printf("selektierte Tasten duplizieren\n");
	int e = 1000 + (Zufallszahl() >> 16);
	int f = Zufallswahl(127);
	selektierte_Tasten_duplizieren(e, f);
};

static void selektierte_Tasten_verschieben_test()
{
	int a = 1000 + (Zufallszahl() >> 16);
	int b = Zufallszahl() >> 16;
	int c = Zufallswahl(127);
	int d = Zufallswahl(127);
	Noten_selektieren(ermittle_aktuelle_Spur(), a, a + b, c, d);
	printf("selektierte Tasten verschieben\n");
	int e = 1000 + (Zufallszahl() >> 16);
	int f = Zufallswahl(127);
	selektierte_Tasten_verschieben(e, f);
};

// GEFAEHRLICHE CONTRACTS in ensembleiterator !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

#define NUMTESTFUNKS 36

typedef void (*Testfunktion) (void);

Testfunktion Testfunktionen[] =
{
	global_zerschneiden_test_extrem,
	global_zerschneiden_test_normal,
	global_loeschen_test_extrem,
	global_loeschen_test_normal,
	global_wegschieben_test_extrem,
	global_kopieren_test_extrem,
	global_kopieren_test_normal,
	global_verschieben_test_extrem,
	global_verschieben_test_normal,
	neue_Spur_anhaengen_test,
	Ereignis_einfuegen_test_extrem,
	Note_einfuegen_test_extrem,
	Note_einfuegen_test_normal,
	alle_Parts_deselektieren_test,
	Tempolinie_test_extrem,
	global_wegschieben_test_normal,
	Pitchbendlinie_test_extrem,
	Pitchbendlinie_test_normal,
	Chanpresslinie_test_extrem,
	Chanpresslinie_test_normal,
	Spur_verdoppeln_test,
	Spur_loeschen_test,
	vorigen_Schlag_strecken_test,
	naechsten_Schlag_strecken_test,
	mixdown_test,
	remix_test,
	Antiueberlappungstest,
	Antidopplertest,
	selektierte_Ereignisse_entfernen_test,
	Noten_deselektieren_test,
	externes_MIDIArray_einfuegen_test,
	Part_wiederholen_test,
	vertausche_Spuren_test,
	Noten_selektieren_test,
	selektierte_Tasten_duplizieren_test,
	selektierte_Tasten_verschieben_test
};

void Testlauf()
{
	initialisiere_Zufall();

	mixdown_test();
	remix_test();
	global_kopieren_test_normal();
	global_verschieben_test_normal();

	int i;
	for (i = 0; i < 10000; i++)
	{
		int Wahl = Zufallswahl(NUMTESTFUNKS);
		assert(Wahl < NUMTESTFUNKS);
		printf("Testlauf - Iteration Nr. %d: ", i);
		Testfunktionen[Wahl]();
		aendere_aktuelle_Spur_test();
	}

	Part_wiederholen_test();

	for (i = 0; i < 100; i++)
	{
		vorigen_Schlag_strecken_test();
		naechsten_Schlag_strecken_test();
	}
};

#endif

/*
int 			ermittle_Spurlaenge(int n);
int 			ermittle_maximale_Spurlaenge(void);
const char* 	ermittle_Spurnamen(void*);
void 			setze_Spurnamen(int n, char* c);
int 			ermittle_Partanzahl(void*);
void* 			ermittle_Part(int Spur, int Zeit);
void* 			erster_Part(int);
pEiffelPart		naechster_Part(pEiffelPart, int);
const char* 	ermittle_Partnamen(void*);
void 			setze_Partnamen(int Spur,  int Zeit, char* c);
char 			ist_Part_selektiert(void*);
void 			ermittle_Partgrenzen(void*, int*, int*);

double			ermittle_Partdauer_in_Msec(void*);
double			ermittle_Partstart_in_Msec(void*);
double			ermittle_Partstopp_in_Msec(void*);

int 			ermittle_Anzahl_Eintraege(void*);
void* 			erster_Eintrag(void*);
void* 			naechster_Eintrag(void*, void*);
short 			ermittle_Status(void*);

int				Notenstufe_ermitteln(int Spur, int Tick, int Ton);

const char*		ermittle_letzten_Undonamen(void);
const char*		ermittle_letzten_Redonamen(void);

void 			alle_Ereignisse_selektieren(void);
void 			alle_Ereignisse_deselektieren(void);

char 			Note_umschalten(int Spur, int Tick, int Ton);
char 			Taste_qua_Dauer_selektieren(int Spur, int Tick, int Ton);
int				Note_als_Startstufe_selektieren(int Spur, int Tick, int Ton, char Kanal);

void 			Part_selektieren(void*);
void 			Part_umschalten(void*);

void 			KeyOns_quantisieren(int quantum, float bereich, float attraktion, float swing);
void 			KeyOffs_quantisieren(int quantum, float bereich, float attraktion);
void 			Laengen_fixieren(int quantum);
void 			Laengenlegato(void);
void 			Quantisierung_loeschen(void);
void 			Quantisierung_einfrieren(void);

void 			Ereignis_loeschen(int zeit, int botschaft);
void 			Note_teilen(int zeit, int ton, int quantwert);
char 			Taste_qua_Dauer_loeschen(int spur, int tick, int ton);
char 			Taste_qua_Starttick_loeschen(int spur, int tick, int ton);
void 			Textereignis_einfuegen(int zeit, DWORD botschaft, char* text);

void 			selektierte_Noten_veraendern(int spur, int laengendiff, int velodiff);
void 			selektierte_Noten_diatonisch_erhoehen(void);
void 			selektierte_Noten_diatonisch_erniedrigen(void);
void 			selektierte_Noten_chromatisch_erhoehen(void);
void 			selektierte_Noten_chromatisch_erniedrigen(void);

void 			selektierte_Tasten_stufenversetzt_duplizieren(int spur, int zeitdiff, int stufendiff, int oktdiff);
void 			selektierte_Tasten_stufenversetzt_verschieben(int spur, int zeitdiff, int stufendiff, int oktdiff);

void			Note_aktualisieren(int, DWORD, int neue_taste, int neuer_kanal, int neue_velo, int neue_laenge, int neue_flags);

void 			Controllerlinie(int typ, int spur, int starttick, int stopptick, int schritt, int startwert, int stoppwert);
void 			Tempoloeschung(int spur, int starttick, int stopptick);
void 			Pitchbendloeschung(int spur, int starttick, int stopptick);
void 			Chanpressloeschung(int spur, int starttick, int stopptick);
void 			Controllerloeschung(int typ, int spur, int starttick, int stopptick);

void 			selektierte_Noten_entfernen(void);
void 			selektierte_Controller_entfernen(void);
void 			selektierte_Ereignisse_transformieren(int start, int stopp, void* ptr);

void 			neue_Partlaenge(int s, int z, int ne);
void 			Parts_duplizieren(int Zeitdifferenz, int Spurdifferenz);
void 			Parts_verschieben(int Zeitdifferenz, int Spurdifferenz);
void 			selektierte_Parts_entfernen(void);

void 			lokal_zerschneiden(int Spur, int Zeit);
void 			vorigen_Takt_strecken(int Zeit);
void 			naechsten_Takt_strecken(int Zeit);

void			setze_Audiolink(void*, int);
int 			ermittle_Audiolink(pEiffelPart);
void* 			loesche_Audiolink(void*);
void			loesche_Audiolink_global(int);
void 			tausche_Audiolinks(void*, void*);
char			Audiolink_auf_Spur(int);
char			Audiolink_vorhanden(int);

void			setze_Midigenlink(void*, int);
int 			ermittle_Midigenlink(void*);

void 			generiere_ALE(int);
int* 			ermittle_ALEZeiger(int j);
int 			ermittle_ALELaenge(int j);
char* 			ermittle_ALENamen(int j);
const char* 	ppListe_aendern(int Spur, int Wert, int ID);
const char* 	ppListe_erstellen(int Spur);

void 			Parameter_lokal_einfrieren(void);
void 			Parameter_global_einfrieren(void);

char			lade_MIDIDatei(char*);
void			speichere_MIDIDatei(char*);
char 			lade_Ensemble(char*);
void 			speichere_Ensemble(char*);
void 			neues_Ensemble_erzeugen(void);
char 			lade_aktuelle_Spur(char*);
void 			speichere_aktuelle_Spur(char*);
*/
