#pragma once

#include <assert.h>

#include "Ensemble.h"

class ABSOLUTIST
{

};
/*

class ABSOLUTIST
inherit
EREIGNISSUCHER redefine make, initialisieren, aktualisieren end

creation{ ENSEMBLE, ZEITMAPPER }
make

feature{}

tick_des_letzten_tempowechsels: INTEGER_32
msec_des_letzten_tempowechsels, tempoverfolgung, ticks_pro_minute, msec_pro_tick_altes_tempo, msec_pro_tick : REAL_64

ermittle_tickbasis : INTEGER_32 is
external "C" alias "die_Tickbasis_ermitteln" end

feature{ ANY }

initialisieren is
do
Precursor
tick_des_letzten_tempowechsels : = 0
msec_des_letzten_tempowechsels : = 0.0
tempoverfolgung : = 120.0
ticks_pro_minute : = tempoverfolgung * ermittle_tickbasis.to_real_64
msec_pro_tick_altes_tempo : = 60000.0 / ticks_pro_minute
msec_pro_tick : = msec_pro_tick_altes_tempo
end

feature{ MIDIENSEMBLE }

make(ms : MIDISPUR) is
do
Precursor(ms)
initialisieren
end

feature{}

-- void Absolutzaehler::initialisieren()
-- {
	--Tick_des_letzten_Tempowechsels = 0;
	--Msec_des_letzten_Tempowechsels = 0.0;
	--
		--Tempoverfolgung = 120.0;
	--double TicksProMinute = Tempoverfolgung * (float)TICKBASIS;
	--msec_pro_tick = msec_pro_tick_altes_tempo = 60000.0f / TicksProMinute;
	--}
--
-- void Absolutzaehler::aktualisieren()
-- {
	--MIDIIterator::aktualisieren();
	--if (zu_initialisieren) Absolutzaehler::initialisieren();
	--}

aktualisieren is
do
Precursor
if
zu_initialisieren
then
initialisieren
end
end
--
-- void Absolutzaehler::berechne_neues_Tempo(ALE * a)
-- {
	--int Zeit = a->_zeit;
	--Msec_des_letzten_Tempowechsels += (double)(Zeit - Tick_des_letzten_Tempowechsels) * msec_pro_tick;
	--Tick_des_letzten_Tempowechsels = Zeit;
	--Tempoverfolgung = a->_aux / 1000.0f; // das sind BeatsPerMinute
	--double TicksProMinute = Tempoverfolgung * (float)TICKBASIS;
	--msec_pro_tick_altes_tempo = msec_pro_tick;
	--msec_pro_tick = 60000.0f / TicksProMinute;
	--}
berechne_neues_tempo(me: MIDIEREIGNIS) is
local
zeit : INTEGER_32; delta: REAL_64
do
zeit : = me.ermittle_absolute_zeit(meinpart)
delta : = (zeit - tick_des_letzten_tempowechsels) * msec_pro_tick
msec_des_letzten_tempowechsels : = msec_des_letzten_tempowechsels + delta
tick_des_letzten_tempowechsels : = zeit
tempoverfolgung : = me.ermittle_info.to_real_64 / 1000.0
ticks_pro_minute : = tempoverfolgung * ermittle_tickbasis.to_real_64
msec_pro_tick_altes_tempo : = msec_pro_tick
msec_pro_tick : = 60000.0 / ticks_pro_minute
end

-- void Absolutzaehler::setze_auf_0()
-- {
	--ALE * a = NULL;
	--initialisieren();
	--a = ErsterEintrag(true);
	--while (a)
		--{
		--if (a->_zeit > 0) break;
		--if ((a->_botschaft & 0xFF) == 0x51)
			--{
			--berechne_neues_Tempo(a);
			--}
		--a = MIDIIterator::NaechsterEintrag();
		--}
	--neu_gestartet = true;
	--}
setze_auf_0 is
local
me : MIDIEREIGNIS
do
me : = Void
initialisieren
from
me : = erster_eintrag(True)
until
me = Void
loop
if
me.ermittle_absolute_zeit(meinpart) > 0
then
me : = Void
else
if
me.ermittle_status = 0x0051
then
berechne_neues_tempo(me)
end
me : = naechster_eintrag
end
end
neu_gestartet : = True
end

-- double Absolutzaehler::setze_auf_Tick(const int Suchtick)
-- {
	--ALE * a = NULL;
	--
		-- if (Suchtick <= 0) { setze_auf_0(); return 0.0; }
	--
		-- if (neu_gestartet || Suchtick < Tick_des_letzten_Tempowechsels)
		--{
		-- //LOG(ITER, "initialisieren ...\n");
			--initialisieren();
		--a = ErsterEintrag(true);
		--neu_gestartet = false;
		--}
	-- else
		-- {
		--a = &MeinMIDIArray[aktueller_Index];
		--}
	--
		-- while (a)
		--{
		--if (a->_zeit > Suchtick) break;
		--
			-- if ((a->_botschaft & 0xFF) == 0x51)
			--{
			--berechne_neues_Tempo(a);
			--}
		--a = MIDIIterator::NaechsterEintrag();
		--}
	-- //LOG(ITER, "Msec/Tick des letzten Tempowechsels = %f, %d [%f]\n", 
		-- //Msec_des_letzten_Tempowechsels, Tick_des_letzten_Tempowechsels, msec_pro_tick);
		-- return Msec_des_letzten_Tempowechsels + (double)(Suchtick - Tick_des_letzten_Tempowechsels) * msec_pro_tick;
	--}

setze_auf_tick(suchtick: INTEGER_32) : REAL_64 is
local
me : MIDIEREIGNIS
do
me : = Void
if
suchtick <= 0
then
setze_auf_0
Result : = 0.0
else
if
neu_gestartet or suchtick < tick_des_letzten_tempowechsels
	then
	initialisieren
	me : = erster_eintrag(True)
	neu_gestartet : = False
else
me : = meinpart.ermittle_eintrag(aktueller_index)
end
from
until
me = Void
loop
if
me.ermittle_absolute_zeit(meinpart) > suchtick
then
me : = Void
else
if
me.ermittle_status = 0x0051
then
berechne_neues_tempo(me)
end
me : = naechster_eintrag
end
end
end
Result : = msec_des_letzten_tempowechsels + (suchtick - tick_des_letzten_tempowechsels) * msec_pro_tick
end

setze_auf_msec(suchzeit : REAL_64) : INTEGER_32 is
local
me : MIDIEREIGNIS
do
if
suchzeit <= 0.0
then
setze_auf_0
Result : = 0
else
if
neu_gestartet or suchzeit < msec_des_letzten_tempowechsels
	then
	initialisieren
	me : = erster_eintrag(True)
	neu_gestartet : = False
else
me : = meinpart.ermittle_eintrag(aktueller_index)
end
from
until
me = Void
loop
if
me.ermittle_status = 0x0051
then
berechne_neues_tempo(me)
end
if
msec_des_letzten_tempowechsels > suchzeit
then
me : = Void
else
me : = naechster_eintrag
end
end
end
Result : = tick_des_letzten_tempowechsels + ((suchzeit - msec_des_letzten_tempowechsels) / msec_pro_tick_altes_tempo).force_to_integer_32
end
-- int Absolutzaehler::setze_auf_Msec(const double Suchzeit)
-- {
	--ALE * a = NULL;
	--
		-- if (Suchzeit <= 0) { setze_auf_0(); return 0; }
	--
		-- if (neu_gestartet || Suchzeit < Msec_des_letzten_Tempowechsels)
		--{
		-- //LOG(ITER, "initialisieren ...\n");
			--initialisieren();
		--a = ErsterEintrag(true);
		--neu_gestartet = false;
		--}
	-- else
		-- {
		--a = &MeinMIDIArray[aktueller_Index];
		--}
	--
		-- while (a)
		--{
		--int at = Tick_des_letzten_Tempowechsels;
		--double am = Msec_des_letzten_Tempowechsels;
		--
			-- if ((a->_botschaft & 0xFF) == 0x51)
			--{
			--berechne_neues_Tempo(a);
			--}
		--
			-- if (Msec_des_letzten_Tempowechsels > Suchzeit)
			--{
			-- //LOG(ITER, "Msec/Tick des letzten Tempowechsels = %f, %d [%f] (1)\n", am, at, msec_pro_tick_altes_tempo);
				-- return at + (int)((Suchzeit - am) / msec_pro_tick_altes_tempo);
			--}
		--
			--a = MIDIIterator::NaechsterEintrag();
		--}
	-- //LOG(ITER, "Msec des letzten Tempowechsels = %f\n", Msec_des_letzten_Tempowechsels);
		-- //LOG(ITER, "Tick des letzten Tempowechsels = %d\n", Tick_des_letzten_Tempowechsels);
		-- return Tick_des_letzten_Tempowechsels + (int)((Suchzeit - Msec_des_letzten_Tempowechsels) / msec_pro_tick);
	--}

feature{ ANY }

--DLLIMPORT double Tick_zu_Msec(Absolutzaehler * a, int tick)
-- {
	-- //LOG(ITER, "setze auf Tick %d ...\n", tick);
		--a->aktualisieren();
	--return a->setze_auf_Tick(tick);
	--}

tick_zu_msec(t: INTEGER_32) : REAL_64 is
do
aktualisieren
Result : = setze_auf_tick(t)
end

msec_zu_tick(t : REAL_64) : INTEGER_32 is
do
aktualisieren
Result : = setze_auf_msec(t)
end

feature{}

--neuer_masteriterator_absolut : POINTER is external "C" end !!!!!!!!!!!!!!!!!!!!!!!!
--masteriterator_absolut_beendet(p : POINTER) is external "C" end !!!!!!!!!!!!!!!!!!!!!!!
--masteriterator_tick_zu_msec(p : POINTER; t: INTEGER_32) : REAL_64 is external "C" end !!!!!!!!!!!!!!!!!!!!
--masteriterator_msec_zu_tick(p : POINTER; t: REAL_64) : INTEGER_32 is external "C" end !!!!!!!!!!!!!!!!!!!!

end-- class ABSOLUTIST
*/

