#pragma once

#include "Ereignisse.h"

#include "assert.h"

class ARRAYLESER;
class ARRAYBEARBEITER;

class ARRAYDATEN
{
public:
	std::vector<std::shared_ptr<MIDIEREIGNIS>> daten;

	ARRAYDATEN()
	{
		daten.reserve(128);
	}

	bool ist_leer() 
	{
		return daten.empty();
	}

	std::shared_ptr<MIDIEREIGNIS> erster_eintrag()
	{
		// std::cout << " Anzahl Eintraege = " << daten.size() << std::endl;
		return daten.front();
	}

	std::shared_ptr<MIDIEREIGNIS> letzter_eintrag()
	{
		// std::cout << " Anzahl Eintraege = " << daten.size() << std::endl;
		return daten.back();
	}

	void anhaengen(std::shared_ptr<MIDIEREIGNIS> e)
	{
		daten.push_back(e);
	}

	void ausdrucken(ZEITSPANNE* z) 
	{
		std::cout << "Anzahl Eintraege in ARRAYDATEN = " << daten.size() << std::endl;
		for (int i = 0; i < daten.size(); i++)
		{
			std::shared_ptr<MIDIEREIGNIS> e = daten[i];
			if (e->ist_Notenereignis())
			{
				std::shared_ptr<NOTENEREIGNIS> n = std::static_pointer_cast<NOTENEREIGNIS>(e);
				n->ausdrucken(z);
			}
			else
			{
				e->ausdrucken(z);
			}
		}
	}

	void sortieren()
	{
		std::sort(daten.begin(), daten.end());
	}

	void alle_versetzen(int zeitliche_versetzung) 
	{
		for (auto it = daten.begin(); it != daten.end(); ++it)
		{
			(*it).get()->versetzen(zeitliche_versetzung);
		}
	}

	int ermittle_anzahl_eintraege() 
	{
		return (int) daten.size();
	}

	std::shared_ptr<MIDIEREIGNIS> ermittle_eintrag(int i) 
	{
		assert(i >= 0); 
		assert(i < daten.size());
		assert(daten[i] != nullptr);
		return daten[i];
	}

	void reduzieren()
	{
		std::vector<std::shared_ptr<MIDIEREIGNIS>> neue_daten;
		neue_daten.reserve(daten.size());
		for (int i = 0; i < daten.size(); i++)
		{
			std::shared_ptr<MIDIEREIGNIS> me = daten[i];
			if (me != nullptr)
			{
				if (!me->ist_verworfen())
				{
					neue_daten.push_back(me);
				}
			}
		}
		daten.swap(neue_daten);
	}

	// -------------- Checks --------------------------

	virtual bool keine_doppelten(short s)
	{
		int za = -1;
		bool gefunden = false;
		for (int i = 0; i < daten.size(); i++)
		{
			std::shared_ptr<MIDIEREIGNIS> e = daten[i];
			if (e->ermittle_status() == s)
			{
				int z = e->ermittle_relative_zeit();
				if (za == z)
				{
					gefunden = true;
				}
				za = z;
			}
			if (gefunden) break;
			assert(!gefunden);
		}
		return !gefunden;
	}
};

