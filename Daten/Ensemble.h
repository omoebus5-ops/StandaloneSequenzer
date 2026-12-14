#pragma once

#include <windows.h>

#include <assert.h>

#include "Spuren.h"

class MIDIDATENGENERATOR;

class EREIGNISEINFUEGER
{
private:
	ENSEMBLE* mein_ensemble = nullptr;
	std::shared_ptr<MIDISPUR> meine_spur = nullptr;

	int		zeit = 0;
	char	kanal = 0;
	DWORD	botschaft = 0; 
	int		info = 0;
	int		ton = 0; 
	int		quant = 0; 
	int		bereich = 0;

	char val1 = 0, val2 = 0, val3 = 0;

public:
	EREIGNISEINFUEGER(ENSEMBLE* e, std::shared_ptr<MIDISPUR> s)
	{
		mein_ensemble = e;
		meine_spur = s;
	}

	void setze_zeit(int n) 
	{
		zeit = maximum(0, minimum(TICKBASIS * 360 * 60 /* eine Stunde */, n));
	}

	void setze_botschaft(DWORD d) 
	{
		botschaft = d;
	}

	void setze_info(int n)
	{
		info = n;
	}

	void neues_tempo(int z, int i) 
	{
		std::shared_ptr<TEMPOEREIGNIS> e = std::make_shared<TEMPOEREIGNIS>(z, (double) i / 1000.0f);
		meine_spur->ereignis_einsetzen(mein_ensemble, e);
	}
	
	void neue_taktart(int z, int i)
	{
		std::shared_ptr<TAKTARTEREIGNIS> e = std::make_shared<TAKTARTEREIGNIS>(z, i);
		meine_spur->ereignis_einsetzen(mein_ensemble, e);
	}

	void neue_note(int zeit, char kanal, char val1, char val2, char val3, int i, int s)
	{
		if (val2 > 0 && val3 >= 0)
		{
			std::shared_ptr<NOTENEREIGNIS> n = std::make_shared<NOTENEREIGNIS>(zeit, kanal, val1, val2, val3, s);
			n->setze_info(i & 0x7FFF);
			meine_spur->ereignis_einsetzen(mein_ensemble, n);
		}
	}

	void entfernen()
	{
		meine_spur->eintrag_entfernen(zeit, botschaft);
	}

	void einfuegen() 
	{
		short status = (short) (botschaft & 0x00FF);
		if ((status >= 0x0080) && (status < 0x00F0))
		{
			status = status & 0x00F0;
			kanal = (char) (botschaft & 0x0000000F);
		}
		else
		{
			kanal = 0;
			assert(meine_spur->keine_doppelten(status));
		}

		val1 = (char) ((botschaft & 0x00007F00) >> 8);
		val2 = (char) ((botschaft & 0x007F0000) >> 16);
		val3 = (char) ((botschaft & 0xFF000000) >> 24);

		switch (status)
		{
		case 0x0051:
			entfernen();
			neues_tempo(zeit, info);
			break;

		case 0x0058:
			entfernen();
			neue_taktart(zeit, info);
			break;

		case 0x0090:
			entfernen();
			neue_note(zeit, kanal, val1, val2, val3, info, 0);
			break;
		}

	}
	/*
		local
		status : INTEGER_16; kanal, val1, val2, val3: INTEGER_8
		do
			status : = (botschaft & 0x00FF).to_integer_16
			if
				status >= 0x0080
				then
				status : = status & 0x00F0
				kanal : = (botschaft & 0x0000000F).to_integer_8
			else
				kanal : = 0
				check meine_spur.keine_doppelten(status) end
				end
				val1 : = ((botschaft & 0x00007F00) |>> 8).to_integer_8
				val2 : = ((botschaft & 0x007F0000) |>> 16).to_integer_8
				val3 : = ((botschaft & 0xFF000000) |>> 24).to_integer_8
				inspect status
				when 0x0001 then
				entfernen
				neuer_text(zeit, 0x0001)
				when 0x0002..0x0004 then
				entfernen
				when 0x0005 then
				entfernen
				neuer_text(zeit, 0x0005)
				when 0x0006 then
				entfernen
				neuer_text(zeit, 0x0006)
				when 0x0007..0x0050 then
				entfernen
				when 0x0052..0x0057 then
				entfernen
				when 0x0059 then
				entfernen
				neue_tonart(zeit, info)
				when 0x005A..0x008F then
				entfernen
				when 0x00A0 then
				entfernen
				neuer_tastendruck(zeit, kanal, val1, val2)
				when 0x00B0 then
				entfernen
				neuer_controller(zeit, kanal, val1, val2)
				when 0x00C0 then
				entfernen
				neuer_programmwechsel(zeit, kanal, val1)
				when 0x00D0 then
				entfernen
				neuer_kanaldruck(zeit, kanal, val1)
				when 0x00E0 then
				entfernen
				neues_glissando(zeit, kanal, val1, val2)
				when 0x00F0 then
				entfernen
				end
				end
*/

	/*
	neue_note(z : INTEGER_32; kanal, val1, val2, val3: INTEGER_8; i, s: INTEGER_32) is
		local
		t : NOTENEREIGNIS
		do
			if
				val2 > 0 and val3 >= 0
				then
				create t.make(z, kanal, val1, val2, val3, s)
				t.setze_info(i & 0x7FFF)
				--check
				-- reale_laenge_entspricht_info: info = t.ermittle_reale_laenge
				-- laenge_entspricht_info : info = t.ermittle_laenge
				-- end
				meine_spur.ereignis_einsetzen(mein_ensemble, t)
				end
				end
*/
};
/*
class EREIGNISEINFUEGER

	creation {
	ENSEMBLE, MIDISPUR
}
make

feature{}

mein_ensemble: ENSEMBLE
meine_spur : MIDISPUR

feature{ ENSEMBLE, MIDISPUR }

make(me : ENSEMBLE; ms: MIDISPUR) is
require
spur_nicht_void : ms /= Void
do
mein_ensemble : = me
meine_spur : = ms
end

feature{}


text : STRING


neuer_tastendruck(z: INTEGER_32; kanal, val1, val2: INTEGER_8) is
local
e : TASTENDRUCKEREIGNIS
do
create e.make(z, kanal, val1, val2)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end

neuer_controller(z: INTEGER_32; kanal, val1, val2: INTEGER_8) is
local
e : KONTROLLEREIGNIS
do
create e.make(z, kanal, val1, val2)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end

neuer_programmwechsel(z: INTEGER_32; kanal, val1: INTEGER_8) is
local
e : PROGRAMMWECHSELEREIGNIS
do
create e.make(z, kanal, val1)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end

neuer_kanaldruck(z: INTEGER_32; kanal, val1: INTEGER_8) is
local
e : KANALDRUCKEREIGNIS
do
create e.make(z, kanal, val1)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end

neues_glissando(z: INTEGER_32; kanal, val1, val2: INTEGER_8) is
local
e : GLISSANDOEREIGNIS
do
create e.make(z, kanal, val1, val2)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end

neue_tonart(z, i: INTEGER_32) is
local
e : TONARTEREIGNIS
do
create e.make(z, i)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end

neuer_text(z: INTEGER_32; status: INTEGER_16) is
local
e : TEXTMETAEREIGNIS
do
if
text /= Void
then
if
not text.is_empty
then
create e.make(z, text, status)
meine_spur.ereignis_einsetzen(mein_ensemble, e)
end
end
end

feature{}
ermittle_tickbasis: INTEGER_32 is
external "C" alias "die_Tickbasis_ermitteln" end

feature{ ANY }

--erfolg : BOOLEAN


setze_ton(n : INTEGER_32) is do ton : = n end
setze_quant(n : INTEGER_32) is do quant : = n end
setze_bereich(n : INTEGER_32) is do bereich : = n end
setze_text(p : POINTER) is do create text.from_external_copy(p) end

taste_suchen_und_teilen : BOOLEAN is
local
metu : TUPLE[MIDIEREIGNIS, PART]; me: MIDIEREIGNIS; kontext: PART; l, start, vel, addens: INTEGER_32; kanal: INTEGER_16
do
metu : = meine_spur.suche_nach_tasten(zeit, ton)
if
metu /= Void
then
me : = metu.item_1
kontext : = metu.item_2
if
me /= Void
then
me.setze_deviation(0)
me.setze_multiplikator({ REAL_32 1.0 })
l : = me.ermittle_laenge
kanal : = me.kanal
vel : = me.ermittle_val2
addens : = me.ermittle_addens
zeit : = me.ermittle_absolute_zeit(kontext)
setze_info(quant - 1)
from
start : = zeit
until
zeit >= start + l
loop
botschaft : = 0x0090 | kanal | (ton.to_integer_16 |<< 8) | (vel.to_integer_16 |<< 16) | (addens.to_integer_16 |<< 24)
einfuegen
zeit : = zeit + quant
end
Result : = True
else
Result : = False
end
else
Result : = False
end
end

taste_suchen_und_anbinden : BOOLEAN is
local
metu : TUPLE[MIDIEREIGNIS, PART]; me0, me1, me2: MIDIEREIGNIS; kontext: PART; mp: MIDIPART
neue_zeit, neue_stoppzeit : INTEGER_32
erg, gefunden : BOOLEAN
do
metu : = meine_spur.suche_nach_tasten(zeit, ton)
if
metu /= Void
then
me1 : = metu.item_1
kontext : = metu.item_2
if
me1 /= Void
then
from
me0 : = me1
mp : = kontext.als_midipart(meine_spur)
erg : = False
gefunden : = False
until
me1 = Void or gefunden = True
loop
me2 : = mp.suche_naechsten_eintrag(me1)
if
me2 /= Void
then
if
me2.status = 0x0090 and me2.ermittle_val1 = ton
then
gefunden : = True
neue_zeit : = me2.ermittle_absolute_zeit(kontext)
neue_stoppzeit : = me2.ermittle_absolute_stoppzeit(kontext)
me0.setze_laenge((neue_stoppzeit - me1.ermittle_absolute_zeit(kontext)).to_integer_16)
erg : = mp.loesche_taste_auf_starttick(neue_zeit, ton)
me2 : = Void
end
end
me1 : = me2
end
Result : = erg
else
Result : = False
end
else
Result : = False
end
end

-- taste_in_zeitspanne_loeschen is
-- do
-- if
--meine_spur.loesche_taste_in_zeitspanne(zeit, ton)
--then
-- erfolg : = True
-- else
--erfolg : = False
-- end
-- end
--
--taste_auf_starttick_loeschen is
-- do
-- if
--meine_spur.loesche_taste_auf_starttick(zeit, ton)
--then
-- erfolg : = True
-- else
--erfolg : = False
-- end
-- end

end-- class EREIGNISEINFUEGER
*/


