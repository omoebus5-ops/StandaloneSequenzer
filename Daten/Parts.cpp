#include "Parts.h"

#include "assert.h"

void MIDIPART::grenzen_selbst_festlegen()
{
	ARRAYLESER* male = mein_array->leser_auswerfen();
	int alter_start = ermittle_startzeit();
	int basis = TICKBASIS;
	if (male->ist_leer())
	{
		start = (ermittle_startzeit() / basis) * basis;
		stopp = ((ermittle_startzeit() / basis) + 4) * basis;
	}
	else
	{
		// std::cout << "Eintraege vorhanden .. \n";
		std::shared_ptr<MIDIEREIGNIS> me1 = male->erster_eintrag();
		std::shared_ptr<MIDIEREIGNIS> me2 = male->letzter_eintrag();
		// std::cout << "Startzeit erster Eintrag " << me1->ermittle_absolute_zeit(this) << ".. \n";
		// std::cout << "Startzeit letzter Eintrag " << me2->ermittle_absolute_zeit(this) << ".. \n";
		// std::cout << "Stoppzeit letzter Eintrag " << me2->ermittle_absolute_stoppzeit(this) << ".. \n";
		int t1 = me1->ermittle_absolute_zeit(this);
		int t2 = me2->ermittle_absolute_stoppzeit(this);
		start = (t1 / basis) * basis;
		stopp = ((t2 / basis) + 4) * basis;
	}
	mein_array->leser_abmelden();

	ARRAYBEARBEITER* maba = mein_array->bearbeiter_auswerfen();
	maba->alle_versetzen(ermittle_startzeit() - alter_start);
	mein_array->bearbeiter_abmelden();

	assert(ermittle_startzeit() >= 0);
	assert(ermittle_stoppzeit() >= 0);
	assert(ermittle_stoppzeit() > ermittle_startzeit());
}

/*
	grenzen_selbst_festlegen is
		local
		me : MIDIEREIGNIS; alter_start, basis: INTEGER_32;
male: ARRAYLESER;
maba: ARRAYBEARBEITER
do
male : = mein_array.leser_auswerfen

alter_start : = start
basis : = ermittle_tickbasis
if
male.ist_leer
then
start : = ((start) // basis ) * basis
	stopp : = (((start) // basis ) + 4 ) * basis
else
me : = male.erster_eintrag
start : = ((me.ermittle_absolute_zeit(Current)) // basis ) * basis
	me : = male.letzter_eintrag
	stopp : = (((me.ermittle_absolute_stoppzeit(Current)) // basis ) + 4 ) * basis
		end
		mein_array.leser_abmelden

		maba : = mein_array.bearbeiter_auswerfen
		maba.alle_versetzen(start - alter_start)
		mein_array.bearbeiter_abmelden

		ensure
		start >= 0 and stopp >= 0 and stopp > start
		end
*/

