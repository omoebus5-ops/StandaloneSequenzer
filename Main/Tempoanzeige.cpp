// Tempoanzeige.cpp

#include <cmath>

#include "Tempoanzeige.h"
// #include "Hauptfenster.h"
// #include "../bibliothekGrafik/Farbwerte.h"
#include "../bibliothekGrafik/Fonts.h"
#include "Namen.h"
// #include "../GUI/Tips.h"
// #include "../bibliothekMIDI/Eingabe.h"

const char* Tempofenstertipps[4] =  
	{
		"The current time signature",
		"The current bar",
		"The current playback position in msec",
		"The current tempo"
	};

Tempoanzeige::Tempoanzeige(Rahmeninterface* dasInterface)
    {
		GlobaleSequenzerinfo = dasInterface->ermittle_Sequenzerinfo();

		Tempoviereck 	= new Viereck();
		Taktviereck 	= new Viereck();
		Taktartviereck 	= new Viereck();
		Echtzeitviereck = new Viereck();

		// MeinRegler = new Regler();

		this->zuruecksetzen();

		int i; for (i = 0; i < 4; i++) 
		{ 
			tipInfo[i].hwnd = 0; 
			Tiptexte[i] = Tempofenstertipps[i]; 
		};
	}
Tempoanzeige::~Tempoanzeige()
    {
	}

//- (void) On_Init { [super On_Init]; SetTimer(hWnd, 4, 50, 0); }; // init timer to a 50 ms rate
//- (void) On_Done {  KillTimer(hWnd, 4); [super On_Done]; };
// - (void) MaxSize: (WINSIZE*) s 
	// { 
		// s->w = 350;
		// s->h = 120;
	// };
void Tempoanzeige::zuruecksetzen()
	{
		altes_Tempo = -9999; 
		alter_Takt = -9999; 
		alter_Numerator = -9999;
		alter_Denominator = -9999;
		alte_Echtzeit = -9999; 
	}

void Tempoanzeige::neue_Grenzen(RECT* r0, HWND hWnd)
	{
		Display::neue_Grenzen(r0);

		if (tipInfo[0].hwnd) { NewRectForTooltip(hWnd, tipInfo[0], Taktartviereck->GetRect()); }
		else { tipInfo[0] = CreateToolTipForRect(hWnd, Taktartviereck->GetRect(), Tiptexte[0]); }
		if (tipInfo[1].hwnd) { NewRectForTooltip(hWnd, tipInfo[1], Taktviereck->GetRect()); }
		else { tipInfo[1] = CreateToolTipForRect(hWnd, Taktviereck->GetRect(), Tiptexte[1]); }
		if (tipInfo[2].hwnd) { NewRectForTooltip(hWnd, tipInfo[2], Echtzeitviereck->GetRect()); }
		else { tipInfo[2] = CreateToolTipForRect(hWnd, Echtzeitviereck->GetRect(), Tiptexte[2]); }
		if (tipInfo[3].hwnd) { NewRectForTooltip(hWnd, tipInfo[3], Tempoviereck->GetRect()); }
		else { tipInfo[3] = CreateToolTipForRect(hWnd, Tempoviereck->GetRect(), Tiptexte[3]); }
	}

