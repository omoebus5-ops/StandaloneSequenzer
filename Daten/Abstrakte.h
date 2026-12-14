#pragma once

#include <cassert>
#include <iostream>
#include <fstream>
#include <cstdint>
#include <algorithm>
#include <vector>

#include "../MIDI/Macros.h"

#include "ALE-Ausgabe.h"

class MIDIEREIGNIS;
class ENSEMBLE;

class ZEITSPANNE
{
protected:
	int start = 0;
	int stopp = 1000;

public:
	bool operator<(ZEITSPANNE& other)
	{
		return start < other.ermittle_startzeit();
	}

	bool sinnvolle_grenzen()
	{
		return start < stopp;
	}

	int ermittle_startzeit()
	{
		return start;
	}

	int ermittle_stoppzeit()
	{
		return stopp;
	}

	int ermittle_laenge()
	{
		assert((stopp - start) >= 0); // part_hat_eine_laenge
		return stopp - start;
	}

	/*

				start_in_msec(a : ABSOLUTIST) : REAL_64 is
				require
				a /= Void
				local
				d : REAL_64
				do
					a.initialisieren
					d : = a.tick_zu_msec(start)
					Result : = d
					end

										stopp_in_msec(a : ABSOLUTIST) : REAL_64 is
					require
					a /= Void
					local
					d : REAL_64
					do
						a.initialisieren
						d : = a.tick_zu_msec(stopp)
						Result : = d
						end

						-- partdauer_in_msec(a : ABSOLUTIST) : REAL_64 is
						-- require
						-- a /= Void
						-- local
						-- d : REAL_64
						-- do
						--a.initialisieren
						-- d : = a.tick_zu_msec(stopp) - a.tick_zu_msec(start)
						--Result : = d
						-- end

	*/

	bool schneidet(ZEITSPANNE& z)
	{
		assert(stopp > start);
		assert(z.ermittle_stoppzeit() > z.ermittle_startzeit());
		return !((z.ermittle_stoppzeit() <= start) || (z.ermittle_startzeit() >= stopp));
	}

	bool versetzbar(int differenz)
	{
		return ((start - differenz) >= 0);
	}

	void versetzen(int differenz)
	{
		assert(sinnvolle_grenzen());
		int laenge = stopp - start;
		start = maximum(0, (start - differenz));
		stopp = start + laenge;
		assert(sinnvolle_grenzen());
	}

	void setze_start(int i)
	{
		if (i < stopp) start = i;
		assert(sinnvolle_grenzen());
	}

	void setze_stopp(int i)
	{
		if (i > start) stopp = i;
		assert(sinnvolle_grenzen());
	}
};

class EREIGNIS
{
private:
	bool verworfen = false;
	unsigned int zeit = 0;
	double msec = 0.0f;

public:
	virtual ~EREIGNIS()
	{
		// std::cout << "Destruktor fuer " << this << " gerufen" << std::endl;
	}

	void verwerfen()
	{
		assert(!verworfen);
		verworfen = true;
	}

	bool ist_verworfen()
	{
		return verworfen;
	}

	void kopiere_ereignis_attribute(EREIGNIS& e)
	{
		zeit = e.zeit;
		msec = e.msec;
	}

	bool operator<(EREIGNIS& other)
	{
		return zeit < other.zeit;
	}

	virtual short ermittle_reale_laenge()
	{
		return 0;
	}

	virtual short ermittle_laenge()
	{
		return 0;
	}

	virtual void setze_laenge(short) = 0;

	int ermittle_reale_zeit()
	{
		return zeit;
	}

	void setze_reale_zeit(int z)
	{
		zeit = z;
	}

	// virtual void laden(std::ifstream, ZEITSPANNE) = 0;
	// virtual void speichern(std::ofstream, ZEITSPANNE) = 0;

	/*
	laden(file : BINARY_FILE_READ; kontext: ZEITSPANNE) : BOOLEAN is deferred end
	speichern(file : BINARY_FILE_WRITE; kontext: ZEITSPANNE) is deferred end
	*/

	void setze_relative_zeit(int n)
	{
		zeit = n;
	}

	int ermittle_relative_zeit()
	{
		return zeit;
	}

	int ermittle_relative_stoppzeit()
	{
		assert((zeit + ermittle_laenge()) >= 0);
		return zeit + ermittle_laenge();
	}

	void setze_absolute_zeit(int n, ZEITSPANNE* kontext)
	{
		assert(kontext != nullptr);
		zeit = n - maximum(0, kontext->ermittle_startzeit());
	}