/*

class ARRAYDATEN

inherit
	COMPARABLE

creation
	make_data, make_with_capacity

feature {ANY}

	infix "<" ( other: ARRAYDATEN ): BOOLEAN is
	do
		Result := erster_eintrag.ermittle_relative_zeit < other.erster_eintrag.ermittle_relative_zeit
	end

feature {MIDIARRAY}

	make_data is
	do
		create daten.with_capacity( 128 )
	end

	make_with_capacity( i: INTEGER_32 ) is
	do
		create daten.with_capacity( i )
	end

	wegwerfen is do daten.clear_count_and_capacity end

feature {ARRAYDATEN, ARRAYLESER}


feature {ARRAYSELEKTOR}

	alle_ereignisse_selektieren is
	do
		daten.do_all( agent {MIDIEREIGNIS}.selektieren )
	end

	alle_ereignisse_deselektieren is
	do
		daten.do_all( agent {MIDIEREIGNIS}.deselektieren )
	end

feature {ARRAYVERSETZER}

	alle_kanalinfos_ueberschreiben( k: INTEGER_8 ) is
	do
		daten.do_all ( agent {MIDIEREIGNIS}.setze_kanal( k ) )
	end

	selektierte_tasten_stufenversetzen( zeitdiff, stufendiff, oktdiff: INTEGER_32 ) is
	local
		i, taste, saencode, nt: INTEGER_32; stimmung: REAL_32; me: MIDIEREIGNIS
	do
		from
			i := 0
		until
			i >= daten.count
		loop
			me := daten @ i
			if
				me.status = 0x0090 and me.ist_selektiert = True
			then
				me.setze_relative_zeit( ( me.ermittle_relative_zeit + zeitdiff ).max( 0 ) )
				if
					stufendiff < 0
				then
					taste := me.ermittle_val1
					saencode := me.ermittle_addens
					stimmung := me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
					nt := taste_um_x_stufen_erniedrigen( taste, stufendiff, $saencode, $stimmung )
					me.setze_val1( ( nt + oktdiff * 12 ).max( 1 ).min( 127 ).to_integer_16 )
					me.setze_addens( saencode )
					me.setze_stimmung( ( ( stimmung + oktdiff.to_real_32 * {REAL_32 1200.0} ) * {REAL_32 1000.0} ).force_to_integer_32 )
				else
					if
						stufendiff > 0
					then
						taste := me.ermittle_val1
						saencode := me.ermittle_addens
						stimmung := me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
						nt := taste_um_x_stufen_erhoehen( taste, stufendiff, $saencode, $stimmung )
						me.setze_val1( ( nt + oktdiff * 12 ).max( 1 ).min( 127 ).to_integer_16 )
						me.setze_addens( saencode )
						me.setze_stimmung( ( ( stimmung + oktdiff.to_real_32 * {REAL_32 1200.0} ) * {REAL_32 1000.0} ).force_to_integer_32 )
					else -- nur im Oktavabstand versetzen
						taste := me.ermittle_val1
						stimmung := me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
						me.setze_val1( ( taste + oktdiff * 12 ).max( 1 ).min( 127 ).to_integer_16 )
						me.setze_stimmung( ( ( stimmung + oktdiff.to_real_32 * {REAL_32 1200.0} ) * {REAL_32 1000.0} ).force_to_integer_32 )
					end
				end
			end
			i := i + 1
		end
	end

	taste_um_x_stufen_erniedrigen( t, d: INTEGER_32; integer_pointer: POINTER; float_pointer: POINTER ): INTEGER_32 is
	external "C" alias "einzelne_Taste_um_x_Stufen_erniedrigen" end

	taste_um_x_stufen_erhoehen( t, d: INTEGER_32; integer_pointer: POINTER; float_pointer: POINTER ): INTEGER_32 is
	external "C" alias "einzelne_Taste_um_x_Stufen_erhoehen" end

feature {MIDIARRAY}

	kollektion_hinzufuegen( coll: FAST_ARRAY[TEMPOEREIGNIS] ) is
	do
		daten.append_collection( coll )
	end

feature {ARRAYBEARBEITER}

	key_offs_substituieren is
	local
		i, a: INTEGER_32; me: MIDIEREIGNIS; te: TASTENEREIGNIS
	do
		a := daten.count
		from
			i := 0
		until
			i >= a
		loop
			me := daten @ i
			if
				me.status = 0x0090
			then
				create te.make_empty_keyoff
				te.setze_relative_zeit( me.ermittle_relative_stoppzeit )
				te.setze_kanal( me.kanal )
				te.setze_val1( me.ermittle_val1 )
				te.setze_val2( 64 )
				daten.add_last( te )
			end
			i := i + 1
		end
		sortieren
	end
--
	-- keyoffs_einfuegen is -- !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	-- local
		-- i, oben: INTEGER_32
	-- do
		-- from
			-- i := 0
		-- until
			-- i >= oben
		-- loop
			-- i := i + 1
		-- end
		-- sortieren
	-- end

	key_offs_loeschen is -- !!!!!!!!!!!!!!!!!!!!!!!!!! verwendet 'remove' !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	local
		i, j, z, z2, l: INTEGER_32; t, t1, t2, neue_laenge: INTEGER_16; me, me2: MIDIEREIGNIS
	do
		from
			i := 0
		until
			i >= daten.count
		loop
			me := daten @ i
			t1 := me.ermittle_val2
			if
				me.status = 0x0080 or ( me.status = 0x0090 and t1 = 0 )
			then
				z := me.ermittle_relative_zeit
				t := me.ermittle_val1
				from
					j := i - 1
				until
					j < 0
				loop
					me2 := daten @ j
					if
						me2.status = 0x0090
					then
						t2 := me2.ermittle_val1
						t1 := me2.ermittle_val2
						l := me2.ermittle_reale_laenge
						--io.put_string( " teste " )
						--io.put_integer( l )
						if
							l = 0 and t = t2 and t1 > 0
						then
							z2 := me2.ermittle_relative_zeit
							if
								( z - z2 ).fit_integer_16
							then
								neue_laenge := ( z - z2 ).to_integer_16
								if
									neue_laenge > 0
								then
									me2.setze_info( neue_laenge )
								end
							end
							j := 0
						end
					end
					j := j - 1
				end
				daten.remove( i )
			else
				i := i + 1
			end
		end
	end

feature {MIDIARRAY}

	tempi_entfernen( z1, z2: INTEGER_32; kontext: MIDIPART ) is
	local
		i, zeit: INTEGER_32; me: MIDIEREIGNIS; neudaten: FAST_ARRAY[MIDIEREIGNIS]
	do
		create neudaten.with_capacity( daten.count )
		zeit := 0
		from
			i := 0
		variant
			daten.count - i
		until
			i >= daten.count
		loop
			me := ( daten @ i )
			zeit := me.ermittle_absolute_zeit( kontext )
			if
				me.ermittle_status /= 0x0051 or zeit < z1 or zeit > z2
			then
				neudaten.add_last( me )
			end
			i := i + 1
		end
		daten := neudaten
	end

-- CHECKS

feature {MIDIARRAY}

end -- class ARRAYDATEN

*/

class MIDIARRAY
{
private:
	ARRAYLESER* mein_leser = nullptr;
	ARRAYBEARBEITER* mein_bearbeiter = nullptr;

	bool veraendert = false;
	bool redundant	= false;
	bool unsortiert	= false;

public:
	std::shared_ptr<ARRAYDATEN> meine_daten = nullptr;

	MIDIARRAY() 
	{
		meine_daten = std::make_shared<ARRAYDATEN>();
	}

	ARRAYLESER* leser_auswerfen();
	void leser_abmelden();

	ARRAYBEARBEITER* bearbeiter_auswerfen();
	void bearbeiter_abmelden();

	virtual bool ist_veraendert() 
	{
		return veraendert; 
	}

	void erklaere_als_veraendert()
	{
		veraendert = true;
	}

	void erklaere_fuer_unveraendert()
	{
		veraendert = false;
	}

	void erklaere_fuer_redundant() 
	{
		redundant = true;
	}

	void erklaere_fuer_unsortiert()
	{
		unsortiert = true;
	}

	bool keine_doppelten(short s)
	{
		return meine_daten->keine_doppelten(s);
	}
};

