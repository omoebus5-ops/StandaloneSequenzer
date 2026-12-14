#ifndef CHRONIST_H
#define CHRONIST_H

#include "Strukturen.h"

Chronist* ermittle_Globalchronisten();

typedef void (*Systemtickprozess) (Chronist*);

int ermittle_Timingmethode();
void setze_Timingmethode(int);

// float ermittle_Frames_pro_Millisekunde();

#endif /* CHRONIST_H */