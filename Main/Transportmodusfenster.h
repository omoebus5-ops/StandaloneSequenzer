/* Transportmodusfenster.h */

#pragma once

#include "../bibliothekGrafik/Auswahlfenster.h"
#include "../Includes/Interfaces.h"

class Transportmodus1 : public Auswahlfenster
{
public:
	Transportmodus1(Rahmeninterface*);
	virtual ~Transportmodus1();
};

class Transportmodus2 : public Auswahlfenster
{
public:
	Transportmodus2(Rahmeninterface*);
	virtual ~Transportmodus2();
};

/*

#include "Grafik/Auswahlfenster.h"
#include "Pythdef.def"

typedef int CALLBACK(*Pythonruf) (int, int, int, int);

@interface Transportmodus1 : Auswahlfenster
{
	Pythonruf DerPythonruf;
}
- (id)init : (HDC)dc : (Pythonruf)r;
-(void)Tempomasterumschaltung;
-(void)Schleifenumschaltung;
-(void)Metronomumschaltung;
-(void)OnLeftDown: (int)y;
@end

@interface Transportmodus2 : Auswahlfenster
{
	Pythonruf DerPythonruf;
}
- (id)init : (HDC)dc : (Pythonruf)r;
-(void)Taptempoumschaltung;
-(void)Punchinumschaltung;
-(void)Punchoutumschaltung;
-(void)OnLeftDown: (int)y;
@end

*/

