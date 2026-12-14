#pragma once

#include <string>
#include <vector>

#include "Parts.h"

class ENSEMBLE;

class MIDISPUR : public SPUR
{
private:

public:
	MIDISPUR() {};

	virtual bool ist_midispur() override { return true; }

	void initialisieren(/*FAST_ARRAY[INSTRUMENT],*/ int nr, bool als_masterspur)
	{
		spurnummer = nr;
		bin_masterspur = als_masterspur;
		// make_data
		// create spurparameter.make_aus_instrumenten(i)
		if (nr == 0)
		{
			name = "Master Track";
		}
		else
		{
			std::string str = std::to_string(spurnummer + 1);
			name = "MIDI Track " + str;
		}
	}

	void auffuellen()
	{
		if (daten.empty())
		{
			daten.push_back(std::make_shared<MIDIPART>());
			std::shared_ptr<PART> sp = daten.back();
			std::shared_ptr<MIDIPART> midipart = std::static_pointer_cast<MIDIPART>(sp);
			midipart->initialisieren(name, spurnummer, 0);
		}
	}

	void ereignis_einsetzen(ENSEMBLE*, std::shared_ptr<MIDIEREIGNIS>);

	virtual std::shared_ptr<MIDIEREIGNIS> suche_ereignis(int zeit, DWORD botschaft) 
	{
		std::shared_ptr<PART> p = suche_part_1(zeit);
		if (p != nullptr)
		{
			return p->suche_ereignis(zeit, botschaft);
		}
		else
		{
			return nullptr;
		}
	}

	virtual bool keine_doppelten(short s) override
	{
		bool result = false;

		for (auto it = daten.begin(); it != daten.end(); ++it)
		{
			result |= (*it).get()->keine_doppelten(s);
		}

		return result;
	}

	void eintrag_entfernen(int zeit, DWORD botschaft)
	{
		for (auto it = daten.begin(); it != daten.end(); ++it)
		{
			(*it).get()->eintrag_entfernen(zeit, botschaft);
		}
	}

	void ale_vorbereiten() {}
/*
		is
		local
		val : INTEGER_32
		do
			val : = spurparameter.parameter_ermitteln(4).to_integer_32
			if
				val >= 0
				then
				ale_a.add_last(0)
				ale_a.add_last(0x000000C0 | val.bit_shift_left(8))
				ale_a.add_last(0)
				ale_a.add_last(0)
				end
				end
*/
	virtual void ordnen(ENSEMBLE* me) override
	{
		/*
		assert(me != nullptr);
		int a = daten.size();
		for (int i = 0; i <= a; i++)
		{
			std::shared_ptr<PART> vorderer_part = daten[i];
		}
		*/
	}
	/*
	ordnen(me: ENSEMBLE) is
		require
		me /= Void
		local
		index : INTEGER_32;
vorderer_part: PART; hinterer_part: PART;
vorderer_midipart: MIDIPART; hinterer_midipart: MIDIPART
do
from
index : = 0
variant
daten.count - index
until
index + 1 >= daten.count
loop
vorderer_part : = daten @ index
if
not vorderer_part.ist_ein_spiegel
then
vorderer_midipart : = vorderer_part.als_midipart(Current)
vorderer_midipart.grenzen_ueberpruefen
end
hinterer_part : = daten @ (index + 1)
check hinterer_part.sinnvolle_grenzen end
if
vorderer_part.schneidet(hinterer_part)
then
vorderer_midipart : = vorderer_part.als_midipart(Current)
vorderer_midipart.grenzen_ueberpruefen
hinterer_midipart : = hinterer_part.als_midipart(Current)
me.referenzen_aufloesen(vorderer_midipart)
me.referenzen_aufloesen(hinterer_midipart)
vorderer_midipart.grenzen_uebernehmen(hinterer_midipart)
vorderer_midipart.importieren(hinterer_midipart)
vorderer_midipart.sortieren
daten.remove(index + 1)
else
index : = index + 1
end
end
end
*/

};

