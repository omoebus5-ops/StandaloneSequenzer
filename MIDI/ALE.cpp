/* ALE-Funcs.c */

#include <assert.h>
#include <stdio.h>

#include "ALE.h"

void zu_ALE(MIDIBotschaftMitZeitangabe& botschaft, ALE& ale)
{
	ale.__members._zeit			= botschaft.Sequenzerzeit;
	ale.__members._botschaft	= botschaft.Botschaft;
	ale.__members._aux			= 0;
	ale.__members._stimmung		= 0;
}

/*
#include "ALE-Funcs.h"

int codiere_Botschaft(int Status, int Kanal, int Val1, int Val2)
{
	return (Status & 0xFF) | (Kanal & 0x0F) | ((Val1 & 0x7F) << 8) | ((Val2 & 0x7F) << 16);
};

int ALEs_abzaehlen(ALE* a, int Laenge, char* Filter)
{
	if (!a) return 0;
	assert(Filter);
	int Res = 0;
	int Idx = 0;
	DecodierteBotschaft d;
	while (Idx < Laenge)
	{
		decodiere_Botschaft(a[Idx]._botschaft, &d);
		//printf("a->Zeit = %d\n", a->Zeit);
		//printf("d.Status = %x\n", d.Status);
		assert(d.Status >= 0 && d.Status < 256);
		if (Filter[d.Status] == 0) Res++;
		Idx++;
	}
	//printf("Ergebnis = %d\n", Res);
	return Res;
};

void suche_ALE_Ton(ALE* a, int Laenge, int Zeit, int Taste, int* z, DecodierteBotschaft* b, int* i)
{
	if (!a) return;
	if (Laenge <= 0) return;
	int Idx = 0;
	DecodierteBotschaft d;
	while (Idx < Laenge)
	{
		decodiere_Botschaft(a[Idx]._botschaft, &d);
		assert(d.Status >= 0 && d.Status < 256);
		// printf("%d <-> %d ", Zeit, a[Idx].Zeit);
		//if (a[Idx].Zeit < Zeit) { Idx++; continue; }
		if (d.Status >= 0x8F && d.Status <= 0x9F && d.Val1 == Taste)
		{
			int Tonstart = a[Idx]._zeit;
			int Tonlaenge = a[Idx]._aux & 0x7FFF;
			//printf("%d <-> %d [%d, %d]", Zeit, Tonstart, Idx, Taste);
			if (Zeit >= Tonstart && Zeit < Tonstart + Tonlaenge)
			{
				*z = a[Idx]._zeit;
				*i = a[Idx]._aux;
				b->Botschaft = d.Botschaft;
				b->Status = d.Status;
				b->Kanal = d.Kanal;
				b->Val1 = d.Val1;
				b->Val2 = d.Val2;
				b->selektiert = d.selektiert;
				return;
			}
		}
		Idx++;
	}
	return;
};

int suche_naechsten_ALE_Ton(ALE* a, int Laenge, int Zeit)
{
	if (!a) return -1;
	if (Laenge <= 0) return -1;
	int Idx = 0;
	DecodierteBotschaft d;
	while (Idx < Laenge)
	{
		decodiere_Botschaft(a[Idx]._botschaft, &d);
		assert(d.Status >= 0 && d.Status < 256);
		if (a[Idx]._zeit < Zeit) { Idx++; continue; }
		if (d.Status >= 0x8F && d.Status <= 0x9F)
		{
			return d.Val1;
		}
		Idx++;
	}
	return -1;
};

int ermittle_ALE_Status(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->_botschaft, &d);
	return d.Status >= 0x80 && d.Status < 0xF0 ? d.Status & 0xF0 : d.Status;
};

int ermittle_ALE_Kanal(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->_botschaft, &d);
	return d.Kanal >= 0 && d.Kanal < 16 ? d.Kanal : -1;
};

int ermittle_ALE_KanalEnc(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->_botschaft, &d);
	char Kanal = d.Kanal >= 0 && d.Kanal < 16 ? d.Kanal : (char)0;
	char Spiegelstatus = ((a->_aux & 0x80000000) != 0);
	char Selektion = d.selektiert;
	return Kanal | (Spiegelstatus << 8) | (Selektion << 16);
};

int ermittle_ALE_Val1(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->_botschaft, &d);
	return d.Val1;
};

int ermittle_ALE_Val2(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->_botschaft, &d);
	return d.Val2;
};

int ermittle_ALE_Val3(ALE* a)
{
	if (!a) return -1;
	DecodierteBotschaft d;
	decodiere_Botschaft(a->_botschaft, &d);
	// printf("%x -> ", (unsigned int) d.Val3);
	//if (d.Val3 > 0) printf(" Stufennummer = %d, Alterationsnummer = %d ", d.Val3 % 8, d.Val3 / 8);
	return d.Val3;
};
int ermittle_ALE_Laenge(ALE* a)
{
	if (!a) return -1;
	return a->_aux & 0x7FFF;
};

int ermittle_ALE_Hinweise(ALE* a)
{
	if (!a) return -1;
	return (a->_aux & 0x7FFF0000) >> 16;
};
*/







