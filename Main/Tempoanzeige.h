#ifndef TEMPOANZEIGE_H
#define TEMPOANZEIGE_H

#include "../Includes/Macros.h"
#include "../Includes/Strukturen.h"
#include "../Includes/Interfaces.h"

#include "../bibliothekGrafik/Display.h"
#include "../bibliothekGrafik/Viereck.h"
#include "../bibliothekGrafik/Tooltips.h"
// #include "../bibliothekPlugins/Regler.h"

class Tempoanzeige : public Display // kein Tiptext, kein XORRahmen
    {
		public:
		Tempoanzeige(Rahmeninterface*);
		virtual ~Tempoanzeige();

        void neue_Grenzen(RECT*, HWND);
		
		void zuruecksetzen();
		void planen_und_zeichnen();
		// virtual void On_Timer();
		void zeichnen(HDC);
		
		protected:
        Viereck*	Tempoviereck;
        Viereck*	Taktviereck;
        Viereck* 	Taktartviereck;
        Viereck*	Echtzeitviereck;
        int 		altes_Tempo;
        int 		alter_Takt;
        int 		alter_Numerator;
        int 		alter_Denominator;
        int 		alte_Echtzeit;
        const char* Tiptexte[4];
        TooltipInfo tipInfo[4];
        // Regler*		MeinRegler;

        private:
        Sequenzerinfo* GlobaleSequenzerinfo;
    };

#endif /* TEMPOANZEIGE_H */