/*

class MIDISPUR

inherit
	SPUR

redefine
	ist_midispur, zeitsperre, zeitstreckung, keine_doppelten end

creation
	make, make_data, make_empty, als_midispur_kopieren, in_spiegel_kopieren

feature {ANY}

	ist_midispur: BOOLEAN is
	do
		Result := True
	end

feature {MIDISPUR, SMFIO}

	spurparameter: SPURPARAMETER

feature {ENSEMBLE}

	parameter_aendern( w: INTEGER_8; i: INTEGER_32 ) is
	do
		spurparameter.parameter_aendern( w, i )
		spurparameter_veraendert := True
	end
	parameter_ermitteln( i: INTEGER_32 ): INTEGER_8 is do Result := spurparameter.parameter_ermitteln( i ) end

feature {ANY}

	als_midispur: MIDISPUR is
	do
		Result := Current
	end

	als_audiospur: AUDIOSPUR is do Result := Void end

feature {ENSEMBLE}


feature {SPUR, ENSEMBLE}

	ermittle_outport: INTEGER_32 is
	do
		Result := spurparameter.outport
	end
	ermittle_inport: INTEGER_32 is
	do
		Result := spurparameter.inport
	end
	setze_outport( p: INTEGER_32 ) is
	do
		spurparameter.setze_outport( p )
	end
	setze_inport( p: INTEGER_32 ) is
	do
		spurparameter.setze_inport( p )
	end

	ermittle_outkanal: INTEGER_32 is
	do
		Result := spurparameter.ermittle_outkanal
	end
	ermittle_inkanal: INTEGER_32 is
	do
		Result := spurparameter.inkanal
	end
	setze_outkanal( k: INTEGER_32 ) is
	do
		spurparameter.setze_outkanal( k )
	end
	setze_inkanal( k: INTEGER_32 ) is
	do
		spurparameter.setze_inkanal( k )
	end

feature {ENSEMBLE, SCHNELLSPURSCHREIBER}


feature {ENSEMBLE}

	make( i: FAST_ARRAY[INSTRUMENT]; nr: INTEGER_32; als_masterspur: BOOLEAN ) is
	do
		make_empty( i, nr, als_masterspur )
		auffuellen
	end

feature {ENSEMBLE}

	alle_spiegelparts_realisieren is
	local
		i, a: INTEGER_32; p: PART; mp: MIDIPART
	do
		from
			i := 0
			a := daten.count
		until
			i >= a
		loop
			p := daten @ i
			if
				p.ist_ein_spiegel
			then
				mp := p.als_midipart( Current.als_midispur )
				mp.sortieren
			end
			i := i + 1
		end
	end

	eventuellen_spiegelpart_realisieren( zeit: INTEGER_32 ) is
	local
		p: PART; mp: MIDIPART
	do
		p := suche_part_1( zeit )
		if
			p /= Void
		then
			if
				p.ist_ein_spiegel
			then
				mp := p.als_midipart( Current.als_midispur )
				mp.sortieren
				check daten.fast_occurrences( mp ) = 1 end
			end
		end
		check p /= Void end
	end

	cuepoints_loeschen is
	require
		bin_masterspur
		nur_ein_part
	local
		mp: MIDIPART
	do
		mp := daten.first.als_midipart( Current.als_midispur )
		mp.cuepoints_loeschen
	end

	cuepoints_erneuern( taktum: TAKTIERER; absolutum: ABSOLUTIST; ensemblelaenge: INTEGER_32 ) is
	require
		bin_masterspur
		nur_ein_part
	local
		mp: MIDIPART
	do
		mp := daten.first.als_midipart( Current.als_midispur )
		mp.cuepoints_erneuern( taktum, absolutum, ensemblelaenge )
	end

feature {}

	fuer_alle_spiegelparts(action: ROUTINE[TUPLE[SPIEGELPART]]) is
	local
		i, a: INTEGER_32; p: PART; sp: SPIEGELPART
	do
		from
			i := 0
			a := daten.count
		variant
			a - i
		until
			i >= a
		loop
			p := daten @ i
			if
				p.ist_ein_spiegel
			then
				sp := p.als_spiegelpart( Current.als_midispur )
				action.call( [ sp ] )
			end
			i := i + 1
		end
	end

feature {MIDISPUR}

	bearbeiter_auswerfen: PARTBEARBEITER is
	require
		mein_bearbeiter = Void
	do
		create mein_bearbeiter.make( Current.als_midispur )
		Result := mein_bearbeiter
	end

	bearbeiter_abmelden is
	require
		mein_bearbeiter /= Void
	do
		mein_bearbeiter := Void
		reduzieren
	end

-- ****************************** PARTS LOESCHEN *******************************

feature {MIDIDATEN, ENSEMBLE}

	selektierte_parts_entfernen( e: ENSEMBLE ) is
	local
		msba: PARTBEARBEITER
	do
		msba := bearbeiter_auswerfen
		msba.selektierte_parts_entfernen( e, Current )
		bearbeiter_abmelden
	end

feature {ENSEMBLE}

-- Bestandteil der 'Undo ausführen'-Funktion

	als_midispur_kopieren(ms: MIDISPUR; als_masterspur: BOOLEAN ) is
	local
		i: INTEGER_32; p: PART; mp: MIDIPART; sp: SPIEGELPART
	do
		bin_masterspur := als_masterspur
		spurnummer := ms.spurnummer
		spurparameter := ( ms.spurparameter ).standard_twin
		create daten.with_capacity( ms.daten.count )
		create name.copy( ms.ermittle_spurnamen )
		from
			i := 0
		until
			i >= ms.daten.count
		loop
			p := ms.daten @ i
			if
				not p.ist_ein_spiegel
			then
				create mp.kopieren( p.als_midipart( Current ) )
				daten.add_last( mp )
			else
				create sp.kopieren( p.als_spiegelpart( Current ) )
				daten.add_last( sp )
			end
			i := i + 1
		end
	ensure
		spurnummer = 0 implies bin_masterspur
	end

-- Bestandteil der 'Spur verdoppeln'-Funktion

	in_spiegel_kopieren( ms: MIDISPUR ) is
	require
		nicht_die_masterspur_kopieren: ms.spurnummer > 0
	local
		i: INTEGER_32; p: PART; sp: SPIEGELPART
	do
		bin_masterspur := False
		spurnummer := ms.spurnummer
		spurparameter := ( ms.spurparameter ).standard_twin
		create daten.with_capacity( ms.daten.count )
		create name.copy( ms.ermittle_spurnamen )
		from
			i := 0
		until
			i >= ms.daten.count
		loop
			p := ms.daten @ i
			create sp.kopieren( p.als_spiegelpart( Current ) )
			daten.add_last( sp )
			i := i + 1
		end
	end

feature {ENSEMBLE, SMFIO, PARTSCHNEIDER, ZEITMAPPER}

	als_masterspur_ordnen( me: ENSEMBLE ) is
	require
		bin_masterspur
		not daten.first.ist_ein_spiegel
	local
		mp: MIDIPART
	do
		alle_parts_verschmelzen( me )
		mp := daten.first.als_midipart( Current )
		mp.sortieren
		mp.grenzen_selbst_festlegen
	end

feature {ENSEMBLE, SMFIO, PARTSCHNEIDER, ZEITMAPPER}

	sortieren is
	local
		sorter: COLLECTION_SORTER[PART]
	do
		sorter.sort( daten )
		fuer_alle_midiparts( agent {MIDIPART}.sortieren )
	end

	partgrenzen_automatisch_festlegen is
	local
		i: INTEGER_32; n: INTEGER_32; p: PART; mp: MIDIPART
	do
		from
			i := 0
			n := daten.count
		until
			i >= n
		loop
			p := daten @ i
			mp := p.als_midipart( Current.als_midispur )
			mp.grenzen_selbst_festlegen
			i := i + 1
		end
	end

	neuer_part( me: ENSEMBLE; sz, ez: INTEGER_32 ): PART is
	require
		startzeit_positiv: sz >= 0
		sinnvolle_grenzen: ez > sz
	local
		p: MIDIPART
	do
		create p.make( name, spurnummer, daten.count )
		p.setze_stopp( ez )
		p.setze_start( sz )
		check
			p.ermittle_startzeit = sz
		end
		daten.add_last( p )
		sortieren
		ordnen( me )
		Result := p
	end

	alle_parts_verschmelzen( me: ENSEMBLE ) is
	-- require
		-- not daten.is_empty -- Masterspur
	local
		letzter_partstopp: INTEGER_32
		neu: PART
	do
		if
			daten.is_empty
		then
			neu := neuer_part( me, 0, ermittle_tickbasis )
		else
			letzter_partstopp := daten.last.ermittle_stoppzeit
			daten.do_all( agent {PART}.setze_stopp( letzter_partstopp ) )
			ordnen( me )
		end
	ensure
		nur_noch_ein_part_uebrig: daten.count = 1
	end

	korrigiere_timesigs( me: ENSEMBLE; korrektor: KORREKTOR ) is
	require
		bin_masterspur
		alles_abgemeldet
	do
		if
			daten.count > 1
		then
			alle_parts_verschmelzen( me )
		end
		fuer_alle_midiparts( agent korrektor.korrigiere_timesigs( ? ) )
	ensure
		nur_ein_part
	end

-- ## Verändern ## --

feature {ENSEMBLE}

	zeitsperre( t: ZEITMAPPER ) is
	do
		fuer_alle_midiparts( agent t.zeitsperre( ? ) )
	end

	zeitstreckung( e: ENSEMBLE; t: ZEITMAPPER ): BOOLEAN is
	local
		neu: PART
	do
		if
			t.ermittle_map_start < t.ermittle_map_ende
		then
			neu := neuer_part( e, t.ermittle_map_start, t.ermittle_map_ende )
			if
				bei_allen_midiparts( agent {MIDIPART}.zeitstreckung( t, not bin_masterspur ) )
			then
				fuer_alle_midiparts( agent {MIDIPART}.grenzen_ueberpruefen )
				sortieren
				ordnen( e )
				Result := True
			else
				Result := False
			end
		end
	end

feature {ZEITMAPPER}

	ermittle_lokales_tempo( z: INTEGER_32 ): REAL_64 is
	require
		daten.count = 1 -- Masterspur
		not daten.first.ist_ein_spiegel
	local
		mp: MIDIPART
	do
		mp := daten.first.als_midipart( Current )
		Result := mp.ermittle_lokales_tempo( z )
	end

-- ***************************** PARTVERDOPPELUNG ******************************

feature {ENSEMBLE, SMFIO, PARTSCHNEIDER, ZEITMAPPER}

	parts_einfuegen( me: ENSEMBLE; ms: MIDISPUR; diff: INTEGER_32 ) is
	local
		i: INTEGER_32; msa: INTEGER_32;
		p: PART; mp: MIDIPART; sp: SPIEGELPART
	do
		msa := ms.ermittle_anzahl_eintraege
		from
			i := 0
		until
			i >= msa
		loop
			p := ms.ermittle_eintrag( i )
			if
				not p.ist_ein_spiegel
			then
				create mp.kopieren( p.als_midipart( Void ) )
				p := mp
			else
				create sp.kopieren( p.als_spiegelpart( Void ) )
				sp.referenznummern_aktualisieren( me )
				sp.referenz_aktualisieren( me )
				p := sp
			end
			p.versetzen( diff )
			daten.add_last( p )
			i := i + 1
		end
	end

-- ***************************** PARTVERSCHIEBUNG ******************************

	selektierte_midiparts_klonen: MIDISPUR is
	local
		ems: MIDISPUR; i: INTEGER_32; p: PART; mp: MIDIPART; sp: SPIEGELPART
	do
		create ems.make_data
		from
			i := 0
		until
			i >= daten.count
		loop
			p := daten @ i
			if
				p.ist_selektiert
			then
				if
					not p.ist_ein_spiegel
				then
					create mp.kopieren( p.als_midipart( Current ) )
				else
					create sp.kopieren( p.als_spiegelpart( Current ) )
					mp := sp.als_midipart( Void )
				end
				ems.anhaengen( mp )
			end
			i := i + 1
		end
		Result := ems
	end

-- ***************************** PARTVERDOPPELUNG ******************************

	selektierte_parts_als_spiegel_extrahieren: MIDISPUR is
	local
		ems: MIDISPUR; i: INTEGER_32; p: PART; sp: SPIEGELPART
	do
		create ems.make_data
		from
			i := 0
		until
			i >= daten.count
		loop
			p := daten @ i
			if
				p.ist_selektiert
			then
				if
					not p.ist_ein_spiegel
				then
					create sp.kopieren( p.als_spiegelpart( Current.als_midispur ) )
					check sp.ermittle_referenz = p end
				else
					create sp.kopieren( p.als_spiegelpart( Current.als_midispur ) )
				end
				--io.put_string( "kopiere Referenz " )
				--io.put_pointer( sp.ermittle_referenz.to_pointer )
				--io.put_new_line
				ems.anhaengen( sp )
			end
			i := i + 1
		end
		Result := ems
	end

-- ## Suchen ## --

feature {ANY}


	suche_nach_tasten( zeit, ton: INTEGER_32 ): TUPLE[MIDIEREIGNIS, PART] is
	local
		i: INTEGER_32; p: PART; mp: MIDIPART
		e: MIDIEREIGNIS; erg: TUPLE[MIDIEREIGNIS, PART]
	do
		from
			i := 0
			erg := Void
		until
			i >= daten.count or erg /= Void
		loop
			p := daten @ i
			if
				zeit >= p.ermittle_startzeit and zeit < p.ermittle_stoppzeit
			then
				mp := p.als_midipart( Current )
				e := mp.suche_taste( zeit, ton )
				if
					e /= Void
				then
					erg := [e, p]
				end
			end
			i := i + 1
		end
		Result := erg
	end

-- ## Einfügen ## --

feature {EREIGNISEINFUEGER}

-- *****************************************************************************

feature {SPUR}

-- ************************ LADE- UND SPEICHERFUNKTION *************************

feature {ENSEMBLE}

	laden( file: BINARY_FILE_READ ): BOOLEAN is
	local
		i, c, version, parttyp: INTEGER_32;
		abbruch: BOOLEAN;
		mp: MIDIPART; sp: SPIEGELPART
	do
		if
			not daten.is_empty
		then
			daten.clear_count_and_capacity
		end
		file.read_integer_32_little_endian
		version := file.last_integer_32
		if
			version >= 1
		then
			abbruch := not spurparameter.laden( file )

			file.read_integer_32_little_endian
			c := file.last_integer_32
			create name.make_empty
			from
				i := 0
			until
				i >= c
			loop
				file.read_integer_32_little_endian
				name.add_last( file.last_integer_32.to_character )
				i := i + 1
			end

			file.read_integer_32_little_endian
			c := file.last_integer_32
			from
				i := 0
			until
				i >= c or abbruch = True
			loop
				if
					version > 1
				then
					file.read_integer_32_little_endian
					parttyp := file.last_integer_32
				else
					parttyp := 0
				end
				if
					parttyp = 0
				then
					create mp.make( "Geladen", spurnummer, 0 )
					if
						mp.laden( file )
					then
						daten.add_last( mp )
						abbruch := False
					else
						abbruch := True
					end
				else
					create sp.make( Void, spurnummer, 0 )
					if
						sp.laden( file )
					then
						daten.add_last( sp )
						abbruch := False
					else
						abbruch := True
					end
				end
				i := i + 1
			end
			Result := not abbruch
		else
			Result := False
		end
	ensure
		Result = True
	end

	speichern( file: BINARY_FILE_WRITE ) is
	local
		i, c, d, typ: INTEGER_32; p: PART; mp: MIDIPART; sp: SPIEGELPART
	do
		file.put_integer_32_little_endian( 0 ) -- MIDI-Spur
		file.put_integer_32_little_endian( 2 ) -- Version des Speicherformats
		spurparameter.speichern( file )

		c := name.count
		file.put_integer_32_little_endian( c )
		from
			i := 0
		until
			i >= c
		loop
			d := ( name @ ( i + 1 ) ).to_integer_8.to_integer_32
			file.put_integer_32_little_endian( d )
			i := i + 1
		end

		c := daten.count
		file.put_integer_32_little_endian( c )
		from
			i := 0
		until
			i >= c
		loop
			p := daten @ i
			if
				not p.ist_ein_spiegel
			then
				typ := 0									-- ab Version 2
				file.put_integer_32_little_endian( typ )	-- ............
				mp := p.als_midipart( Current )
				mp.speichern( file )
			else
				typ := 1									-- ab Version 2
				file.put_integer_32_little_endian( typ )	-- ............
				sp := p.als_spiegelpart( Current )
				sp.speichern( file )
			end
			i := i + 1
		end
	end

feature {ENSEMBLE}

	nummern_neu_setzen( sn: INTEGER_32 ) is
	local
		i, a: INTEGER_32; p: PART
	do
		spurnummer := sn
		from
			i := 0
			a := daten.count
		variant
			daten.count - i
		until
			i >= a
		loop
			p := daten @ i
			p.nummern_neu_setzen( sn, i )
			i := i + 1
		end
	end

feature {SPURARRAY}

	referenznummern_aktualisieren( me: SPURARRAY ) is
	do
		fuer_alle_spiegelparts( agent {SPIEGELPART}.referenznummern_aktualisieren( me ) );
	end

	referenzen_aktualisieren( me: SPURARRAY ) is
	do
		fuer_alle_spiegelparts( agent {SPIEGELPART}.referenz_aktualisieren( me ) );
	end

	suche_nummer_fuer_referenz( mp: MIDIPART): INTEGER_32 is
	local
		i, a, partnummer: INTEGER_32; p: PART; mp2: MIDIPART
	do
		partnummer := -1
		from
			i := 0
			a := daten.count
		variant
			a - i
		until
			i >= a or partnummer >= 0
		loop
			p := daten @ i
			if
				not p.ist_ein_spiegel
			then
				mp2 := p.als_midipart( Current )
				if
					mp = mp2
				then
					partnummer := i
				end
			end
			i := i + 1
		end
		Result := partnummer
	end

	suche_referenz_fuer_nummer( partnummer: INTEGER_32 ): MIDIPART is
	require
		partnummer >= 0
		partnummer < daten.count
	local
		p: PART; sp: SPIEGELPART
	do
		from
			p := daten @ partnummer
		until
			not p.ist_ein_spiegel
		loop
			sp := p.als_spiegelpart( Current )
			p := sp.ermittle_referenz
			check p /= Void end
		end
		Result := p.als_midipart( Current )
	end

	alle_referenzen_aufloesen( me: SPURARRAY ) is
	local
		i, a: INTEGER_32; p: PART; mp: MIDIPART
	do
		from
			i := 0
			a := daten.count
		until
			i >= a
		loop
			p := daten @ i
			if
				p /= Void
			then
				if
					not p.ist_ein_spiegel
				then
					mp := p.als_midipart( Current )
					me.referenzen_aufloesen( mp )
				end
			end
			i := i + 1
		end
	end

	referenzen_aufloesen( mp: MIDIPART ) is
	local
		i, a: INTEGER_32; p: PART; sp: SPIEGELPART
	do
		from
			i := 0
			a := daten.count
		until
			i >= a
		loop
			p := daten @ i
			if
				p /= Void
			then
				if
					p.ist_ein_spiegel
				then
					sp := p.als_spiegelpart( Current )
					if
						sp.ermittle_referenz = mp
					then
						daten.put( p.als_midipart( Current ), i )
					end
				end
			end
			i := i + 1
		end
	end

feature {EREIGNISVERAENDERER, EREIGNISEINFUEGER}

	fuer_alle_midiparts(action: ROUTINE[TUPLE[MIDIPART]]) is
	local
		i, a: INTEGER_32; p: PART; mp: MIDIPART
	do
		from
			i := 0
			a := daten.count
		until
			i >= a
		loop
			p := daten @ i
			if
				not p.ist_ein_spiegel
			then
				mp := p.als_midipart( Current.als_midispur )
				action.call( [ mp ] )
			end
			i := i + 1
		end
	end

	bei_allen_midiparts(function: FUNCTION[TUPLE[MIDIPART], BOOLEAN]): BOOLEAN is
	local
		i, a: INTEGER_32; p: PART; mp: MIDIPART; b: BOOLEAN
	do
		from
			i := 0
			a := daten.count
			b := True
		until
			i >= a or not b
		loop
			p := daten @ i
			if
				not p.ist_ein_spiegel
			then
				mp := p.als_midipart( Current.als_midispur )
				b := function.item( [ mp ] )
			end
			i := i + 1
		end
		Result := b
	end

-- ## Entfernen ## --

feature {MIDISPUR, ENSEMBLE}

	loesche_nichtmasterereignisse is
	do
		fuer_alle_midiparts( agent {MIDIPART}.ereignistyp_loeschen( 0x0007 ) )
		fuer_alle_midiparts( agent {MIDIPART}.ereignistyp_loeschen( 0x0051 ) )
		fuer_alle_midiparts( agent {MIDIPART}.ereignistyp_loeschen( 0x0058 ) )
		fuer_alle_midiparts( agent {MIDIPART}.ereignistyp_loeschen( 0x0059 ) )
	end

feature {ANY}

	ereignis_entfernen( zeit, botschaft: INTEGER_32 ) is
	do
		fuer_alle_midiparts( agent {MIDIPART}.eintrag_entfernen( zeit, botschaft ) )
	end

	ereignis_umschalten( zeit: INTEGER_32; botschaft: INTEGER_32 ): BOOLEAN is
	local
		e: MIDIEREIGNIS
	do
		e := suche_ereignis( zeit, botschaft )
		if
			e /= Void
		then
			e.umschalten
			Result := True
		else
			Result := False
		end
	end

	selektierte_ereignisse_entfernen is
	do
		fuer_alle_midiparts( agent {MIDIPART}.selektierte_ereignisse_entfernen )
	end

	tempi_entfernen( start, stopp: INTEGER_32 ) is
	do
		fuer_alle_midiparts( agent {MIDIPART}.tempi_entfernen( start, stopp ) )
	ensure
		daten.count = old daten.count
	end

	ereignistyp_loeschen( status: INTEGER_16 ) is
	do
		fuer_alle_midiparts( agent {MIDIPART}.ereignistyp_loeschen( status ) )
	end

-- ## Extrahieren ## --

feature {SMFIO}

	alles_extrahieren: MIDIARRAY is
	local
		i, a: INTEGER_32; ema: MIDIARRAY; aba: ARRAYBEARBEITER
	do
		create ema.make_data
		aba := ema.bearbeiter_auswerfen
		a := daten.count
		from
			i := 0
		until
			i >= a
		loop
			( ( daten @ i ).als_midipart( Current.als_midispur ) ).alles_extrahieren( aba )
			i := i + 1
		end
		ema.bearbeiter_abmelden
		Result := ema
	end

feature {ANY}

	externes_array_einfuegen( e: ENSEMBLE; p: POINTER; arraylaenge: INTEGER_32; takt: TAKTIERER ) is
	local
		p2: MIDIPART
	do
		if
			arraylaenge > 0
		then
			create p2.aus_externem_array_erzeugen( p, arraylaenge, "Recording", daten.count, takt, spurparameter.inport, spurparameter.inkanal )
			if
				not p2.ist_leer
			then
				daten.add_last( p2 )
			end
			sortieren
			ordnen( e )
		end
	end

feature {}

	suche_taste_qua_starttick( zeit, ton: INTEGER_32; kanal: INTEGER_8 ): MIDIEREIGNIS is
	local
		i: INTEGER_32; gefunden: BOOLEAN; p: PART
	do
		from
			i := 0
			gefunden := False
		until
			i >= daten.count or gefunden
		loop
			p := daten @ i
			if
				zeit >= p.ermittle_startzeit and zeit < p.ermittle_stoppzeit
			then
				Result := p.aktivierte_taste( zeit, ton, kanal )
			else
				Result := Void
			end
			gefunden := ( Result /= Void )
			i := i + 1
		end
	end

	beflagge( me: MIDIEREIGNIS; neue_flags: INTEGER_32 ) is
	local
		flags, alte_flags, alte_sysinfo, neue_sysinfo, alte_stimminfo, neue_stimminfo: INTEGER_16
		alte_info: INTEGER_32
	do
		alte_info := me.ermittle_info
		alte_flags := alte_info.bit_shift_right( 16 ).to_integer_16
		alte_info := alte_info & 0x0000FFFF
		alte_sysinfo := alte_flags & 0x0003
		neue_sysinfo := neue_flags.to_integer_16 & 0x0003
		if neue_sysinfo = 0 then neue_sysinfo := alte_sysinfo end
		alte_stimminfo := alte_flags & 0x000C
		neue_stimminfo := neue_flags.to_integer_16 & 0x000C
		if neue_stimminfo = 0 then neue_stimminfo := alte_stimminfo end
		flags := neue_sysinfo | neue_stimminfo
		me.setze_info( alte_info | flags.to_integer_32.bit_shift_left( 16 ) )
	end

-- ## Edieren ## --

feature {ANY}

	note_aktualisieren( zeit, botschaft, neue_taste, neuer_kanal, neue_velo, neue_laenge, neue_flags: INTEGER_32 ) is
	-- Funktion des "Edit Note"-Dialogs
	require
		neue_taste.fit_integer_8
		neue_velo.fit_integer_8
		neue_laenge.fit_integer_16
		neue_flags.fit_integer_16
	local
		me: MIDIEREIGNIS; alte_taste: INTEGER_32; alter_kanal: INTEGER_8
	do
		alte_taste := ( botschaft.bit_shift_right( 8 ) ) & 0x0000007F
		alter_kanal := ( botschaft & 0x0000000F ).to_integer_8
		me := suche_taste_qua_starttick( zeit, alte_taste, alter_kanal )
		if
			me /= Void
		then
			me.setze_kanal( neuer_kanal.to_integer_8 )
			if
				neue_taste /= alte_taste
			then
				me.setze_val1( neue_taste.to_integer_16 )
			end
			me.setze_val2( neue_velo.to_integer_16 )
			me.setze_info( neue_laenge | neue_flags.bit_shift_left( 16 ) )
		end
	end

	notenflags_aktualisieren( zeit, botschaft, neue_flags: INTEGER_32 ) is
	require
		neue_flags.fit_integer_16
	local
		me: MIDIEREIGNIS
		alte_taste: INTEGER_32
		alter_kanal: INTEGER_8
	do
		alte_taste := ( botschaft.bit_shift_right( 8 ) ) & 0x0000007F
		alter_kanal := ( botschaft & 0x0000000F ).to_integer_8
		me := suche_taste_qua_starttick( zeit, alte_taste, alter_kanal )
		if
			me /= Void
		then
			beflagge( me, neue_flags )
		end
	end

end -- class MIDISPUR

*/
