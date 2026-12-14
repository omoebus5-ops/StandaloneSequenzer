#ifndef WARTESCHLANGE_H
#define WARTESCHLANGE_H

#include <windows.h>

typedef struct
{
    union
    {
        char* Zeiger;
        int   Botschaft;
    };
    int Laenge;
    int Port;
} WarteschlangenEintrag;

void Kurzbotschaft_in_Warteschlange_eintragen(int, int);
void Langbotschaft_in_Warteschlange_eintragen(char*, int, int);

void installiere_Warteschlange(void);
void deinstalliere_Warteschlange(void);
void Warteschlangenstart();
void Warteschlangenstopp();

#endif /* WARTESCHLANGE_H */
