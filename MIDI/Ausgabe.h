#ifndef AUSGABE_H
#define AUSGABE_H

#include "Eingabe.h"

void initialisiere_Protokoll(void);
void MIDIEvent_an_Aussenwelt(int, int);
void SysExBotschaft_an_Aussenwelt(char*, int, int);

void an_Warteschlange_schicken(DWORD Botschaft, int Port);

void SysExBotschaft_absenden(char* Zeiger, int Laenge, int Port);

void KeyOn_auf_Port_ausgeben(int Port, int Kanal, unsigned char Taste, unsigned char Vel);
void KeyOff_auf_Port_ausgeben(int Port, int Kanal, unsigned char Taste, unsigned char Offvel);


void initialisiere_Protokoll();
//MIDIBotschaftMitZeitangabe* Protokoll_auslesen(int* lpi);

#endif /* AUSGABE_H */
