#pragma once

#include <Windows.h>

#include "../GUI/Displays.h"

class Spureditorauswahl : public Auswahldisplay
{
public:
    Spureditorauswahl(HINSTANCE);
    virtual ~Spureditorauswahl();
};

/*

#ifndef SPURUMGEBUNG_H
#define SPURUMGEBUNG_H

#include "../Grafik/Auswahlfenster.h"

@interface Spureditorauswahl : Auswahlfenster
    {
        Pythonruf DerPythonruf;
    }
- (id) init: (HDC) dc: (Pythonruf) r;
- (void) OnLeftDown: (int) x;
@end

@interface Spurpluginwahl1 : Auswahlfenster
- (id) init;
@end

@interface Spurpluginwahl2 : Auswahlfenster
- (id) init;
@end
*/
