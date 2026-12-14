#include <windows.h>

#include "MIDI-Library.h"

static BOOL MIDISystem_installiert = FALSE;

char MIDI_System_wurde_installiert() { return (char)MIDISystem_installiert; };

void installiere_MIDISystem()
{
	initialisiere_Protokoll();
	installiere_Warteschlange();
	Warteschlangenstart();
	MIDISystem_installiert = TRUE;
};

void deinstalliere_MIDISystem()
{
	deinstalliere_Warteschlange();
	Warteschlangenstopp();
	MIDISystem_installiert = FALSE;
};