class MIDIDATENGENERATOR
{
private:
	std::shared_ptr<ENSEMBLE>	fokussiertes_ensemble;
	std::shared_ptr<MIDISPUR>	fokussierte_masterspur;
	std::shared_ptr<SPUR>		fokussierte_spur;
	std::shared_ptr<PART>		fokussierter_part;
	std::shared_ptr<MIDIARRAY>	fokussiertes_midiarray;

	std::vector<std::shared_ptr<ENSEMBLE>> undo_ensembles;
	std::vector<std::string> undo_namen;

	std::vector<std::shared_ptr<ENSEMBLE>> redo_ensembles;
	std::vector<std::string> redo_namen;

	EREIGNISEINFUEGER* mein_einfueger = nullptr;

public:
	MIDIDATENGENERATOR()
	{
		erzeuge_minimalarray();
	};

	void erzeuge_minimalarray()
	{
		if (undo_namen.empty()) undo_namen.reserve(10);
		if (redo_namen.empty()) redo_namen.reserve(10);

		fokussiertes_ensemble = std::make_shared<ENSEMBLE>();
		fokussierte_masterspur = fokussiertes_ensemble->neue_midispur();
		fokussierte_spur = fokussiertes_ensemble->neue_midispur();
		fokussierter_part = fokussierte_spur->suche_ersten_part();
		fokussierter_part->grenzen_selbst_festlegen();
		/*
		fokussiertes_midiarray = fokussierter_part->array_ermitteln();
		// if (fokussiertes_midiarray != nullptr) return fokussiertes_midiarray.leser_auswerfen(); else Result : = Void end
		*/
	}
	/*
	EREIGNISEINFUEGER* einfueger_auswerfen()
	{
		std::shared_ptr<MIDISPUR> upcastPtr = std::static_pointer_cast<MIDISPUR>(fokussierte_spur);
		mein_einfueger = new EREIGNISEINFUEGER(fokussiertes_ensemble, upcastPtr);
		return mein_einfueger;
	}

	void einfueger_abmelden()
	{
		delete mein_einfueger;
		mein_einfueger = nullptr;
	}
	*/
	void ausdrucken()
	{
		fokussiertes_ensemble->ausdrucken();
	}