class ENSEMBLE : public SPURARRAY
{
	friend class MIDIDATENGENERATOR;

private:

public:
	std::shared_ptr<MIDISPUR> neue_midispur()
	{
		std::shared_ptr<MIDISPUR> neue_midispur = nullptr;

		if (daten.size() > 0)
		{
			if (daten.size() < 64)
			{
				neue_midispur = std::make_shared<MIDISPUR>();
				neue_midispur->initialisieren(/*instrumente,*/(int) daten.size(), false);
				neue_midispur->auffuellen();
				daten.push_back(neue_midispur);
			}
			// masterereignisse_auf_nichtmastern_loeschen();
		}
		else
		{
			neue_midispur = std::make_shared<MIDISPUR>();
			neue_midispur->initialisieren(/*instrumente,*/0, true);
			neue_midispur->auffuellen();
			daten.push_back(neue_midispur);
			ergaenze_masterdefaults();
		}

		return neue_midispur;
	}

	void ergaenze_masterdefaults() 
	{
		assert(!daten.empty());
		std::shared_ptr<SPUR> s = daten.front();
		assert(s->ist_midispur());
		std::shared_ptr<MIDISPUR> ms = std::static_pointer_cast<MIDISPUR>(s);
		std::unique_ptr<EREIGNISEINFUEGER> einfueger = std::make_unique<EREIGNISEINFUEGER>(this, ms);

		std::shared_ptr<MIDIEREIGNIS> me;

		me = ms->suche_ereignis(0, 0x00000051);
		if (me == nullptr)
		{
			einfueger->setze_zeit(0);
			einfueger->setze_botschaft(0x00000051);
			einfueger->setze_info(120000);
			einfueger->einfuegen();
			assert(ms->keine_doppelten(0x00000051));
		}

		me = ms->suche_ereignis(0, 0x00000058);
		if (me == nullptr)
		{
			einfueger->setze_zeit(0);
			einfueger->setze_botschaft(0x00000058);
			einfueger->setze_info(0x0402);
			einfueger->einfuegen();
			assert(ms->keine_doppelten(0x00000058));
		}
	}
		
/*
		is
		require
		not daten.is_empty
		local
		einfueger : EREIGNISEINFUEGER
		do
			if
				daten.first.als_midispur.suche_ereignis(0, 0x00000051) = Void
				then
				create einfueger.make(Current, daten.first.als_midispur)
				einfueger.setze_zeit(0)
				einfueger.setze_botschaft(0x00000051)
				einfueger.setze_info(120000)
				einfueger.einfuegen
				check daten.first.als_midispur.keine_doppelten(0x0051) end
				end
				if
					daten.first.als_midispur.suche_ereignis(0, 0x00000058) = Void
					then
					-- io.put_string("ergaenze_masterdefaults: TIMESIGNAT")
					--io.put_new_line
					create einfueger.make(Current, daten.first.als_midispur)
					einfueger.setze_zeit(0)
					einfueger.setze_botschaft(0x00000058)
					einfueger.setze_info(0x0402)
					einfueger.einfuegen
					end
					if
						daten.first.als_midispur.suche_ereignis(0, 0x00000059) = Void
						then
						create einfueger.make(Current, daten.first.als_midispur)
						einfueger.setze_zeit(0)
						einfueger.setze_botschaft(0x00000059)
						einfueger.setze_info(0)
						einfueger.einfuegen
						end
						daten.first.als_midispur.partgrenzen_automatisch_festlegen
						daten.first.als_midispur.sortieren
						daten.first.als_midispur.als_masterspur_ordnen(Current)
						ensure
						daten.first.nur_ein_part
						daten.first.als_midispur.suche_ereignis(0, 0x00000051) /= Void
						daten.first.als_midispur.suche_ereignis(0, 0x00000058) /= Void
						daten.first.als_midispur.suche_ereignis(0, 0x00000059) /= Void
						end

						masterereignisse_auf_nichtmastern_loeschen is
						local
						i : INTEGER_32
						s : SPUR; ms: MIDISPUR;
	do
		from
		i : = 1
		variant
		daten.count - i
		until
		i >= daten.count
		loop
		s : = daten @ i
		if
			s.ist_midispur
			then
			ms : = s.als_midispur
			ms.loesche_nichtmasterereignisse
			end
			i : = i + 1
			end
			end

*/
	void ereignis_einfuegen(int spurnummer, int zeit, DWORD botschaft, int info)
	{
		std::shared_ptr<SPUR> s;

		if (zeit >= 0)
		{
			if ((botschaft & 0x000000F0) == 0x00000050)
			{
				s = daten.front();
			}
			else
			{
				s = daten[spurnummer];
			}

			if (s->ist_midispur())
			{
				std::shared_ptr<MIDISPUR> ms = std::static_pointer_cast<MIDISPUR>(s);
				std::unique_ptr<EREIGNISEINFUEGER> einfueger = std::make_unique<EREIGNISEINFUEGER>(this, ms);

				einfueger->setze_zeit(zeit);
				einfueger->setze_botschaft(botschaft);
				einfueger->setze_info(info);
				einfueger->einfuegen();
				// postdestruktiv(); !!!!!!!!!!!!!!!!!
			}

		}
	}

	/*
	ereignis_einfuegen(spur, zeit, botschaft, info: INTEGER_32) is
		local
		s : SPUR; ms: MIDISPUR; einfueger: EREIGNISEINFUEGER
		do
			if
				zeit >= 0
				then
				if
					botschaft & 0x000000F0 = 0x00000050
					then
					s : = daten.first
				else
					s : = daten @ spur
					end
					if
						s.ist_midispur
						then
						ms : = s.als_midispur
						create einfueger.make(Current, ms)
						einfueger.setze_zeit(zeit)
						einfueger.setze_botschaft(botschaft)
						einfueger.setze_info(info)
						einfueger.einfuegen
						postdestruktiv
						end
						end
						end
*/

	void ausdrucken()
	{
		for (auto it = daten.begin(); it != daten.end(); ++it)
		{
			(*it).get()->ausdrucken();
		}
	}
};

