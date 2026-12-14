/* ALE-Ausgabe.cpp */

#include <vector>

#include "ALE-Ausgabe.h"

#include "../MIDI/Macros.h"

/* ************************************************************************ */

std::vector<ALE>*			DieALEs[MAXSPUREN]			= { nullptr };
std::vector<std::string>*	DieALEStrings[MAXSPUREN]	= { nullptr };

int	DieALEIDs[MAXSPUREN];

std::vector<ALE>* ermittle_ALEZeiger(int j)
{
	return DieALEs[j];
}

void setze_ALEZeiger(std::vector<ALE>* a, int j)
{
	DieALEs[j] = a;
}

std::vector<std::string>* ermittle_ALENamen(int j)
{
	return DieALEStrings[j];
}

void setze_ALENamen(std::vector<std::string>* s, int j)
{
	DieALEStrings[j] = s;
}

void ALEs_ausdrucken()
{
	for (int i = 0; i < MAXSPUREN; i++)
	{
		if (DieALEs[i])
		{
			std::vector<ALE>* ale_a = DieALEs[i];
			int n = (int) ale_a->size();
			std::cout << n << " Eintraege auf " << i << std::endl;
			for (int j = 0; j < n; j++)
			{
				ALE a = ale_a->at(j);
				std::cout << "Zeit: " << a.__members._zeit << " Status: " << std::hex << a.__members._botschaft << std::dec << std::endl;
			}
		}
	}
}

/*
int** /DLLIMPORT/ ermittle_ALEZeigerblock()
{
	return ALEZeiger;
};

int* /DLLIMPORT/ ermittle_ALELaengenblock()
{
	return ALELaenge;
};


int* /DLLIMPORT/ ALEZeiger_ermitteln(int j)
{
	return ALEZeiger[j];
};

int ermittle_ALELaenge(int j)
{
	return ALELaenge[j];
};

int /DLLIMPORT/ ALELaenge_ermitteln(int j)
{
	return ALELaenge[j];
};

int* /DLLIMPORT/ ermittle_ALEIDblock()
{
	return ALEID;
};
*/
/* ************************************************************************ */
/*

void setze_ALELaenge(int n, int j)
{
	ALELaenge[j] = n;
};

void setze_ALEID(int n, int j)
{
	ALEID[j] = n;
};
*/

/* ************************************************************************ */