/*
class MIDIARRAY

creation
	make_data, make_with_capacity

feature {ARRAYLESER, EREIGNISSUCHER}


feature {ANY}

	make_data is
	do
		create meine_daten.make_data
	end

	make_with_capacity( i: INTEGER_32 ) is
	do
		create meine_daten.make_with_capacity( i )
	end

	ist_leer: BOOLEAN is
	do
		Result := meine_daten.ist_leer
	end

feature {}

	mein_selektor: ARRAYSELEKTOR
	mein_versetzer: ARRAYVERSETZER
	mein_quantisator: ARRAYQUANTISATOR

feature {ARRAYBEARBEITER}

	kollektion_hinzufuegen( coll: FAST_ARRAY[TEMPOEREIGNIS] ) is
	do
		meine_daten.kollektion_hinzufuegen( coll )
	end

feature {ANY}

	alles_abgemeldet: BOOLEAN is
	do
		Result := 	mein_bearbeiter = Void and
					mein_leser = Void and
					mein_selektor = Void and
					mein_versetzer = Void --and
					--mein_quantisator = Void
	end

	intakte_daten: BOOLEAN is
	do
		Result := not unsortiert and not redundant
	end

	selektor_auswerfen: ARRAYSELEKTOR is
	require
		alles_abgemeldet
		intakte_daten
	do
		create mein_selektor.make( Current )
		veraendert := True
		Result := mein_selektor
	end

	selektor_abmelden is
	require
		mein_selektor /= Void
	do
		mein_selektor := Void
	end

	versetzer_auswerfen: ARRAYVERSETZER is
	require
		alles_abgemeldet
		intakte_daten
	do
		create mein_versetzer.make( Current )
		veraendert := True
		Result := mein_versetzer
	end

	versetzer_abmelden is
	require
		mein_versetzer /= Void
	do
		mein_versetzer := Void
		meine_daten.sortieren
		unsortiert := False
	end

	quantisator_auswerfen: ARRAYQUANTISATOR is
	require
		alles_abgemeldet
		intakte_daten
	do
		create mein_quantisator.make( Current )
		Result := mein_quantisator
	end

	quantisator_abmelden is
	require
		mein_quantisator /= Void
	do
		mein_quantisator := Void
		meine_daten.sortieren
		unsortiert := False
	end

	-- ====================================== --

	mit_zufallstasten_fuellen( fuellstart, fuellstopp, anzahl: INTEGER_32 ) is
	require
		fuellstart < fuellstopp
	local
		i, b: INTEGER_32; rand: MINIMAL_RANDOM_NUMBER_GENERATOR; te: TASTENEREIGNIS; maba: ARRAYBEARBEITER
	do
		create rand.make
		maba := bearbeiter_auswerfen
		b := fuellstopp - fuellstart
		from
			i := 0
		variant
			anzahl - i
		until
			i >= anzahl
		loop
			create te.make_empty
			te.setze_relative_zeit( rand.last_integer( b ).abs )
			rand.next
			te.setze_taste( rand.last_integer( 127 ).abs.to_integer_16 )
			rand.next
			te.setze_velo( rand.last_integer( 127 ).abs.to_integer_8 )
			rand.next
			te.setze_laenge( rand.last_integer( 10000 ).abs.to_integer_16 )
			rand.next
			maba.anhaengen( te )
			i := i + 1
		end
		bearbeiter_abmelden
	end

	ausdrucken( z: ZEITSPANNE ) is
	do
		meine_daten.ausdrucken( z )
	end

feature {MIDIPART, KORREKTOR}

	sortieren is do meine_daten.sortieren end

feature {MIDIDATEN}

	selektiere_ton( tick, ton, start, stopp: INTEGER_32; umschalten: BOOLEAN ): BOOLEAN is
	require
		tick >= 0
	local
		gefunden: BOOLEAN; e: MIDIEREIGNIS; maba: ARRAYBEARBEITER; reltick: INTEGER_32
	do
		reltick := tick - start
		maba := bearbeiter_auswerfen
		from
			maba.beginnen
			gefunden := False
		variant
			maba.noch_verfuegbar
		until
			maba.beendet or gefunden
		loop
			e := maba.aktuell
			if
				e.status = 0x0090 and
				reltick >= e.ermittle_relative_zeit and
				reltick < e.ermittle_relative_stoppzeit and
				ton = e.ermittle_val1
			then
				if
					maba.ist_selektiert
				then
					if
						umschalten = True
					then
						maba.deselektieren
					end
				else
					maba.selektieren
				end
				gefunden := True
			end
			maba.weitergehen
		end
		bearbeiter_abmelden
		Result := gefunden
	end

	finde_ton( tick, ton, start, stopp: INTEGER_32 ): BOOLEAN is
	require
		tick >= 0
	local
		gefunden: BOOLEAN; e: MIDIEREIGNIS; maba: ARRAYBEARBEITER; reltick: INTEGER_32
	do
		reltick := tick - start
		maba := bearbeiter_auswerfen
		from
			maba.beginnen
			gefunden := False
		variant
			maba.noch_verfuegbar
		until
			maba.beendet or gefunden
		loop
			e := maba.aktuell
			if
				e.status = 0x0090 and
				reltick >= e.ermittle_relative_zeit and
				reltick < e.ermittle_relative_stoppzeit and
				ton = e.ermittle_val1
			then
				maba.selektieren
				gefunden := True
			end
			maba.weitergehen
		end
		bearbeiter_abmelden
		Result := gefunden
	end

	finde_letzte_selektierte_taste: MIDIEREIGNIS is
	local
		se, e: MIDIEREIGNIS; maba: ARRAYBEARBEITER
	do
		se := Void
		maba := bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			maba.beendet
		loop
			e := maba.aktuell
			if
				e.status = 0x0090 and e.ist_selektiert
			then
				se := e
			end
			maba.weitergehen
		end
		bearbeiter_abmelden
		Result := se
	end

	zeichne_ton( tick, ton, laenge, stimmung, start, stopp: INTEGER_32 ): BOOLEAN is -- Die "Draw Note"-Funktion
	local
		gefunden: BOOLEAN; maba: ARRAYBEARBEITER; ne: NOTENEREIGNIS; kanal, val1, val2, val3: INTEGER_8
	do
		gefunden := False
		kanal := 0x00
		val1 := ton.to_integer_8
		val2 := 0x40
		val3 := 0x00
		if
			val1 < 128 and val2 > 0 and val3 >= 0 and tick >= start and tick < stopp
		then
			create ne.make( tick - start, kanal, val1, val2, val3, stimmung )
			ne.setze_info( laenge )
			maba := bearbeiter_auswerfen
			maba.anhaengen( ne )
			bearbeiter_abmelden
			gefunden := True
		end
		Result := gefunden
	end

	loesche_ton( tick, ton, start, stopp: INTEGER_32 ): BOOLEAN is
	require
		tick >= start and tick < stopp
	local
		gefunden: BOOLEAN; e: MIDIEREIGNIS; maba: ARRAYBEARBEITER; reltick: INTEGER_32
	do
		reltick := tick - start
		maba := bearbeiter_auswerfen
		from
			maba.beginnen
			gefunden := False
		variant
			maba.noch_verfuegbar
		until
			maba.beendet or gefunden
		loop
			e := maba.aktuell
			if
				e.status = 0x0090 and
				reltick >= e.ermittle_relative_zeit and
				reltick < e.ermittle_relative_stoppzeit and
				ton = e.ermittle_val1
			then
				maba.verwerfen
				gefunden := True
			end
			maba.weitergehen
		end
		bearbeiter_abmelden
		Result := gefunden
	end

feature {}

	lade_textmeta( status: INTEGER_32; file: BINARY_FILE_READ; maba: ARRAYBEARBEITER; mp: MIDIPART ): BOOLEAN is
	local
		textmeta: TEXTMETAEREIGNIS
	do
		create textmeta.make_empty( status.to_integer_16 )
		if
			textmeta.laden( file, mp )
		then
			maba.anhaengen( textmeta )
			Result := True
		else
			Result := False
		end
	end

feature {MIDIPART, MIDIDATEN}

	laden( file: BINARY_FILE_READ; mp: MIDIPART ): BOOLEAN is
	local
		i, status, c: INTEGER_32; abbruch: BOOLEAN;
		tempo: TEMPOEREIGNIS;
		taktart: TAKTARTEREIGNIS;
		tonart: TONARTEREIGNIS;
		ton: NOTENEREIGNIS;
		tastendruck: TASTENDRUCKEREIGNIS;
		kontrolle: KONTROLLEREIGNIS;
		programm: PROGRAMMWECHSELEREIGNIS;
		kanaldruck: KANALDRUCKEREIGNIS;
		glissando: GLISSANDOEREIGNIS;
		maba: ARRAYBEARBEITER
	do
		meine_daten.wegwerfen

		maba := bearbeiter_auswerfen

		file.read_integer_32_little_endian
		c := file.last_integer_32
		from
			i := 0
			abbruch := False
		until
			i >= c or abbruch = True
		loop
			file.read_integer_32_little_endian
			status := file.last_integer_32
			if
				status >= 0 and status < 256
			then
				inspect status
				when 0..0x00000050 then
					if
						not lade_textmeta( status, file, maba, mp )
					then
						abbruch := True
					end
				when 0x00000051 then
					create tempo.make_empty
					if
						tempo.laden( file, mp )
					then
						maba.anhaengen( tempo )
					else
						abbruch := True
					end
				when 0x00000052..0x00000057 then
					if
						not lade_textmeta( status, file, maba, mp )
					then
						abbruch := True
					end
				when 0x00000058 then
					create taktart.make_empty
					if
						taktart.laden( file, mp )
					then
						maba.anhaengen( taktart )
					else
						abbruch := True
					end
				when 0x00000059 then
					create tonart.make_empty
					if
						tonart.laden( file, mp )
					then
						maba.anhaengen( tonart )
					else
						abbruch := True
					end
				when 0x0000005A..0x0000008F then
					if
						not lade_textmeta( status, file, maba, mp )
					then
						abbruch := True
					end
				when 0x00000090..0x0000009F then
					create ton.make_empty
					if
						ton.laden( file, mp )
					then
						maba.anhaengen( ton )
					else
						abbruch := True
					end
				when 0x000000A0..0x000000AF then
					create tastendruck.make_empty
					if
						tastendruck.laden( file, mp )
					then
						maba.anhaengen( tastendruck )
					else
						abbruch := True
					end
				when 0x000000B0..0x000000BF then
					create kontrolle.make_empty
					if
						kontrolle.laden( file, mp )
					then
						maba.anhaengen( kontrolle )
					else
						abbruch := True
					end
				when 0x000000C0..0x000000CF then
					create programm.make_empty
					if
						programm.laden( file, mp )
					then
						maba.anhaengen( programm )
					else
						abbruch := True
					end
				when 0x000000D0..0x000000DF then
					create kanaldruck.make_empty
					if
						kanaldruck.laden( file, mp )
					then
						maba.anhaengen( kanaldruck )
					else
						abbruch := True
					end
				when 0x000000E0..0x000000EF then
					create glissando.make_empty
					if
						glissando.laden( file, mp )
					then
						maba.anhaengen( glissando )
					else
						abbruch := True
					end
				when 0x000000F0 then -- SysEx
					if
						not lade_textmeta( status, file, maba, mp )
					then
						abbruch := True
					end
				when 0x000000F1..255 then abbruch := True
				end
			else
				abbruch := True
			end
			i := i + 1
		end
		bearbeiter_abmelden
		Result := not abbruch
	ensure
		Result = True
	end

	speichern( file: BINARY_FILE_WRITE; mp: MIDIPART ) is
	local
		i, c: INTEGER_32;
		male: ARRAYLESER
	do
		male := leser_auswerfen

		c := male.ermittle_anzahl_eintraege

		file.put_integer_32_little_endian( c )
		from
			i := 0
		until
			i >= c
		loop
			( male.ermittle_eintrag( i ) ).speichern( file, mp )
			i := i + 1
		end

		leser_abmelden
	end

feature {MIDIPART}

	tempi_entfernen( z1, z2: INTEGER_32; kontext: MIDIPART ) is
	do
		meine_daten.tempi_entfernen( z1, z2, kontext )
	end

end -- class MIDIARRAY

*/