	ENSEMBLE* ermittle_ensemble()
	{
		return fokussiertes_ensemble.get();
	}

	void generiere_ale()
	{
		assert(fokussiertes_ensemble != nullptr);
		for (int n = 0; n < fokussiertes_ensemble->arraylaenge(); n++)
		{
			std::shared_ptr<SPUR> s = fokussiertes_ensemble->eintrag(n);
			s->generiere_ale();
		}
	}
};
	/*
	ENSEMBLE* ermittle_ensemble()
	{	
		assert(fokussiertes_ensemble  != nullptr);
		assert(fokussierte_masterspur != nullptr)
		assert(fokussiertes_midiarray != nullptr)
		
			fokussiertes_ensemble /= Void
fokussierte_masterspur /= Void
fokussiertes_midiarray = Void
do
end

};
*/
/*

// Mididaten.h

#pragma once

#include <string>

#include "Ensemble.h"

Arrayleser* erzeuge_minimalarray();

erzeuge_minimalarray: ARRAYLESER is
do
if
undo_namen = Void
then
create undo_namen.with_capacity(10)
end
if
redo_namen = Void
then
create redo_namen.with_capacity(10)
end
create fokussiertes_ensemble.make
fokussierte_masterspur : = fokussiertes_ensemble.neue_midispur
fokussierte_spur : = fokussiertes_ensemble.neue_midispur
fokussierter_part : = fokussierte_spur.suche_ersten_part
fokussierter_part.grenzen_selbst_festlegen
fokussiertes_midiarray : = fokussierter_part.array_ermitteln
if fokussiertes_midiarray /= Void then Result : = fokussiertes_midiarray.leser_auswerfen else Result : = Void end
end
};
*/
/*

class MIDIDATEN

creation {ANY}

	make

feature {ANY}

	make is
	do
	end

-- *****************************************************************************

	n_max_undo: INTEGER_32 is do Result := 10 end

feature {}

	ausgabestring: STRING

feature {ANY}

	erzeuge_minimalarray: ARRAYLESER is
	do
		if
			undo_namen = Void
		then
			create undo_namen.with_capacity( 10 )
		end
		if
			redo_namen = Void
		then
			create redo_namen.with_capacity( 10 )
		end
		create fokussiertes_ensemble.make
		fokussierte_masterspur := fokussiertes_ensemble.neue_midispur
		fokussierte_spur := fokussiertes_ensemble.neue_midispur
		fokussierter_part := fokussierte_spur.suche_ersten_part
		fokussierter_part.grenzen_selbst_festlegen
		fokussiertes_midiarray := fokussierter_part.array_ermitteln
		if fokussiertes_midiarray /= Void then Result := fokussiertes_midiarray.leser_auswerfen else Result := Void end
	end

	ermittle_fokusarray: MIDIARRAY is
	require
		fokussierter_part /= Void
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
	do
		Result := fokussiertes_midiarray
	end

	array_fokussieren: ARRAYLESER is
	require
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
	local
		mp: MIDIPART
	do
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
			fokussierter_part := mp
			fokussiertes_midiarray := mp.mein_array
		end
		if fokussiertes_midiarray /= Void then Result := fokussiertes_midiarray.leser_auswerfen else Result := Void end
	ensure
		fokussierter_part /= Void
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
	end

	arrayfokussierung_aufheben is
	do
		if fokussiertes_midiarray /= Void then fokussiertes_midiarray.leser_abmelden fokussiertes_midiarray := Void end
	end

	ermittle_fokuspart: PART is
	require
		fokussierter_part /= Void
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
	do
		Result := fokussierter_part
	end

	part_fokussieren( tick: INTEGER_32) is
	require
		fokussierte_spur /= Void
		fokussiertes_midiarray = Void
	local
		p: PART
	do
		p := fokussierte_spur.suche_part_1( tick )
		if
			p = Void
		then
			p := fokussierte_spur.suche_ersten_part
		end
		if
			p /= Void
		then
			fokussierter_part := p
		end
	ensure
		fokussierter_part /= Void
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
	end

	vorigen_part_fokussieren( spiegel_miteinbeziehen: BOOLEAN ): BOOLEAN is
	require
		fokussierter_part /= Void
		fokussierte_spur /= Void
		fokussiertes_midiarray = Void
	local
		p: PART
		gefunden: BOOLEAN
	do
		gefunden := False
		from
			p := fokussierter_part
		until
			p = Void or gefunden = True
		loop
			p := fokussierte_spur.suche_vorigen_part( p )
			if
				p /= Void
			then
				if
					spiegel_miteinbeziehen or not p.ist_ein_spiegel
				then
					fokussierter_part := p
					gefunden := True
				end
			end
			Result := gefunden
		end
	ensure
		fokussierter_part /= Void
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
		Result = True implies fokussierter_part /= old fokussierter_part
	end

	naechsten_part_fokussieren( spiegel_miteinbeziehen: BOOLEAN ): BOOLEAN is
	require
		fokussierter_part /= Void
		fokussierte_spur /= Void
		fokussiertes_midiarray = Void
	local
		p: PART
		gefunden: BOOLEAN
	do
		gefunden := False
		from
			p := fokussierter_part
		until
			p = Void or gefunden = True
		loop
			p := fokussierte_spur.suche_naechsten_part( p )
			if
				p /= Void
			then
				if
					spiegel_miteinbeziehen or not p.ist_ein_spiegel
				then
					fokussierter_part := p
					gefunden := True
				end
			end
		end
		Result := gefunden
	ensure
		fokussierter_part /= Void
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
		Result = True implies fokussierter_part /= old fokussierter_part
	end

	partfokussierung_aufheben: INTEGER_32 is
	local
		z: INTEGER_32
	do
		z := fokussierter_part.ermittle_startzeit
		fokussierter_part := Void
		Result := z
	end

	spur_fokussieren( n: INTEGER_32) is
	require
		fokussierter_part = Void
		fokussiertes_midiarray = Void
	do
		fokussierte_spur := fokussiertes_ensemble.aktuelle_spur_aendern( n )
	end

	enthaelt_spur_audio( n: INTEGER_32): BOOLEAN is
	do
		Result := fokussiertes_ensemble.enthaelt_spur_audio( n )
	end

	suche_part_1( tick, spur: INTEGER_32 ): PART is
	local
		s: SPUR; p: PART
	do
		s := fokussiertes_ensemble.ermittle_spur( spur )
		p := s.suche_part_1( tick )
		Result := p
	end

	suche_part_2( starttick, stopptick, spur: INTEGER_32 ): PART is
	local
		s: SPUR; p: PART
	do
		s := fokussiertes_ensemble.ermittle_spur( spur )
		p := s.suche_part_2( starttick, stopptick )
		Result := p
	end

	arrangierarbeit( tick, spur, aktion: INTEGER_32 ): BOOLEAN is
	require
		fokussiertes_ensemble /= Void
		fokussierte_masterspur /= Void
		fokussierter_part = Void
		fokussiertes_midiarray = Void
	local
		gefunden: BOOLEAN; s: SPUR
	do
		gefunden := False
		s := fokussiertes_ensemble.ermittle_spur( spur )
		if
			s /= Void
		then
			inspect aktion
			when 0 then -- Select
				gefunden := s.selektiere_part( tick )
			when 1..2 then -- Duplicate, Shift
				gefunden := s.finde_part( tick )
			when 5..8 then -- Size, Draw, Erase, Repeat
				gefunden := s.finde_part( tick )
			when 9 then -- Merge
				gefunden := s.finde_part( tick )
			end
		end
		Result := gefunden
	end

	partarbeit( tick, spur, aktion: INTEGER_32 ): BOOLEAN is
	require
		fokussiertes_ensemble /= Void
		fokussierte_masterspur /= Void
		fokussierter_part = Void
		fokussiertes_midiarray = Void
	do
	end

	notenarbeit( tick, ton, aux1, aux2, aktion: INTEGER_32 ): BOOLEAN is
	require
		fokussierter_part /= Void
		fokussiertes_midiarray = Void
	local
		gefunden: BOOLEAN; mp: MIDIPART
	do
		if
			fokussierte_spur.ist_midispur
		then
			if
				not fokussierter_part.ist_ein_spiegel
			then
				mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
				fokussiertes_midiarray := mp.mein_array
			end
		end
		gefunden := False
		-- check fokussiertes_midiarray /= Void end
		if
			fokussiertes_midiarray /= Void and tick >= fokussierter_part.ermittle_startzeit and tick < fokussierter_part.ermittle_stoppzeit
		then
			inspect aktion
			when 0 then -- Select
				gefunden := fokussiertes_midiarray.selektiere_ton( tick, ton, fokussierter_part.ermittle_startzeit, fokussierter_part.ermittle_stoppzeit, True )
			when 1..2 then -- Duplicate, Shift
				gefunden := fokussiertes_midiarray.selektiere_ton( tick, ton, fokussierter_part.ermittle_startzeit, fokussierter_part.ermittle_stoppzeit, False )
			when 3..4 then
				gefunden := fokussiertes_midiarray.finde_ton( tick, ton, fokussierter_part.ermittle_startzeit, fokussierter_part.ermittle_stoppzeit )
			when 5 then -- Size
				gefunden := fokussiertes_midiarray.selektiere_ton( tick, ton, fokussierter_part.ermittle_startzeit, fokussierter_part.ermittle_stoppzeit, False )
			when 6 then
				gefunden := fokussiertes_midiarray.zeichne_ton( tick, ton, aux1, aux2, fokussierter_part.ermittle_startzeit, fokussierter_part.ermittle_stoppzeit )
			when 7 then
				gefunden := fokussiertes_midiarray.loesche_ton( tick, ton, fokussierter_part.ermittle_startzeit, fokussierter_part.ermittle_stoppzeit )
			end
		end
		fokussiertes_midiarray := Void
		Result := gefunden
	ensure
		fokussierte_spur.daten.fast_occurrences( fokussierter_part ) = 1
	end

	starttick_letzte_selektierte_taste: INTEGER_32 is
	local
		tick: INTEGER_32; e: MIDIEREIGNIS; mp: MIDIPART
	do
		check fokussiertes_midiarray = Void end
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
			fokussiertes_midiarray := mp.mein_array
		end
		check fokussiertes_midiarray /= Void end
		tick := -1
		e := fokussiertes_midiarray.finde_letzte_selektierte_taste
		if
			e /= Void
		then
			tick := e.ermittle_absolute_zeit( fokussierter_part )
		end
		fokussiertes_midiarray := Void
		Result := tick
	end

	stopptick_letzte_selektierte_taste: INTEGER_32 is
	local
		tick: INTEGER_32; e: MIDIEREIGNIS; mp: MIDIPART
	do
		check fokussiertes_midiarray = Void end
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
			fokussiertes_midiarray := mp.mein_array
		end
		check fokussiertes_midiarray /= Void end
		tick := -1
		e := fokussiertes_midiarray.finde_letzte_selektierte_taste
		if
			e /= Void
		then
			tick := e.ermittle_absolute_stoppzeit( fokussierter_part )
		end
		fokussiertes_midiarray := Void
		Result := tick
	end

	ereignisarbeit( tick, botschaft, info, stimmung, aktion: INTEGER_32 ): BOOLEAN is
	require
		fokussierter_part /= Void
	local
		gefunden: BOOLEAN; mp: MIDIPART
		me: MIDIEREIGNIS; kanal, val1, val2, val3: INTEGER_8; megen: EREIGNISGENERATOR; status: INTEGER_16
	do
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
		end
		gefunden := False
		if
			mp /= Void and fokussiertes_midiarray = Void
		then
			inspect aktion
			-- when 0 then
				-- gefunden := fokussierter_midipart.selektiere_ton( tick, ton )
			-- when 1 then
				-- gefunden := fokussierter_midipart.loesche_ton( tick, ton )
			when 2 then
				create megen.make
				status := ( botschaft & 0x000000F0 ).to_integer_16
				me := megen.generiere_midiereignis( status )

				kanal := ( botschaft & 0x0000000F ).to_integer_8
				val1 := ( ( botschaft & 0x00007F00 ) |>> 8 ).to_integer_8
				val2 := ( ( botschaft & 0x007F0000 ) |>> 16 ).to_integer_8
				val3 := ( ( botschaft & 0xFF000000 ) |>> 24 ).to_integer_8

				me.setze_kanal( kanal )
				me.setze_val1( val1 )
				me.setze_val2( val2 )
				me.setze_addens( val3 )
				me.setze_info( info )
				me.setze_stimmung( stimmung )

				gefunden := mp.zeichne_ereignis( tick, me )
			-- when 3..5 then
				-- gefunden := fokussierter_midipart.finde_ton( tick, ton )
			end
		end
		Result := gefunden
	end

	quantenarbeit( typ, quantum: INTEGER_32; bereich, attraktion, swing: REAL_32 ): BOOLEAN is
	require
		fokussierter_part /= Void
		fokussierte_spur /= Void
		fokussierte_masterspur /= Void
	local
		gefunden: BOOLEAN; quantisator: QUANTISATOR; mp: MIDIPART
	do
		gefunden := False
		if
			not	fokussierte_spur.bin_masterspur
		then
			if
				fokussierte_spur.ist_midispur
			then
				mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
				create quantisator.make( fokussierte_masterspur )
				quantisator.einstellen( quantum, attraktion, bereich, swing )
				if
					fokussiertes_midiarray = Void
				then
					inspect typ
						when 0 then
							gefunden := mp.key_ons_quantisieren( quantisator )
						when 1 then
							gefunden := mp.key_offs_quantisieren( quantisator )
					end
				end
			end
		end
		Result := gefunden
	end

	quantisiere( tick, quantum: INTEGER_32 ): INTEGER_32 is
	require
		fokussierte_masterspur /= Void
	local
		quantisator: QUANTISATOR
	do
		create quantisator.make( fokussierte_masterspur )
		quantisator.einstellen( quantum, {REAL_32 1.0}, {REAL_32 1.0}, {REAL_32 0.0} )
		Result := ( tick + quantisator.ermittle_deviation( tick ) ).max( 0 )
	end

	note_selektieren( zeit, taste: INTEGER_32 ): INTEGER_32 is
	require
		fokussierter_part /= Void
	do
		Result := 0 --fokussierter_part.note_selektieren( zeit, taste ) ?????????????????????????
	end

	tastenquadrat_selektieren( startzeit, stoppzeit, unten, oben: INTEGER_32 ) is
	require
		fokussierte_spur /= Void
		fokussierter_part /= Void
	local
		mp: MIDIPART
	do
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
			mp.tasten_selektieren( startzeit, stoppzeit, unten, oben )
		end
	end

	ermittle_undo_namen: STRING is
	require
		undo_namen /= Void
	do
		if
			not undo_namen.is_empty
		then
			create ausgabestring.copy( undo_namen.first )
			ausgabestring.prepend( "Undo: " )
			-- --ausgabestring.append( "\\tU" )
			Result := ausgabestring
		else
			Result := "Nothing to Undo"
		end
	end

	ermittle_redo_namen: STRING is
	require
		redo_namen /= Void
	do
		if
			not redo_namen.is_empty
		then
			create ausgabestring.copy( redo_namen.first )
			ausgabestring.prepend( "Redo: " )
			-- --ausgabestring.append( "\tR" )
			Result := ausgabestring
		else
			Result := "Nothing to Redo"
		end
	end

undo_stufe_anlegen( p: POINTER ) is
	local
		s: STRING; d: INTEGER_32; e: ENSEMBLE
	do
		if
			undo_ensembles = Void
		then
			create undo_ensembles.with_capacity( 10 )
		end
		if
			redo_ensembles = Void
		then
			create redo_ensembles.with_capacity( 10 )
		end
		create s.from_external_copy( p )
		if
			undo_ensembles.count > n_max_undo
		then
			d := undo_ensembles.count - n_max_undo
			undo_ensembles.remove_tail( d )
			undo_namen.remove_tail( d )
		end
		fokussiertes_ensemble.alle_referenznummern_aktualisieren
		create e.kopieren( fokussiertes_ensemble )
		-- --midifile.me.alles_ankoppeln
		undo_ensembles.add( e, 0 )
		undo_namen.add( s, 0 )
		-- --undo_namen_aktualisieren
	end

-- void Redo_Stufe_anlegen(const char* Aktionsname)
-- {
		-- #ifdef AUFRUFDEBUG
		-- printf("\nREDO-Stufe wird angelegt");
		-- #endif
--
		-- delete Redo_Ensembles[MAXUNDO - 1];
--
		-- for (int i = (MAXUNDO - 1); i > 0; i--)
		-- {
				-- Redo_Ensembles[i]       = Redo_Ensembles[i - 1];
				-- Redo_Namen[i]           = Redo_Namen[i - 1];
		-- }
--
		-- #ifdef SPEICHERDEBUG
		-- printf("\nNeues Ensemble wird erzeugt");
		-- #endif
--
		-- Redo_Ensembles[0]       = new MIDIEnsemble(false);
		-- Redo_Namen[0]           = Aktionsname;
--
		-- #ifdef SPEICHERDEBUG
		-- printf("\nEnsemble-Daten werden kopiert");
		-- #endif
--
		-- Redo_Ensembles[0]->kopiere(GlobalesMIDIEnsemble);
		-- // Redo_Namen_aktualisieren();
-- }
	-- redo_stufe_anlegen( s: STRING ) is
	-- local
		-- d: INTEGER_32; e: MIDIENSEMBLE
	-- do
		-- if
			-- redo_ensembles.count > n_max_undo
		-- then
			-- d := redo_ensembles.count - n_max_undo
			-- redo_ensembles.remove_tail( d )
			-- redo_namen.remove_tail( d )
		-- end
		-- midifile.me.alle_referenznummern_aktualisieren
		-- create e.kopieren( midifile.me )
		-- --midifile.me.alles_ankoppeln
		-- --e.alles_ankoppeln
		-- redo_ensembles.add( e, 0 )
		-- redo_namen.add( s, 0 )
	-- end

-- void Undo_Stufen_loeschen()
-- {
		-- for (int i = 0; i < MAXUNDO; i++)
		-- {
				-- delete Undo_Ensembles[i];
				-- Undo_Ensembles[i] = NULL;
				-- Undo_Namen[i] = NULL;
				-- delete Redo_Ensembles[i];
				-- Redo_Ensembles[i] = NULL;
				-- Redo_Namen[i] = NULL;
		-- }
		-- // Undo_Namen_aktualisieren();
		-- // Redo_Namen_aktualisieren();
-- }
	-- undo_stufen_loeschen is
	-- do
		-- undo_ensembles.clear_count
		-- undo_namen.clear_count
	-- end
 --
-- void Undo_ausfuehren()
-- {
		-- #ifdef AUFRUFDEBUG
		-- printf("\nUNDO wird jetzt ausgefuehrt");
		-- #endif
--
		-- #ifdef SPURFENSTER
		-- // Spurparameterfenster_schliessen();
		-- #endif // SPURFENSTER
--
		-- #ifdef SEQUENZERSYSTEM
		-- BeginneMIDIDatenzugriff();
		-- #endif // SEQUENZERSYSTEM
--
		-- MIDIEnsemble* me = Undo_Ensembles[0];
		--
		-- if (me)
		-- {
				-- // Undo-Stufe existiert ...
				-- Redo_Stufe_anlegen(Undo_Namen[0]);
--
				-- delete GlobalesMIDIEnsemble;
				-- GlobalesMIDIEnsemble = me;
				-- for (int i = 0; i < (MAXUNDO - 1); i++)
				-- {
						-- Undo_Ensembles[i]       = Undo_Ensembles[i + 1];
						-- Undo_Namen[i]           = Undo_Namen[i + 1];
				-- }
				-- Undo_Ensembles[MAXUNDO - 1] = NULL;
				-- Undo_Namen[MAXUNDO - 1] = NULL;
		-- }
--
		-- #ifdef SEQUENZERSYSTEM
		-- BeendeMIDIDatenzugriff();
		-- #endif // SEQUENZERSYSTEM
--
		-- #ifdef AUFRUFDEBUG
		-- printf("\nUNDO ausfuehren: Mutex entsperrt");
		-- #endif
--
		-- // Undo_Namen_aktualisieren();
--
		-- #ifdef AUFRUFDEBUG
		-- printf("\nUNDO wurde beendet");
		-- #endif
--
		-- #ifdef SEQUENZERSYSTEM
		-- // if (bin_am_aufnehmen()) Sequenzer_aktualisieren_und_fortsetzen();
		-- // neuer_Sequenzerfensteraufbau();
		-- // alle_Sequenzerfenster_neuzeichnen(true);
		-- #endif // SEQUENZERSYSTEM
-- }
	undo_ausfuehren is
	do
		if
			not undo_ensembles.is_empty
		then
			-- redo_stufe_anlegen( undo_namen.first )
			fokussiertes_ensemble := undo_ensembles.first
			fokussierte_masterspur := fokussiertes_ensemble.ermittle_masterspur
			fokussierte_spur := fokussiertes_ensemble.ermittle_masterspur
			fokussierter_part := fokussierte_spur.suche_ersten_part
			-- midifile.ensemble_uebernehmen(  )
			fokussiertes_ensemble.alle_referenzen_aktualisieren
			-- fokussiertes_ensemble.alles_deselektieren
			undo_ensembles.remove_first
			undo_namen.remove_first
			-- --undo_namen_aktualisieren
			-- --redo_namen_aktualisieren
		end
	end

-- void Redo_ausfuehren()
-- {
		-- #ifdef AUFRUFDEBUG
		-- printf("\nREDO wird jetzt ausgefuehrt");
		-- #endif
--
		-- #ifdef SEQUENZERSYSTEM
		-- BeginneMIDIDatenzugriff();
		-- #endif // SEQUENZERSYSTEM
--
		-- #ifdef SPURFENSTER
		-- // Spurparameterfenster_schliessen();
		-- #endif // SPURFENSTER
--
		-- MIDIEnsemble* me = Redo_Ensembles[0];
--
		-- if (me)
		-- {
				-- delete GlobalesMIDIEnsemble;
				-- GlobalesMIDIEnsemble = me;
				-- for (int i = 0; i < (MAXUNDO - 1); i++)
				-- {
						-- Redo_Ensembles[i]       = Redo_Ensembles[i + 1];
						-- Redo_Namen[i]           = Redo_Namen[i + 1];
				-- }
				-- Redo_Ensembles[MAXUNDO - 1] = NULL;
				-- Redo_Namen[MAXUNDO - 1] = NULL;
		-- }
--
		-- #ifdef SEQUENZERSYSTEM
		-- BeendeMIDIDatenzugriff();
		-- #endif // SEQUENZERSYSTEM
--
		-- #ifdef AUFRUFDEBUG
		-- printf("\nREDO ausfuehren: Mutex entsperrt");
		-- #endif
--
		-- // Redo_Namen_aktualisieren();
--
		-- #ifdef AUFRUFDEBUG
		-- printf("\nREDO wurde beendet");
		-- #endif
--
		-- #ifdef SEQUENZERSYSTEM
		-- // if (bin_am_aufnehmen()) Sequenzer_aktualisieren_und_fortsetzen();
		-- // neuer_Sequenzerfensteraufbau();
		-- // alle_Sequenzerfenster_neuzeichnen(true);
		-- #endif // SEQUENZERSYSTEM
-- }

	-- redo_ausfuehren is
	-- do
		-- if
			 -- not redo_ensembles.is_empty
		-- then
			-- --redo_stufe_anlegen( undo_namen.first )
			-- midifile.ensemble_uebernehmen( redo_ensembles.first )
			-- midifile.me.alle_referenzen_aktualisieren
			-- midifile.me.alles_deselektieren
			-- redo_ensembles.remove_first
			-- redo_namen.remove_first
			-- --undo_namen_aktualisieren
			-- --redo_namen_aktualisieren
		-- end
	-- end

-- *****************************************************************************

	-- spurnamen_ausgeben( n: INTEGER_32 ): STRING is
	-- require
		-- midifile.me /= Void
		-- n >= 0
		-- n < midifile.me.daten.count
	-- do
		-- letzter_string.copy( ( midifile.me.daten @ n ).ermittle_spurnamen )
		-- Result := letzter_string
	-- end

feature {}

	midifile: SMFIO

feature {ANY}

	ensemble_umschalten is
	do
		if
			midifile = Void
		then
			create midifile.make_fuer_ensemble( fokussiertes_ensemble )
		end
		fokussiertes_ensemble := midifile.me
		fokussiertes_ensemble.postdestruktiv
		fokussierte_masterspur := fokussiertes_ensemble.ermittle_masterspur
		fokussierte_spur := fokussierte_masterspur
		fokussierter_part := fokussierte_spur.suche_ersten_part
	end

	mididatei_laden( p: POINTER ): BOOLEAN is
	local
		s: STRING
	do
		create s.from_external_copy( p )
		create midifile.lade( s )
		if
			midifile.fehlermeldung.is_empty
		then
			ensemble_umschalten
			Result := True
		else
			midifile := Void
			Result := False
		end
	end

	mididatei_speichern( p: POINTER ) is
	local
		s: STRING
	do
		create s.from_external_copy( p )
		create midifile.make_fuer_ensemble( fokussiertes_ensemble )
		midifile.speichere( s )
	end


	array_laden( p: POINTER;  ): BOOLEAN is
	require
		fokussierter_part /= Void
		fokussiertes_midiarray = Void
	local
		s: STRING; res: BOOLEAN; mp: MIDIPART
		eingabe: BINARY_FILE_READ
	do
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
			fokussiertes_midiarray := mp.mein_array
			create s.from_external_copy( p )
			create eingabe.connect_to( s )
			if
				eingabe.is_connected
			then
				res := fokussiertes_midiarray.laden( eingabe, fokussierter_part.als_midipart( fokussierte_spur.als_midispur ) )
				eingabe.disconnect
				Result := res
			else
				Result := False
			end
			fokussiertes_midiarray := Void
		else
			Result := False
		end
	ensure
		fokussiertes_midiarray = Void
	end

	array_speichern( p: POINTER ): BOOLEAN is
	require
		fokussierter_part /= Void
		fokussiertes_midiarray = Void
	local
		s: STRING; mp: MIDIPART
		ausgabe: BINARY_FILE_WRITE
	do
		if
			fokussierte_spur.ist_midispur
		then
			mp := fokussierter_part.als_midipart( fokussierte_spur.als_midispur )
			fokussiertes_midiarray := mp.mein_array
			create s.from_external_copy( p )
			create ausgabe.connect_to( s )
			if
				ausgabe.is_connected
			then
				fokussiertes_midiarray.speichern( ausgabe, fokussierter_part.als_midipart( fokussierte_spur.als_midispur ) )
				ausgabe.disconnect
				Result := True
			else
				Result := False
			end
			fokussiertes_midiarray := Void
		else
			Result := False
		end
	ensure
		fokussiertes_midiarray = Void
	end

	ensemble_laden( p: POINTER ): BOOLEAN is
	local
		mf: SMFIO; s: STRING
	do
		create s.from_external_copy( p )
		create mf.make_empty
		if
			mf.lade_nativ( s )
		then
			midifile := mf
			check midifile.fehlermeldung.is_empty end
			fokussiertes_ensemble := midifile.me
			fokussiertes_ensemble.postdestruktiv
			fokussierte_masterspur := fokussiertes_ensemble.ermittle_masterspur
			fokussierte_spur := fokussierte_masterspur
			fokussierter_part := fokussierte_spur.suche_ersten_part
			Result := True
		else
			Result := False
		end
	ensure
		Result = True
	end

	ensemble_speichern( p: POINTER ) is
	local
		s: STRING
	do
		create s.from_external_copy( p )
		if
			midifile = Void
		then
			create midifile.make_fuer_ensemble( fokussiertes_ensemble )
		end
		-- --io.put_string( s )
		-- --io.put_new_line
		midifile.speichere_nativ( s )
		-- --io.put_new_line
		-- --io.put_new_line
	end

	-- neues_ensemble_erzeugen is
	-- do
		-- undo_stufen_loeschen
		-- --undo_namen_aktualisieren
		-- --redo_namen_aktualisieren
		-- create midifile.make
	-- end
--
	-- aktuelle_spur_laden( p: POINTER ): BOOLEAN is
	-- local
		-- s: STRING
	-- do
		-- create s.from_external_copy( p )
		-- --io.put_string( s )
		-- --io.put_new_line
		-- Result := midifile.aktuelle_spur_laden( s )
		-- --io.put_new_line
		-- --io.put_new_line
	-- end
--
	-- aktuelle_spur_speichern( p: POINTER ) is
	-- local
		-- s: STRING
	-- do
		-- create s.from_external_copy( p )
		-- --io.put_string( s )
		-- --io.put_new_line
		-- midifile.aktuelle_spur_speichern( s )
		-- --io.put_new_line
		-- --io.put_new_line
	-- end

	-- mixdown is
	-- require
		-- midifile /= Void
	-- do
		-- midifile.mixdown
	-- end
 --
	-- remix is
	-- require
		-- midifile /= Void
	-- do
		-- midifile.remix
	-- end

	einrichten is
	do
		-- if
			-- midifile = Void
		-- then
			-- create midifile.make
		-- end
		-- if
			-- undo_ensembles = Void
		-- then
			-- create undo_ensembles.with_capacity( 10 )
		-- end
		-- if
			-- redo_ensembles = Void
		-- then
			-- create redo_ensembles.with_capacity( 10 )
		-- end
		-- if
			-- undo_namen = Void
		-- then
			-- create undo_namen.with_capacity( 10 )
		-- end
		-- if
			-- redo_namen = Void
		-- then
			-- create redo_namen.with_capacity( 10 )
		-- end
	end

	vorigen_schlag_strecken( zeit: INTEGER_32 ) is
	require
		fokussiertes_ensemble /= Void
	do
		fokussiertes_ensemble.alle_referenznummern_aktualisieren
		if
			fokussiertes_ensemble.vorigen_schlag_strecken( zeit )
		then
			fokussiertes_ensemble.alle_referenzen_aktualisieren
		end
	end

	naechsten_schlag_strecken( zeit: INTEGER_32 ) is
	require
		fokussiertes_ensemble /= Void
	do
		fokussiertes_ensemble.alle_referenznummern_aktualisieren
		if
			fokussiertes_ensemble.naechsten_schlag_strecken( zeit )
		then
			fokussiertes_ensemble.alle_referenzen_aktualisieren
		end
	end

-- Checks
--
	-- checks: BOOLEAN is
	-- do
		-- midifile.me.alle_referenznummern_aktualisieren
		-- midifile.me.alle_referenzen_aktualisieren
		-- Result := midifile.me.keine_doppelten( 0x0051 )
	-- end


end -- class MIDIDATEN

*/

