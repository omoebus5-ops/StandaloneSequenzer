
#include "Daten-Library.h"

namespace MathLibrary {
	double __cdecl Add(double a, double b) { return a + b; }
	double __cdecl Subtract(double a, double b) { return a - b; }
	double __cdecl Multiply(double a, double b) { return a * b; }
	double __cdecl Divide(double a, double b) { return a / b; }
}
/*
NOTENEREIGNIS* __cdecl erzeuge_Notenereignis()
{
	return new NOTENEREIGNIS();
}
*/

ARRAYDATEN* __cdecl erzeuge_Arraydaten()
{
	ARRAYDATEN* ad = new ARRAYDATEN();
	// ad->ausdrucken();
	return ad;
}
/*
MIDIPART* __cdecl erzeuge_MIDIPart()
{
	return new MIDIPART();
}

MIDISPUR* __cdecl erzeuge_MIDISpur()
{
	return new MIDISPUR();
}

ENSEMBLE* __cdecl erzeuge_MIDIEnsemble()
{
	return new ENSEMBLE();
}

MIDIDATENGENERATOR* __cdecl erzeuge_MIDIDatengenerator()
{
	return new MIDIDATENGENERATOR();
}
*/