class SPURARRAY
{
protected:
	std::vector<std::shared_ptr<SPUR>> daten;

public:
	int arraylaenge() { return (int) daten.size(); }
	std::shared_ptr<SPUR> eintrag(int n) { return daten[n]; }
};

/*
class SPURARRAY

feature {ANY}

	daten: FAST_ARRAY[ SPUR ]

feature {MIDISPUR, PARTBEARBEITER, PARTSCHNEIDER}

	referenzen_aufloesen( mp: MIDIPART ) is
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
				ms.referenzen_aufloesen( mp )
			end
			i := i + 1
		end
	end

-- ************************ LADE- UND SPEICHERFUNKTION *************************

feature {SPIEGELPART}

	suche_nummern_fuer_referenz( mp: MIDIPART): TUPLE[INTEGER_32, INTEGER_32] is
	local
		spurnummer, partnummer: INTEGER_32;
		s: SPUR; ms: MIDISPUR;
		i, a: INTEGER_32
	do
		spurnummer := -1
		partnummer := -1
		from
			i := 0
			a := daten.count
		variant
			a - i
		until
			i >= a or partnummer >= 0
		loop
			s := daten @ i
			if
				s.ist_midispur
			then
				ms := s.als_midispur
				partnummer := ms.suche_nummer_fuer_referenz( mp )
				if
					partnummer >= 0
				then
					spurnummer := i
				end
			end
			i := i + 1
		end
		check spurnummer >= 0 and partnummer >= 0 end
		Result := [ spurnummer, partnummer ]
	end

	suche_referenz_fuer_nummern( spurnummer, partnummer: INTEGER_32 ): MIDIPART is
	require
		spurnummer >= 0
		spurnummer < daten.count
	local
		referenz: MIDIPART
	do
		referenz := ( daten @ spurnummer ).als_midispur.suche_referenz_fuer_nummer( partnummer )
		Result := referenz
	ensure
		Result /= Void
	end

end -- class SPURARRAY

*/

