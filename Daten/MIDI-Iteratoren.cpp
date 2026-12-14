// MIDI-Iteratoren.cpp

#include <string.h>
#include <stdio.h>
#include <assert.h>
#include <limits.h>
#include <vector>

#include "../MIDI/Macros.h"

#include "MIDI-Iteratoren.h"
#include "ALE-Ausgabe.h"

/*
static int** pazb = NULL;
static int* palb = NULL;
static int* paib = NULL;

void /DLLIMPORT/ setze_ALEZeigerblock(int** p) { pazb = p; };
void /DLLIMPORT/ setze_ALELaengenblock(int* p) { palb = p; };
void /DLLIMPORT/ setze_ALEIDblock(int* p) { paib = p; };
int* ermittle_ALEZeiger(int n) { assert(pazb); return pazb[n]; };
int ermittle_ALELaenge(int n) { assert(palb); return palb[n]; };
int ermittle_ALEID(int n) { assert(paib); return paib[n]; };
*/

#undef ITERLOG
#undef TAKTLOG

void MIDIIterator::aktualisieren()
{	
	zu_initialisieren = false;

	std::vector<ALE>* ale_aktuell = ermittle_ALEZeiger(Spurnummer);
	assert(ale_aktuell);
	ALE* neues_MIDIArray = ale_aktuell->data();

	if (!(Stoppindex) || (MeinMIDIArray != neues_MIDIArray /* || (MeinALEID != ermittle_ALEID(Spurnummer))*/))
	{
		MeinMIDIArray = neues_MIDIArray;
		assert(MeinMIDIArray);
		// MeinALEID = ermittle_ALEID(Spurnummer);
		Stoppindex = (int) ale_aktuell->size();
		#ifdef ITERLOG
		printf("Spur %d nicht mehr aktuell (Eintraege#=%d).<%p %p>.. \n", Spurnummer, Stoppindex, MeinMIDIArray, (ALE*) ermittle_ALEZeiger(Spurnummer));
		#endif 
		initialisieren();
		zu_initialisieren = true;
	}
};

MIDIIterator::MIDIIterator(int n) : Spurnummer(n)
{
	MeinMIDIArray = NULL;
	MeinALEID = -1;
	Startindex = Stoppindex = 0;
	aktualisieren();
};
    
ALE* MIDIIterator::suche_Eintrag(const int Suchtick)
{
    ALE* m = NULL;
        
    int unten = Startindex, oben = Stoppindex;
    int temp = 0;

    while (unten < oben)
    {
        aktueller_Index = (unten + oben) >> 1;
        m = &MeinMIDIArray[aktueller_Index];
        temp = m->__members._zeit;
        
        if (temp < Suchtick)    unten = aktueller_Index + 1;
        else                    oben  = aktueller_Index;        
    }
        
    if (aktueller_Index < Stoppindex - 1 && temp < Suchtick)
    {
        m = &MeinMIDIArray[++aktueller_Index];
        temp = m->__members._zeit;
    }		
    #ifdef ITERLOG
    printf("(%d=%d.%d=%d)... \n", aktueller_Index, Stoppindex, temp, Suchtick);
    #endif 
    if (aktueller_Index < Stoppindex && temp >= Suchtick)
    {
        return m;               
    }
    return NULL;
};

bool MIDIIterator::setze_Suchbereich(int Starttick, int Stopptick)
{	
	#ifdef ITERLOG
	printf("Suchbereich = %d bis %d .<%p %p>..\n", Starttick, Stopptick, MeinMIDIArray, (ALE*) ermittle_ALEZeiger(Spurnummer));
	#endif 
		
    if (Starttick >= Stopptick) return false;

    initialisieren();
    
    if (suche_Eintrag(Starttick))
    {
        Startindex = aktueller_Index;

        if (suche_Eintrag(Stopptick))
        {
            Stoppindex = aktueller_Index;
        }	
        #ifdef ITERLOG
        printf("neuer Stoppindex = %d... \n", Stoppindex);
        #endif 
        
        if (Startindex < Stoppindex) return true;
    }
    initialisieren();
    return false;
}

MIDIIterator* neue_MIDIIteration(int n)
{
	return new MIDIIterator(n);
}
	
