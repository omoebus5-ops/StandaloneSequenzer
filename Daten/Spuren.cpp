/*************************************************************************************/
//
//
//										Spuren.cpp
//
//
/*************************************************************************************/

#include <cassert>

#include "Spuren.h"
#include "Ensemble.h"

void MIDISPUR::ereignis_einsetzen(ENSEMBLE* me, std::shared_ptr<MIDIEREIGNIS> e)
{
	int z = e->ermittle_relative_zeit();
	std::shared_ptr < PART> p = suche_part_1(z);
	if (p == nullptr)
	{
		std::shared_ptr <MIDIPART> mp = std::make_shared<MIDIPART>();
		mp->initialisieren(name, spurnummer, (int) daten.size());
		e->setze_absolute_zeit(z, mp->als_Zeitspanne());
		mp->anhaengen(e);
		mp->sortieren();
		mp->grenzen_selbst_festlegen();
		daten.emplace_back(mp);
	}
	else
	{
		assert(p->ist_midipart());
		std::shared_ptr<MIDIPART> mp = std::static_pointer_cast<MIDIPART>(p);
		e->setze_absolute_zeit(z, mp->als_Zeitspanne());
		mp->anhaengen(e);
		mp->sortieren();
	}
	sortieren();
	ordnen(me);
};

/*
ereignis_einsetzen(me: ENSEMBLE; e: MIDIEREIGNIS) is
	local
	z : INTEGER_32; p: PART; mp: MIDIPART
	do
		z : = e.ermittle_relative_zeit
		p : = suche_part_1(z)
		if
			p = Void
			then
			create mp.make(name, spurnummer, daten.count)
			e.setze_absolute_zeit(z, mp)
			mp.anhaengen(e)
			mp.sortieren
			mp.grenzen_selbst_festlegen
			daten.add_last(mp)
		else
			mp : = p.als_midipart(Current.als_midispur)
			e.setze_absolute_zeit(z, mp)
			mp.anhaengen(e)
			mp.sortieren
			end
			sortieren
			ordnen(me)
			end
			*/