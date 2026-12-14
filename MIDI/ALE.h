#pragma once

#include "Strukturen.h"

typedef struct
{
    union
    {
        struct 
        {
            int _zeit;
            union
            {
                struct
                {
                    unsigned char _status;
                    unsigned char __val1; 
                    unsigned char __val2;
                    unsigned char __val3;
                } __botschaft;
                long _botschaft;
            };
            union 
            {
                struct
                {
                    unsigned short _auxLW;
                    unsigned short _auxHW;
                } __aux;
                int _aux;
            };
            int _stimmung;
        } __members;
        char _c[16];     
    };
} ALE; 

typedef struct
{
	ALE*  	Zeiger;
	char* 	Namen;
	int		Laenge;
} ALEInfo;

typedef void (*ALEGeneration) (int, ALEInfo*);

typedef struct
{
	int   Botschaft;
	char  Kanal;
	short Status;
	short Val1;
	short Val2;
	short Val3;
	char  selektiert;
} DecodierteBotschaft;

void zu_ALE(MIDIBotschaftMitZeitangabe& botschaft, ALE& ale);



