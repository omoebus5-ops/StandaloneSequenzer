#pragma once

#include "../GUI/Displays.h"
#include "../GUI/Menueknopf.h"

class Pianoeditorauswahl : public Auswahldisplay
{
public:
    Pianoeditorauswahl(HINSTANCE);
    virtual ~Pianoeditorauswahl();
};
    
/*
#ifndef PIANOUMGEBUNG_H
#define PIANOUMGEBUNG_H

#include "Editorfenster.h"
#include "../Grafik/Auswahlfenster.h"

@interface Pianoeditorauswahl : Auswahlfenster
    {
        Pythonruf DerPythonruf;
    }
- (id) init: (HDC) dc: (Pythonruf) r;
- (void) OnLeftDown: (int) x;
@end

*/

class Pianomausmodifenster : public Menueknopf
{
public:
    Pianomausmodifenster();
    virtual ~Pianomausmodifenster();

	void zeichnen(Graphics*);
};

/*
#ifndef PIANOMENUE_H
#define PIANOMENUE_H

#include "Spurmenue.h"

@interface Pianomausmodifenster : Menueknopf
- (id) init;
- (void) zeichnen;
@end

@interface Pianoaufloesungsfenster : Menueknopf
- (id) init;
- (void) zeichnen;
@end

@interface Pianolaengenfenster : Menueknopf
- (id) init;
- (void) zeichnen;
@end

@interface Pianomaustonhoehenfenster : Menueanzeige
- (void) zeichnen;
- (void) zeichne_Text: (char*) c;
@end

*/