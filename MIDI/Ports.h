#ifndef MIDI_H
#define MIDI_H

#include "Macros.h"

#define KEINDEVICE -1

extern int MIDIInDevice[MAXPORTS];
extern int MIDIOutDevice[MAXPORTS];

extern HMIDIIN  MIDIInHandle[MAXPORTS];
extern HMIDIOUT MIDIOutHandle[MAXPORTS];

BOOL MIDIInDevice_schon_in_Gebrauch(int n);
BOOL MIDIOutDevice_schon_in_Gebrauch(int n);

//BOOL oeffne_MIDIInPort(int Port);
//BOOL schliesse_MIDIInPort(int Port);
//BOOL oeffne_MIDIOutPort(int Port);
//BOOL schliesse_MIDIOutPort(int Port);

#endif /* MIDI_H */