class ARRAYLESER 
{
public:
	MIDIARRAY* mein_array;

	ARRAYLESER(MIDIARRAY*);

	bool ist_leer() 
	{
		return mein_array->meine_daten->ist_leer();
	}

	std::shared_ptr<MIDIEREIGNIS> erster_eintrag() 
	{
		return mein_array->meine_daten->erster_eintrag();
	}

	std::shared_ptr<MIDIEREIGNIS> letzter_eintrag()
	{
		return mein_array->meine_daten->letzter_eintrag();
	}

	int ermittle_anzahl_eintraege() { return mein_array->meine_daten->ermittle_anzahl_eintraege(); };

	std::shared_ptr<MIDIEREIGNIS> ermittle_eintrag(int i) 
	{
		return mein_array->meine_daten->ermittle_eintrag(i);
	}

	std::shared_ptr<MIDIEREIGNIS> suche_ereignis(int zeit, DWORD botschaft, ZEITSPANNE* kontext) 
	{
		std::shared_ptr<MIDIEREIGNIS> ergebnis = nullptr;
		short status = (short) (botschaft & 0x00FF);
		if (status >= 0x0080)
		{
			short val1 = (short) ((botschaft & 0x00007F00) >> 8);
			short val2 = (short) ((botschaft & 0x007F0000) >> 16);
			bool gefunden = false;
			for (int i = 0; i < ermittle_anzahl_eintraege(); i++)
			{
				std::shared_ptr<MIDIEREIGNIS> e = ermittle_eintrag(i);
				if ((zeit == e->ermittle_absolute_zeit(kontext)) && (status == e->ermittle_status()) && (val1 == e->ermittle_val1()) && (val2 == e->ermittle_val2()))
				{
					ergebnis = e;
					gefunden = true;
				}
				if (gefunden) break;
			}
		}
		return ergebnis;
	}

	std::shared_ptr<MIDIEREIGNIS> suche_taste_in_zeitspanne(int zeit, int ton, ZEITSPANNE* kontext)
	{
		assert(zeit >= 0);
		std::shared_ptr<MIDIEREIGNIS> ergebnis = nullptr;
		bool gefunden = false;
		for (int i = 0; i < ermittle_anzahl_eintraege(); i++)
		{
			std::shared_ptr<MIDIEREIGNIS> e = ermittle_eintrag(i);
			if ((e->ermittle_status() == 0x0090) && (zeit >= e->ermittle_absolute_zeit(kontext)) && (zeit <= e->ermittle_absolute_stoppzeit(kontext)) && (ton == e->ermittle_val1()))
			{
				ergebnis = e;
				gefunden = true;
			}
			if (gefunden) break;
		}
		return ergebnis;
	}
};