	int ermittle_absolute_zeit(ZEITSPANNE* kontext)
	{
		assert(kontext != nullptr);
		return zeit + kontext->ermittle_startzeit();
	}

	void setze_absolute_stoppzeit(int n, ZEITSPANNE* kontext)
	{
		assert(kontext != nullptr);
		int diff = n - ermittle_absolute_zeit(kontext);
		if ((diff >= 0) && (diff <= 0x7FFFF))
		{
			setze_laenge((short)diff);
		}
	}

	int ermittle_absolute_stoppzeit(ZEITSPANNE* kontext)
	{
		return zeit + kontext->ermittle_startzeit() + ermittle_laenge();
	}

	double ermittle_msec()
	{ 
		return msec;
	}

	void setze_msec(double d)
	{
		msec = d;
	}

	void ausdrucken(ZEITSPANNE* z)
	{
		int summe;
		if (z != nullptr)
		{
			summe = zeit + z->ermittle_startzeit();
		}
		else
		{
			summe = zeit;
		}
		std::cout << "Zeit: " << summe << std::endl;
	}
};

class PART : public ZEITSPANNE
{
protected:
	bool selektiert = false;
	std::string name = "Part";

public:
	void setze_namen(std::string s)
	{
		name = s;
	}

	virtual void grenzen_selbst_festlegen() {};

	virtual void ausdrucken() {};

	virtual bool alles_abgemeldet() 
	{
		return true;
	}

	virtual bool ist_midipart() { return false; }

	virtual bool ist_veraendert() { return false; };

	virtual void erklaere_fuer_unveraendert() {};

	virtual std::shared_ptr<MIDIEREIGNIS> suche_ereignis(int, DWORD) { return nullptr;  }

	virtual void generiere_ale(std::vector<ALE>*, std::vector<std::string>*) {};

	virtual bool keine_doppelten(short)
	{
		return true;
	}

	virtual void eintrag_entfernen(int, DWORD)
	{
	}
};

/*

class PART

inherit
	ZEITSPANNE

feature {PART}

	selektiert: BOOLEAN

feature {MIDIPART, AUDIOPART}

	name: STRING

feature {ANY}

	ermittle_namen: STRING is do Result := name end

feature {AUDIOSPUR, AUDIOPART}

	setze_audiolink( clip: INTEGER_32 ) is deferred end

feature {ANY}

	ermittle_audiolink: INTEGER_32 is do Result := -1 end

feature {}

	bin_spiegel: BOOLEAN

feature {ANY}

	ist_ein_spiegel: BOOLEAN is
	do
		Result := bin_spiegel
	end

	selektieren is
	do
		selektiert := True
	end

	deselektieren is
	do
		selektiert := False
	end

	umschalten is
	do
		selektiert := not selektiert
	end

	ist_selektiert: BOOLEAN is
	do
		Result := selektiert
	end


feature {PART}

	spurnummer: INTEGER_32
	partnummer: INTEGER_32

feature {MIDISPUR}

	nummern_neu_setzen( sn, pn: INTEGER_32 ) is
	do
		spurnummer := sn
		partnummer := pn
	end

	ermittle_spurnummer: INTEGER_32 is
	do
		Result := spurnummer
	end

	ermittle_partnummer: INTEGER_32 is
	do
		Result := partnummer
	end

feature {ANY}

	ermittle_anzahl_eintraege: INTEGER_32 is deferred end
	ermittle_eintrag( i: INTEGER_32 ): MIDIEREIGNIS is deferred end
	erster_eintrag: MIDIEREIGNIS is deferred end
	ermittle_stoppzeit_letztes_ereignis( kontext: ZEITSPANNE ): INTEGER_32 is deferred end

	als_midipart( ms: MIDISPUR ): MIDIPART is deferred end
	als_audiopart( ms: AUDIOSPUR ): AUDIOPART is deferred end

feature {MIDISPUR}

	als_spiegelpart( ms: MIDISPUR ): SPIEGELPART is deferred end

feature {MIDIDATEN, MIDISPUR, PARTSCHNEIDER, ZEITMAPPER}


	--suche_aktive_taste( zeit, ton: INTEGER_32 ): MIDIEREIGNIS is deferred end
	aktivierte_taste( zeit, ton: INTEGER_32; kanal: INTEGER_8 ): MIDIEREIGNIS is deferred end

feature {SPUR}


	laden( file: BINARY_FILE_READ ): BOOLEAN is deferred end
	speichern( file: BINARY_FILE_WRITE ) is deferred end

feature {ENSEMBLE}

	setze_namen(  p: POINTER  ) is do end

-- CHECKS ---

feature {MIDISPUR}

feature {ANY}

	ausdrucken is do end
	array_ermitteln: MIDIARRAY is do Result := Void end

	ermittle_ppp( num: INTEGER_32 ): INTEGER_32 is deferred end
	setze_ppp( num, wert: INTEGER_32 ) is deferred end
	ppps_einfrieren is deferred end

end -- class PART

*/