/*

class ENSEMBLE

inherit
	SPURARRAY

creation {ANY}
	make, make_ohne_instrumente, make_xport, kopieren

feature {}

feature {ANY}

	instrumente: FAST_ARRAY[ INSTRUMENT ]

	ermittle_outport( spurnr: INTEGER_32): INTEGER_32 is
	do
		Result := ( daten @ spurnr ).ermittle_outport
	end
	ermittle_inport( spurnr: INTEGER_32): INTEGER_32 is
	do
		Result := ( daten @ spurnr ).ermittle_inport
	end
	setze_outport( spurnr: INTEGER_32; p: INTEGER_32 ) is
	do
		( daten @ spurnr ).setze_outport( p )
	end
	setze_inport( spurnr: INTEGER_32; p: INTEGER_32 ) is
	do
		( daten @ spurnr ).setze_inport( p )
	end

	ermittle_outkanal( spurnr: INTEGER_32): INTEGER_32 is
	do
		Result := ( daten @ spurnr  ).ermittle_outkanal
	end
	ermittle_inkanal( spurnr: INTEGER_32): INTEGER_32 is
	do
		Result := ( daten @ spurnr  ).ermittle_inkanal
	end
	setze_outkanal( spurnr: INTEGER_32; k: INTEGER_32 ) is
	do
		( daten @ spurnr ).setze_outkanal( k )
	end
	setze_inkanal( spurnr: INTEGER_32; k: INTEGER_32 ) is
	do
		( daten @ spurnr ).setze_inkanal( k )
	end

	parameter_aendern( si: INTEGER_32; w: INTEGER_32; i: INTEGER_32 ) is
	local
		s: SPUR; ms: MIDISPUR
	do
		s := daten @ si
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			ms.parameter_aendern( w.to_integer_8, i )
		end
	end

	parameter_ermitteln( si: INTEGER_32; i: INTEGER_32 ): INTEGER_8 is
	local
		s: SPUR; ms: MIDISPUR
	do
		s := daten @ si
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			Result := ms.parameter_ermitteln( i )
		else
			Result := -1
		end
	end

	generiere_neuen_master is
	require
		not daten.is_empty
	do
		daten.first.generiere_ale( 0 )
	end

	make is
	local
		i: INTEGER_32; inst: INSTRUMENT
	do
		create daten.with_capacity( 16 )
		create instrumente.with_capacity( 16 * 6 )
		from
			i := 0
		until
			i >= 16 * 6
		loop
			create inst.make
			instrumente.add_last( inst )
			i := i + 1
		end
	end

	make_xport is
	local
		i: INTEGER_32; inst: INSTRUMENT
	do
		create daten.with_capacity( 16 )
		create instrumente.with_capacity( 16 * 6 )
		from
			i := 0
		until
			i >= 16 * 6
		loop
			create inst.make_xport
			instrumente.add_last( inst )
			i := i + 1
		end
	end

	make_ohne_instrumente( inst: FAST_ARRAY[ INSTRUMENT ] ) is
	do
		create daten.with_capacity( 16 )
		instrumente := inst
	end

	kopieren( e: ENSEMBLE ) is
	local
		i: INTEGER_32; s1, s2: SPUR; als_masterspur: BOOLEAN
		ms1, ms2: MIDISPUR
		as1, as2: AUDIOSPUR
	do
		create daten.with_capacity( e.daten.count )
		instrumente := e.instrumente
		from
			i := 0
		until
			i >= e.daten.count
		loop
			if i = 0 then als_masterspur := True else als_masterspur := False end
			s1 := e.daten @ i
			if
				s1.ist_midispur
			then
				ms1 := s1.als_midispur
				create ms2.als_midispur_kopieren( ms1, als_masterspur )
				s2 := ms2
			end
			if
				s1.ist_audiospur
			then
				as1 := s1.als_audiospur
				create as2.als_audiospur_kopieren( as1 )
				s2 := as2
			end
			check s2 /= Void end
			daten.add_last( s2 )
			i := i + 1
		end
	end

	ermittle_spuranzahl: INTEGER_32 is
	do
		Result := daten.count
	end

	ermittle_spurlaenge( n: INTEGER_32 ): INTEGER_32 is
	do
		Result := ( daten @ n ).ermittle_spurlaenge
	end

	ermittle_maximale_spurlaenge: INTEGER_32 is
	local
		i, laenge: INTEGER_32
	do
		laenge := 0
		from
			i := 0
		until
			i >= daten.count
		loop
			laenge := ermittle_spurlaenge( i ).max( laenge )
			i := i + 1
		end
		Result := laenge
	end

	ermittle_spur( n: INTEGER_32 ): SPUR is
	do
		Result := daten @ n.max( 0 ).min( daten.count - 1 )
	end

	ermittle_midispur( n: INTEGER_32 ): MIDISPUR is
	local
		s: SPUR
	do
		s := daten @ n.max( 0 ).min( daten.count - 1 )
			if
				s.ist_midispur
			then
				Result := s.als_midispur
			else
				Result := Void
			end
	end

	ermittle_masterspur: MIDISPUR is
	do
		Result := daten.first.als_midispur
	end

	enthaelt_spur_audio( n: INTEGER_32): BOOLEAN is
	require
		n >= 0 and n < daten.count
	do
		Result := ( daten @ n ).ist_audiospur
	end

	setze_spurnamen( n: INTEGER_32; p: POINTER ) is
	local
		s: STRING; sp: SPUR
	do
		create s.from_external_copy( p )
		sp := ermittle_spur( n )
		sp.setze_spurnamen( s )
	end

	aktuelle_spur_aendern( n: INTEGER_32 ): SPUR is
	require
		n < 64
	do
		Result := daten @ ( n.max( 0 ).min( daten.count - 1 ) )
	end

	instrumente_uebernehmen( me: ENSEMBLE ) is
	do
		instrumente.copy( me.instrumente )
	end

	parts_deselektieren is
	do
		daten.do_all( agent {SPUR}.alle_parts_deselektieren )
	end

	leere_spuren_auffuellen is
	local
		i: INTEGER_32
		s: SPUR; ms: MIDISPUR; aus: AUDIOSPUR
	do
		from
			i := 1
		variant
			daten.count - i
		until
			i >= daten.count
		loop
			s := daten @ i
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				ms.auffuellen
			else
				if
					s.ist_audiospur
				then
					aus := s.als_audiospur
					aus.auffuellen
				end
			end
			i := i + 1
		end
	end

	-- audiolink_vorhanden( l: INTEGER_32 ): BOOLEAN is
	-- -- local
		-- -- i: INTEGER_32; gefunden: BOOLEAN
	-- do
		-- Result := daten.exists( agent {MIDISPUR}.audiolink_vorhanden( l ) )
		-- -- from
			-- -- i := 0
			-- -- gefunden := False
		-- -- variant
			-- -- daten.count - i
		-- -- until
			-- -- i >= daten.count or gefunden = True
		-- -- loop
			-- -- if
				-- -- ( daten @ i ).audiolink_vorhanden( l )
			-- -- then
				-- -- gefunden := True
			-- -- else
				-- -- i := i + 1
			-- -- end
		-- -- end
		-- -- Result := gefunden
	-- end

	-- audiolink_auf_spur( n: INTEGER_32 ): BOOLEAN is
	-- do
		-- Result := ( daten @ n ).irgendein_audiolink_vorhanden
	-- end

	eventuellen_spiegelpart_realisieren( spur, zeit: INTEGER_32 ) is
	require
		spur >= 0
		spur < daten.count
	local
		s: SPUR; ms: MIDISPUR
	do
		s := daten @ spur
		ms := s.als_midispur
		check ms /= Void end
		ms.eventuellen_spiegelpart_realisieren( zeit )
		postdestruktiv
	end

	-- alles_deselektieren is
	-- do
		-- parts_deselektieren
		-- daten.do_all( agent {MIDISPUR}.alle_ereignisse_deselektieren )
	-- end

feature {SMFIO}

	neue_leere_midispur: MIDISPUR is
	local
		ms: MIDISPUR
	do
		if
			daten.count > 0
		then
			if
				daten.count < 64
			then
				create ms.make( instrumente, daten.count, False )
				daten.add_last( ms )
			end
			masterereignisse_auf_nichtmastern_loeschen
		else
			create ms.make( instrumente, 0, True )
			daten.add_last( ms )
		end
		Result := ms
	end

feature {ANY}

	neue_audiospur(partstart, clipnum: INTEGER_32 ): AUDIOSPUR is
	require
		masterspur_vorhanden: daten.count > 0
	local
		aus: AUDIOSPUR
	do
		if
			daten.count < 64
		then
			create aus.make( daten.count, partstart, clipnum )
			daten.add_last( aus )
		end
		Result := aus
	end

	spur_verdoppeln( n: INTEGER_32 ) is
	require
		masterspur_vorhanden: daten.count > 0
	local
		s: SPUR; ms, ms2: MIDISPUR
	do
		if
			n > 0 and daten.count < 64
		then
			s := daten @ n
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				create ms2.in_spiegel_kopieren( ms )
				daten.add( ms2, n )
			end
		end
		postdestruktiv
	end

	spur_loeschen( n: INTEGER_32 ) is
	require
		n < daten.count
	local
		s: SPUR; ms: MIDISPUR; aus: AUDIOSPUR
	do
		if
			n > 0
		then
			s := daten @ n
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				daten.remove( n )
				ms.alle_referenzen_aufloesen( Current )
				if
					daten.is_empty
				then -- neue Masterspur erzeugen
					create ms.make( instrumente, 0, True )
					daten.add_last( ms )
				end
			else
				if
					s.ist_audiospur
				then
					aus := s.als_audiospur
					daten.remove( n )
					-- aus.alle_referenzen_aufloesen( Current )
				 end
			end
			-- aktuelle_spur := aktuelle_spur.min( daten.count - 1 )
			postdestruktiv
		end
	end

	vertausche_spuren( n1, n2: INTEGER_32 ) is
	do
		if
			n1 /= n2 and n1 > 0 and n2 > 0 and daten.count < 64
		then
			daten.swap( n1, n2 )
		end
		masterereignisse_auf_nichtmastern_loeschen
	end

	-- key_ons_quantisieren( quantum: INTEGER_32; anziehung, bereich, swing: REAL_32 ) is
	-- local
		-- quantisator: QUANTISATOR
	-- do
		-- create quantisator.make( daten.first )
		-- quantisator.einstellen( quantum, anziehung, bereich, swing )
		-- daten.do_all( agent {MIDISPUR}.key_ons_quantisieren( quantisator ) )
	-- end
--
	-- key_offs_quantisieren( quantum: INTEGER_32; anziehung, bereich: REAL_32 ) is
	-- local
		-- quantisator: QUANTISATOR
	-- do
		-- create quantisator.make( daten.first )
		-- quantisator.einstellen( quantum, anziehung, bereich, {REAL_32 0.0} )
		-- daten.do_all( agent {MIDISPUR}.key_offs_quantisieren( quantisator ) )
	-- end

	-- laengen_fixieren( quantum: INTEGER_32 ) is
	-- do
		-- daten.do_all( agent {MIDISPUR}.laengen_fixieren( quantum ) )
	-- end
--
	-- laengen_legato is
	-- do
		-- daten.do_all( agent {MIDISPUR}.laengen_legato( Current ) )
	-- end
--
	-- quantisierung_loeschen is
	-- do
		-- daten.do_all( agent {MIDISPUR}.quantisierung_loeschen )
	-- end
--

	-- lokaler_parameterfrost is
	-- do
		-- ( daten @ aktuelle_spur ).parameterfrost( Current )
	-- end
	--
	-- globaler_parameterfrost	is
	-- do
		-- daten.do_all( agent {MIDISPUR}.parameterfrost( Current ) )
	-- end

	praedestruktiv is
	do
		--daten.first.cuepoints_loeschen
	end

	postdestruktiv is
	local
		korrektor: KORREKTOR--; taktum: TAKTIERER; absolutum: ABSOLUTIST
	do
		daten.first.als_midispur.alle_parts_verschmelzen( Current )
		ergaenze_masterdefaults
		leere_spuren_auffuellen
		create korrektor.make( daten.first.als_midispur )
		daten.first.als_midispur.korrigiere_timesigs( Current, korrektor )
		--create taktum.make( daten.first )
		--create absolutum.make( daten.first )
		--daten.first.cuepoints_erneuern( taktum, absolutum, ermittle_maximale_spurlaenge )
		masterereignisse_auf_nichtmastern_loeschen
	end

	destruktive_operation_fuer_alle_spuren( proc: PROCEDURE[TUPLE[SPUR]] ) is
	require
		proc /= Void
	local
		i: INTEGER_32
	do
		from
			i := 0
		variant
			daten.count - i
		until
			i >= daten.count
		loop
			proc.call( [daten @ i] )
			i := i + 1
		end
		postdestruktiv
	end

feature {ANY}

	textereignis_einfuegen( spur, zeit, botschaft: INTEGER_32; p: POINTER ) is
	local
		s: SPUR; ms: MIDISPUR; einfueger: EREIGNISEINFUEGER
	do
		s := daten @ spur
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			create einfueger.make( Current, ms )
			einfueger.setze_zeit( zeit )
			einfueger.setze_botschaft( botschaft )
			einfueger.setze_text( p )
			einfueger.einfuegen
			postdestruktiv
		end
	end

	-- ereignis_auf_starttick_loeschen( zeit, botschaft: INTEGER_32 ) is
	-- local
		-- m: MIDISPUR
	-- do
		-- m := daten @ aktuelle_spur
		-- m.ereignis_entfernen( zeit, botschaft )
		-- postdestruktiv
	-- end

	-- taste_auf_starttick_loeschen( spur, zeit, ton: INTEGER_32 ): BOOLEAN is
	-- local
		-- m: MIDISPUR; einfueger: EREIGNISEINFUEGER
	-- do
		-- m := daten @ spur
		-- create einfueger.make( Current, m )
		-- einfueger.setze_zeit( zeit )
		-- einfueger.setze_ton( ton )
		-- einfueger.taste_auf_starttick_loeschen
		-- postdestruktiv
		-- Result := einfueger.erfolg
	-- end

	-- selektierte_noten_diatonisch_erhoehen is
	-- local
		-- ms: MIDISPUR
	-- do
		-- ms := daten @ aktuelle_spur
		-- ms.selektierte_noten_diatonisch_erhoehen
	-- end
 --
	-- selektierte_noten_diatonisch_erniedrigen is
	-- local
		-- ms: MIDISPUR
	-- do
		-- ms := daten @ aktuelle_spur
		-- ms.selektierte_noten_diatonisch_erniedrigen
	-- end
 --
	-- selektierte_noten_chromatisch_erhoehen is
	-- local
		-- ms: MIDISPUR
	-- do
		-- ms := daten @ aktuelle_spur
		-- ms.selektierte_noten_chromatisch_erhoehen
	-- end
 --
	-- selektierte_noten_chromatisch_erniedrigen is
	-- local
		-- ms: MIDISPUR
	-- do
		-- ms := daten @ aktuelle_spur
		-- ms.selektierte_noten_chromatisch_erniedrigen
	-- end

	-- tempoloeschung( spur, startzeit, stoppzeit: INTEGER_32 ) is
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- --io.put_string(" loeschung von " )
		-- --io.put_integer( startzeit )
		-- --io.put_integer( stoppzeit )
		-- m := daten @ spur
		-- create mult.make( m )
		-- mult.setze_startzeit( startzeit )
		-- mult.setze_stoppzeit( stoppzeit )
		-- mult.tempoloeschung
		-- postdestruktiv
	-- end

	-- pitchbendloeschung( spur, startzeit, stoppzeit: INTEGER_32 ) is
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- m := daten @ spur
		-- create mult.make( m )
		-- mult.setze_startzeit( startzeit )
		-- mult.setze_stoppzeit( stoppzeit )
		-- mult.pitchbendloeschung
		-- postdestruktiv
	-- end

	-- chanpressloeschung( spur, startzeit, stoppzeit: INTEGER_32 ) is
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- m := daten @ spur
		-- create mult.make( m )
		-- mult.setze_startzeit( startzeit )
		-- mult.setze_stoppzeit( stoppzeit )
		-- mult.chanpressloeschung
		-- postdestruktiv
	-- end

	-- controllerloeschung( spur, startzeit, stoppzeit, typ: INTEGER_32 ) is
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- m := daten @ spur
		-- create mult.make( m )
		-- mult.setze_startzeit( startzeit )
		-- mult.setze_stoppzeit( stoppzeit )
		-- mult.setze_typ( typ )
		-- mult.controllerloeschung
		-- postdestruktiv
	-- end

	selektierte_ereignisse_entfernen( spur: INTEGER_32 ) is
	local
		s: SPUR; ms: MIDISPUR
	do		s := daten @ spur
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			ms.selektierte_ereignisse_entfernen
			postdestruktiv
		end
	end

	ereignis_umschalten( spur: INTEGER_32; zeit: INTEGER_32; botschaft: INTEGER_32 ): BOOLEAN is
	local
		s: SPUR; ms: MIDISPUR
	do
		s := daten @ spur
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			Result := ms.ereignis_umschalten( zeit, botschaft )
			postdestruktiv
		else
			Result := False
		end
	end

	-- selektierte_noten_entfernen is
	-- do
		-- ( daten @ aktuelle_spur ).selektierte_noten_entfernen
		-- postdestruktiv
	-- end
	--
	-- selektierte_controller_entfernen is
	-- do
		-- ( daten @ aktuelle_spur ).selektierte_controller_entfernen
		-- postdestruktiv
	-- end

	externes_array_einfuegen( p: POINTER; arraylaenge: INTEGER_32; spurnummer: INTEGER_32 ) is
	local
		s: SPUR; ms: MIDISPUR; takt: TAKTIERER
	do
		if
			arraylaenge > 0
		then
			if
				spurnummer >= 0 and spurnummer < daten.count
			then
				s := daten @ spurnummer
				if
					s.ist_midispur
				then
					ms := s.als_midispur
					create takt.make( daten.first.als_midispur )
					ms.externes_array_einfuegen( Current, p, arraylaenge, takt )
					postdestruktiv
				end
			end
		end
	end

	-- global_zerschneiden( zeit: INTEGER_32 ) is
	-- local
		-- i: INTEGER_32
	-- do
		-- if
			-- zeit > 0
		-- then
			-- praedestruktiv
			-- from
				-- i := 0
			-- until
				-- i >= daten.count
			-- loop
				-- lokal_zerschneiden_sub( i, zeit )
				-- i := i + 1
			-- end
			-- postdestruktiv
		-- end
	-- end

	-- mixdown( ms: MIDISPUR ) is
	-- require
		-- not daten.is_empty
	-- local
		-- p: PART; mp: MIDIPART; amaba: ARRAYBEARBEITER
	-- do
		-- check
			-- ms.ermittle_partanzahl = 1
		-- end
		-- praedestruktiv
		-- daten.do_all( agent {MIDISPUR}.alle_spiegelparts_realisieren )
		-- p := ms.suche_ersten_part
		-- mp := p.als_midipart( ms )
		-- amaba := mp.bearbeiter_auswerfen
		-- daten.do_all( agent {MIDISPUR}.mixdown( Current, amaba, mp ) )
		-- mp.bearbeiter_abmelden
		-- ms.als_masterspur_ordnen( Current )
		-- ms.setze_spurnamen( "Mixdown" )
		-- postdestruktiv
	-- end
 --
	-- remix( alte_masterspur: MIDISPUR ) is
	-- local
		-- i: INTEGER_32; nms: MIDISPUR; neuer_name: STRING
	-- do
		-- alte_masterspur.alle_spiegelparts_realisieren
		-- create nms.make( instrumente, 0, True )
		-- create neuer_name.make_empty
		-- neuer_name.append( "Master Track" )
		-- nms.setze_spurnamen( neuer_name )
		-- nms.als_masterspur_kopieren( alte_masterspur )
		-- daten.add_last( nms )
		-- from
			-- i := 0
		-- until
			-- i >= 16
		-- loop
			-- create nms.make( instrumente, i + 1, False )
			-- create neuer_name.make_empty
			-- neuer_name.append( "Channel " )
			-- neuer_name.append( ( i + 1 ).to_string )
			-- nms.setze_spurnamen( neuer_name )
			-- nms.remix( alte_masterspur, i )
			-- daten.add_last( nms )
			-- i := i + 1
		-- end
		-- postdestruktiv
	-- end

	-- vorigen_takt_strecken( zeit: INTEGER_32 ): BOOLEAN is
	-- require
		-- valide_masterspur: daten.first.nur_ein_part
	-- local
		-- t: ZEITMAPPER; iter: ENSEMBLEITERATOR
	-- do
		-- create t.make( daten.first )
		-- t.streckung_voriger_takt_einstellen( zeit )
		-- if
			-- daten.for_all( agent {MIDISPUR}.zeitstreckung( Current, t ) )
		-- then
			-- daten.first.alle_parts_verschmelzen( Current )
			-- create iter.make( Current )
			-- if
				-- t.tempi_neu_schreiben( iter )
			-- then
				-- daten.first.alle_parts_verschmelzen( Current )
				-- postdestruktiv
				-- Result := True
			-- else
				-- Result := False
			-- end
		-- else
			-- Result := False
		-- end
	-- end

	-- naechsten_takt_strecken( zeit: INTEGER_32 ): BOOLEAN is
	-- require
		-- valide_masterspur: daten.first.nur_ein_part
	-- local
		-- t: ZEITMAPPER; iter: ENSEMBLEITERATOR
	-- do
		-- create t.make( daten.first )
		-- t.streckung_naechster_takt_einstellen( zeit )
		-- if
			-- daten.for_all( agent {MIDISPUR}.zeitstreckung( Current, t ) )
		-- then
			-- daten.first.alle_parts_verschmelzen( Current )
			-- create iter.make( Current )
			-- if
				-- t.tempi_neu_schreiben( iter )
			-- then
				-- daten.first.alle_parts_verschmelzen( Current )
				-- postdestruktiv
				-- Result := True
			-- else
				-- Result := False
			-- end
		-- else
			-- Result := False
		-- end
	-- end

	vorigen_schlag_strecken( zeit: INTEGER_32 ): BOOLEAN is
	require
		keine_doppelten( 0x0051 )
	local
		t: ZEITMAPPER; iter: ENSEMBLEITERATOR; master: MIDISPUR
		tzr: TICKZEITRECHNER; z: INTEGER_32
	do
		create tzr.make
		z := tzr.im_tickzeitrahmen( zeit )
		master := daten.first.als_midispur
		create t.make( master )
		t.streckung_voriger_schlag_einstellen( z )
		daten.do_all( agent {SPUR}.zeitsperre( t ) )
		if
			daten.for_all( agent {SPUR}.zeitstreckung( Current, t ) )
		then
			master.alle_parts_verschmelzen( Current )
			create iter.make( Current )
			if
				t.tempi_neu_schreiben( iter )
			then
				master.alle_parts_verschmelzen( Current )
				postdestruktiv
				Result := True
			else
				Result := False
			end
		else
			Result := False
		end
	ensure
		keine_doppelten( 0x0051 )
	end

	naechsten_schlag_strecken( zeit: INTEGER_32 ): BOOLEAN is
	require
		keine_doppelten( 0x0051 )
	local
		t: ZEITMAPPER; iter: ENSEMBLEITERATOR; master: MIDISPUR
		tzr: TICKZEITRECHNER; z: INTEGER_32
	do
		create tzr.make
		z := tzr.im_tickzeitrahmen( zeit )
		master := daten.first.als_midispur
		create t.make( master )
		t.streckung_naechster_schlag_einstellen( z )
		daten.do_all( agent {SPUR}.zeitsperre( t ) )
		if
			daten.for_all( agent {SPUR}.zeitstreckung( Current, t ) )
		then
			master.alle_parts_verschmelzen( Current )
			create iter.make( Current )
			if
				t.tempi_neu_schreiben( iter )
			then
				check keine_doppelten( 0x0051 ) end
				master.alle_parts_verschmelzen( Current )
				postdestruktiv
				Result := True
			else
				Result := False
			end
		else
			Result := False
		end
	ensure
		keine_doppelten( 0x0051 )
	end

	-- loesche_audiolink_global( n: INTEGER_32 ) is
	-- do
		-- daten.do_all( agent {MIDISPUR}.loesche_audiolink_global( n ) )
	-- end

	-- ueberlappungen_berichtigen is
	-- do
		-- daten.do_all( agent {MIDISPUR}.ueberlappungen_berichtigen )
	-- end
		--
	-- doppler_loeschen is
	-- do
		-- daten.do_all( agent {MIDISPUR}.doppler_loeschen )
	-- end

	-- ermittle_partdauer_in_msec( mp: MIDIPART ): REAL_64 is
	-- local
		-- a: ABSOLUTIST
	-- do
		-- create a.make( daten.first )
		-- if mp /= Void then Result := mp.partdauer_in_msec( a ) else Result := 0.0 end
	-- end

	ermittle_partstart( p: PART ): INTEGER_32 is
	-- local
	--    mp: MIDPART; ap: AUDIOPART
	do
		if p /= Void then Result := p.ermittle_startzeit else Result := 0 end
	end

	ermittle_partstart_in_msec( mp: MIDIPART ): REAL_64 is
	local
		a: ABSOLUTIST
	do
		create a.make( daten.first.als_midispur )
		if mp /= Void then Result := mp.start_in_msec( a ) else Result := 0.0 end
	end

	ermittle_partstopp_in_msec( mp: MIDIPART ): REAL_64 is
	local
		a: ABSOLUTIST
	do
		create a.make( daten.first.als_midispur )
		if mp /= Void then Result := mp.stopp_in_msec( a ) else Result := 0.0 end
	end

feature {ANY}

	spuren_laden( file: BINARY_FILE_READ ): BOOLEAN is
	require
		daten.is_empty
	local
		i, c, t: INTEGER_32; abbruch: BOOLEAN; ms: MIDISPUR; aus: AUDIOSPUR
	do
		file.read_integer_32_little_endian
		c := file.last_integer_32
		from
			i := 0
		variant
			c - i
		until
			i >= c or abbruch = True
		loop
			file.read_integer_32_little_endian
			t := file.last_integer_32
			if
				t = 0
			then
				create ms.make_empty( instrumente, i, i = 0 )
				if
					ms.laden( file )
				then
					daten.add_last( ms )
					abbruch := False
				else
					abbruch := True
				end
			else
				create aus.make( daten.count, 0, 1 )
				if
					aus.laden( file )
				then
					daten.add_last( aus )
					abbruch := False
				else
					abbruch := True
				end
			end
			i := i + 1
		end
		Result := not abbruch
	ensure
		Result = True
	end

	alle_referenzen_aktualisieren is
	local
		s: SPUR; ms: MIDISPUR;
		i, a: INTEGER_32
	do
		from
			i := 0
			a := daten.count
		variant
			a - i
		until
			i >= a
		loop
			s := daten @ i
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				ms.referenzen_aktualisieren( Current )
			end
			i := i + 1
		end
	end

	laden( file: BINARY_FILE_READ ): BOOLEAN is
	local
		i, c: INTEGER_32; abbruch, res: BOOLEAN
	do
		file.read_integer_32_little_endian
		if
			file.end_of_input
		then
			Result := False
		else
			c := file.last_integer_32
			if
				c = instrumente.count
			then
				from
					i := 0
				until
					i >= c or abbruch = True
				loop
					abbruch := not ( ( instrumente @ i ).laden( file ) )
					i := i + 1
				end
			else
				abbruch := True
			end
			if
				abbruch = False
			then
				res := spuren_laden( file )
				if
					res
				then
					alle_referenzen_aktualisieren
				end
			else
				res := False
			end
			Result := res
		end
	ensure
		Result /= False
	end

	-- aktuelle_spur_laden( file: BINARY_FILE_READ ): BOOLEAN is
	-- require
		-- aktuelle_spur < daten.count
	-- local
		-- ms: MIDISPUR
	-- do
		-- ms := neue_midispur
		-- if
			-- ms /= Void
		-- then
			-- Result := ( daten.last ).laden( file )
		-- else
			-- Result := True
		-- end
	-- end

	-- aktuelle_spur_speichern( file: BINARY_FILE_WRITE ) is
	-- require
		-- aktuelle_spur < daten.count
	-- do
		-- ( daten @ aktuelle_spur ).speichern( file )
	-- end

	alle_referenznummern_aktualisieren is
	local
		i, c: INTEGER_32
	do
		from
			i := 0
			c := daten.count
		variant
			daten.count - i
		until
			i >= c
		loop
			( daten @ i ).nummern_neu_setzen( i )
			i := i + 1
		end
		daten.do_all( agent {SPUR}.referenznummern_aktualisieren( Current ) )
	end

	speichern( file: BINARY_FILE_WRITE ) is
	local
		i, c: INTEGER_32
	do
		alle_referenznummern_aktualisieren

		c := instrumente.count
		file.put_integer_32_little_endian( c )
		from
			i := 0
		variant
			c - i
		until
			i >= c
		loop
			( instrumente @ i ).speichern( file )
			i := i + 1
		end

		c := daten.count
		file.put_integer_32_little_endian( c )
		from
			i := 0
		variant
			c - i
		until
			i >= c
		loop
			( daten @ i ).speichern( file )
			i := i + 1
		end
	end

-- ***************************** PARTVERDOPPELUNG ******************************

	parts_als_spiegel_ausschneiden: FAST_ARRAY[MIDISPUR] is
	local
		i, a: INTEGER_32; lems: FAST_ARRAY[MIDISPUR]
		s: SPUR; ms: MIDISPUR
	do
		create lems.with_capacity( 16 )
		a := daten.count
		from
			i := 0
		variant
			a - i
		until
			i >= a
		loop
			s := daten @ i
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				lems.add_last( ( ms ).selektierte_parts_als_spiegel_extrahieren )
			end
			i := i + 1
		end
		Result := lems
	end

	parts_als_midiparts_ausschneiden: FAST_ARRAY[MIDISPUR] is
	local
		i, a: INTEGER_32; lems: FAST_ARRAY[MIDISPUR]
		s: SPUR; ms: MIDISPUR
	do
		create lems.with_capacity( 16 )
		a := daten.count
		from
			i := 0
		variant
			a - i
		until
			i >= a
		loop
			s := daten @ i
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				lems.add_last( ms.selektierte_midiparts_klonen )
			end
			i := i + 1
		end
		Result := lems
	end

	parts_als_audioparts_ausschneiden: FAST_ARRAY[AUDIOSPUR] is
	local
		i, a: INTEGER_32; lems: FAST_ARRAY[AUDIOSPUR]
		s: SPUR; aus: AUDIOSPUR
	do
		create lems.with_capacity( 16 )
		a := daten.count
		from
			i := 0
		variant
			a - i
		until
			i >= a
		loop
			s := daten @ i
			if
				s.ist_audiospur
			then
				aus := s.als_audiospur
				lems.add_last( aus.selektierte_audioparts_klonen )
			end
			i := i + 1
		end
		Result := lems
	end

	parts_duplizieren( zeitdifferenz, spurdifferenz: INTEGER_32 ) is
	local
		i, j: INTEGER_32; ni: INTEGER_32; a, alems: INTEGER_32; midilems: FAST_ARRAY[MIDISPUR]; audiolems: FAST_ARRAY[AUDIOSPUR]
		s: SPUR; ms: MIDISPUR; aus: AUDIOSPUR
	do
		if
			zeitdifferenz /= 0 or spurdifferenz /= 0
		then
			a := daten.count
			midilems := parts_als_spiegel_ausschneiden
			alems := midilems.count
			from
				i := 0
				j := 0
			variant
				a - i
			until
				i >= a or j >= alems
			loop
				ni := ( ( i - spurdifferenz ). max( 0 ) ).min( a - 1 )
				s := daten @ ni
				if
					s.ist_midispur
				then
					ms := s.als_midispur
					ms.parts_einfuegen( Current, ( midilems @ j ), zeitdifferenz )
					j := j + 1
				end
				i := i + 1
			end
			audiolems := parts_als_audioparts_ausschneiden
			alems := audiolems.count
			from
				i := 0
				j := 0
			variant
				a - i
			until
				i >= a or j >= alems
			loop
				ni := ( ( i - spurdifferenz ). max( 0 ) ).min( a - 1 )
				s := daten @ ni
				if
					s.ist_audiospur
				then
					aus := s.als_audiospur
					aus.parts_einfuegen( Current, ( audiolems @ j ), zeitdifferenz )
					check aus.daten.count > 0 end
					j := j + 1
				end
				i := i + 1
			end
			daten.do_all( agent {SPUR}.sortieren )
			daten.do_all( agent {SPUR}.ordnen( Current ) )
			postdestruktiv
		end
	end

-- ***************************** PARTVERSCHIEBUNG ******************************

	parts_verschieben( zeitdifferenz, spurdifferenz: INTEGER_32 ) is
	local
		i, j: INTEGER_32; ni: INTEGER_32; a, alems: INTEGER_32; midilems: FAST_ARRAY[MIDISPUR]; audiolems: FAST_ARRAY[AUDIOSPUR]
		s: SPUR; ms: MIDISPUR; aus: AUDIOSPUR
	do
		if
			zeitdifferenz /= 0 or spurdifferenz /= 0
		then
			a := daten.count
			midilems := parts_als_midiparts_ausschneiden
			alems := midilems.count
			from
				i := 0
			variant
				a - i
			until
				i >= a
			loop
				s := daten @ i
				if
					s.ist_midispur
				then
					ms := s.als_midispur
					ms.selektierte_parts_entfernen( Current )
				end
				i := i + 1
			end
			from
				i := 0
				j := 0
			variant
				a - i
			until
				i >= a or j >= alems
			loop
				ni := ( ( i - spurdifferenz ). max( 0 ) ).min( a - 1 )
				s := daten @ ni
				if
					s.ist_midispur
				then
					ms := s.als_midispur
					ms.parts_einfuegen( Current, ( midilems @ j ), zeitdifferenz )
					j := j + 1
				end
				i := i + 1
			end
			audiolems := parts_als_audioparts_ausschneiden
			alems := audiolems.count
			from
				i := 0
			variant
				a - i
			until
				i >= a
			loop
				s := daten @ i
				if
					s.ist_audiospur
				then
					aus := s.als_audiospur
					aus.selektierte_parts_entfernen( Current )
				end
				i := i + 1
			end
			from
				i := 0
				j := 0
			variant
				a - i
			until
				i >= a or j >= alems
			loop
				ni := ( ( i - spurdifferenz ). max( 0 ) ).min( a - 1 )
				s := daten @ ni
				if
					s.ist_audiospur
				then
					aus := s.als_audiospur
					aus.parts_einfuegen( Current, ( audiolems @ j ), zeitdifferenz )
					check aus.daten.count > 0 end
					j := j + 1
				end
				i := i + 1
			end
			daten.do_all( agent {SPUR}.sortieren )
			daten.do_all( agent {SPUR}.ordnen( Current ) )
			postdestruktiv
		end
	end

-- ****************************** PARTS LOESCHEN *******************************

	selektierte_parts_entfernen is
	do
		destruktive_operation_fuer_alle_spuren( agent {SPUR}.selektierte_parts_entfernen( Current ) )
	end

-- **************************** PART ZERSCHNEIDEN ******************************

	lokal_zerschneiden_sub( spur, zeit: INTEGER_32 ) is
	require
		spur >= 0
		spur < daten.count
	local
		s: SPUR; ms: MIDISPUR; schneider: PARTSCHNEIDER
	do
		s := daten @ spur
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			create schneider.make_als_schneider( Current, ms, zeit, zeit )
			schneider.zerschneiden( Current )
		end
	end

	lokal_zerschneiden( spur, zeit: INTEGER_32 ) is
	require
		spur >= 0
		spur < daten.count
	do
		praedestruktiv
		lokal_zerschneiden_sub( spur, zeit )
		postdestruktiv
	end

-- *************************** PART DIMENSIONIEREN *****************************

	part_neudimensionieren( spur, zeit, neustopp: INTEGER_32 ) is
	local
		s: SPUR; ms: MIDISPUR; aus: AUDIOSPUR; schneider: PARTSCHNEIDER
	do
		praedestruktiv
		s := daten @ spur
		if
			s.ist_midispur
		then
			ms := s.als_midispur
			create schneider.make_als_schneider( Current, ms, zeit, neustopp )
			schneider.neudimensionieren
		else
			aus := s.als_audiospur
			create schneider.make_als_audioschneider( Current, aus, zeit, neustopp )
			schneider.neudimensionieren
		end
		postdestruktiv
	end

	part_wiederholen( spur, zeit, neustopp, quant: INTEGER_32 ) is
	local
		s: SPUR; ms: MIDISPUR; schneider: PARTSCHNEIDER
	do
		s := daten @ spur
		if
			s.ist_midispur
		then
			praedestruktiv
			ms := s.als_midispur
			create schneider.make_als_schneider( Current, ms, zeit, neustopp )
			schneider.wiederholen( quant )
			postdestruktiv
		end
	end

-- ***************************** LINIEN ZEICHNEN *******************************

feature {}

	-- setze_mult( mult: MULTIEINFUEGER; startzeit, stoppzeit, schritt: INTEGER_32; startwert, stoppwert: REAL_64 ) is
	-- local
		-- tzr: TICKZEITRECHNER
	-- do
		-- create tzr.make
		-- mult.setze_startzeit( tzr.im_tickzeitrahmen( startzeit ) )
		-- mult.setze_stoppzeit( tzr.im_tickzeitrahmen( stoppzeit ) )
		-- mult.setze_schritt( schritt.max( 10 ).min( stoppzeit - startzeit ) )
		-- mult.setze_startwert( startwert )
		-- mult.setze_stoppwert( stoppwert )
	-- end

feature {ANY}

	-- tempolinie( startzeit, stoppzeit, schritt: INTEGER_32; startwert, stoppwert: REAL_64 ) is
	-- require
		-- not daten.is_empty
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- if
			-- startzeit >= 0 and startzeit < stoppzeit and schritt > 0
		-- then
			-- m := daten.first
			-- create mult.make( m )
			-- setze_mult( mult, startzeit, stoppzeit, schritt, startwert, stoppwert )
			-- mult.tempolinie
			-- postdestruktiv
		-- end
	-- end

	-- pitchbendlinie( spur, startzeit, stoppzeit, schritt, startwert, stoppwert: INTEGER_32 ) is
	-- require
		-- spur < daten.count
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- if
			-- startzeit >= 0 and startzeit < stoppzeit and schritt > 0
		-- then
			-- m := daten @ spur
			-- create mult.make( m )
			-- setze_mult( mult, startzeit, stoppzeit, schritt, startwert.to_real_64, stoppwert.to_real_64 )
			-- mult.pitchbendlinie
			-- postdestruktiv
		-- end
	-- end

	-- chanpresslinie( spur, startzeit, stoppzeit, schritt, startwert, stoppwert: INTEGER_32 ) is
	-- require
		-- spur < daten.count
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- if
			-- startzeit >= 0 and startzeit < stoppzeit and schritt > 0
		-- then
			-- m := daten @ spur
			-- create mult.make( m )
			-- setze_mult( mult, startzeit, stoppzeit, schritt, startwert.to_real_64, stoppwert.to_real_64 )
			-- mult.chanpresslinie
			-- postdestruktiv
		-- end
	-- end

	-- controllerlinie( spur, startzeit, stoppzeit, schritt, startwert, stoppwert, typ: INTEGER_32 ) is
	-- require
		-- spur < daten.count
	-- local
		-- m: MIDISPUR; mult: MULTIEINFUEGER
	-- do
		-- if
			-- startzeit >= 0 and startzeit < stoppzeit and schritt > 0
		-- then
			-- m := daten @ spur
			-- create mult.make( m )
			-- setze_mult( mult, startzeit, stoppzeit, schritt, startwert.to_real_64, stoppwert.to_real_64 )
			-- mult.setze_typ( typ )
			-- mult.controllerlinie
			-- postdestruktiv
		-- end
	-- end

-- ***************************** TASTEN VERDOPPELN *****************************

	-- selektierte_tasten_duplizieren( zeitdiff, tastendiff: INTEGER_32 ) is
	-- local
		-- ms: MIDISPUR
	-- do
		-- if
			-- zeitdiff /= 0 or tastendiff /= 0
		-- then
			-- ms := daten @ aktuelle_spur
			-- ms.selektierte_tasten_duplizieren( Current, zeitdiff, tastendiff )
			-- postdestruktiv
		-- end
	-- end

-- **************************** TASTEN VERSCHIEBEN *****************************

	-- selektierte_tasten_verschieben( zeitdiff, tastendiff: INTEGER_32 ) is
	-- local
		-- ms: MIDISPUR
	-- do
		-- if
			-- zeitdiff /= 0 or tastendiff /= 0
		-- then
			-- ms := daten @ aktuelle_spur
			-- ms.selektierte_tasten_verschieben( Current, zeitdiff, tastendiff )
			-- postdestruktiv
		-- end
	-- end

-- *************************** TASTEN TEILEN & ANBINDEN ************************

	taste_suchen_und_teilen( spur, zeit, ton, quant: INTEGER_32 ): BOOLEAN is
	local
		s: SPUR; ms: MIDISPUR; einfueger: EREIGNISEINFUEGER; res: BOOLEAN
	do
		res := False
		s := daten @ spur
		if
			s.ist_midispur
		then
			praedestruktiv
			ms := s.als_midispur
			create einfueger.make( Current, ms )
			einfueger.setze_zeit( zeit )
			einfueger.setze_ton( ton )
			einfueger.setze_quant( quant )
			res := einfueger.taste_suchen_und_teilen
			postdestruktiv
		end
		Result := res
	end

	taste_suchen_und_anbinden( spur, zeit, ton, bereich: INTEGER_32 ): BOOLEAN is
	local
		s: SPUR; ms: MIDISPUR; einfueger: EREIGNISEINFUEGER; res: BOOLEAN
	do
		res := False
		s := daten @ spur
		if
			s.ist_midispur
		then
			praedestruktiv
			ms := s.als_midispur
			create einfueger.make( Current, ms )
			einfueger.setze_zeit( zeit )
			einfueger.setze_ton( ton )
			einfueger.setze_bereich( bereich )
			res := einfueger.taste_suchen_und_anbinden
			postdestruktiv
		end
		Result := res
	end

-- *********************** TASTEN NEUDIMENSIONIEREN ****************************

	-- selektierte_noten_veraendern( spur, laengendiff, velodiff: INTEGER_32 ) is
	-- local
		-- m: MIDISPUR; veraenderer: EREIGNISVERAENDERER
	-- do
		-- if
			-- laengendiff /= 0 or velodiff /= 0
		-- then
			-- m := daten @ spur
			-- create veraenderer.make( m )
			-- veraenderer.setze_laengendiff( laengendiff )
			-- veraenderer.setze_velodiff( velodiff )
			-- veraenderer.veraendern
			-- postdestruktiv
		-- end
	-- end

-- zum Testen

	tick_zu_msec( t: INTEGER_32 ): REAL_64 is
	local
		absolutum: ABSOLUTIST
	do
		create absolutum.make( daten.first.als_midispur )
		Result := absolutum.tick_zu_msec( t )
	end

	msec_zu_tick( t: REAL_64 ): INTEGER_32 is
	local
		absolutum: ABSOLUTIST
	do
		create absolutum.make( daten.first.als_midispur )
		Result := absolutum.msec_zu_tick( t )
	end

	-- note_auf_msecposition_einfuegen( msec: REAL_64; botschaft, laenge: INTEGER_32; stimmung: REAL_32 ) is
	-- require
		-- daten.count > 0
	-- local
		-- tick: INTEGER_32
	-- do
		-- tick := msec_zu_tick( msec )
		-- note_einfuegen( tick, botschaft, laenge, stimmung )
	-- end

	-- note_auf_msecposition_selektieren( msec: REAL_64; taste: INTEGER_32; kanal: INTEGER_8 ): BOOLEAN is
	-- local
		-- tick: INTEGER_32
	-- do
		-- tick := msec_zu_tick( msec )
		-- Result := ( daten @ aktuelle_spur ).aktivierte_taste_selektieren( tick, taste, kanal )
	-- end

-- ***************************** TASTEN LOESCHEN *******************************

	-- taste_in_zeitspanne_loeschen( spur, zeit, ton: INTEGER_32 ): BOOLEAN is
	-- local
		-- m: MIDISPUR; einfueger: EREIGNISEINFUEGER
	-- do
		-- m := daten @ spur
		-- create einfueger.make( Current, m )
		-- einfueger.setze_zeit( zeit )
		-- einfueger.setze_ton( ton )
		-- einfueger.taste_in_zeitspanne_loeschen
		-- postdestruktiv
		-- Result := einfueger.erfolg
	-- end

-- *************************** GLOBALE FUNKTIONEN ******************************

	-- global_loeschen_sub( start, stopp: INTEGER_32 ) is
	-- local
		-- i: INTEGER_32; m: MIDISPUR; schneider: PARTSCHNEIDER
	-- do
		-- from
			-- i := 0
		-- until
			-- i >= daten.count
		-- loop
			-- m := daten @ i
			-- create schneider.make( Current, m, start, start )
			-- schneider.zerschneiden( Current )
			-- create schneider.make( Current, m, stopp, stopp )
			-- schneider.zerschneiden( Current )
			-- m.parts_lokal_loeschen( Current, start, stopp )
			-- i := i + 1
		-- end
	-- end

	-- global_loeschen( start, stopp: INTEGER_32 ) is
	-- local
		-- z1, z2: INTEGER_32; tzr: TICKZEITRECHNER
	-- do
		-- create tzr.make
		-- z1 := tzr.im_tickzeitrahmen( start )
		-- z2 := tzr.im_tickzeitrahmen( stopp )
		-- if
			-- z1 < z2
		-- then
			-- praedestruktiv
			-- global_loeschen_sub( z1, z2 )
			-- postdestruktiv
		-- end
	-- end

	-- global_wegschieben_sub( von, nach: INTEGER_32 ) is
	-- local
		-- i: INTEGER_32; m: MIDISPUR; schneider: PARTSCHNEIDER
	-- do
		-- from
			-- i := 0
		-- until
			-- i >= daten.count
		-- loop
			-- m := daten @ i
			-- create schneider.make( Current, m, von, nach )
			-- schneider.zerschneiden( Current )
			-- m.parts_lokal_wegschieben( Current, von, nach )
			-- i := i + 1
		-- end
	-- end

	-- global_wegschieben( z1, z2: INTEGER_32 ) is
	-- local
		-- start, stopp: INTEGER_32; tzr: TICKZEITRECHNER
	-- do
		-- create tzr.make
		-- start := tzr.im_tickzeitrahmen( z1 )
		-- stopp := tzr.im_tickzeitrahmen( z2 )
		-- if
			-- start < stopp
		-- then
			-- praedestruktiv
			-- global_wegschieben_sub( start, stopp )
			-- postdestruktiv
		-- end
	-- end

	-- global_kopieren( z1, z2, z3: INTEGER_32 ) is
	-- local
		-- i, start, stopp, ziel, bereich: INTEGER_32; ms: MIDISPUR; tzr: TICKZEITRECHNER
	-- do
		-- create tzr.make
		-- start := tzr.im_tickzeitrahmen( z1 )
		-- stopp := tzr.im_tickzeitrahmen( z2 )
		-- ziel := tzr.im_tickzeitrahmen( z3 )
		-- if
			-- start < stopp and ( ziel < start or ziel > stopp )
		-- then
			-- praedestruktiv
			-- bereich := stopp - start
			-- if
				-- ziel > stopp
			-- then
				-- global_wegschieben_sub( ziel, ziel + bereich )
				-- from
					-- i := 0
				-- until
					-- i >= daten.count
				-- loop
					-- lokal_zerschneiden_sub( i, start )
					-- lokal_zerschneiden_sub( i, stopp )
					-- ( daten @ i ).parts_lokal_kopieren( Current, start, stopp, ziel )
					-- i := i + 1
				-- end
			-- else
				-- if
					-- ziel < start
				-- then
					-- --io.put_string( "vor wegschieben " ) daten.do_all( agent {MIDISPUR}.ausdrucken )
					-- global_wegschieben_sub( ziel, ziel + bereich )
					-- --io.put_string( "nach wegschieben " ) daten.do_all( agent {MIDISPUR}.ausdrucken )
					-- from
						-- i := 0
					-- until
						-- i >= daten.count
					-- loop
						-- lokal_zerschneiden_sub( i, start + bereich )
						-- lokal_zerschneiden_sub( i, stopp + bereich )
						-- ms := daten @ i
						-- --io.put_string( "vor kopieren" ) ms.ausdrucken
						-- ms.parts_lokal_kopieren( Current, start + bereich, stopp + bereich, ziel )
						-- --io.put_string( "nach kopieren" ) ms.ausdrucken
						-- i := i + 1
					-- end
				-- end
			-- end
			-- postdestruktiv
		-- end
	-- end

	-- global_verschieben( z1, z2, z3: INTEGER_32 ) is
	-- local
		-- i, start, stopp, ziel, bereich: INTEGER_32; ms: MIDISPUR; tzr: TICKZEITRECHNER
	-- do
		-- create tzr.make
		-- start := tzr.im_tickzeitrahmen( z1 )
		-- stopp := tzr.im_tickzeitrahmen( z2 )
		-- ziel := tzr.im_tickzeitrahmen( z3 )
		-- if
			-- start < stopp and ( ziel < start or ziel > stopp )
		-- then
			-- bereich := stopp - start
			-- if
				-- ziel > stopp
			-- then
				-- praedestruktiv
				-- global_wegschieben_sub( ziel, ziel + bereich ) -- schiebt alle Parts ab 'ziel' nach hinten
				-- --daten.do_all( agent {MIDISPUR}.ausdrucken )
				-- from
					-- i := 0
				-- until
					-- i >= daten.count
				-- loop
					-- lokal_zerschneiden_sub( i, start )
					-- lokal_zerschneiden_sub( i, stopp )
					-- ms := daten @ i
					-- ms.parts_lokal_kopieren( Current, start, stopp, ziel )
					-- i := i + 1
				-- end
				-- --io.put_string( "vor loeschen" ) daten.do_all( agent {MIDISPUR}.ausdrucken )
				-- global_loeschen_sub( start, stopp )
				-- --io.put_string( "nach loeschen" ) daten.do_all( agent {MIDISPUR}.ausdrucken )
				-- global_wegschieben_sub( start, stopp )
				-- --io.put_string( "nach wegschieben" ) daten.do_all( agent {MIDISPUR}.ausdrucken )
			-- else
				-- if
					-- ziel < start
				-- then
					-- global_wegschieben_sub( ziel, ziel + bereich )
					-- from
						-- i := 0
					-- until
						-- i >= daten.count
					-- loop
						-- lokal_zerschneiden_sub( i, start + bereich )
						-- lokal_zerschneiden_sub( i, stopp + bereich )
						-- ( daten @ i ).parts_lokal_kopieren( Current, start + bereich, stopp + bereich, ziel )
						-- i := i + 1
					-- end
					-- global_loeschen_sub( start + bereich, stopp + bereich )
					-- global_wegschieben_sub( start + bereich, stopp + bereich )
				-- end
				-- postdestruktiv
			-- end
		-- end
	-- end

-- CHECKS

feature {MIDIDATEN}

	keine_doppelten( s: INTEGER_16 ): BOOLEAN is
	do
		Result := daten.for_all( agent {SPUR}.keine_doppelten( s ) )
	end


end -- class ENSEMBLE

*/
