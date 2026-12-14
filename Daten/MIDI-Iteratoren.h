#pragma once

#include <windows.h>
#include <assert.h>

#include "../MIDI/Macros.h"

#include "../MIDI/ALE.h"

class MIDIIterator
{
    protected:
	bool zu_initialisieren;
	int Spurnummer;

    void initialisieren()
	{
	    aktueller_Index = Startindex;
		keine_Eintraege_mehr = false;
		neu_gestartet = true;
	};

	public:
	void aktualisieren();
	
	protected:
    ALE* MeinMIDIArray;
    int MeinALEID;
    int Startindex, Stoppindex;

    int aktueller_Index;
    bool keine_Eintraege_mehr;
    bool neu_gestartet;
    
    public:
    MIDIIterator(int);
    
    ALE* suche_Eintrag(const int Suchtick);

    bool setze_Suchbereich(int, int);

    ALE* ErsterEintrag(bool init)
	{
	    if (init) 
		{
			initialisieren();
		}
		else
		{
			aktueller_Index = Startindex;
			keine_Eintraege_mehr = false;
			neu_gestartet = true;
		}
		return &MeinMIDIArray[aktueller_Index];
	};
    
	ALE* NaechsterEintrag()
	{
		if (aktueller_Index < Stoppindex - 1)
		{ 
			return &MeinMIDIArray[++aktueller_Index]; 
		}       
		else
		{
			keine_Eintraege_mehr = true; return NULL;
		}
	};
	
    ALE* AktuellerEintrag()
	{
		if (keine_Eintraege_mehr) return NULL;
		
		if (aktueller_Index < Stoppindex)
		{ 
			return &MeinMIDIArray[aktueller_Index]; 
		}       
		else return NULL;
	};

    ALE* nter_Eintrag(int n)
	{
		if (n < Startindex || n >= Stoppindex) return NULL;
		return &MeinMIDIArray[n];
	};

	void setze_aktuellen_Index(int n)
	{
		if (!(n < Startindex || n >= Stoppindex)) aktueller_Index = n;
	};
	
    int ermittle_aktuellen_Index() { return aktueller_Index; };
};

class Taktzaehler : public MIDIIterator
{
    private:
    void berechne_neue_Taktart(ALE* a);
		
	void setze_auf_0();

	protected:
    void initialisieren()
	{
		TaktwechselGefunden = false;
		Taktnummer = Taktzeit = 0;
		TicksProViertel = TICKBASIS;
		SchlaegeProTakt = 4;
		TicksProTakt = TicksProViertel * 4;
		TicksProSchlag = TicksProTakt / SchlaegeProTakt;
		LetzterNumerator = 4;
		LetzterDenominator = 2;
		Vorzeichensignatur = 0;
	};

    public:
	void aktualisieren();

    int Taktzeit;
    int Taktnummer;
    unsigned char LetzterNumerator;
    unsigned char LetzterDenominator;
    int SchlaegeProTakt;
    int TicksProSchlag;
    int TicksProViertel;
    int TicksProTakt;
    int Vorzeichensignatur;

    Taktzaehler(int);
    void setze_Zeit(int);

    void setze_Takt(const int Suchtakt);
	
    void NaechsterTakt();
    
    int Zeit_zu_voriger_Taktzeit(int);
    int Zeit_zu_naechster_Taktzeit(int);

    bool TaktwechselGefunden;

    int ermittle_TicksProTakt();
    int ermittle_TicksProSchlag();
    int ermittle_SchlaegeProTakt();
};

class Absolutzaehler : public MIDIIterator
{
    private:
    void berechne_neues_Tempo(ALE*);
    void setze_auf_0();

	protected:
    void initialisieren();

    public:
    void aktualisieren();

    double Tempoverfolgung;
    double msec_pro_tick, msec_pro_tick_altes_tempo;

    int    Tick_des_letzten_Tempowechsels;
    double Msec_des_letzten_Tempowechsels;

    Absolutzaehler(int);
    
    double setze_auf_Tick(int);
    int setze_auf_Msec(double);
};