/*
class ARRAYLESER

	creation {
	MIDIARRAY
}
make

feature{}
mein_array: MIDIARRAY

feature{ MIDIARRAY }

make(a : MIDIARRAY) is
do
mein_array : = a
end

feature{ ANY }

feature{ MIDIPART }

suche_taste_qua_starttick(zeit, ton: INTEGER_32; kanal: INTEGER_8; kontext: MIDIPART) : MIDIEREIGNIS is
require
zeit >= 0
local
i : INTEGER_32; gefunden: BOOLEAN; e, ergebnis: MIDIEREIGNIS
do
ergebnis : = Void
from
i : = 0
gefunden : = False
until
i >= ermittle_anzahl_eintraege or gefunden
loop
e : = ermittle_eintrag(i)
if
e.status = 0x0090 and kanal = e.kanal
then
if
zeit = e.ermittle_absolute_zeit(kontext) and ton = e.ermittle_val1
then
ergebnis : = e
end
end
gefunden : = (ergebnis /= Void)
i : = i + 1
end
Result : = ergebnis
end

suche_naechsten_eintrag(me : MIDIEREIGNIS) : MIDIEREIGNIS is
local
i : INTEGER_32; gefunden: BOOLEAN; e: MIDIEREIGNIS
do
from
i : = 0
gefunden : = False
until
i >= ermittle_anzahl_eintraege or gefunden
loop
e : = ermittle_eintrag(i)
if
e = me
then
if
i < ermittle_anzahl_eintraege - 1
	then
	Result : = ermittle_eintrag(i + 1)
else
Result : = Void
end
else
Result : = Void
end
gefunden : = (Result /= Void)
i : = i + 1
end
ensure
Result /= me
end

ermittle_lokales_tempo(z: INTEGER_32; kontext: MIDIPART) : REAL_64 is
local
tempo : REAL_64; i, zeit: INTEGER_32; me: MIDIEREIGNIS
do
tempo : = 120.0
zeit : = 0
from
i : = 0
variant
mein_array.meine_daten.ermittle_anzahl_eintraege - i
until
i >= mein_array.meine_daten.ermittle_anzahl_eintraege or zeit > z
loop
me : = mein_array.meine_daten.ermittle_eintrag(i)
zeit : = me.ermittle_absolute_zeit(kontext)
if
me.ermittle_status = 0x00000051 and zeit <= z
then
tempo : = me.ermittle_info.to_real_64 / 1000.0
end
i : = i + 1
end
Result : = tempo
end

alles_extrahieren(aba : ARRAYBEARBEITER; kontext: MIDIPART) is
local
i, a : INTEGER_32; me, me2: MIDIEREIGNIS; megen: EREIGNISGENERATOR
do
create megen.make
a : = mein_array.meine_daten.ermittle_anzahl_eintraege
from
i : = 0
until
i >= a
loop
me : = mein_array.meine_daten.ermittle_eintrag(i)
me2 : = megen.generiere_midiereignis(me.status)
me2.kopiere(me)
me2.setze_relative_zeit(me.ermittle_absolute_zeit(kontext))
me2.setze_kanal(me.kanal)
me2.setze_val1(me.ermittle_val1)
me2.setze_val2(me.ermittle_val2)
me2.setze_addens(me.ermittle_addens)
me2.setze_deviation(me.ermittle_deviation)
me2.setze_multiplikator(me.ermittle_multiplikator)
me2.setze_stimmung(me.ermittle_stimmung)
aba.anhaengen(me2)
i : = i + 1
end
end

selektierte_tasten_extrahieren(aba : ARRAYBEARBEITER) is
local
i, a: INTEGER_32; me, me2: MIDIEREIGNIS; megen: EREIGNISGENERATOR
do
create megen.make
a : = mein_array.meine_daten.ermittle_anzahl_eintraege
from
i : = 0
until
i >= a
loop
me : = mein_array.meine_daten.ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
me2 : = megen.generiere_midiereignis(me.status)
me2.kopiere(me)
me2.setze_relative_zeit(me.ermittle_relative_zeit)
me2.setze_kanal(me.kanal)
me2.setze_val1(me.ermittle_val1)
me2.setze_val2(me.ermittle_val2)
me2.setze_addens(me.ermittle_addens)
me2.setze_deviation(me.ermittle_deviation)
me2.setze_multiplikator(me.ermittle_multiplikator)
me2.setze_stimmung(me.ermittle_stimmung)
aba.anhaengen(me2)
end
i : = i + 1
end
end

end-- class ARRAYLESER



*/

class ARRAYVERSETZER : public ARRAYLESER
{
public:
	ARRAYVERSETZER(MIDIARRAY*);

	void alle_versetzen(int zeitliche_versetzung)
	{
		mein_array->meine_daten->alle_versetzen(zeitliche_versetzung);
	}
};