class PROTOMIDIPART : public PART
{
protected:
	bool parameter_veraendert = false;

};

/*

class PROTOMIDIPART

inherit
	PART

feature {ANY}

	als_audiopart( ms: AUDIOSPUR ): AUDIOPART is do Result := Void end

feature {AUDIOSPUR, AUDIOPART}

	setze_audiolink( clip: INTEGER_32 ) is do end

feature {ANY}

	oktave, halbton, veloplus, velobereich, tickdelay, laengenmod, lautstaerke, panorama, programm: INTEGER_32

	ermittle_ppp( num: INTEGER_32 ): INTEGER_32 is
	do
		inspect num
			when 0 then Result := oktave
			when 1 then Result := halbton
			when 2 then Result := veloplus
			when 3 then Result := velobereich
			when 4 then Result := tickdelay
			when 5 then Result := laengenmod
			when 6 then Result := lautstaerke
			when 7 then Result := panorama
			when 8 then Result := programm
		end
	end

	setze_ppp( num, wert: INTEGER_32 ) is
	do
		inspect num
			when 0 then oktave := wert
			when 1 then halbton := wert
			when 2 then veloplus := wert
			when 3 then velobereich := wert
			when 4 then tickdelay := wert
			when 5 then laengenmod := wert
			when 6 then lautstaerke := wert
			when 7 then panorama := wert
			when 8 then programm := wert
		end
		parameter_veraendert := True
	end

	neue_parameter is
	do
		programm := -1
		parameter_veraendert := True
	end

	kopiere_parameter( p: PROTOMIDIPART ) is
	do
		oktave := p.oktave
		halbton := p.halbton
		programm := p.programm
		veloplus := p.veloplus
		velobereich := p.velobereich
	end

feature {SPUR}

	generiere_ale( a: FAST_ARRAY[INTEGER_32]; s: STRING ) is deferred end

	laden( file: BINARY_FILE_READ ): BOOLEAN is deferred end
	speichern( file: BINARY_FILE_WRITE ) is deferred end

end -- class PROTOMIDIPART

*/

class SPUR
{
protected:
	std::vector<std::shared_ptr<PART>> daten;
	int spurnummer = 0;
	bool bin_masterspur = false;
	std::string name = "Spur";
	bool spurparameter_veraendert = false;

public:
	SPUR()
	{
		daten.reserve(16);
	}

	virtual bool ist_midispur() { return false;  }

	std::shared_ptr<PART> suche_ersten_part()
	{
		assert(!daten.empty());
		return daten.front();
	}

	std::shared_ptr<PART> suche_part_1(int zeit)
	{
		std::shared_ptr<PART> pp = nullptr;
		for (int i = 0; i < daten.size(); i++)
		{
			std::shared_ptr<PART> p = daten[i];
			if ((zeit >= p->ermittle_startzeit()) && (zeit < p->ermittle_stoppzeit()))
			{
				pp = p;
			}
			if (pp != nullptr) break;
		}
		return pp;
	}

	void ausdrucken()
	{
		std::cout << "Beginn Spur " << name << " \n";

		for (auto it = daten.begin(); it != daten.end(); ++it)
		{
			(*it).get()->ausdrucken();
		}

		std::cout << "Ende Spur " << name << " \n";
	}

	bool alles_abgemeldet()
	{
		bool result = false;

		for (auto it = daten.begin(); it != daten.end(); ++it)
		{
			result |= (*it).get()->alles_abgemeldet();
		}
	}

	virtual void sortieren() {}

	virtual bool keine_doppelten(short)
	{
		return true;
	}

