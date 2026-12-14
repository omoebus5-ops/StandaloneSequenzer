#pragma once

#include "Arrays.h"

class MIDIPART : public PROTOMIDIPART
{
protected:
	std::shared_ptr<MIDIARRAY> mein_array = nullptr;

public:
	virtual bool ist_midipart() override { return true; }

	ZEITSPANNE* als_Zeitspanne() { return (ZEITSPANNE*) this; };

	MIDIPART() {};

	void initialisieren(std::string& s, int sn, int pn)
	{
		mein_array = std::make_shared<MIDIARRAY>();
		mein_array->erklaere_als_veraendert();

		name = s;

		/*
		make(s : STRING; sn, pn: INTEGER_32) is
			local
			i1, i2: INTEGER_32
			do
				create mein_array.make_data
				mein_array.erklaere_als_veraendert
				create name.make_from_string(s)
				i1 : = name.index_of('(', 1)
				if
					i1 >= 1
					then
					i2 : = name.index_of(')', i1)
					if
						i1 < i2
						then
						name.remove_between(i1, i2)
						end
						end

						spurnummer : = sn
						partnummer : = pn

						name.left_adjust
						name.right_adjust
						name.append(" (")
						name.append((partnummer + 1).to_string)
						name.append(")")

						start : = 0
						stopp : = ermittle_tickbasis * 4
						selektiert : = False
						neue_parameter
						end
			*/
	}


	void anhaengen(std::shared_ptr<MIDIEREIGNIS> e)
	{
		ARRAYBEARBEITER* maba = mein_array->bearbeiter_auswerfen();
		maba->anhaengen(e);
		mein_array->bearbeiter_abmelden();
	}
	/*
	anhaengen(e: MIDIEREIGNIS) is
		local
		maba : ARRAYBEARBEITER
		do
			maba : = mein_array.bearbeiter_auswerfen
			maba.anhaengen(e)
			mein_array.bearbeiter_abmelden
			end */

	virtual void ausdrucken() override
	{
		std::cout << " Part: " << name << std::endl;
		std::cout << "| Start = " << ermittle_startzeit() << std::endl;
		mein_array->meine_daten->ausdrucken(this);
		std::cout << "| Stopp = " << ermittle_stoppzeit() << std::endl;
	};

	virtual void sortieren() 
	{
		mein_array->meine_daten->sortieren();
	}

	bool ist_veraendert()
	{
		return mein_array->ist_veraendert() || parameter_veraendert;
	}

	virtual void erklaere_fuer_unveraendert() 
	{
		mein_array->erklaere_fuer_unveraendert();
	};

	virtual void grenzen_selbst_festlegen();

	std::shared_ptr<MIDIEREIGNIS> ermittle_ereignis(int zeit, DWORD botschaft, ZEITSPANNE* kontext) 
	{
		ARRAYLESER* male = mein_array->leser_auswerfen();
		std::shared_ptr<MIDIEREIGNIS> ergebnis = male->suche_ereignis(zeit, botschaft, kontext);
		mein_array->leser_abmelden();
		return ergebnis;
	}

	std::shared_ptr<MIDIEREIGNIS> ermittle_taste(int zeit, int ton, ZEITSPANNE* kontext) 
	{
		ARRAYLESER* male = mein_array->leser_auswerfen();
		std::shared_ptr<MIDIEREIGNIS> ergebnis = male->suche_taste_in_zeitspanne(zeit, ton, kontext);
		mein_array->leser_abmelden();
		return ergebnis;
	}

	std::shared_ptr<MIDIEREIGNIS> suche_ereignis(int zeit, DWORD botschaft) 
	{
		return ermittle_ereignis(zeit, botschaft, this);
	}

	std::shared_ptr<MIDIEREIGNIS> suche_taste(int zeit, int tonnummer)
	{
		return ermittle_taste(zeit, tonnummer, this);
	}

	/* --------------------------------------------------------------------- */
	/*									IO									 */
	/* --------------------------------------------------------------------- */

	virtual void generiere_ale(std::vector<ALE>* ale_a, std::vector<std::string>* ale_s)
	{
		ARRAYLESER* male = mein_array->leser_auswerfen();

		ALE a;

		a.__members._zeit			= start;
		a.__members._botschaft	= 0x000000F3; // StatSongSelect
		a.__members._aux			= 0x7FFFFFFF;
		a.__members._stimmung		= 0;

		ale_a->push_back(a);

		a.__members._zeit			= start;
		a.__members._botschaft	= 0x000000FA; // StatStartPlay
		a.__members._aux			= 0x7FFFFFFF;
		a.__members._stimmung		= 0;

		ale_a->push_back(a);
		
		/*
		if
			programm >= 0
			then
			a.add_last(start)
			a.add_last(0x000000C0 | programm.bit_shift_left(8))
			a.add_last(0)
			a.add_last(0)
			end
		*/

		int n = male->ermittle_anzahl_eintraege();

		for (int i = 0; i < n; i++)
		{
			std::shared_ptr<MIDIEREIGNIS> me = male->ermittle_eintrag(i);
			int z = me->ermittle_absolute_zeit(this);
			if ((z >= start) && (z < stopp))
			{
				me->generiere_ale_quadrupel(ale_a, ale_s, this);
			}
		}

		a.__members._zeit = maximum(0, stopp - 1);
		a.__members._botschaft = 0x000000FC; // StatStopPlay
		a.__members._aux = 0x7FFFFFFF;
		a.__members._stimmung = 0;

		ale_a->push_back(a);

		mein_array->leser_abmelden();
	}