void* /*DLLIMPORT*/ Iteration_neue_MIDIIteration(int n)
{
	return (void*) neue_MIDIIteration(n);
}

void MIDIIteration_beendet(MIDIIterator* m)
{
	delete m;
}

void /*DLLIMPORT*/ Iteration_MIDIIteration_beendet(void* m)
{
	delete (MIDIIterator*) m;
};

void setze_MIDISuchbereich(MIDIIterator* m, int s1, int s2)
{
	m->aktualisieren();
	m->setze_Suchbereich(s1, s2);
}

void /*DLLIMPORT*/ Iteration_setze_MIDISuchbereich(void* m, int s1, int s2)
{
	setze_MIDISuchbereich((MIDIIterator*) m, s1, s2);
}
	
ALE* MIDIIteration_erster_Eintrag(MIDIIterator* m)
{
	return m->ErsterEintrag(false);
}
	
void* /*DLLIMPORT*/ Iteration_MIDIIteration_erster_Eintrag(void* m)
{
	return (void*) ((MIDIIterator*) m)->ErsterEintrag(false);
};
	
ALE* MIDIIteration_naechster_Eintrag(MIDIIterator* m)
{
	return m->NaechsterEintrag();
}
	
void* /*DLLIMPORT*/ Iteration_MIDIIteration_naechster_Eintrag(void* m)
{
	return (void*) ((MIDIIterator*) m)->NaechsterEintrag();
};
	
ALE* MIDIIteration_nter_Eintrag(MIDIIterator* m, int n)
{
	return m->nter_Eintrag(n);
};

void MIDIIteration_setze_auf_Index(MIDIIterator* m, int n)
{
	return m->setze_aktuellen_Index(n);
};

ALE* MIDIIteration_aktueller_Eintrag(MIDIIterator* m)
{
	return m->AktuellerEintrag();
};
	
int MIDIIteration_aktueller_Index(MIDIIterator* m)
{
	return m->ermittle_aktuellen_Index();
};

void Taktzaehler::aktualisieren()
{
	MIDIIterator::aktualisieren();
	if (zu_initialisieren) Taktzaehler::initialisieren();
}

Taktzaehler::Taktzaehler(int n) : MIDIIterator(n) { initialisieren(); }

int Taktzaehler::ermittle_TicksProTakt()    { return TicksProTakt; }
int Taktzaehler::ermittle_TicksProSchlag()  { return TicksProSchlag; }
int Taktzaehler::ermittle_SchlaegeProTakt() { return SchlaegeProTakt; }

void Taktzaehler::berechne_neue_Taktart(ALE* a)
{
	assert(a);
	TaktwechselGefunden = true;
	LetzterNumerator = a->__members._aux >> 8;
	if (LetzterNumerator == 0) LetzterNumerator = 1;
	LetzterDenominator = a->__members._aux & 0xFF;
	TicksProTakt = TicksProViertel * 4;
	TicksProTakt = LetzterNumerator * TicksProTakt / ( 1 << LetzterDenominator );
	SchlaegeProTakt = LetzterNumerator;
	TicksProSchlag = TicksProTakt / SchlaegeProTakt;
	#ifdef TAKTLOG
	printf("Neue Taktart auf <%d>: Num = %d, Den = %d, TPT = %d\n", a->_zeit, LetzterNumerator, LetzterDenominator, TicksProTakt); 
	#endif
};

void Taktzaehler::setze_auf_0()
{
	#ifdef TAKTLOG
	printf("Taktzaehler auf 0 .........\n"); 
	#endif

	ALE* a = NULL;
	initialisieren();
	TaktwechselGefunden = false;
	a = ErsterEintrag(true);
	while (a)
	{
		if (a->__members._zeit > 0) break;
		if ((a->__members._botschaft & 0xFF) == 0x58)
		{
			berechne_neue_Taktart(a);
		}
		else if ((a->__members._botschaft & 0xFFFFFF) == 0x59)
		{
			//printf("VORZEICHEN = %d !!!!!!!!!!!!!!!!\n", a->Aux);
			Vorzeichensignatur = a->__members._aux;
		}                       
		a = MIDIIterator::NaechsterEintrag();
	}
	Taktnummer = 0; Taktzeit = 0;
	neu_gestartet = true;
};

