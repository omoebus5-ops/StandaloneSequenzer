/* Protokoll.c */

#include "Protokoll.h"

int lies_Protokoll_Zeit(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return p[i].Sequenzerzeit;
};
 
short lies_Protokoll_Kanal(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return (short) (p[i].Botschaft & 0x0F);
};
 
short lies_Protokoll_Status(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return (short) (p[i].Botschaft & 0xFF);
};
 
short lies_Protokoll_Val1(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return (short) ((p[i].Botschaft >> 8) & 0x7F);
};
 
short lies_Protokoll_Val2(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return (short) ((p[i].Botschaft >> 16) & 0x7F);
};
 
short lies_Protokoll_Val3(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return (short) ((p[i].Botschaft >> 24) & 0xFF);
};
 
int lies_Protokoll_Stimmung(void* v, int i)
{
	MIDIBotschaftMitZeitangabe* p = (MIDIBotschaftMitZeitangabe*) v;
	return p[i].Stimmung;
};