	virtual bool keine_doppelten(short s) override
	{
		return mein_array->keine_doppelten(s);
	}

	virtual void eintrag_entfernen(int zeit, DWORD botschaft) override
	{
		short status = (short) (botschaft & 0x000000FF);
		char kanal = 0;

		if ((status >= 0x0080) && (status < 0x00F0))
		{
			kanal = (char) (status & 0x0F);
			status = status & 0xF0;
		}

		short val1 = (short) ((botschaft & 0x00007F00) >> 8);

		ARRAYBEARBEITER* maba = mein_array->bearbeiter_auswerfen();

		for (maba->beginnen(); !maba->beendet(); maba->weitergehen())
		{
			std::shared_ptr<MIDIEREIGNIS> me = maba->aktuell();
			if ((me->ermittle_status() == status) && (me->ermittle_absolute_zeit(this) == zeit))
			{
				if (me->ist_metaereignis())
				{
					maba->verwerfen();
				}
				else
				{
					if (me->ermittle_kanal() == kanal)
					{
						if (me->ist_monoereignis())
						{
							maba->verwerfen();
						}
						else
						{
							if (me->ermittle_val1() == val1)
							{
								maba->verwerfen();
							}
						}
					}
				}
			}
		} 
		mein_array->bearbeiter_abmelden();
	}
};

