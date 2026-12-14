/* Chronist.c */

#include <stdio.h>
#include <windows.h>

#include "Chronist.h"

Chronist Globalchronist;

Chronist* /*DLLIMPORT*/ ermittle_Globalchronisten()
{ 
	return &Globalchronist; 
};

static int Timingmethode = 0;

int ermittle_Timingmethode() { return Timingmethode; };

void setze_Timingmethode(int m)
{
	if (m >= 0 && m < 3)
	{
		Timingmethode = m;
	}
}