void Taktzaehler::setze_Takt(const int Suchtakt)
{
	ALE* a;

	if (!Suchtakt) { setze_auf_0(); return; }

	if (neu_gestartet || Taktnummer < Suchtakt)
	{
		TaktwechselGefunden = false;
		Taktnummer = 0; Taktzeit = 0;
		TicksProTakt = TicksProViertel * 4;
		a = ErsterEintrag(true);
		neu_gestartet = false;
	}       
	else
	{
		a = &MeinMIDIArray[aktueller_Index];
	}
	assert(a);
	assert(TicksProTakt > 0);
	assert(TicksProTakt < 32 * TICKBASIS);

	for (;;)
	{
		while (a)
		{
			assert(a->__members._zeit >= 0);
			if (a->__members._zeit > Taktzeit) break;
			
			if ((a->__members._botschaft & 0xFF) == 0x58)
			{
				berechne_neue_Taktart(a);
			}
			else if ((a->__members._botschaft & 0xFF) == 0x59)
			{
				Vorzeichensignatur = a->__members._aux;
			}
			a = MIDIIterator::NaechsterEintrag();
		}

		Taktzeit += TicksProTakt;
		Taktnummer++;

		if (Taktnummer == Suchtakt)
		{
			while (a)
			{
				if (a->__members._zeit > Taktzeit)
				{
				   // wxLogTrace("Taktzaehler", "Takt setzen beendet (> Taktzeit)");
				   return;
				}
				if ((a->__members._botschaft & 0xFF) == 0x58)
				{
					berechne_neue_Taktart(a);
				}
				else if ((a->__members._botschaft & 0xFF) == 0x59)
				{
					Vorzeichensignatur = a->__members._aux;
				}
				a = MIDIIterator::NaechsterEintrag();
			}
			return;
		}
	}
};
	
void Taktzaehler::setze_Zeit(const int Suchtick)
{
	ALE* a = NULL;

	if (Suchtick <= 0) { setze_auf_0(); return; }

	if (neu_gestartet || Suchtick < Taktzeit)
	{
		#ifdef TAKTLOG
		printf("Neustart fuer Suchtick %d\n", Suchtick); 
		#endif
		initialisieren();
		a = ErsterEintrag(true);
		#ifdef TAKTLOG
		//printf("Erster Eintrag = %p\n", me); 
		#endif
		neu_gestartet = false;
	}       
	else
	{
		#ifdef TAKTLOG
		printf("Kein Neustart fuer Suchtick %d\n", Suchtick); 
		#endif
		a = &MeinMIDIArray[aktueller_Index];
	}

	for (;;)
	{
		while (a)
		{
			if (a->__members._zeit > Taktzeit) break;
			if ((a->__members._botschaft & 0xFF) == 0x58)
			{
				#ifdef TAKTLOG
				printf("Neue Taktart auf %d [Taktzeit = %d, Suchzeit = %d]\n", a->_zeit, Taktzeit, Suchtick); 
				#endif
				berechne_neue_Taktart(a);
			}                       
			else if ((a->__members._botschaft & 0xFF) == 0x59)
			{
				Vorzeichensignatur = a->__members._aux;
			}                       
			a = MIDIIterator::NaechsterEintrag();
			// wxLogTrace("Taktzaehler", "Naechster Eintrag = %p", me); 
		}

		// wxLogTrace("Taktzaehler", "Teste auf: %d + %d > %d", Taktzeit, TicksProTakt, Suchtick); 
		if (Taktzeit + TicksProTakt > Suchtick) 
		{
			#ifdef TAKTLOG
			printf("Abbruch der Suche bei Taktzeit = %d, Suchzeit = %d, TPT = %d\n", Taktzeit, Suchtick, TicksProTakt); 
			#endif
			return;
		}
		Taktzeit += TicksProTakt;
		#ifdef TAKTLOG
		//printf("Weiterzaehlen auf %d\n", Taktzeit); 
		#endif
		Taktnummer++; 
	}
};