void Tempoanzeige::planen_und_zeichnen()
	{
		int l = MeineZeichenflaeche->Left() + 1;
		int t = MeineZeichenflaeche->Top() + 1;
		int r = MeineZeichenflaeche->Right() - 1;
		int b = MeineZeichenflaeche->Bottom() - 1;
		int w = MeineZeichenflaeche->Width() - 1;
		int h = MeineZeichenflaeche->Height() - 1;
		if (r <= l) return;
		//assert(r > l);
		int x1 = l + w / 2;
		int y2 = t + h / 3;
		Taktartviereck->SetRect(l, t, x1, y2);
		Taktviereck->SetRect(x1, t, r, y2);
		Echtzeitviereck->SetRect(l, y2, r, y2 + y2);
		Tempoviereck->SetRect(l, y2 + y2, r, b);

		int num = GlobaleSequenzerinfo->Numerator;
		int den = GlobaleSequenzerinfo->Denominator;
		
		//[MeinDC LineColor: Linien];
		::SetTextColor(memDC, POSITIONSFARBE);
		::SetBkColor(memDC, Hintergrund->Color());
		::SelectObject(memDC, KleinerFont());
		
		Taktartviereck->reduzieren_um(1);
		Taktviereck->reduzieren_um(1);
		Echtzeitviereck->reduzieren_um(1);
		Tempoviereck->reduzieren_um(1);
		
		int seqtakt = 0; // MIDIIn_PufferIndex; 
		// GlobaleSequenzerinfo.letztes_empfangenes_Ereignis; // (int) GlobaleSequenzerinfo.PPQPosition;
		// 0; // DerPythonruf(PYTH_TEMPOANZEIGE, PYTH_TAKT, 0, 0);//ermittle_Sequenzertakt();
		// assert(seqtakt >= 0);
		if (seqtakt != alter_Takt)
		{
			alter_Takt = seqtakt;
			::FillRect(memDC, Taktviereck->GetRect(), Hintergrund->Brush());
			::FrameRect(memDC, Taktviereck->GetRect(), Linien->Brush());
			const char* c = Zahlname(seqtakt);
			::DrawTextA(memDC, c, (int) strlen(c), Taktviereck->GetRect(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
	
		::SelectObject(memDC, GrosserFont());
				
		if (num != alter_Numerator || den != alter_Denominator)
		{
			alter_Numerator = num;
			alter_Denominator = den;
			::FillRect(memDC, Taktartviereck->GetRect(), Hintergrund->Brush());
			::FrameRect(memDC, Taktartviereck->GetRect(), Linien->Brush());
			const char* c = Taktartname(num, den);
			::DrawTextA(memDC, c, (int) strlen(c), Taktartviereck->GetRect(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
		
		// int seqzeit = (int) ((float) GlobaleSequenzerinfo.Sampleposition / (float) GlobaleSequenzerinfo.Samplerate);
		// 0; // DerPythonruf(PYTH_TEMPOANZEIGE, PYTH_ECHTZEIT, 0, 0);//ermittle_aktuelle_SequenzerEchtzeit();
		// if (seqzeit != alte_Echtzeit)
		// {
			// alte_Echtzeit = seqzeit;
			::FillRect(memDC, Echtzeitviereck->GetRect(), Hintergrund->Brush());
			::FrameRect(memDC, Echtzeitviereck->GetRect(), Linien->Brush());

			SYSTEMTIME lt;

			// GetSystemTime(&st);
			GetLocalTime(&lt);

			// printf("The system time is: %02d:%02d\n", st.wHour, st.wMinute);
			// printf(" The local time is: %02d:%02d\n", lt.wHour, lt.wMinute);

			char c[120];
			snprintf(c, 120, "%d m %d s", lt.wMinute, lt.wSecond);
			::DrawTextA(memDC, c, (int) strlen(c), Echtzeitviereck->GetRect(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);

			// [MeinDC MoveTo: [Echtzeitviereck Left] + 1:  [Echtzeitviereck Top] + 1];
			// [MeinDC LineTo: [Echtzeitviereck Left] + 1:  [Echtzeitviereck Bottom] - 1];
			// [MeinDC LineTo: [Echtzeitviereck Right] - 1:  [Echtzeitviereck Bottom] - 1];
			// [MeinDC LineTo: [Echtzeitviereck Right] - 1:  [Echtzeitviereck Top] + 1];
			// [MeinDC LineTo: [Echtzeitviereck Left] + 1:  [Echtzeitviereck Top] + 1];
			// MeinDC->DrawText(Msecname(seqzeit), Echtzeitviereck->GetRect(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		// WHITE SetTextColor: MeinDC
		// GetHandle: NormalerFont SelectObject: MeinDC drop
		// 0 msecdruck
		// Echtzeitviereck [ DT_CENTER DT_VCENTER or DT_SINGLELINE or ] literal DrawText: MeinDC
		// }
		// 
		// 
		// double seqtemp = GlobaleSequenzerinfo.Tempo;
		// 0; // DerPythonruf(PYTH_TEMPOANZEIGE, PYTH_TEMPO, 0, 0);//ermittle_Sequenzertempo_als_Integer();
		// if (seqtemp != altes_Tempo)
		// {
			// altes_Tempo = (int) floor(seqtemp);
			::FillRect(memDC, Tempoviereck->GetRect(), Hintergrund->Brush());
			::FrameRect(memDC, Tempoviereck->GetRect(), Linien->Brush());

			// [MeinDC MoveTo: [Tempoviereck Left] + 1:  [Tempoviereck Top] + 1];
			// [MeinDC LineTo: [Tempoviereck Left] + 1:  [Tempoviereck Bottom] - 1];
			// [MeinDC LineTo: [Tempoviereck Right] - 1:  [Tempoviereck Bottom] - 1];
			// [MeinDC LineTo: [Tempoviereck Right] - 1:  [Tempoviereck Top] + 1];
			// [MeinDC LineTo: [Tempoviereck Left] + 1:  [Tempoviereck Top] + 1];
			// char temp[64];
			// sprintf_s(temp, "%.3f", seqtemp);
			// MeinDC->DrawText(temp, Tempoviereck->GetRect(), DT_CENTER | DT_VCENTER | DT_SINGLELINE);
			// WHITE SetTextColor: 
		// GetHandle: NormalerFont SelectObject: MeinDC drop
		// 0 <# # # [char] . hold #s #>
		// Tempoviereck [ DT_CENTER DT_VCENTER or DT_SINGLELINE or ] literal DrawText: MeinDC
		// }
		
	}
void Tempoanzeige::zeichnen(HDC dc)
	{
		//altes_Tempo = 0;
		this->planen_und_zeichnen();
	};

/*- (void) OnLeftDown
	{
		[self Maus_fangen];
		if ([Tempoviereck innerhalb: letzte_Mausposition.x: letzte_Mausposition.y])
		{
			[MeinRegler setze_Aufschaltpunkt: letzte_Mausposition.x: letzte_Mausposition.y];
			float refIn = (ermittle_Sequenzertempo_als_Integer() - 10000.0f) / 350000.0f;
			//printf("RefIn: %f \n", refIn);
			[MeinRegler setze_Referenzwert: refIn];
			[MeinRegler setze_Schrittweite: 3500];
		}
	};
- (void) OnLeftUp
	{	
		[self Maus_loslassen];
	};
- (void) OnMove
	{
		POINT p = [MeinRegler ermittle_Aufschaltpunkt];
		if ([Tempoviereck innerhalb: p.x: p.y])
		{
			//printf("%d, %d ...\n", Mausdifferenz.w, Mausdifferenz.h);
			[MeinRegler aktualisiere_Regelpunkt: Mausdifferenz.w: Mausdifferenz.h];
			float refOut = [MeinRegler ermittle_Regelwert];
			//printf("RefOut: %f \n", refOut);
			refOut = (10000.0f + (350000.0f * refOut));
			setze_Sequenzertempo_als_Integer((int) refOut);
			unsigned int b = StatSetTempo;
			MIDIIn_Puffer_beschreiben(b, ermittle_Sequenzertempo_als_Integer() / 1000.0f);
		}
	};*/
/*
:M OnMove: ( -- )
	mousex letzter_Mauspunkt @ - abs 10 - 2 max
	mousey letzter_Mauspunkt 4 + @ - dup 0< IF 2/ -1 min ELSE 2/ 1 max THEN * ( -- differenz )
	call ermittle_Seqtempo_als_Integer + call setze_Seqtempo_als_Integer drop
	zeichnen: self
;M

;Class
*/