/*
class ARRAYVERSETZER

	inherit
	ARRAYLESER

	creation
	make

	feature {
	ANY
}

selektierte_tasten_stufenversetzen(zeitdiff, stufendiff, oktdiff: INTEGER_32) is
do
mein_array.meine_daten.selektierte_tasten_stufenversetzen(zeitdiff, stufendiff, oktdiff)
end

alle_kanalinfos_ueberschreiben(k: INTEGER_8) is
do
mein_array.meine_daten.alle_kanalinfos_ueberschreiben(k)
end

feature{}

note_diatonisch_erhoehen(i: INTEGER_32; float_pointer: POINTER) : INTEGER_32 is external "C" alias "eine_Note_diatonisch_erhoehen" end
note_diatonisch_erniedrigen(i : INTEGER_32; float_pointer: POINTER) : INTEGER_32 is external "C" alias "eine_Note_diatonisch_erniedrigen" end
note_chromatisch_erhoehen(i : INTEGER_32; float_pointer: POINTER) : INTEGER_32 is external "C"  alias "eine_Note_chromatisch_erhoehen" end
note_chromatisch_erniedrigen(i : INTEGER_32; float_pointer: POINTER) : INTEGER_32 is external "C"  alias "eine_Note_chromatisch_erniedrigen" end

tastennummer_fuer_note(i : INTEGER_32) : INTEGER_32 is external "C" alias "ermittle_Tastennummer_fuer_Note" end
stufennummer_fuer_note(i : INTEGER_32) : INTEGER_32 is external "C" alias "ermittle_Stufennummer_fuer_Note"  end
alterationsnummer_fuer_note(i : INTEGER_32) : INTEGER_32 is external "C" alias "ermittle_Alterationsnummer_fuer_Note" end

feature{ MIDIPART }

selektierte_noten_diatonisch_erhoehen is
local
i, t, tn, sn, an: INTEGER_32; me: MIDIEREIGNIS; stimmung: REAL_32
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
t : = me.ermittle_val1
stimmung : = me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
t: = note_diatonisch_erhoehen(t, $stimmung)
tn : = tastennummer_fuer_note(t)
me.setze_val1(tn.to_integer_16)
sn : = stufennummer_fuer_note(t)
an : = alterationsnummer_fuer_note(t)
me.setze_addens((an * 8 + sn) + 1)
end
i : = i + 1
end
end

selektierte_noten_chromatisch_erhoehen is
local
i, t, tn, sn, an: INTEGER_32; me: MIDIEREIGNIS; stimmung: REAL_32
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
t : = me.ermittle_val1
stimmung : = me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
t: = note_chromatisch_erhoehen(t, $stimmung)
tn : = tastennummer_fuer_note(t)
me.setze_val1(tn.to_integer_16)
sn : = stufennummer_fuer_note(t)
an : = alterationsnummer_fuer_note(t)
me.setze_addens((an * 8 + sn) + 1)
me.setze_stimmung((stimmung* { REAL_32 1000.0 }).force_to_integer_32)
end
i : = i + 1
end
end

selektierte_noten_diatonisch_erniedrigen is
local
i, t, tn, sn, an: INTEGER_32; me: MIDIEREIGNIS; stimmung: REAL_32
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
t : = me.ermittle_val1
stimmung : = me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
t: = note_diatonisch_erniedrigen(t, $stimmung)
tn : = tastennummer_fuer_note(t)
me.setze_val1(tn.to_integer_16)
sn : = stufennummer_fuer_note(t)
an : = alterationsnummer_fuer_note(t)
me.setze_addens((an * 8 + sn) + 1)
me.setze_stimmung((stimmung* { REAL_32 1000.0 }).force_to_integer_32)
end
i : = i + 1
end
end

selektierte_noten_chromatisch_erniedrigen is
local
i, t, tn, sn, an: INTEGER_32; me: MIDIEREIGNIS; stimmung: REAL_32
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
t : = me.ermittle_val1
stimmung : = me.ermittle_stimmung.to_real_32 / {REAL_32 1000.0}
t: = note_chromatisch_erniedrigen(t, $stimmung)
tn : = tastennummer_fuer_note(t)
me.setze_val1(tn.to_integer_16)
sn : = stufennummer_fuer_note(t)
an : = alterationsnummer_fuer_note(t)
me.setze_addens((an * 8 + sn) + 1)
me.setze_stimmung((stimmung* { REAL_32 1000.0 }).force_to_integer_32)
end
i : = i + 1
end
end

daten_versetzen(zeitdifferenz : INTEGER_32; kontext: MIDIPART) is
local
i, z: INTEGER_32; me: MIDIEREIGNIS
do
from
i : = 0
variant
ermittle_anzahl_eintraege - i
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.ermittle_status /= 0x00000058 and me.ermittle_status /= 0x00000059
then
z : = me.ermittle_absolute_zeit(kontext)
me.setze_absolute_zeit(z + zeitdifferenz, kontext)
end
i : = i + 1
end
end

feature{ MIDIPART }

selektierte_tasten_verschieben_und_veraendern(zeitliche_versetzung, tastendiff, laengendiff, velodiff: INTEGER_32) is
local
i : INTEGER_32; me: MIDIEREIGNIS
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
me.setze_relative_zeit((me.ermittle_relative_zeit + zeitliche_versetzung).max(0))
me.setze_val1((me.ermittle_val1 + tastendiff).max(1).min(127).to_integer_16)
me.setze_val2((me.ermittle_val2 + velodiff).max(1).min(127).to_integer_16)
me.setze_info((me.ermittle_laenge + laengendiff).max(10).min(0x00007FFF))
me.setze_addens(0)
me.setze_stimmung(-1000)
end
i : = i + 1
end
end

selektierte_tasten_veraendern(laengendiff, velodiff: INTEGER_32) is
local
i : INTEGER_32; me: MIDIEREIGNIS
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert = True
then
me.setze_info((me.ermittle_laenge + laengendiff).max(10))
me.setze_val2((me.ermittle_val2 + velodiff).max(1).min(127).to_integer_16)
end
i : = i + 1
end
end

end-- class ARRAYVERSETZER
*/

class ARRAYBEARBEITER : public ARRAYVERSETZER
{
private:
	int mein_index = -1;

public:
	ARRAYBEARBEITER(MIDIARRAY*);

	void anhaengen(std::shared_ptr<MIDIEREIGNIS> me) 
	{
		mein_array->meine_daten->daten.emplace_back(me);
		mein_array->erklaere_fuer_unsortiert();
	}

	void beginnen()
	{
		mein_index = 0;
	}

	std::shared_ptr<MIDIEREIGNIS> aktuell()
	{
		assert(!beendet());
		return mein_array->meine_daten->daten[mein_index];
	}

	void weitergehen()
	{
		assert(!beendet());
		mein_index = mein_index + 1;
	}

	bool beendet()
	{
		return ((mein_index < 0) || (mein_index >= mein_array->meine_daten->daten.size()));
	}

	void verwerfen()
	{ 
		assert(!beendet());
		mein_array->meine_daten->daten[mein_index]->verwerfen();
		mein_array->erklaere_fuer_redundant();
	}
};