void Taktzaehler::NaechsterTakt()
{
    #ifdef TAKTLOG
    printf("NaechsterTakt\n"); 
    #endif
    
	ALE* a;
	
	Taktnummer++;
	Taktzeit += TicksProTakt;
	TaktwechselGefunden = false;

	if (!keine_Eintraege_mehr)
	{
		a = &MeinMIDIArray[aktueller_Index];
		while (a)
		{
            #ifdef TAKTLOG
            printf("Gefunden %x auf %d<%d>\n", (unsigned int) a->_botschaft, a->_zeit, Taktzeit); 
            #endif
			if (a->__members._zeit > Taktzeit)
			{
                #ifdef TAKTLOG
                printf("BREAK\n"); 
                #endif
			    break;
			}

			if ((a->__members._botschaft & 0xFF) == 0x58)
			{
				berechne_neue_Taktart(a);
			}
			else if ((a->__members._botschaft & 0xFF) == 0x59)
			{
				Vorzeichensignatur = a->__members._aux;
			}                       
			a = MIDIIterator::NaechsterEintrag();
            #ifdef TAKTLOG
            printf("[%d|%d]\n", aktueller_Index, Stoppindex); 
            #endif
		}
	}       
};

int Taktzaehler::Zeit_zu_voriger_Taktzeit(const int z)
{
    if (neu_gestartet || z < Taktzeit || z >= Taktzeit + TicksProTakt)
    {
        setze_Zeit(z);
    }
    return Taktzeit;
}

int Taktzaehler::Zeit_zu_naechster_Taktzeit(const int z)
{
    if (neu_gestartet || z < Taktzeit || z >= Taktzeit + TicksProTakt)
    {
        setze_Zeit(z);
    }
    return Taktzeit + TicksProTakt;
}

Taktzaehler* neue_Taktiteration(int n)
{
	return new Taktzaehler(n);
};

void Taktiteration_beendet(Taktzaehler* t)
{
	delete t;
}

void Taktiteration_auf_Tick(Taktzaehler* t, int z)
{
	t->setze_Suchbereich(0, LONG_MAX);
	t->aktualisieren();
	t->setze_Zeit(z);
}
	
void Taktiteration_auf_Takt(Taktzaehler* t, int n)
{
	t->aktualisieren();
	t->setze_Takt(n);
};

int aktuelle_Taktzeit(Taktzaehler* t)
{
	return t->Taktzeit;
};

int naechste_Taktzeit(Taktzaehler* t)
{
	return t->Taktzeit + t->TicksProTakt;
};

int SchlaegeProTakt(Taktzaehler* t)
{
	return t->SchlaegeProTakt;
};

int TicksProSchlag(Taktzaehler* t)
{
	return t->TicksProSchlag;
};
	
int aktuelle_Taktnummer(Taktzaehler* t)
{
	return t->Taktnummer;
}
	
void Taktiteration_naechster_Takt(Taktzaehler* t)
{
	return t->NaechsterTakt();
}
	
int letzter_Taktwechsel(Taktzaehler* t)
{
	if (t->TaktwechselGefunden)
	{
		return (t->LetzterNumerator << 8) | (t->LetzterDenominator);
	}
	else return 0;
}
	
int aktuelle_TicksProTakt(Taktzaehler* t)
{
	return t->ermittle_TicksProTakt();
};

void Absolutzaehler::initialisieren()
{
	Tick_des_letzten_Tempowechsels = 0;
	Msec_des_letzten_Tempowechsels = 0.0;

    Tempoverfolgung = 120.0;
	double TicksProMinute = Tempoverfolgung * (float) TICKBASIS;
    msec_pro_tick = msec_pro_tick_altes_tempo = 60000.0f / TicksProMinute;
}

void Absolutzaehler::aktualisieren()
{
	MIDIIterator::aktualisieren();
	if (zu_initialisieren) Absolutzaehler::initialisieren();
}

Absolutzaehler::Absolutzaehler(int n) : MIDIIterator(n) { initialisieren(); }

void Absolutzaehler::berechne_neues_Tempo(ALE* a)
{
    int Zeit = a->__members._zeit;
    Msec_des_letzten_Tempowechsels += (double) (Zeit - Tick_des_letzten_Tempowechsels) * msec_pro_tick; 
    Tick_des_letzten_Tempowechsels = Zeit;
    Tempoverfolgung = a->__members._aux / 1000.0f; // das sind BeatsPerMinute
	double TicksProMinute = Tempoverfolgung * (float) TICKBASIS;
	msec_pro_tick_altes_tempo = msec_pro_tick;
    msec_pro_tick = 60000.0f / TicksProMinute;
}