	void generiere_ale() 
	{
		bool irgendein_array_veraendert = false;
		int n = (int) daten.size();
		for (int i = 0; i < n; i++)
		{
			if (daten[i]->ist_veraendert() || spurparameter_veraendert)	irgendein_array_veraendert = true;
		}
		spurparameter_veraendert = false;

		if (irgendein_array_veraendert)
		{
			assert(spurnummer >= 0);
			assert(spurnummer < MAXSPUREN);
			std::vector<ALE>*			ale_a = ermittle_ALEZeiger(spurnummer);
			std::vector<std::string>*	ale_s = ermittle_ALENamen(spurnummer);

			if (ale_a == nullptr)
			{
				ale_a = new std::vector<ALE>;
				ale_a->reserve(128);
				setze_ALEZeiger(ale_a, spurnummer);

				ale_s = new std::vector<std::string>;
				setze_ALENamen(ale_s, spurnummer);
			}
			else
			{
				ale_a->clear();
				ale_a->reserve(128);
				ale_s->clear();
			}

			// ale_vorbereiten();
			for (int i = 0; i < n; i++)
			{
				daten[i]->generiere_ale(ale_a, ale_s);
			}
			for (int i = 0; i < n; i++)
			{
				daten[i]->erklaere_fuer_unveraendert();
			}
		}
	}

	void reduzieren()
	{
		std::vector<std::shared_ptr<PART>> neue_daten;
		neue_daten.reserve(daten.size());
		for (int i = 0; i < daten.size(); i++)
		{
			std::shared_ptr<PART> p = daten[i];
			if (p != nullptr)
			{
				neue_daten.push_back(p);
			}
		}
		daten.swap(neue_daten);
	}

	virtual void ordnen(ENSEMBLE*) {}

};