/*
class ARRAYBEARBEITER

	inherit
	ARRAYVERSETZER
	redefine make end

	creation
	make

	feature {
}
mein_index: INTEGER_32

feature{ MIDIARRAY }

make(a : MIDIARRAY) is
do
mein_array : = a
mein_index : = -1
end

feature{ ANY }

		selektieren is
		require
		not beendet
		do
			(mein_array.meine_daten.daten @ mein_index).selektieren
			end

			deselektieren is
			require
			not beendet
			do
				(mein_array.meine_daten.daten @ mein_index).deselektieren
				end

				ist_selektiert : BOOLEAN is
				require
				not beendet
				do
					Result : = (mein_array.meine_daten.daten @ mein_index).ist_selektiert
					end

					ausloeschen is
					require
					not beendet
					do
						mein_array.meine_daten.daten.put(Void, mein_index)
						mein_array.erklaere_fuer_redundant
						end

						tauschen_mit(idx: INTEGER_32) is
						require
						not beendet
						do
							mein_array.meine_daten.daten.swap(mein_index, idx)
							mein_array.erklaere_fuer_unsortiert
							end

								anfuegen(mp: MIDIPART; ame: FAST_ARRAY[MIDIEREIGNIS]) is
								require
								beendet
								do
									--ame.do_all(agent mp.bei_bedarf_ankoppeln(? ))
									ame.do_all(agent mein_array.meine_daten.daten.add_last(? ))
									mein_array.erklaere_fuer_unsortiert
									end

									-- austauschen(mp: MIDIPART; me: MIDIEREIGNIS) is
									-- require
									-- not beendet-- and
									-- --not me.ist_angekoppelt
									-- local
									-- z: INTEGER_32
									-- do
									-- --z : = me.ermittle_relative_zeit
									-- --me.ankoppeln(mp)
									--me.setze_absolute_zeit(z, mp)
									--mein_array.meine_daten.daten.put(me, mein_index)
									--mein_array.erklaere_fuer_unsortiert
									-- end

									auf_position(idx: INTEGER_32) : MIDIEREIGNIS is
											require
											idx >= 0 and idx < mein_array.meine_daten.daten.count
											do
												Result : = mein_array.meine_daten.daten @ idx
												end

												index : INTEGER_32 is
												require
												not beendet
												do
													Result : = mein_index
													end

													noch_verfuegbar : INTEGER_32 is
													do
														Result : = mein_array.meine_daten.daten.count - mein_index
														ensure
														Result >= 0
														end

														feature{ SMFIO }

														key_offs_substituieren is do mein_array.meine_daten.key_offs_substituieren end

														feature{ MIDIPART }

														key_offs_loeschen is do mein_array.meine_daten.key_offs_loeschen end

														importieren(mpq: MIDIPART; mpz: MIDIPART) is
														require
														mpq /= Void
														local
														i, z: INTEGER_32; me: MIDIEREIGNIS
														do
															from
															i : = 0
															until
															i >= mpq.ermittle_anzahl_eintraege
															loop
															me : = mpq.ermittle_eintrag(i)
															z : = me.ermittle_absolute_zeit(mpq)
															--me.umkoppeln(mpz)
															me.setze_absolute_zeit(z, mpz)
															mein_array.meine_daten.daten.add_last(me)
															i : = i + 1
															end
															end

															-- exportieren(mpq : MIDIPART; amaba: ARRAYBEARBEITER; az: ZEITSPANNE) is
															-- local
															-- z: INTEGER_32; me: MIDIEREIGNIS
															-- do
															--from
															-- mein_index : = 0
															--until
															-- mein_index >= mein_array.meine_daten.daten.count
															-- loop
															-- me : = mein_array.meine_daten.daten @ mein_index
															-- z : = me.ermittle_absolute_zeit(mpq)
															-- --me.umkoppeln(mp)
															--me.setze_absolute_zeit(z, az)
															--amaba.anhaengen(me)
															--ausloeschen
															-- mein_index : = mein_index + 1
															--end
															-- end

															kollektion_hinzufuegen(coll : FAST_ARRAY[TEMPOEREIGNIS]) is
															do
																mein_array.kollektion_hinzufuegen(coll)
																mein_array.erklaere_fuer_unsortiert
																end

																ereignistyp_loeschen(status: INTEGER_16) is
																local
																me : MIDIEREIGNIS
																do
																	from
																	mein_index : = 0
																	variant
																	mein_array.meine_daten.daten.count - mein_index
																	until
																	mein_index >= mein_array.meine_daten.daten.count
																	loop
																	me : = mein_array.meine_daten.daten @ mein_index
																	if
																		me.ermittle_status = status
																		then
																		verwerfen
																		end
																		mein_index : = mein_index + 1
																		end
																		end

																		ppps_einfrieren(kontext : MIDIPART) is
																		local
																		i : INTEGER_32;
me: MIDIEREIGNIS
do
from
i : = 0
variant
ermittle_anzahl_eintraege - i
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090
then
me.setze_val1((me.ermittle_val1.to_integer_32 + kontext.oktave * 12 + kontext.halbton).max(0).min(127).to_integer_16)
end
i : = i + 1
end
mein_array.erklaere_fuer_unsortiert
end

key_ons_quantisieren(quantisator : QUANTISATOR; kontext: MIDIPART) : BOOLEAN is
local
i, zeit, deviation : INTEGER_32;
me: MIDIEREIGNIS;
gefunden: BOOLEAN
do
gefunden : = False
from
i : = 0
variant
ermittle_anzahl_eintraege - i
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert
then
gefunden : = True
me.setze_deviation(0)
zeit : = me.ermittle_absolute_zeit(kontext)
deviation : = quantisator.ermittle_deviation(zeit)
me.setze_deviation(deviation)
end
i : = i + 1
end
mein_array.erklaere_fuer_unsortiert
Result : = gefunden
end

key_offs_quantisieren(quantisator : QUANTISATOR; kontext: MIDIPART) : BOOLEAN is
local
i, startzeit, alte_stoppzeit, neue_stoppzeit, alte_laenge, neue_laenge, deviation : INTEGER_32;
multiplikator: REAL_32;
me: MIDIEREIGNIS;
gefunden: BOOLEAN
do
gefunden : = False
from
i : = 0
variant
ermittle_anzahl_eintraege - i
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert
then
gefunden : = True
me.setze_multiplikator(1.0.force_to_real_32)
alte_stoppzeit : = me.ermittle_absolute_stoppzeit(kontext)
startzeit : = me.ermittle_absolute_zeit(kontext)
alte_laenge : = alte_stoppzeit - startzeit
check
alte_laenge >= 1
end
deviation : = quantisator.ermittle_deviation(alte_stoppzeit)
neue_stoppzeit : = alte_stoppzeit + deviation
neue_laenge : = neue_stoppzeit - startzeit
if
neue_laenge >= 1
then
multiplikator : = neue_laenge.to_real_32 / alte_laenge.to_real_32
me.setze_multiplikator(multiplikator)
end
end
i : = i + 1
end
Result : = gefunden
end

quantisierung_loeschen is
local
i : INTEGER_32; me: MIDIEREIGNIS
do
from
i : = 0
until
i >= ermittle_anzahl_eintraege
loop
me : = ermittle_eintrag(i)
if
me.status = 0x0090 and me.ist_selektiert
then
me.setze_deviation(0)
me.setze_multiplikator(1.0.force_to_real_32)
end
i : = i + 1
end
end

ueberlappungen_berichtigen(kontext : MIDIPART) is
local
antilapper : ANTILAPPER
do
create antilapper.make(mein_array)
antilapper.ueberlappungen_berichtigen(Current, kontext)
end

doppler_loeschen(kontext: MIDIPART) is
local
antilapper : ANTILAPPER
do
create antilapper.make(mein_array)
antilapper.doppler_loeschen(Current, kontext)
end

end -- ARRAYBEARBEITER
*/




