void Absolutzaehler::setze_auf_0()
{
	ALE* a = NULL;
    initialisieren();
    a = ErsterEintrag(true);
    while (a)
    {
		if (a->__members._zeit > 0) break;
        if ((a->__members._botschaft & 0xFF) == 0x51)
        {
			berechne_neues_Tempo(a);
        }
        a = MIDIIterator::NaechsterEintrag();
	}
    neu_gestartet = true;
}

double Absolutzaehler::setze_auf_Tick(const int Suchtick)
{
	ALE* a = NULL;

    if (Suchtick <= 0) { setze_auf_0(); return 0.0; }

    if (neu_gestartet || Suchtick < Tick_des_letzten_Tempowechsels)
    {
		//LOG(ITER, "initialisieren ...\n");
		initialisieren();
        a = ErsterEintrag(true);
        neu_gestartet = false;
	}       
    else
    {
		a = &MeinMIDIArray[aktueller_Index];
    }

    while (a)
    {
		if (a->__members._zeit > Suchtick) break;
                        
        if ((a->__members._botschaft & 0xFF) == 0x51)
        {
			berechne_neues_Tempo(a);
        }                       
        a = MIDIIterator::NaechsterEintrag();
    }
	//LOG(ITER, "Msec/Tick des letzten Tempowechsels = %f, %d [%f]\n", 
	//Msec_des_letzten_Tempowechsels, Tick_des_letzten_Tempowechsels, msec_pro_tick);
	return Msec_des_letzten_Tempowechsels + (double) (Suchtick - Tick_des_letzten_Tempowechsels) * msec_pro_tick;
}

int Absolutzaehler::setze_auf_Msec(const double Suchzeit)
{
	ALE* a = NULL;

    if (Suchzeit <= 0) { setze_auf_0(); return 0; }

    if (neu_gestartet || Suchzeit < Msec_des_letzten_Tempowechsels)
    {
		//LOG(ITER, "initialisieren ...\n");
		initialisieren();
        a = ErsterEintrag(true);
        neu_gestartet = false;
	}       
    else
    {
		a = &MeinMIDIArray[aktueller_Index];
    }

    while (a)
    {
		int at    = Tick_des_letzten_Tempowechsels;
		double am = Msec_des_letzten_Tempowechsels;
                        
        if ((a->__members._botschaft & 0xFF) == 0x51)
        {
			berechne_neues_Tempo(a);
        }                       

		if (Msec_des_letzten_Tempowechsels > Suchzeit)
		{
			//LOG(ITER, "Msec/Tick des letzten Tempowechsels = %f, %d [%f] (1)\n", am, at, msec_pro_tick_altes_tempo);
			return at + (int)((Suchzeit - am) / msec_pro_tick_altes_tempo);
		}

        a = MIDIIterator::NaechsterEintrag();
    }
	//LOG(ITER, "Msec des letzten Tempowechsels = %f\n", Msec_des_letzten_Tempowechsels);
	//LOG(ITER, "Tick des letzten Tempowechsels = %d\n", Tick_des_letzten_Tempowechsels);
	return Tick_des_letzten_Tempowechsels + (int) ((Suchzeit - Msec_des_letzten_Tempowechsels) / msec_pro_tick);
};

Absolutzaehler* neue_Millisekundeniteration(int n)
{
	return new Absolutzaehler(n);
}

void Millisekundeniteration_beendet(Absolutzaehler* a)
{
	delete a;
}

double Tick_zu_Msec(Absolutzaehler* a, int tick)
{
	//LOG(ITER, "setze auf Tick %d ...\n", tick);
	a->aktualisieren();
	return a->setze_auf_Tick(tick);
}

int Msec_zu_Tick(Absolutzaehler* a, double msec)
{
	//LOG(ITER, "setze auf Msec %f ...\n", *msec);
	a->aktualisieren();
	return a->setze_auf_Msec(msec);
}