/*

class SPUR

feature {ANY}

	ist_midispur: BOOLEAN is
	do
		Result := False
	end

	ist_audiospur: BOOLEAN is
	do
		Result := False
	end

feature {ANY}

	make_data is
	do
		create daten.with_capacity( 16 )
	end

	als_midispur: MIDISPUR is deferred end
	als_audiospur: AUDIOSPUR is deferred end

feature {ANY}


	setze_spurnamen( s: STRING ) is
	require
		s /= Void
	do
		name.copy( s )
	end

	ermittle_spurnamen: STRING is
	do
		Result := name
	end

feature {SPUR, ENSEMBLE}

	anhaengen( p: PART ) is do daten.add_last( p ) end

	ermittle_outport: INTEGER_32 is deferred end
	ermittle_inport: INTEGER_32 is deferred end
	ermittle_outkanal: INTEGER_32 is deferred end
	ermittle_inkanal: INTEGER_32 is deferred end
	setze_outport( p: INTEGER_32 ) is deferred end
	setze_inport( p: INTEGER_32 ) is deferred end
	setze_outkanal( k: INTEGER_32 ) is deferred end
	setze_inkanal( k: INTEGER_32 ) is deferred end

feature {MIDISPUR}
	ermittle_tickbasis: INTEGER_32 is
	external "C" alias "die_Tickbasis_ermitteln" end

feature {ANY}

	ermittle_anzahl_eintraege: INTEGER_32 is do Result := daten.count end

	ermittle_eintrag( i: INTEGER_32 ): PART is do Result := daten @ i end

	ermittle_spurlaenge: INTEGER_32 is
	local
		z: INTEGER_32
	do
		if
			not daten.is_empty
		then
			z := daten.last.ermittle_stoppzeit_letztes_ereignis( daten.last )
			Result := ( ermittle_tickbasis * 4 ) + z.max( daten.last.ermittle_stoppzeit )
		else
			Result := ermittle_tickbasis * 4
		end
	end

feature {ENSEMBLE, SMFIO, PARTSCHNEIDER, ZEITMAPPER}

	nur_ein_part: BOOLEAN is do Result := ( daten.count = 1 ) end

	neuer_part( me: ENSEMBLE; sz, ez: INTEGER_32 ): PART is deferred end

feature {ENSEMBLE}

	zeitsperre( t: ZEITMAPPER ) is do end

	zeitstreckung( e: ENSEMBLE; t: ZEITMAPPER ): BOOLEAN is do Result := True end

feature {}

	mein_bearbeiter: PARTBEARBEITER

feature {SPIEGELPART}

	spiegelpart_austauschen( sp: SPIEGELPART; mp: MIDIPART) is
	require
		daten.fast_occurrences( sp ) = 1
	local
		index: INTEGER_32
	do
		index := daten.first_index_of( sp )
		check index >= 0 end
		check index < daten.count end
		daten.put( mp, index )
	ensure
		daten.fast_occurrences( mp ) = 1
	end

-- ## Struktur ## --

feature {PARTSCHNEIDER}

	part_anhaengen( p: PART ) is
	do
		daten.add_last( p )
	end

-- ## Suchen ## --

feature {ANY}

	suche_part_2( startzeit, stoppzeit: INTEGER_32 ): PART is
	local
		i: INTEGER_32; p, pp: PART
	do
		from
			i := 0
			pp := Void
		until
			i >= daten.count or pp /= Void
		loop
			p := daten @ i
			if
				p.ermittle_startzeit < stoppzeit and p.ermittle_stoppzeit >= startzeit
			then
				pp := p
			end
			i := i + 1
		end
		Result := pp
	end

	finde_part( zeit: INTEGER_32 ): BOOLEAN is
	local
		i: INTEGER_32; p: PART; gefunden: BOOLEAN
	do
		gefunden := False
		from
			i := 0
		until
			i >= daten.count or gefunden = True
		loop
			p := daten @ i
			if
				zeit >= p.ermittle_startzeit and zeit < p.ermittle_stoppzeit
			then
				if
					not p.ist_selektiert
				then
					p.selektieren
				end
				gefunden := True
			end
			i := i + 1
		end
		Result := gefunden
	end

	selektiere_part( zeit: INTEGER_32 ): BOOLEAN is
	local
		p: PART
	do
		p := suche_part_1( zeit )
		if
			p /= Void
		then
			if
				p.ist_selektiert
			then
				p.deselektieren
			else
				p.selektieren
			end
			Result := True
		else
			Result := False
		end
	end

	alle_parts_deselektieren is
	do
		daten.do_all( agent {PART}.deselektieren )
	end

feature {MIDIDATEN, ENSEMBLE}

	setze_ale_laenge( i: INTEGER_32; j: INTEGER_32 ) is external "C" alias "setze_ALELaenge" end
	setze_ale_namen( s: POINTER; j: INTEGER_32 ) is external "C" alias "setze_ALENamen" end
	setze_ale_zeiger( s: POINTER; j: INTEGER_32 ) is external "C" alias "setze_ALEZeiger" end
	setze_ale_id( i: INTEGER_32; j: INTEGER_32 ) is external "C" alias "setze_ALEID" end

	ale_a: FAST_ARRAY[INTEGER_32]
	ale_s: STRING

feature {SPUR}

	ale_vorbereiten is deferred end

feature {}

	genid: INTEGER_32

feature {MIDIDATEN, ENSEMBLE}

		setze_ale_laenge( ale_a.count // 4, index )
		genid := genid + 1
		if genid > 10000 then genid := 0 end
		setze_ale_id( genid, index )

		if
			not ale_a.is_empty
		then
			setze_ale_zeiger( ale_a.to_external, index )
			setze_ale_namen( ale_s.to_external, index )
		end
	end

	selektierte_parts_entfernen( e: ENSEMBLE ) is deferred end

feature {MIDIDATEN}

	suche_vorigen_part( p1: PART ): PART is
	require
		p1 /= Void
	local
		i: INTEGER_32; gefunden: BOOLEAN; p2: PART
	do
		from
			i := 0
			gefunden := False
		until
			i >= daten.count or gefunden
		loop
			p2 := daten @ i
			if
				p2 = p1
			then
				if
					i > 0
				then
					Result := daten @ ( i - 1 )
				else
					Result := Void
				end
			else
				Result := Void
			end
			gefunden := ( Result /= Void )
			i := i + 1
		end
	ensure
		Result /= p1
	end

	suche_naechsten_part( p1: PART ): PART is
	require
		p1 /= Void
	local
		i: INTEGER_32; gefunden: BOOLEAN; p2: PART
	do
		from
			i := 0
			gefunden := False
		until
			i >= daten.count or gefunden
		loop
			p2 := daten @ i
			if
				p2 = p1
			then
				if
					i < daten.count - 1
				then
					Result := daten @ ( i + 1 )
				else
					Result := Void
				end
			else
				Result := Void
			end
			gefunden := ( Result /= Void )
			i := i + 1
		end
	ensure
		Result /= p1
	end

-- ************************ LADE- UND SPEICHERFUNKTION *************************

feature {ENSEMBLE}

	laden( file: BINARY_FILE_READ ): BOOLEAN is deferred end
	speichern( file: BINARY_FILE_WRITE ) is deferred end
	nummern_neu_setzen( sn: INTEGER_32 ) is deferred end

-- CHECKS

feature {ANY}

feature {SPURARRAY}

	referenznummern_aktualisieren( me: SPURARRAY ) is deferred end
	referenzen_aktualisieren( me: SPURARRAY ) is deferred end

end -- class SPUR

*/