/*

class MIDIPART

inherit
	PROTOMIDIPART

redefine
	setze_namen, alles_abgemeldet, keine_doppelten, grenzen_selbst_festlegen, array_ermitteln, ausdrucken end

creation {PART, MIDISPUR, SCHNELLSPURSCHREIBER}
	make, kopieren, aus_externem_array_erzeugen

feature {ANY}

	array_ermitteln: MIDIARRAY is do Result := mein_array end

	ist_leer: BOOLEAN is
	do
		Result := mein_array.ist_leer
	end

feature {MIDISPUR, PARTSCHNEIDER}

	als_spiegelpart( ms: MIDISPUR ): SPIEGELPART is
	local
		sp: SPIEGELPART
	do
		create sp.make( Current, spurnummer, partnummer )
		sp.midipart_kopieren( Current )
		Result := sp
	end

feature {ANY}

	als_midipart( ms: MIDISPUR ): MIDIPART is do Result := Current end

feature {}
	ermittle_tickbasis: INTEGER_32 is
	external "C" alias "die_Tickbasis_ermitteln" end

feature {MIDISPUR}

	kopieren( mp: MIDIPART ) is
	local
		i: INTEGER_32; me1, me2: MIDIEREIGNIS;
		megen: EREIGNISGENERATOR;
		maba: ARRAYBEARBEITER
	do
		create mein_array.make_with_capacity( mp.ermittle_anzahl_eintraege )
		mein_array.erklaere_als_veraendert
		create name.copy( mp.name )
		create megen.make
		maba := mein_array.bearbeiter_auswerfen
		from
			i := 0
		until
			i >= mp.ermittle_anzahl_eintraege
		loop
			me1 := mp.ermittle_eintrag( i )
			me2 := megen.generiere_midiereignis( me1.status )
			me2.kopiere( me1 )
			--me2.setze_absolute_zeit( me1.ermittle_absolute_zeit( Current ), Current )
			maba.anhaengen( me2 )
			i := i + 1
		end
		spurnummer := mp.spurnummer
		partnummer := mp.partnummer
		start := mp.start
		stopp := mp.stopp
		mein_array.bearbeiter_abmelden
		kopiere_parameter( mp )
	end

feature {MIDIENSEMBLE}

	bearbeiter_auswerfen: ARRAYBEARBEITER is
	do
		Result := mein_array.bearbeiter_auswerfen
	end

	bearbeiter_abmelden is
	do
		mein_array.bearbeiter_abmelden
	end

feature {ANY}


feature {SPUR, SPIEGELPART}

	erklaere_fuer_unveraendert is
	do
		mein_array.erklaere_fuer_unveraendert
		parameter_veraendert := False
	end

feature {MIDISPUR}

	auf_selektierte_anwenden_arg0( proc: PROCEDURE[TUPLE[MIDIEREIGNIS]] ) is
	local
		i, a: INTEGER_32
		me: MIDIEREIGNIS
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		from
			i := 0
			a := male.ermittle_anzahl_eintraege
		until
			i >= a
		loop
			me := male.ermittle_eintrag( i )
			if
				me.ist_selektiert
			then
				proc.call( [me] )
			end
			i := i + 1
		end
		mein_array.leser_abmelden
	end

	auf_selektierte_anwenden_arg1( proc: PROCEDURE[TUPLE[MIDIEREIGNIS, INTEGER_32]]; arg: INTEGER_32 ) is
	local
		i, a: INTEGER_32
		me: MIDIEREIGNIS
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		from
			i := 0
			a := male.ermittle_anzahl_eintraege
		until
			i >= a
		loop
			me := male.ermittle_eintrag( i )
			if
				me.ist_selektiert
			then
				proc.call( [me, arg] )
			end
			i := i + 1
		end
		mein_array.leser_abmelden
	end

feature {PART, PARTSCHNEIDER}

	uebersteher_loeschen is
	local
		z: INTEGER_32; maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			 maba.beendet
		loop
			z := ( maba.aktuell ).ermittle_absolute_zeit( Current )
			if
				z < start or z >= stopp
			then
				maba.verwerfen
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

feature {MULTIEINFUEGER, SPURPARAMETER}

	eintraege_im_bereich_entfernen( unten, oben: INTEGER_32; status: INTEGER_16; kanal: INTEGER_8 ) is
	require
		status /= 0x00B0
	local
		me: MIDIEREIGNIS; maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			maba.beendet
		loop
			me := maba.aktuell
			if
				me.status = status and
				( me.kanal = kanal or status < 0x0080 ) and
				me.ermittle_absolute_zeit( Current ) >= unten and
				me.ermittle_absolute_stoppzeit( Current ) <= oben
			then
				maba.verwerfen
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

	controller_im_bereich_entfernen( unten, oben: INTEGER_32; typ: INTEGER_16; kanal: INTEGER_8 ) is
	local
		me: MIDIEREIGNIS; maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			maba.beendet
		loop
			me := maba.aktuell
			if
				me.status = 0x00B0 and
				me.kanal = kanal and
				me.ermittle_val1 = typ and
				me.ermittle_absolute_zeit( Current ) >= unten and
				me.ermittle_absolute_stoppzeit( Current ) <= oben
			then
				maba.verwerfen
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

	controllerlinie( typ, tickschritt, startzeit, stoppzeit, startwert, stoppwert: INTEGER_32 ) is
	require
		startzeit < stoppzeit
	local
		z: INTEGER_32; w: REAL_64; w8, aw8: INTEGER_16; ws: REAL_64; k: KONTROLLEREIGNIS; maba: ARRAYBEARBEITER
	do
		controller_im_bereich_entfernen( startzeit, stoppzeit, typ.to_integer_16, 0 )
		ws := ( stoppwert.to_real_64 - startwert.to_real_64 ) / ( ( stoppzeit - startzeit ).to_real_64 / tickschritt.to_real_64 )
		aw8 := -1
		maba := mein_array.bearbeiter_auswerfen
		from
			z := startzeit.max( start )
			w := startwert
		until
			z >= stoppzeit.min( stopp )
		loop
			w8 := w.force_to_integer_16
			if
				w8 /= aw8
			then
				aw8 := w8
				create k.make( z, 0, typ.to_integer_8, w8.to_integer_8 )
				k.setze_absolute_zeit( z, Current )
				maba.anhaengen( k )
			end
			w := w + ws
			z := z + tickschritt
		end
		mein_array.bearbeiter_abmelden
	end

feature {MIDIDATEN, MIDISPUR, PARTSCHNEIDER, ZEITMAPPER}

	abspalten( spaltzeit: INTEGER_32 ): MIDIPART is
	require
		spaltzeit >= start and spaltzeit <= stopp
	local
		z: INTEGER_32; me: MIDIEREIGNIS; mp: MIDIPART; maba1, maba2: ARRAYBEARBEITER
	do
		create mp.make( name, spurnummer, partnummer )
		mp.setze_start( start )
		mp.setze_stopp( stopp )
		mp.setze_start( spaltzeit )
		setze_stopp( spaltzeit )
		maba1 := mein_array.bearbeiter_auswerfen
		maba2 := mp.mein_array.bearbeiter_auswerfen
		from
			maba1.beginnen
		variant
			maba1.noch_verfuegbar
		until
			maba1.beendet
		loop
			me := maba1.aktuell
			z := me.ermittle_absolute_zeit( Current )
			if
				z >= spaltzeit
			then
				me.setze_absolute_zeit( z, mp )
				maba2.anhaengen( me )
				maba1.ausloeschen
			end
			maba1.weitergehen
		end
		mein_array.bearbeiter_abmelden
		mp.mein_array.bearbeiter_abmelden
		Result := mp
	ensure
		Result.alles_abgemeldet
		Result.ermittle_anzahl_eintraege = old ermittle_anzahl_eintraege - ermittle_anzahl_eintraege
	end

	importieren( mp: MIDIPART ) is
	local
		maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		maba.importieren( mp, Current )
		mein_array.bearbeiter_abmelden
	end

	grenzen_uebernehmen( p: MIDIPART ) is
	local
		alter_start: INTEGER_32;
		maba: ARRAYBEARBEITER
	do
		alter_start := start
		start := start.min( p.ermittle_startzeit )
		stopp := stopp.max( p.ermittle_stoppzeit )

		maba := mein_array.bearbeiter_auswerfen
		maba.alle_versetzen( start - alter_start )
		mein_array.bearbeiter_abmelden

	ensure
		start >= 0 and stopp >= 0 and stopp > start
	end

	grenzen_ueberpruefen is
	require
		start >= 0 and stopp >= 0 and stopp > start
	local
		male: ARRAYLESER; z: INTEGER_32
	do
		male := mein_array.leser_auswerfen
		if
			not male.ist_leer
		then
			z := male.letzter_eintrag.ermittle_absolute_zeit( Current )
			if z > stopp then stopp := z end
		end
		mein_array.leser_abmelden
	ensure
		start >= 0 and stopp >= 0 and stopp > start
	end

-- ## Suchen und Anfragen ## --

feature {ANY}

	alles_abgemeldet: BOOLEAN is
	do
		Result := mein_array.alles_abgemeldet
	end

	ermittle_anzahl_eintraege: INTEGER_32 is
	local
		ergebnis: INTEGER_32;
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		ergebnis := male.ermittle_anzahl_eintraege
		mein_array.leser_abmelden
		Result := ergebnis
	end

	erster_eintrag: MIDIEREIGNIS is
	local
		ergebnis: MIDIEREIGNIS;
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		ergebnis := male.erster_eintrag
		mein_array.leser_abmelden
		Result := ergebnis
	end

	ermittle_stoppzeit_letztes_ereignis( kontext: ZEITSPANNE ): INTEGER_32 is
	local
		ergebnis: INTEGER_32;
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		if
			not male.ist_leer
		then
			ergebnis := male.letzter_eintrag.ermittle_absolute_stoppzeit( kontext )
		else
			ergebnis := 0
		end
		mein_array.leser_abmelden
		Result := ergebnis
	end

	ermittle_eintrag( i: INTEGER_32 ): MIDIEREIGNIS is
	local
		male: ARRAYLESER;
		ergebnis: MIDIEREIGNIS
	do
		male := mein_array.leser_auswerfen
		ergebnis := male.ermittle_eintrag( i )
		mein_array.leser_abmelden
		Result := ergebnis
	end

	suche_naechsten_eintrag( me: MIDIEREIGNIS ): MIDIEREIGNIS is
	local
		male: ARRAYLESER; ergebnis: MIDIEREIGNIS
	do
		male := mein_array.leser_auswerfen
		ergebnis := male.suche_naechsten_eintrag( me )
		mein_array.leser_abmelden
		Result := ergebnis
	ensure
		Result /= me
	end

feature	{PART}

feature {MIDISPUR}

feature {MIDIDATEN, ZEITMAPPER}

	zeichne_ereignis( tick: INTEGER_32; me: MIDIEREIGNIS ): BOOLEAN is -- Die "Draw Note"-Funktion
	local
		gefunden: BOOLEAN; maba: ARRAYBEARBEITER
	do
		gefunden := False
		if
			tick >= start and tick < stopp
		then
			me.setze_absolute_zeit( tick, Current )
			maba := mein_array.bearbeiter_auswerfen
			maba.anhaengen( me )
			mein_array.bearbeiter_abmelden
			gefunden := True
		end
		Result := gefunden
	end

feature {MIDISPUR, EREIGNISEINFUEGER}

	loesche_taste_auf_starttick( zeit, ton: INTEGER_32 ): BOOLEAN is
	require
		zeit >= 0
	local
		gefunden: BOOLEAN; e: MIDIEREIGNIS; maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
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
				( e.status = 0x0090 ) and ( zeit = e.ermittle_absolute_zeit( Current ) ) and ( ton = e.ermittle_val1 )
			then
				maba.verwerfen
				gefunden := True
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

feature {ANY}

	setze_namen( p: POINTER ) is
	local
		 s: STRING
	do
		create s.from_external_copy( p )
		name := s
	end

-- ## Selektieren ## --

	alle_ereignisse_selektieren is
	local
		mase: ARRAYSELEKTOR
	do
		mase := mein_array.selektor_auswerfen
		mase.alle_ereignisse_selektieren
		mein_array.selektor_abmelden
	end

	alle_ereignisse_deselektieren is
	local
		mase: ARRAYSELEKTOR
	do
		mase := mein_array.selektor_auswerfen
		mase.alle_ereignisse_deselektieren
		mein_array.selektor_abmelden
	end

	tasten_selektieren( startzeit, stoppzeit, unten, oben: INTEGER_32 ) is
	local
		mase: ARRAYSELEKTOR
	do
		mase := mein_array.selektor_auswerfen
		mase.tasten_selektieren( startzeit, stoppzeit, unten, oben, Current )
		mein_array.selektor_abmelden
	end

	tasten_deselektieren is
	local
		mase: ARRAYSELEKTOR
	do
		mase := mein_array.selektor_auswerfen
		mase.tasten_deselektieren
		mein_array.selektor_abmelden
	end

-- ## Entfernen ## --

	selektierte_ereignisse_entfernen is
	local
		maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			maba.beendet
		loop
			if
				( maba.aktuell ).ist_selektiert
			then
				maba.verwerfen
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

-- ## Extrahieren & Einsetzen ## --

feature {MIDISPUR}

	alles_extrahieren( aba: ARRAYBEARBEITER ) is
	local
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		male.alles_extrahieren( aba, Current )
		mein_array.leser_abmelden
	end

feature {ANY}

-- ## Duplizieren und Verschieben ## --

	selektierte_tasten_extrahieren( aba: ARRAYBEARBEITER ) is
	local
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		male.selektierte_tasten_extrahieren( aba )
		mein_array.leser_abmelden
	end

	selektierte_tasten_loeschen is
	local
		me: MIDIEREIGNIS; maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			maba.beendet
		loop
			me := maba.aktuell
			if
				me.status = 0x0090 and me.ist_selektiert
			then
				maba.verwerfen
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

	array_einfuegen( ema: MIDIARRAY ) is
	local
		emale: ARRAYLESER
		aba: ARRAYBEARBEITER
		i, a: INTEGER_32
	do
		emale := ema.leser_auswerfen
		aba := mein_array.bearbeiter_auswerfen

		a := emale.ermittle_anzahl_eintraege
		from
			i := 0
		until
			i >= a
		loop
			aba.anhaengen( emale.ermittle_eintrag( i ) )
			i := i + 1
		end

		ema.leser_abmelden
		mein_array.bearbeiter_abmelden
	end

	selektierte_tasten_duplizieren( zeitdiff, tastendiff, modus: INTEGER_32 ) is
	local
		ema: MIDIARRAY
		aba: ARRAYBEARBEITER
		emave: ARRAYBEARBEITER
	do
		create ema.make_data

		aba := ema.bearbeiter_auswerfen
		selektierte_tasten_extrahieren( aba )
		if
			modus = 0
		then
			selektierte_tasten_loeschen
		end
		ema.bearbeiter_abmelden

		emave := ema.bearbeiter_auswerfen
		emave.selektierte_tasten_verschieben_und_veraendern( zeitdiff, tastendiff, 0, 0 )
		ema.bearbeiter_abmelden

		array_einfuegen( ema )

		uebersteher_loeschen
	end

	selektierte_tasten_veraendern( laengendiff, velodiff: INTEGER_32 ) is
	local
		mave: ARRAYVERSETZER
	do
		mave := mein_array.versetzer_auswerfen
		mave.selektierte_tasten_veraendern( laengendiff, velodiff )
		mein_array.versetzer_abmelden
	end

	tasten_versetzt_duplizieren( zeitdiff, stufendiff, oktdiff: INTEGER_32 ) is
	local
		ema: MIDIARRAY
		emave: ARRAYVERSETZER
		aba: ARRAYBEARBEITER
	do
		create ema.make_data

		aba := ema.bearbeiter_auswerfen
		selektierte_tasten_extrahieren( aba )
		ema.bearbeiter_abmelden

		emave := ema.versetzer_auswerfen
		emave.selektierte_tasten_stufenversetzen( zeitdiff, stufendiff, oktdiff )
		ema.versetzer_abmelden

		array_einfuegen( ema )
	end

	tasten_versetzt_verschieben( zeitdiff, stufendiff, oktdiff: INTEGER_32 ) is
	local
		ema: MIDIARRAY
		emave: ARRAYVERSETZER
		aba: ARRAYBEARBEITER
	do
		create ema.make_data

		aba := ema.bearbeiter_auswerfen
		selektierte_tasten_extrahieren( aba )
		selektierte_tasten_loeschen
		ema.bearbeiter_abmelden

		emave := ema.versetzer_auswerfen
		emave.selektierte_tasten_stufenversetzen( zeitdiff, stufendiff, oktdiff )
		ema.versetzer_abmelden

		array_einfuegen( ema )
	end

	-- alle_kanalinfos_ueberschreiben( k: INTEGER_8 ) is
	-- local
		-- mave: ARRAYVERSETZER
	-- do
		-- mave := mein_array.versetzer_auswerfen
		-- mave.alle_kanalinfos_ueberschreiben( k )
		-- mein_array.versetzer_abmelden
	-- end

	selektierte_noten_diatonisch_erhoehen is
	local
		mave: ARRAYVERSETZER
	do
		mave := mein_array.versetzer_auswerfen
		mave.selektierte_noten_diatonisch_erhoehen
		mein_array.versetzer_abmelden
	end

	selektierte_noten_chromatisch_erhoehen is
	local
		mave: ARRAYVERSETZER
	do
		mave := mein_array.versetzer_auswerfen
		mave.selektierte_noten_chromatisch_erhoehen
		mein_array.versetzer_abmelden
	end

	selektierte_noten_diatonisch_erniedrigen is
	local
		mave: ARRAYVERSETZER
	do
		mave := mein_array.versetzer_auswerfen
		mave.selektierte_noten_diatonisch_erniedrigen
		mein_array.versetzer_abmelden
	end

	selektierte_noten_chromatisch_erniedrigen is
	local
		mave: ARRAYVERSETZER
	do
		mave := mein_array.versetzer_auswerfen
		mave.selektierte_noten_chromatisch_erniedrigen
		mein_array.versetzer_abmelden
	end

	kollektion_hinzufuegen( coll: FAST_ARRAY[TEMPOEREIGNIS] ) is
	local
		maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		maba.kollektion_hinzufuegen( coll )
		mein_array.bearbeiter_abmelden
	end

	-- ereignisse_mit_kanalfilter_extrahieren( mp: MIDIPART; k: INTEGER_8 ) is
	-- local
		-- i: INTEGER_32; me, me2: MIDIEREIGNIS;
		-- megen: EREIGNISGENERATOR;
		-- maba: ARRAYBEARBEITER
	-- do
		-- create megen.make
		-- maba := mein_array.bearbeiter_auswerfen
		-- from
			-- i := 0
		-- until
			-- i >= mp.ermittle_anzahl_eintraege
		-- loop
			-- me := mp.ermittle_eintrag( i )
			-- if
				-- ( me.status < 0x0007 or me.status > 0x005F ) and me.kanal = k
			-- then
				-- me2 := megen.generiere_midiereignis( me.status )
				-- me2.kopiere( me )
				-- me.setze_absolute_zeit( me.ermittle_absolute_zeit( mp ), Current )
				-- maba.anhaengen( me2 )
			-- end
			-- i := i + 1
		-- end
		-- mein_array.bearbeiter_abmelden
	-- end

	note_ueber_zeitpunkt_teilen( tick, ton, quantstart, quant: INTEGER_32 ): BOOLEAN is
	local
		aba: ARRAYBEARBEITER
		me: MIDIEREIGNIS
		ne: NOTENEREIGNIS
		i, quantende: INTEGER_32
		gefunden: BOOLEAN
	do
		gefunden := False
		if
			quantstart >= start
		then
			me := ermittle_taste( tick, ton, Current )
			if
				me /= Void
			then
				quantende := me.ermittle_absolute_zeit( Current ) + me.ermittle_laenge
				me.setze_deviation( 0 )
				me.setze_laenge( (quant - 1).max( 1 ).to_integer_16 )
				me.setze_absolute_zeit( quantstart, Current )

				aba := mein_array.bearbeiter_auswerfen
				from
					i := quantstart + quant
				until
					i >= quantende
				loop
					create ne.make_empty
					ne.kopiere( me )
					ne.setze_absolute_zeit( i, Current )
					aba.anhaengen( ne )
					i := i + quant
				end
				mein_array.bearbeiter_abmelden
				gefunden := True
			end
		end
		Result := gefunden
	end

	zeitstreckung( t: ZEITMAPPER; mapping: BOOLEAN ): BOOLEAN is do Result := t.streckung_ausfuehren( Current, mapping ) end

	laden( file: BINARY_FILE_READ ): BOOLEAN is
	local
		i, c, dummy: INTEGER_32
	do
		file.read_integer_32_little_endian
		c := file.last_integer_32
		if
			c >= 3
		then
			file.read_integer_32_little_endian
			start := file.last_integer_32
			file.read_integer_32_little_endian
			stopp := file.last_integer_32
			file.read_integer_32_little_endian
			dummy := file.last_integer_32

			if
				c >= 4
			then
				file.read_integer_32_little_endian
				oktave := file.last_integer_32
				file.read_integer_32_little_endian
				halbton := file.last_integer_32
				file.read_integer_32_little_endian
				veloplus := file.last_integer_32
				file.read_integer_32_little_endian
				velobereich := file.last_integer_32
				file.read_integer_32_little_endian
				tickdelay := file.last_integer_32
				file.read_integer_32_little_endian
				laengenmod := file.last_integer_32
				file.read_integer_32_little_endian
				lautstaerke := file.last_integer_32
				file.read_integer_32_little_endian
				panorama := file.last_integer_32
				file.read_integer_32_little_endian
				programm := file.last_integer_32
			end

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

			Result := mein_array.laden( file, Current )
		end
	end

	speichern( file: BINARY_FILE_WRITE ) is
	local
		i, c, d: INTEGER_32
	do
		file.put_integer_32_little_endian( 5 )
		file.put_integer_32_little_endian( start )
		file.put_integer_32_little_endian( stopp )
		file.put_integer_32_little_endian( 0 )

		file.put_integer_32_little_endian( oktave )
		file.put_integer_32_little_endian( halbton )
		file.put_integer_32_little_endian( veloplus )
		file.put_integer_32_little_endian( velobereich )
		file.put_integer_32_little_endian( tickdelay )
		file.put_integer_32_little_endian( laengenmod )
		file.put_integer_32_little_endian( lautstaerke )
		file.put_integer_32_little_endian( panorama )
		file.put_integer_32_little_endian( programm )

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

		mein_array.speichern( file, Current )
	end

	aus_externem_array_erzeugen( p: POINTER; arraylaenge: INTEGER_32; s: STRING; nr: INTEGER_32; takt: TAKTIERER; inport, inkanal: INTEGER_8 ) is
	require
		arraylaenge > 0
	local
		i, zeit: INTEGER_32
		port, kanal: INTEGER_8
		me: MIDIEREIGNIS; status: INTEGER_16; x: INTEGER_32;
		megen: EREIGNISGENERATOR;
		maba: ARRAYBEARBEITER;
		maqa: ARRAYQUANTISATOR
	do
		create mein_array.make_data
		create name.make_from_string( s )
		partnummer := nr
		start := lies_externes_array_zeit( p, 0 ).max( 0 )
		stopp := lies_externes_array_zeit( p, arraylaenge - 1 ).max( ermittle_tickbasis )
		selektiert := False
		create megen.make
		-- --io.put_string( "aus externem array " )
		-- --io.flush

		maba := mein_array.bearbeiter_auswerfen
		from
			i := 0
		variant
			arraylaenge - i
		until
			i >= arraylaenge
		loop
			port := lies_externes_array_port( p, i ).to_integer_8

			if
				inport = -1 or port = -1 or inport = port
			then
				status := lies_externes_array_status( p, i )
				-- --io.put_string( "status = " )
				-- --io.put_string( status.to_hexadecimal )
				-- --io.put_string( " " )
				-- --io.flush
				kanal := lies_externes_array_kanal( p, i ).to_integer_8

				if
					inkanal = -1 or inkanal = kanal
				then
					me := megen.generiere_midiereignis( status )

					zeit := ( lies_externes_array_zeit( p, i ) - start ).max( 0 )
					-- --io.put_string( "neue zeit = " )
					-- --io.put_integer( lies_externes_array_zeit( p, i ) )
					-- --io.put_string( " " )
					-- --io.flush
					me.setze_relative_zeit( zeit )
					me.setze_kanal( kanal )
					me.setze_val1( lies_externes_array_val1( p, i ) )
					me.setze_val2( lies_externes_array_val2( p, i ) )
					me.setze_addens( lies_externes_array_val3( p, i ) )
					x := lies_externes_array_stimmung( p, i )
					if
						status = 0x0051
					then
						me.setze_info( x )
					else
						me.setze_stimmung( x )
					end
					maba.anhaengen( me  )
				end
			end
			i := i + 1
		end

		maba.key_offs_loeschen
		maba.doppler_loeschen( Current )
		mein_array.bearbeiter_abmelden

		maqa := mein_array.quantisator_auswerfen
		maqa.legato( Current, takt )
		mein_array.quantisator_abmelden

		grenzen_selbst_festlegen
		neue_parameter
	end

	-- transformiere( ptr: POINTER; t1, t2: INTEGER_32 ) is
	-- local
		-- trans: TRANSFORMATOR
	-- do
		-- create trans.make( mein_array, Current, ptr )
		-- trans.transformieren( t1, t2 )
	-- end

feature {MIDISPUR}

	cuepoints_loeschen is
	local
		maba: ARRAYBEARBEITER;
		me: MIDIEREIGNIS;
	do
		maba := mein_array.bearbeiter_auswerfen
		from
			maba.beginnen
		variant
			maba.noch_verfuegbar
		until
			maba.beendet
		loop
			me := maba.aktuell
			if
				me.status = 0x0007 -- StatCuePoint
			then
				maba.verwerfen
			end
			maba.weitergehen
		end
		mein_array.bearbeiter_abmelden
	end

	cuepoints_erneuern( taktum: TAKTIERER; absolutum: ABSOLUTIST; ensemblelaenge: INTEGER_32 ) is
	local
		maba: ARRAYBEARBEITER;
		neue_cuepoints: FAST_ARRAY[MIDIEREIGNIS];
		cuepoint: CUEPOINT;
		maximale_taktanzahl: INTEGER_32; msec: REAL_64;
	do
		cuepoints_loeschen

		create neue_cuepoints.with_capacity( 100 )

		maximale_taktanzahl := 0x7FFFFFFF

		from
			taktum.setze_auf_0
		variant
			maximale_taktanzahl - taktum.ermittle_taktnummer
		until
			taktum.ermittle_letzten_takttick >= ensemblelaenge + ( ermittle_tickbasis * 4 )
		loop
			msec := absolutum.tick_zu_msec( taktum.ermittle_letzten_takttick )
			create cuepoint.make_on_time( taktum.ermittle_letzten_takttick, msec )
			neue_cuepoints.add_last( cuepoint )
			taktum.naechster_takt
		end

		maba := mein_array.bearbeiter_auswerfen
		maba.anfuegen( Current, neue_cuepoints )
		mein_array.bearbeiter_abmelden
	end

feature {ANY}

	ereignistyp_loeschen( status: INTEGER_16 ) is
	local
		maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		maba.ereignistyp_loeschen( status )
		mein_array.bearbeiter_abmelden
	end

	-- ueberlappungen_berichtigen is
	-- local
		-- maba: ARRAYBEARBEITER
	-- do
		-- maba := mein_array.bearbeiter_auswerfen
		-- maba.ueberlappungen_berichtigen( Current )
		-- mein_array.bearbeiter_abmelden
	-- end

	-- doppler_loeschen is
	-- local
		-- maba: ARRAYBEARBEITER
	-- do
		-- maba := mein_array.bearbeiter_auswerfen
		-- maba.doppler_loeschen( Current )
		-- mein_array.bearbeiter_abmelden
	-- end

	ermittle_lokales_tempo( z: INTEGER_32 ): REAL_64 is
	local
		male: ARRAYLESER; ergebnis: REAL_64
	do
		male := mein_array.leser_auswerfen
		ergebnis := male.ermittle_lokales_tempo( z, Current )
		mein_array.leser_abmelden
		Result := ergebnis
	end

	ppps_einfrieren is
	local
		maba: ARRAYBEARBEITER
	do
		maba := mein_array.bearbeiter_auswerfen
		maba.ppps_einfrieren( Current )
		mein_array.bearbeiter_abmelden
	end

	quantisierung_loeschen is
	local
		maqu: ARRAYBEARBEITER
	do
		maqu := mein_array.bearbeiter_auswerfen
		maqu.quantisierung_loeschen
		mein_array.bearbeiter_abmelden
	end

	quantisierung_einfrieren is
	local
		maqu: ARRAYQUANTISATOR
	do
		maqu := mein_array.quantisator_auswerfen
		maqu.quantisierung_einfrieren( Current )
		mein_array.quantisator_abmelden
	end

	key_ons_quantisieren( quantisator: QUANTISATOR ): BOOLEAN is
	local
		gefunden: BOOLEAN; maqu: ARRAYBEARBEITER
	do
		maqu := mein_array.bearbeiter_auswerfen
		gefunden := maqu.key_ons_quantisieren( quantisator, Current )
		mein_array.bearbeiter_abmelden
		Result := gefunden
	end

	key_offs_quantisieren( quantisator: QUANTISATOR ): BOOLEAN is
	local
		gefunden: BOOLEAN; maqu: ARRAYBEARBEITER
	do
		maqu := mein_array.bearbeiter_auswerfen
		gefunden := maqu.key_offs_quantisieren( quantisator, Current )
		mein_array.bearbeiter_abmelden
		Result := gefunden
	end

	-- laengen_fixieren( quantum: INTEGER_32 ) is
	-- local
		-- maqu: ARRAYQUANTISATOR
	-- do
		-- maqu := mein_array.quantisator_auswerfen
		-- maqu.laengen_fixieren( quantum, Current )
		-- mein_array.quantisator_abmelden
	-- end
	--
	-- legato_virtuell is
	-- local
		-- maqu: ARRAYQUANTISATOR
	-- do
		-- maqu := mein_array.quantisator_auswerfen
		-- maqu.legato_virtuell( Current )
		-- mein_array.quantisator_abmelden
	-- end

	tempi_entfernen( t1, t2: INTEGER_32 ) is do mein_array.tempi_entfernen( t1, t2, Current ) end

	lies_externes_array_zeit( p: POINTER; i: INTEGER_32 ): INTEGER_32 is external "C" alias "lies_Protokoll_Zeit" end
	lies_externes_array_port( p: POINTER; i: INTEGER_32 ): INTEGER_32 is external "C" alias "lies_Protokoll_Port" end
	lies_externes_array_status( p: POINTER; i: INTEGER_32 ): INTEGER_16 is external "C" alias "lies_Protokoll_Status" end
	lies_externes_array_kanal( p: POINTER; i: INTEGER_32 ): INTEGER_16 is external "C" alias "lies_Protokoll_Kanal" end
	lies_externes_array_val1( p: POINTER; i: INTEGER_32 ): INTEGER_16 is external "C" alias "lies_Protokoll_Val1" end
	lies_externes_array_val2( p: POINTER; i: INTEGER_32 ): INTEGER_16 is external "C" alias "lies_Protokoll_Val2" end
	lies_externes_array_val3( p: POINTER; i: INTEGER_32 ): INTEGER_16 is external "C" alias "lies_Protokoll_Val3" end
	lies_externes_array_stimmung( p: POINTER; i: INTEGER_32 ): INTEGER_32 is external "C" alias "lies_Protokoll_Stimmung" end

-- CHECKS

feature {MIDISPUR}

feature {MIDIDATEN}

	note_selektieren( zeit, taste: INTEGER_32 ): INTEGER_32 is
	local
		e: MIDIEREIGNIS
	do
		e := ermittle_taste( zeit, taste, Current )
		if
			e /= Void
		then
			if
				not e.ist_selektiert
			then
				e.umschalten
			end
			Result := e.ermittle_addens
		else
			Result := -1
		end
	end

feature {ANY}

feature {PART}

	aktivierte_taste_relativ( zeit, ton: INTEGER_32; kanal: INTEGER_8; kontext: ZEITSPANNE ): MIDIEREIGNIS is
	require
		zeit >= 0
	local
		ergebnis: MIDIEREIGNIS;
		male: ARRAYLESER
	do
		male := mein_array.leser_auswerfen
		ergebnis := male.suche_taste_qua_starttick( zeit, ton, kanal, Current )
		mein_array.leser_abmelden
		Result := ergebnis
	end

feature {MIDIDATEN, MIDISPUR, PARTSCHNEIDER, ZEITMAPPER}

	aktivierte_taste( zeit, ton: INTEGER_32; kanal: INTEGER_8 ): MIDIEREIGNIS is
	do
		Result := aktivierte_taste_relativ( zeit, ton, kanal, Current )
	end

end -- class MIDIPART

*/
