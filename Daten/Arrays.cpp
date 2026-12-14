#include <assert.h>

#include "Arrays.h"

ARRAYLESER* MIDIARRAY::leser_auswerfen()
{
	// assert(alles_abgemeldet()); !!!!!
	// assert(intakte_daten()); !!!!!
	mein_leser = new ARRAYLESER(this);
	return mein_leser;
}

void MIDIARRAY::leser_abmelden() 
{
	assert(mein_leser != nullptr);
	delete mein_leser;
	mein_leser = nullptr;
}

ARRAYBEARBEITER* MIDIARRAY::bearbeiter_auswerfen()
{
	// assert(alles_abgemeldet()); !!!!!
	// assert(intakte_daten()); !!!!!
	mein_bearbeiter = new ARRAYBEARBEITER(this);
	veraendert = true;
	return mein_bearbeiter;
}

/*
: is
require
alles_abgemeldet
intakte_daten
do
create mein_bearbeiter.make(Current)
veraendert : = True
Result : = mein_bearbeiter
end
*/

void MIDIARRAY::bearbeiter_abmelden()
{
	assert(mein_bearbeiter != nullptr);
	delete mein_bearbeiter;
	mein_bearbeiter = nullptr;
	
	if (redundant)
	{
		meine_daten->reduzieren();
		redundant = false;
	}
	if (unsortiert)
	{
		meine_daten->sortieren();
		unsortiert = false;
	}
}

/*
require
mein_bearbeiter /= Void
do
mein_bearbeiter : = Void
if
redundant
then
meine_daten.reduzieren
redundant : = False
end
if
unsortiert
then
meine_daten.sortieren
unsortiert : = False
end
end
*/

ARRAYLESER::ARRAYLESER(MIDIARRAY* a)
{
	mein_array = a;
}

ARRAYVERSETZER::ARRAYVERSETZER(MIDIARRAY* a) : ARRAYLESER(a)
{
	// mein_array = a;
}

ARRAYBEARBEITER::ARRAYBEARBEITER(MIDIARRAY* a) : ARRAYVERSETZER(a)
{
	// mein_array = a;
	mein_index = -1;
}
