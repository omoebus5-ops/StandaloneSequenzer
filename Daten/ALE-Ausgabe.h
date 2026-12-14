#pragma once

#include <iostream>
#include <vector>
#include <string>

#include "../MIDI/ALE.h"

std::vector<ALE>* ermittle_ALEZeiger(int);
std::vector<std::string>* ermittle_ALENamen(int);

void setze_ALEZeiger(std::vector<ALE>*, int);
void setze_ALENamen(std::vector<std::string>*, int);

void ALEs_ausdrucken();

typedef void (*ALEGeneration) (int, ALEInfo*);


