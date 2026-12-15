#pragma once

#include "../Daten/Daten-Library.h"

/* Namen.c */

#define MAXNAMENLAENGE 120

static WCHAR Name[MAXNAMENLAENGE];

static const WCHAR* Msecname(int e)
{
	int Sekunden = e / 1000;
	int Millisekunden = e - Sekunden * 1000;
	int Minuten = Sekunden / 60; Sekunden -= Minuten * 60;
	int Stunden = Minuten / 60; Minuten -= Stunden * 60;
	swprintf(Name, MAXNAMENLAENGE, L"%02d : %02d : %02d : %03d", Stunden, Minuten, Sekunden, Millisekunden);
	return Name;
}

static std::map<int, std::wstring> Statusnamen =
{
	{ 0x00, L"Sequence" },
	{ 0x01, L"Text" },
	{ 0x02, L"Copyright" },
	{ 0x03, L"Track Name" },
	{ 0x04, L"Instrument" },
	{ 0x05, L"Lyrics" },
	{ 0x06, L"Marker" },
	{ 0x07, L"Cue Point" },
	{ 0x20, L"Channel" },
	{ 0x21, L"Port" },
	{ 0x51, L"Tempo" },
	{ 0x58, L"Time Signature" },
	{ 0x59, L"Key Signature" },
	{ 0x80, L"Key Off" },
	{ 0x90, L"Key On" },

	{ 0xF3, L"Song Select" },
	{ 0xFA, L"Start Playback" },
	{ 0xFC, L"Stop Playback" }

	/*
Statusnamen = {}
Statusnamen[0xA0] = "Key Pressure"
Statusnamen[0xB0] = "Control"
Statusnamen[0xC0] = "Program Change"
Statusnamen[0xD0] = "Chan. Pressure"
Statusnamen[0xE0] = "Pitch Bend"
Statusnamen[0xF0] = "SysEx"
*/
};

static WCHAR Statusname[MAXNAMENLAENGE];

static std::wstring unbekannter_Status = L"unknown";

static std::wstring ermittle_Statusnamen(int num)
{
	auto it = Statusnamen.find(num);
	if (it != Statusnamen.end())
	{
		return it->second;
	}
	else
	{
		std::wstring s1 = L"Status ";
		std::wstring s2 = std::format(L"0x{:X}", num);
		return s1 + s2;
	}
}

static std::wstring ermittle_Temponamen(int i)
{
	double value = (float)i / 1000.0f;
	std::wostringstream woss;
	woss << std::fixed << std::setprecision(2) << value;
	return woss.str();
};

static std::wstring ermittle_Taktartnamen(int i)
{
	int numerator = (i >> 8) & 0xFF;
	int denominator = 1 << (i & 0xFF);
	std::wostringstream woss;
	woss << numerator << "/" << denominator;
	return woss.str();
}

static std::wstring Seqtickname = L"";

static void neuer_Seqtickname(int i)
{
	float Zaehlzeit = floor((float)i / TICKBASIS);
	Seqtickname = L"";
	if (Zaehlzeit > 0)
	{
		i = i % TICKBASIS;
		Seqtickname = std::to_wstring((int) Zaehlzeit) + L"/4 ";
	}
	float t2 = floor((float) TICKBASIS / 2);
	Zaehlzeit = floor((float) i / t2);
	if (Zaehlzeit > 0)
	{
		i = i % (int) t2;
		Seqtickname += std::to_wstring((int) Zaehlzeit) + L"/8 ";
	}
	Seqtickname += std::to_wstring((int) i) + L"t";
}

/*
const WCHAR* ermittle_Seqticknamen(int i) 
{ 
	float Zaehlzeit = floor((float) i / TICKBASIS);
	if (Zaehlzeit > 0)
	{
		i = i % TICKBASIS;
		swprintf(Seqtickname, MAXNAMENLAENGE, L"%d/4 ", (int) Zaehlzeit);
	}

	float t2 = floor((float) TICKBASIS / 2);	
	Zaehlzeit = floor((float) i / t2);	
	if (Zaehlzeit > 0)
	{
		i = i % (int) t2;
		swprintf(Seqtickname + wcslen(Seqtickname), MAXNAMENLAENGE - wcslen(Seqtickname), L"%d/8 ", (int) Zaehlzeit);
	}

	Seqtickname = function(x)
		Res = ""
		Zaehlzeit = math.floor(x / TICKBASIS)
		if (Zaehlzeit > 0)
			then
			x = math.fmod(x, TICKBASIS)
			Res = Res ..tostring(Zaehlzeit) .. "/4 "
			end
			t2 = math.floor(TICKBASIS / 2)
			Zaehlzeit = math.floor(x / t2)
			if (Zaehlzeit > 0)
				then
				x = math.fmod(x, t2)
				Res = Res ..tostring(Zaehlzeit) .. "/8 "
				end
				Res = Res ..tostring(x) .. "t"
				return Res
				end

	return Luaname(i, "Seqtickname"); 
}
*/

static const std::wstring ermittle_Kanalnamen(int i) 
{ 
	return (i < 0) || (i > 15) ? L"all" : std::to_wstring(i + 1);
}

static const std::wstring GMIDrumnamen[] =
{
	L"Acoustic BD",
	L"Bass Drum1",
	L"Side Stick",
	L"Acoustic Snare",
	L"Hand Clap",
	L"Electric Snare",
	L"Low Floor Tom",
	L"Closed Hi-Hat",
	L"High Floor Tom",
	L"Pedal Hi-Hat",
	L"Low Tom",
	L"Open Hi-Hat",
	L"Low-Mid Tom",
	L"Hi-Mid Tom",
	L"Crash Cymbal 1",
	L"High Tom",
	L"Ride Cymbal 1",
	L"Chinese Cymbal",
	L"Ride Bell",
	L"Tambourine",
	L"Splash Cymbal",
	L"Cowbell",
	L"Crash Cymbal 2",
	L"Vibraslap",
	L"Ride Cymbal 2",
	L"Hi Bongo",
	L"Low Bongo",
	L"Mute Hi Conga",
	L"Open Hi Conga",
	L"Low Conga",
	L"High Timbale",
	L"Low Timbale",
	L"High Agogo",
	L"Low Agogo",
	L"Cabasa",
	L"Maracas",
	L"Short Whistle",
	L"Long Whistle",
	L"Short Guiro",
	L"Long Guiro",
	L"Claves",
	L"Hi Wood Block",
	L"Low Wood Block",
	L"Mute Cuica",
	L"Open Cuica",
	L"Mute Triangle",
	L"Open Triangle",
	L"Shaker"
};

static const std::wstring Tonnamen[] = { L"c", L"c#", L"d", L"d#", L"e", L"f", L"f#", L"g", L"g#", L"a", L"a#", L"b" };

static std::wstring ermittle_Tonnamen(int i, bool isDrum)
{
	if (isDrum)
	{
		// Handle drum note names
		if ((i < 35) || (i > 82))
		{
			return L"unknown";
		}
		else
		{
			return GMIDrumnamen[i - 34];
		}
	}
	else
	{
		// Handle regular note names
		int q = (int) floor(i / 12);
		int m = i - q * 12;
		return Tonnamen[1 + m] + std::to_wstring(q);
	}
	return L"unknown";
}

static const std::wstring ermittle_Zahlnamen(int i) 
{ 
	return std::to_wstring(i); 
}


/*

#include <windows.h>
#include <assert.h>

#include "Namen.h"
#include "Werte.h"



const char* Luaname(int i, const char* func);
const char* Luaname(int i, const char* func)
{
	if (!(LUANamen_wurden_initialisiert)) initialisiere_Namen();
	lua_getfield(L, LUA_GLOBALSINDEX, func);
	lua_pushinteger(L, i);
	lua_call(L, 1, 1);
	const char* c = lua_tostring(L, 1);
	if (c)
	{
		strncpy(Name, c, MAXNAMENLAENGE);
		lua_pop(L, 1);  / remove pointer ! /
		return Name;
	}
	else
	{
		lua_pop(L, 1);  / remove pointer ! /
		return "???";
	}
};

const char* Portname(int i) { return Luaname(i, "Portname"); };
const char* PortnameKurz(int i) { return Luaname(i, "PortnameKurz"); };
const char* Statusname(int i) { return Luaname(i, "Statusname"); };
const char* Raummassname(int i) { return Luaname(i, "Raummassname"); };

char Trommelkanalmodus = 1;
char ermittle_Trommelkanalmodus() { return Trommelkanalmodus; };

const char* Tonname(int i, int Port, int Kanal)
{
};

const char* Tonname_ohne_Port_und_Kanal(int i)
{
	return Tonname(i, 0, 0);
};

const char* Grundtonname(int i) { return Luaname(i, "Grundtonname"); };

const char* Numeratorname(int i) { return Zahlname(i + 1); };
const char* Denominatorname(int i) { return Zahlname(1 << (i + 1)); };
const char* Tonartname_nach_Code(int i)
{
	//printf("Tonartcode = %x\n", i);
	return Luaname(i, "Tonartname_nach_Code");
};
const char* Tonartname_nach_Index(int i)
{
	return Luaname(TonartIndexZuCode(i), "Tonartname_nach_Code");
};

const char* ControllernameLang(int i) { return Luaname(i, "ControllernameLang"); };
const char* ControllernameKurz(int i) { return Luaname(i, "ControllernameKurz"); };
const char* Programmname(int i) { return Luaname(i, "Programmname"); };
const char* Pitchbendname(int i)
{
	sprintf(Name, "%3.4f", (float)i / 10000.0f);
	return Name;
};
const char* Mausmodusname(int i) { return Luaname(i, "Mausmodusname"); };
const char* Snapname(int i) { return Luaname(i, "Snapname"); };
const char* Zeicheneventname(int i) { return Luaname(i, "Zeicheneventname"); };
const char* Notenzeicheneventname(int i) { return Luaname(i, "Notenzeicheneventname"); };
const char* Laengungsmodusname(int i) { return Luaname(i, "Laengungsmodusname"); };
const char* Taktartname(int n, int d) { sprintf(Name, "%d/%d", n, d); return Name; };
const char* Filterbedingungsname(int i) { return Luaname(i, "Filterbedingungsname"); };
const char* Transformschlagname(int i) { return Luaname(i, "Transformschlagname"); };
const char* Transformtickname(int i) { return Luaname(i, "Transformtickname"); };
const char* Filterstatusname(int i) { return Luaname(i, "Filterstatusname"); };
const char* Filterkanalname(int i) { return Luaname(i, "Filterkanalname"); };
const char* Stimmungsname(int i) { return Luaname(i, "Stimmungsname"); };
const char* Modusname(int i) { return Luaname(i, "Modusname"); };
const char* Modmatrixname(int i) { return Luaname(i, "Modmatrixname"); };
const char* Voicemodename(int i) { return Luaname(i, "Voicemodename"); };
const char* LFOTypname(int i) { return Luaname(i, "LFOTypname"); };
const char* Quantvalname(int i) { return Luaname(i, "Quantvalname"); };

typedef const char* (CALLBACK* Aufzaehlcallback) (int);
Aufzaehlcallback Audioinstrumentbefehl;
int DLLIMPORT setze_Audioinstrumentaufzaehlbefehl(Aufzaehlcallback c) { Audioinstrumentbefehl = c; return -1; };

const char* Audioinstrumentname(int i) { assert(Audioinstrumentbefehl); return Audioinstrumentbefehl(i); };
// const char* Audiosamplename(int i) { return Audiosamples_direkt_aufzaehlen(i); };

const char* Oktavenname(int i) { return Luaname(i, "Oktavenname"); };
const char* Suboktavenname(int i) { return Luaname(i, "Suboktavenname"); };
const char* Pfeifenbasisname(int i) { return Luaname(i, "Pfeifenbasisname"); };
const char* Richtungsname(int i) { return Luaname(i, "Richtungsname"); };
const char* Systemname(int i) { return Luaname(i, "Systemname"); };
const char* Vorzeichenname(int i) { return Luaname(i, "Vorzeichenname"); };
const char* Halbtonmodusname(int i) { return Luaname(i, "Halbtonmodusname"); };
const char* Teilungsmodusname(int i) { return Luaname(i, "Teilungsmodusname"); };
const char* FFTGroessenname(int i) { return Luaname(i, "FFTGroessenname"); };
const char* Hopfaktorname(int i) { return Luaname(i, "Hopfaktorname"); };
const char* Fenstertypname(int i) { return Luaname(i, "Fenstertypname"); };
const char* Audiorendermethodenname(int i) { return i == 0 ? "Variable Speed" : "Grainy Stretch"; };

void setze_Controllermodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "Tonfilter_Controllermodus");
}

void setze_GMIModus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "Wertfilter_GMIModus");
}

const char* Tonfiltername(int i) { return Luaname(i, "Tonfiltername"); };
const char* Wertfiltername(int i) { return Luaname(i, "Wertfiltername"); };
const char* Leerraum(int i) { return " "; };
const char* Transformopname(int i) { return Luaname(i, "Transformopname"); };

void setze_Schlagaktion_Floatmodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "SchlagAktion_Floatmodus");
}
const char* Schlagaktionname(int i) { return Luaname(i, "Schlagaktionname"); };

void setze_Tickaktion_Floatmodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "TickAktion_Floatmodus");
}
const char* Tickaktionname(int i) { return Luaname(i, "Tickaktionname"); };

void setze_Laengenaktion_Floatmodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "LaengenAktion_Floatmodus");
}
const char* Laengenaktionname(int i) { return Luaname(i, "Laengenaktionname"); };

void setze_Tonaktion_Tonmodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "TonAktion_Tonmodus");
}
void setze_Tonaktion_Controllermodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "TonAktion_Controllermodus");
}
void setze_Tonaktion_Floatmodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "TonAktion_Floatmodus");
}
const char* Tonaktionname(int i) { return Luaname(i, "Tonaktionname"); };

void setze_Wertaktion_GMIModus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "WertAktion_GMIModus");
}
void setze_Wertaktion_Floatmodus(char b)
{
	lua_pushboolean(L, b);
	lua_setfield(L, LUA_GLOBALSINDEX, "WertAktion_Floatmodus");
}
const char* Wertaktionname(int i) { return Luaname(i, "Wertaktionname"); };

extern int Taste_zu_Tonklassennummer(int, int);
const char* Tonklassenname(int i, int j)
{
	int tknummer = Taste_zu_Tonklassennummer(i, j);
	const char* c = Luaname(tknummer, "Tonklassenname");
	int Oktave = i / 12;
	sprintf(Name, "%s%d", c, Oktave);
	return Name;
};

const char* Buchstabenname(int i)
{
	if (i < 0) i = 0;
	if (i > 25) i = 25;
	sprintf(Name, "%c", 'A' + i);
	return Name;
};

const char* Superparamname(int i)
{
	if (i < 0) i = 0;
	if (i > 2) i = 2;
	sprintf(Name, "%c", 'x' + i);
	return Name;
};

-- Farben.lua

print("Lua - Isch jebb die Namen wech")

Portnamen =
	{
		"Port A", "Port  B", "Port  C", "Port D", "Live I", "Live II", "Live III", "Live IV"
	}

Portname = function(x) return Portnamen[x + 1] end

PortnamenKurz =
	{
		"A", "B", "C", "D", "I"
	}

PortnameKurz = function(x) return PortnamenKurz[x + 1] end


Statusname = function(x) return Statusnamen[x] end

Raummassname = function(x) return tostring((x + 1)  * 5) .. "m" end

Tonklassennamen =
{
	"Abb", "Ab", "A", "A#", "A##",
	"Bbb", "Bb", "B", "B#", "B##",
	"Cbb", "Cb", "C", "C#", "C##",
	"Dbb", "Db", "D", "D#", "D##",
	"Ebb", "Eb", "E", "E#", "E##",
	"Fbb", "Fb", "F", "F#", "F##",
	"Gbb", "Gb", "G", "G#", "G##",
	"A--", "A-", "A+", "A++",
	"A#--",
	"Bb--", "Bb-", "Bb+", "Bb++",
	"B--", "B-", "B+", "B++",
	"Cb++",
	"C--", "C-", "C+",
	"C#--", "C#-", "C#+", "C#++",
	"Db--", "Db-", "Db+", "Db++",
	"D--", "D-", "D+", "D++",
	"D#--", "D#-", "D#+",
	"Eb--", "Eb-", "Eb+", "Eb++",
	"E--", "E-", "E+", "E++",
	"E#-",
	"Fb++", "F--", "F-", "F+", "F++",
	"F#--", "F#-", "F#+", "F#++",
	"Gb--", "Gb-", "Gb++",
	"G--", "G-", "G+", "G++",
	"G#--", "G#-", "G#+", "G#++",
	"Ab--", "Ab-", "Ab+", "Ab++"
}
Tonklassenname = function(x) return Tonklassennamen[x + 1] end

Tonartnamen = {}
Tonartnamen[0x0000] = "C Major"
Tonartnamen[0x0100] = "G Major"
Tonartnamen[0x0200] = "D Major"
Tonartnamen[0x0300] = "A Major"
Tonartnamen[0x0400] = "E Major"
Tonartnamen[0x0500] = "B Major"
Tonartnamen[0x0600] = "F# Major"
Tonartnamen[0x0700] = "C# Major"
Tonartnamen[0xFF00] = "F Major"
Tonartnamen[0xFE00] = "Bb Major"
Tonartnamen[0xFD00] = "Eb Major"
Tonartnamen[0xFC00] = "Ab Major"
Tonartnamen[0xFB00] = "Db Major"
Tonartnamen[0xFA00] = "Gb Major"
Tonartnamen[0xF900] = "Cb Major"
Tonartnamen[0x0001] = "A Minor"
Tonartnamen[0x0101] = "E Minor"
Tonartnamen[0x0201] = "B Minor"
Tonartnamen[0x0301] = "F# Minor"
Tonartnamen[0x0401] = "C# Minor"
Tonartnamen[0x0501] = "G# Minor"
Tonartnamen[0x0601] = "D# Minor"
Tonartnamen[0x0701] = "A# Minor"
Tonartnamen[0xFF01] = "D Minor"
Tonartnamen[0xFE01] = "G Minor"
Tonartnamen[0xFD01] = "C Minor"
Tonartnamen[0xFC01] = "F Minor"
Tonartnamen[0xFB01] = "Bb Minor"
Tonartnamen[0xFA01] = "Eb Minor"
Tonartnamen[0xF901] = "Ab Minor"

Tonartname_nach_Code = function(x) return Tonartnamen[x] end

ControllernamenLang = {
	"Bank select MSB",
	"Modulation" 					,
	"Breath Controller",
	"Undefined (4)" 					,
	"Foot Controller",
	"Portamento Time",
	"Data Byte",
	"Main Volume",
	"Balance",
	"Undefined (10)",
	"Panorama",
	"Expression",
	"Effect Control 1",
	"Effect Control 2",
	"Undefined (14)",
	"Undefined (15)",
	"General Purpose Controllers 1",
	"General Purpose Controllers 2",
	"General Purpose Controllers 3",
	"General Purpose Controllers 4",
	"Undefined (20)",
	"Undefined (21)",
	"Undefined (22)",
	"Undefined (23)",
	"Undefined (24)",
	"Undefined (25)",
	"Undefined (26)",
	"Undefined (27)",
	"Undefined (28)",
	"Undefined (29)",
	"Undefined (30)",
	"Undefined (31)",
	"Bank select LSB",
	"Modulation LSB",
	"Breath Controller LSB",
	"Undefined (35)",
	"Foot Controller LSB",
	"Portamento Time",
	"Undefined (38)",
	"Main Volume LSB",
	"Balance LSB"	,
	"Undefined (41)",
	"Panorama LSB"	,
	"Expression LSB",
	"Undefined (44)",
	"Undefined (45)",
	"Undefined (46)",
	"Undefined (47)",
	"General Purpose Controllers 1 LSB",
	"General Purpose Controllers 2 LSB",
	"General Purpose Controllers 3 LSB",
	"General Purpose Controllers 4 LSB",
	"Undefined (52)",
	"Undefined (53)",
	"Undefined (54)",
	"Undefined (55)",
	"Undefined (56)",
	"Undefined (57)",
	"Undefined (58)",
	"Undefined (59)",
	"Undefined (60)",
	"Undefined (61)",
	"Undefined (62)",
	"Undefined (63)",
	"Hold 1"		,
	"Portamento"	,
	"Sostenuto"		,
	"Soft Pedal"	,
	"Legato Footswitch",
	"Hold 2",
	"Sound Controller 1 (Sound Variation)",
	"Sound Controller 2 (Harmonic Content)",
	"Sound Controller 3 (Release Time)",
	"Sound Controller 4 (Attack Time)",
	"Sound Controller 5 (Brightness)",
	"Sound Controller 6",
	"Sound Controller 7",
	"Sound Controller 8",
	"Sound Controller 9",
	"Sound Controller 10",
	"General Purpose Button 1",
	"General Purpose Button 2",
	"General Purpose Button 3",
	"General Purpose Button 4",
	"Portamento Control",
	"Undefined (85)",
	"Undefined (86)",
	"Undefined (87)",
	"Undefined (88)",
	"Undefined (89)",
	"Undefined (90)",
	"Effects 1 Depth",
	"Effects 2 Depth",
	"Effects 3 Depth",
	"Effects 4 Depth",
	"Effects 5 Depth",
	"Data Increment RPN/NRPN",
	"Data Decrement RPN/NRPN",
	"NRPN LSB",
	"NRPN MSB",
	"RPN LSB",
	"RPN MSB",
	"Undefined (102)",
	"Undefined (103)",
	"Undefined (104)",
	"Undefined (105)",
	"Undefined (106)",
	"Undefined (107)",
	"Undefined (108)",
	"Undefined (109)",
	"Undefined (110)",
	"Undefined (111)",
	"Undefined (112)",
	"Undefined (113)",
	"Undefined (114)",
	"Undefined (115)",
	"Undefined (116)",
	"Undefined (117)",
	"Undefined (118)",
	"Undefined (119)",
	"All Sounds Off",
	"Controller Reset",
	"Local Control On/Off",
	"All Notes Off",
	"Omni Off",
	"Omni On",
	"Mono On / Poly Off",
	"Poly on / Mono Off"
}

ControllernameLang = function(x) return ControllernamenLang[x + 1] end

ControllernamenKurz = {
	"Bank select MSB",
	"Modulation" 					,
	"Breath Controller",
	"Undefined (4)" 					,
	"Foot Controller",
	"Portamento Time",
	"Data Byte",
	"Main Volume",
	"Balance",
	"Undefined (10)",
	"Panorama",
	"Expression",
	"Effect Control 1",
	"Effect Control 2",
	"Undefined (14)",
	"Undefined (15)",
	"GPC 1",
	"GPC 2",
	"GPC 3",
	"GPC 4",
	"Undefined (20)",
	"Undefined (21)",
	"Undefined (22)",
	"Undefined (23)",
	"Undefined (24)",
	"Undefined (25)",
	"Undefined (26)",
	"Undefined (27)",
	"Undefined (28)",
	"Undefined (29)",
	"Undefined (30)",
	"Undefined (31)",
	"Bank select LSB",
	"Modulation LSB",
	"Breath Controller LSB",
	"Undefined (35)",
	"Foot Controller LSB",
	"Portamento Time",
	"Undefined (38)",
	"Main Volume LSB",
	"Balance LSB"	,
	"Undefined (41)",
	"Panorama LSB"	,
	"Expression LSB",
	"Undefined (44)",
	"Undefined (45)",
	"Undefined (46)",
	"Undefined (47)",
	"GPC 1 LSB",
	"GPC 2 LSB",
	"GPC 3 LSB",
	"GPC 4 LSB",
	"Undefined (52)",
	"Undefined (53)",
	"Undefined (54)",
	"Undefined (55)",
	"Undefined (56)",
	"Undefined (57)",
	"Undefined (58)",
	"Undefined (59)",
	"Undefined (60)",
	"Undefined (61)",
	"Undefined (62)",
	"Undefined (63)",
	"Hold 1"		,
	"Portamento"	,
	"Sostenuto"		,
	"Soft Pedal"	,
	"Legato Footswitch",
	"Hold 2",
	"Sound Controller 1",
	"Sound Controller 2",
	"Sound Controller 3",
	"Sound Controller 4",
	"Sound Controller 5",
	"Sound Controller 6",
	"Sound Controller 7",
	"Sound Controller 8",
	"Sound Controller 9",
	"Sound Controller 10",
	"GPB 1",
	"GPB 2",
	"GPB 3",
	"GPB 4",
	"Portamento",
	"Undefined (85)",
	"Undefined (86)",
	"Undefined (87)",
	"Undefined (88)",
	"Undefined (89)",
	"Undefined (90)",
	"Effects 1 Depth",
	"Effects 2 Depth",
	"Effects 3 Depth",
	"Effects 4 Depth",
	"Effects 5 Depth",
	"Data Increment RPN/NRPN",
	"Data Decrement RPN/NRPN",
	"NRPN LSB",
	"NRPN MSB",
	"RPN LSB",
	"RPN MSB",
	"Undefined (102)",
	"Undefined (103)",
	"Undefined (104)",
	"Undefined (105)",
	"Undefined (106)",
	"Undefined (107)",
	"Undefined (108)",
	"Undefined (109)",
	"Undefined (110)",
	"Undefined (111)",
	"Undefined (112)",
	"Undefined (113)",
	"Undefined (114)",
	"Undefined (115)",
	"Undefined (116)",
	"Undefined (117)",
	"Undefined (118)",
	"Undefined (119)",
	"All Sounds Off",
	"Controller Reset",
	"Local Control On/Off",
	"All Notes Off",
	"Omni Off",
	"Omni On",
	"Mono On / Poly Off",
	"Poly on / Mono Off"
}

ControllernameKurz = function(x) return ControllernamenKurz[x + 1] end

Programmnamen = {
	"Acoustic Grand Piano",
	"Bright Piano",
	"Electric Grand",
	"Honky-Tonk",
	"Electric Piano 1",
	"Electric Piano 2", -- (5)
	"Harpsichord",
	"Clavinet",
	"Celesta",
	"Glockenspiel",
	"Music Box", -- (10)
	"Vibraphone",
	"Marimba",
	"Xylophone",
	"Tubular Bells",
	"Dulcimer", -- (15)
	"Drawbar Organ",
	"Percussive Organ",
	"Rock Organ",
	"Church Organ",
	"Reed Organ", -- (20)
	"Accordion",
	"Harmonica",
	"Tango Accordion",
	"Acoustic Guitar (nylon)",
	"Acoustic Guitar (steel)", -- (25)
	"Electric Guitar (jazz)",
	"Electric Guitar (clean)",
	"Electric Guitar (muted)",
	"Overdriven Guitar",
	"Distortion Guitar", -- (30)
	"Guitar Harmonics",
	"Acoustic Bass",
	"Fingered Bass",
	"Picked Bass",
	"Fretless Bass", -- (35)
	"Slap Bass 1",
	"Slap Bass 2",
	"Synth Bass 1",
	"Synth Bass 2",
	"Violin", -- (40)
	"Viola",
	"Cello",
	"Contrabass",
	"Tremolo Strings",
	"Pizzicato",
	"Harp",
	"Timpani",
	"Strings",
	"Slow Strings",
	"Synth Strings 1", -- (50)
	"Synth Strings 2",
	"Choir Aahs",
	"Voice Oohs",
	"Synth Voice",
	"Orchestra Hit", -- (55)
	"Trumpet",
	"Trombone",
	"Tuba",
	"Muted Trumpet",
	"French Horn", -- (60)
	"Brass",
	"Synth Brass 1",
	"Synth Brass 2",
	"Soprano Sax",
	"Alto Sax", -- (65)
	"Tenor Sax",
	"Baritone Sax",
	"Oboe",
	"English Horn",
	"Bassoon", -- (70)
	"Clarinet",
	"Piccolo",
	"Flute",
	"Recorder",
	"Pan Flute", -- (75)
	"Blown Bottle",
	"Shakuhachi",
	"Whistle",
	"Ocarina",
	"Square Wave Lead", -- (80)
	"Saw Wave Lead",
	"Calliope Lead",
	"Chiffer Lead",
	"Charang Lead",
	"Voice Lead",
	"5ths Lead",
	"Bass + Lead",
	"Fantasia Pad",
	"Warm Pad",
	"Polysynth Pad",
	"Choir Pad",
	"Bowed Pad",
	"Metal Pad",
	"Halo Pad",
	"Sweep Pad",
	"FX Rain",
	"FX Soundtrack",
	"FX Crystal",
	"FX Atmosphere",
	"FX Brightness",
	"FX Goblin",
	"FX Echoes",
	"FX Sci-Fi",
	"Sitar",
	"Banjo",
	"Shamisen",
	"Koto",
	"Kalimba",
	"Bagpipe",
	"Fiddle",
	"Shenai",
	"Tinkle Bell",
	"Agogo Bells",
	"Steel Drums",
	"Woodblock",
	"Taiko Drum",
	"Melodic Tom",
	"Synth Drum",
	"Reverse Cymbal",
	"Guitar Fret Noise",
	"Breath Noise",
	"Sea Shore",
	"Bird Tweet",
	"Telephone Ring",
	"Helicopter",
	"Applause",
	"Gun Shot"
}

Programmname = function(x) return Programmnamen[x + 1] end

Mausmodinamen = {}
Mausmodinamen[0x90D0] =	"Mouse Mode: Select"
Mausmodinamen[0x90D1] =	"Mouse Mode: Duplicate"
Mausmodinamen[0x90D2] =	"Mouse Mode: Shift"
Mausmodinamen[0x90D3] =	"Mouse Mode: Split"
Mausmodinamen[0x90D4] =	"Mouse Mode: Merge"
Mausmodinamen[0x90D5] =	"Mouse Mode: Size"
Mausmodinamen[0x90D6] =	"Mouse Mode: Draw"
Mausmodinamen[0x90D7] =	"Mouse Mode: Erase"
Mausmodinamen[0x90D8] =	"Mouse Mode: Repeat"

Mausmodusname = function(x) return Mausmodinamen[x] end

Teilungsmodusnamen = {}
Teilungsmodusnamen[0x9288] = "Division : 1/2"
Teilungsmodusnamen[0x9289] = "Division : 1/3"
Teilungsmodusnamen[0x928A] = "Division : 1/5"
Teilungsmodusnamen[0x928B] = "Division : 1/7"

Teilungsmodusname = function(x) return Teilungsmodusnamen[x] end

Halbtonmodusnamen = {}
Halbtonmodusnamen[0x9284] = "Accidentals : Key"
Halbtonmodusnamen[0x9285] = "Accidentals : None"
Halbtonmodusnamen[0x9286] = "Accidentals : Flat"
Halbtonmodusnamen[0x9287] = "Accidentals : Sharp"

Halbtonmodusname = function(x) return Halbtonmodusnamen[x] end

Snapnamen =  {}
Snapnamen[0x90F7] =	"off"
Snapnamen[0x90F0] =	"1 / 1"
Snapnamen[0x90F1] =	"1 / 2"
Snapnamen[0x90F8] =	"1 / 2T"
Snapnamen[0x90FE] =	"3 / 4"
Snapnamen[0x90F2] =	"1 / 4"
Snapnamen[0x90F9] =	"1 / 4T"
Snapnamen[0x90FF] =	"3 / 8"
Snapnamen[0x90F3] =	"1 / 8"
Snapnamen[0x90FA] =	"1 / 8T"
Snapnamen[0x9100] =	"3 / 16"
Snapnamen[0x90F4] =	"1 / 16"
Snapnamen[0x90FB] =	"1 / 16T"
Snapnamen[0x9101] =	"3 / 32"
Snapnamen[0x90F5] =	"1 / 32"
Snapnamen[0x90FC] =	"1 / 32T"
Snapnamen[0x9102] =	"3 / 64"

Quantvalids =  {
	0x90F0,
	0x90F1,
	0x90F8,
	0x90FE,
	0x90F2,
	0x90F9,
	0x90FF,
	0x90F3,
	0x90FA,
	0x9100,
	0x90F4,
	0x90FB,
	0x9101,
	0x90F5,
	0x90FC,
	0x9102
}

Snapname = function(x) return Snapnamen[x] end

Quantvalname = function(x) return Snapnamen[Quantvalids[x + 1]] end

Zeicheneventnamen = {}
Zeicheneventnamen[0x07] = "Event : Volume"
Zeicheneventnamen[0x08] = "Event : Balance"
Zeicheneventnamen[0x0A] = "Event : Panorama"
Zeicheneventnamen[0x0B] = "Event : Expression"
Zeicheneventnamen[0x02] = "Event : Breath"
Zeicheneventnamen[0x04] = "Event : Foot"
Zeicheneventnamen[0x10] = "Event : GPC 1"
Zeicheneventnamen[0x11] = "Event : GPC 2"
Zeicheneventnamen[0x12] = "Event : GPC 3"
Zeicheneventnamen[0x13] = "Event : GPC 4"
Zeicheneventnamen[0x14] = "Event : GPC 5"
Zeicheneventnamen[0x15] = "Event : GPC 6"
Zeicheneventnamen[0x46] = "Event : Sound 1"
Zeicheneventnamen[0x47] = "Event : Sound 2"
Zeicheneventnamen[0x48] = "Event : Sound 3"
Zeicheneventnamen[0x49] = "Event : Sound 4"
Zeicheneventnamen[0x4A] = "Event : Sound 5"

Zeicheneventname = function(x) return Zeicheneventnamen[x] end

Notenzeicheneventnamen = {
	"Event : Note",
	"Event : Lyrics",
	"Event : Pedal Marker (Down)",
	"Event : Pedal Marker (Up)"
}

Notenzeicheneventname = function(x) return Notenzeicheneventnamen[x + 1] end

Laengungsmodusnamen = {
	"Borders",
	"Repeat"
}

Laengungsmodusname = function(x) return Laengungsmodusnamen[x + 1] end

Grundtonnamen = { "A", "A#", "Bb", "B", "Cb", "C", "C#", "Db", "D", "D#", "Eb", "E", "F", "F#", "Gb", "G", "G#", "Ab" }

Grundtonname = function(x) if x >= 0 then return Grundtonnamen[x + 1] else return " " end end

Stimmungsnamen = {
	"12-tone Equal Temperament",
	"Werckmeister's Temperament No. 3",
	"Werckmeister's Temperament No. 4",
	"Werckmeister's Temperament No. 5",
	"Werckmeister's Temperament No. 6",
	"Kirnberger's Temperament",
	-- "Chinese Mouth Organ Tuning",
	-- "Chinese Oboe Tuning",
	-- "Chinese Dulcimer Tuning",
	-- "Chinese Gong Chime Tuning",
	-- "Chinese Lute Tuning",
	-- "Chinese Tamboura Tuning",
	-- "Tibetan Buddhist Gyaling Tuning",
	"Pelog on Bem I",
	-- "Gamelan Saih Pitu",
	-- "Bamboo Gambang from Batu Lulan",
	-- "Gamelan Kyahi Munggang",
	-- "Gamelan Kantjilbelik",
	-- "Surupan Ajeng",
	-- "Surupan Degung",
	-- "Surupan Madenda",
	-- "Surupan Melog",
	-- "Surupan Miring",
	"Rossi's Meantone",
	"7-Tone Equal Temperament",
	"Zarlino's Meantone",
	"9-Tone Equal Temperament",
	"Silbermann Organ Tuning",
	"10-Tone Equal Temperament from C",
	"22-Tone Equal Temperament from A",
	"22-Tone Equal Temperament from C",
	"40-Tone Equal Temperament from A",
	"40-Tone Equal Temperament from C",
	"53-tone Equal Temperament from A",
	"53-tone Equal Temperament from C",
	"Kepler's Monochord",
	"Agricola's Monochord",
	"Terry Riley's 'Harp of New Albion' Scale",
	"35-tone Pythagoreaen",
	"Harry Partch's Pure Scale",
	"Danielou's Harmonic Division of the Octave",
	"Arabic Tuning (with Quartertones)",
	-- "Pythagorean Diatonic",
	"Ptolemy's Tuning",
	-- "Archytas' Diatonic",
	-- "Archytas' Chromatic",
	-- "Archytas' Enharmonic",
	"Arabic Pythagorean"
};

Stimmungsname = function(x) if x >= 0 then return Stimmungsnamen[x + 1] else return " " end end

Modusnamen = {
	-- Dodekatonik
	"Ascending Chromatic",
	"Descending Chromatic",
	-- "Hemitonic Pentatonic 1 (Rag Revati)",
	-- "Hemitonic Pentatonic 9 (Rag Vaijayanti)",
	-- "Hemitonic Pentatonic 13 (Hira-joshi)",
	-- "Hemitonic Pentatonic 15 (Rag Bhinn Shadja)",
	-- "Messiaen 4",
	-- "Messiaen 6",
	-- "Maqam Saba",
	-- "Ancient Enharmonic Mode",
	-- "Slendro II",
	-- "Manyura",
	-- "Safi al-Din's Maqam Husaini",
	-- "Safi al-Din's Maqam Iraq",
	"Rag Pilu",

	-- Dekatonik
	"Makam Buselik",
	"Messiaen's 7th mode",
	"Rag Sindhi Bhairavi",

	-- Nonatonik
	"Makam Buzurk",
	"Rag Nat",
	"Full Minor",
	"Makam Hisar",
	"Makam Arazbar",
	"Makam Kucek",
	"Rag Sindh Kafi",
	"Sadharanikrta Uttaramandra",
	"Sadharanikrta Suddhashadja",
	"Makam Hicazkar",
	"Makam Suzidil",
	"Messiaen's 3rd mode",
	"Sadharanikrta Rajani",
	"Sadharanikrta Uttarayata",
	"Rag Bhairavi",
	"Makam Kurdi",
	"Makam Suzinak",

	-- Oktatonik
	"Makam Rast",
	"Makam Zirgule",
	"Messiaen's 6th mode",
	"Makam Nikriz",
	"Rag Bahar",
	"Makam Nisabur",
	"Makam Saba Zemzeme",
	"Makam Huzzam",
	"Makam Sedaraban",
	"Makam Hicaz",
	"Makam Iraq",
	"Makam Vechi Arazbar",
	"Diminished octatonic, Messiaen's 2nd mode",
	"Messiaen's 4th mode",

	-- Heptatonik
	"Mela Rasikapriya",
	"Mela Kosalam",
	"Hungarian Major, Mela Nasikabhushani",
	"Mela Dhatuvardhani",
	"Mela Jyotihsvarupini",
	"Mela Sucaritra",
	"Chromatic Phrygian",
	"Chromatic Dorian Inverse, Mela Calanata",
	"Mela Sulini",
	"Mela Vagadhishwari",
	"Mela Gangeyabhushani",
	"Mela Ragavardhini",
	"Mela Yagapriya",
	"Jazz minor 3rd mode (Lydian augmented)",
	"Mela Citrambari",
	-- Kalyan That
	"Murcchana Abhirudgata",
	"Rag Yaman",
	"Ancient Hypolydian, Medieval Lydian, Mela Mecakalyani",
	"Rag Bihag",
	"Jazz minor 4th mode (Lydian dominant), Mela Vacaspati",
	"Mela Latangi",
	"Lydian Minor, Mela Rishabhapriya",
	"Mela Kantamani",
	"Augmented major 13th chord",
	"Augmented 13th chord",
	"Mela Naganandini",
	-- Bilawal That
	"Major, Major 13th chord, Ancient Lydian, Medieval Ionian, Mela Sankarabharanam",
	"Murcchana Rajani",
	"Rag Gopi Kambhoji",
	"Murcchana Margavi",
	"Rag Bilaval",
	"Maqam Jiharkah",
	"Maqam Rast",
	-- Khammaj That
	"Dominant 13th chord, Ancient Ionian, Medieval Mixolydian, Mela Harikambhoji",
	"Makam Sazkar, Rag Surat Malhar",
	"Makam Urmawi",
	"Safi al-Din's Maqam Rast",
	"Murcchana Asvakranta",
	"Safi al-Din's Maqam Zangulah",
	"Harmonic Major, Mela Sarasangi",
	"Jazz minor 5th mode (Mixolydian flat 6), Mela Carukesi",
	"Makam Nisaburek",
	"Safi al-Din's Maqam Rahawi",
	"Mela Mararanjani",
	"Major Locrian",
	"Mela Nitimati",
	"Lydian Diminished, Mela Dharmavati",
	"Mela Hemavati",
	"Maqam Nawa Athar",
	"Hungarian minor, Mela Simhendramadhyamam",
	"Makam Rengidil",
	"Minor Gipsy, Mela Shanmukhapriya",
	"Mela Syamalangi",
	"Mela Varunapriya",
	"Ascending melodic minor, Jazz minor 1st mode, Minor-major 13th chord, Mela Gaurimanohari",
	-- Kaphi That
	"Rag Nayaki Kanhra",
	"Rag Kafi",
	"Minor 13th chord, Ancient Phrygian, Medieval Dorian, Mela Kharaharapriya",
	"Safi al-Din's Maqam Higazi",
	"Murcchana Uttaramandra",
	"Murcchana Suddhamadhya",
	"Harmonic minor, Mela Kirvani",
	"Makam Sehnaz Buselik",
	-- Asavari That
	"Rag Darbari Kanhra",
	"Rag Desi",
	"Natural minor, Ancient Aeolian, Mela Natabhairavi",
	"Makam Ussak",
	"Makam Huseyniasiran",
	"Maqam Bayati",
	"Murcchana Suddhashadja",
	"Makam Necid Huseyni",
	"Mela Jhankaradhvani",
	"Half-diminished 13th chord",
	"Jazz minor 6th mode (Minor Locrian, 'Half-dimished' scale)",
	"Makam Saba",
	"Mela Visvambari",
	"Rag Anand Bhairav",
	"Mela Gamanasrama",
	"Petrushka Scale, Mela Ramapriya",
	-- Shri That
	"Rag Dipak",
	"Mela Namanarayani",
	"Mela Dhavalambari",
	"Mela Hatakambari",
	"Mela Suryakantam",
	"Harmonic minor inverse, Mela Cakravaka",
	"Sundanese Mode Pelog Saptanada",
	-- Bhairava That
	"Rag Ramkali",
	"Rag Bhairav",
	"Rag Prabhat",
	"Rag Shiv Bhairav",
	"Rag Kaligada",
	"Major Gypsy, Mela Mayamalavagaula",
	"Harmonic major inverse, Phrygian dominant, Mela Vakulabharanam",
	"Mela Gayakapriya",
	"Mela Divyamani",
	"Mela Suvarnangi",
	"Mela Shadvidhamargini",
	"Rag Multani",
	"Chromatic Lydian inverse, Mela Subhapantuvarali",
	"Murcchana Matsarikrta",
	"Mela Bhavapriya",
	"Mela Gavambhodhi",
	"Mela Rupavati",
	"Neapolitan major, Mela Kokilapriya",
	"Jazz Minor 2nd mode (Dorian flat 2), Mela Natakapriya",
	"Neapolitan minor, Mela Dhenuka",
	-- Bhairavi That
	"Ancient Dorian, Medieval Phrygian, Mela Hanumatodi",
	"Makam Ferahnuma",
	"Rag Asavari",
	"Mela Senavati",
	"Makam Arak",
	"Murcchana Uttarayata",
	"Ancient Mixolydian, Medieval Locrian",
	"Jazz minor 7th mode (Super Locrian, Altered dominant scale)",
	"Mela Raghupriya",
	"Mela Pavani",
	"Mela Navanitam",
	"Mela Jhalavarali",
	"Mela Jalarnavam",
	"Mela Salagam",
	"Mela Tanarupi",
	"Mela Manavati",
	"Mela Vanaspati",
	"Mela Ganamurti",
	"Mela Ratnangi",
	"Chromatic Mixolydian",
	"Chromatic Dorian, Mela Kanakangi",

	-- Hexatonik
	"Blues scale 1, Rag Nilesvari",
	"Whole-tone scale, Messiaen's 1st mode",
	"Augmented major 11th chord",
	"Augmented dominant 11th chord",
	"Major 11th chord",
	"Dominant 11th chord",
	"Minor-major 11th chord",
	"Rag Suha",
	"Minor 11th chord",
	"Rag Marva",
	"Rag Pancham",
	"Rag Bilaskhani Todi",
	"Half-diminished 11th chord",
	"Diminished 11th chord",
	"Messiaen's 5th mode",

	-- Pentatonik
	"Rag Shankar",
	"Rag Hindol",
	"Rag Malsri",
	"Lydian pentatonic",
	"Rag Khamaji Durga",
	"Sundanese mode Sorog Madenda",
	"Ionian pentatonic, Japanese mode (?) Ryukyu",
	"Sundanese mode Pelog Pancanada",
	"Sundanese mode Pelog Degung",
	"Rag Candrakauns",
	"Rag Malkauns",
	"Blues minor",
	"Thai mode 6",
	"Rag Dhani",
	"Minor pentatonic",
	"Rag Jaykauns",
	"Rag Madhyamat Sarang",
	"Rag Sarang",
	"Suspended pentatonic, Japanese mode Yo, Rag Megh",
	"Thai mode 2",
	"Blues major, Rag Durga",
	"Japanese mode (?) Han-kumoi",
	"Augmented major 9th chord",
	"Augmented dominant 9th chord",
	"Major 9th chord",
	"Dominant 9th chord, Dominant pentatonic",
	"Rag Bhupali",
	"Major pentatonic",
	"Minor-major 9th chord",
	"Minor 9th chord",
	"Dorian pentatonic, Rag Sivranjini",
	"Thai mode 1",
	"Japanese mode In (?), Rag Samant",
	"Half-diminished 9th chord",
	"Diminished 9th chord",
	"Rag Gunkali",
	"Japanese mode Iwato",
	"Altered pentatonic",
	"Rag Reva",
	"Rag Bibhas",
	"Javanese mode Surupan Miring",
	"Javanese mode Surupan Ajeng",
	"Javanese mode Surupan Melog",
	"Rag Bhupal Todi",
	"Balinese mode Selisir",
	"Half-diminished minor 9th chord",
	"Diminished minor 9th chord",

	-- Tetratonik
	"Augmented major 7th chord",
	"Augmented 7th chord",
	"Major 7th chord",
	"Dominant 7th chord",
	"Dominant 7th flat five chord",
	"Minor-major 7th chord",
	"Minor 7th chord, Chinese mode Bi Yu",
	"Half-diminished 7th chord",
	"Diminished 7th chord",
	"Eskimo tetratonic",
	"Warao tetratonic",

	-- Tritonik
	"Japanese mode Sansagari",
	"Warao tritonic",
	"Augmented triad",
	"Major triad, Peruvian tritonic",
	"Minor triad, Ute tritonic",
	"Diminished triad",

	-- Ditonik
	"Minor 7th, Warao ditonic",
	"Minor 6th",
	"Pure 5th, Japanese mode Niagari",
	"Ascending tritone",
	"Descending tritone",
	"Pure 4th, Japanese Mode Honchoshi",
	"Major 3rd",
	"Minor 3rd"
}

Modusname = function(x) if x >= 0 then return Modusnamen[x + 1] else return " " end end

Modmatrixnamen = {
	"LFO1",
	"LFO2",
	"LFO3",
	"LFO4",
	"Env 1",
	"Env 2",
	"Env 3",
	"Env 4",
	"Modulation",
	"Expression",
	"Foot",
	"Breath"
}

Modmatrixname = function(x) if x >= 0 then return Modmatrixnamen[x + 1] else return " " end end

Voicemodenamen = {
	"Tenuto",
	"Portamento",
	"Legato"
}

Voicemodename = function(x) if x >= 0 then return Voicemodenamen[x + 1] else return " " end end

LFOTypnamen = {
	"Sine",
	"Triangle",
	"Ramp Up",
	"Ramp Down",
	"Square",
	"Drift"
}

LFOTypname = function(x) if x >= 0 then return LFOTypnamen[x + 1] else return " " end end

Filterbedingungsnamen = {
	"all",
	"is equal",
	"is unequal",
	"less than",
	"greater than",
	"is inside",
	"is outside"
}

Filterbedingungsname = function(x) if x >= 0 then return Filterbedingungsnamen[x + 1] else return " " end end

FFTGroessennamen = {
	"small",
	"medium",
	"large"
}

FFTGroessenname = function(x) if x >= 0 then return FFTGroessennamen[x + 1] else return " " end end

Hopfaktornamen = {
	"Saw",
	"Square",
	"Triangle",
	"/ 32"
}

Hopfaktorname = function(x) if x >= 0 then return Hopfaktornamen[x + 1] else return " " end end

Fenstertypnamen = {
	"Hamming",
	"Blackman",
	"Blackman-Harris",
	"Triangular",
	"Nuttal",
	"Nuttal-Blackman",
	"Flat Top",
	"Rectangular"
}

Fenstertypname = function(x) if x >= 0 then return Fenstertypnamen[x + 1] else return " " end end

Transformschlagname = function(x) if x < 0 then return " " else return Zahlname(x + 1) end end

Filterkanalname = function(x) if x < 0 then return " " else return Kanalname(x) end end

Oktavenname = function(x) return tostring(x - 3) end
Suboktavenname = function(x) return tostring(x - 6) end

Pfeifenbasisname = function(x) if x >= 0 then return "/" .. tostring(x + 1) else return " " end end

Richtungsnamen = {
	"up",
	"down"
}

Richtungsname = function(x) if x >= 0 then return Richtungsnamen[x + 1] else return " " end end

Systemnamen = {
	"auto",
	"upper",
	"lower"
}

Systemname = function(x) if x >= 0 then return Systemnamen[x + 1] else return " " end end

Vorzeichennamen = {
	"auto",
	"sharp",
	"flat"
}

Vorzeichenname = function(x) if x >= 0 then return Vorzeichennamen[x + 1] else return " " end end

TICKBASIS = 480


Transformtickname = function(x) if x < 0 then return " " else return Seqtickname(x) end end

Filterstatusnamen = {
	"Note",
	"Pitch",
	"Key Press.",
	"Program",
	"Chan Press.",
	"Control"
}

Filterstatusname = function(x) if x < 0 then return " " else return Filterstatusnamen[x + 1] end end

Tonfilter_Controllermodus = false

Tonfiltername = function(x)
	if x < 0
	then return " "
	else
		if Tonfilter_Controllermodus
		then return ControllernameKurz(x)
		else return Tonname(x)
		end
	end
end

Wertfilter_GMIModus = false

Wertfiltername = function(x)
	if x < 0
	then return " "
	else
		if Wertfilter_GMIModus
		then return Programmname(x)
		else return Zahlname(x)
		end
	end
end

Transformopnamen = {
	"none",
	"replace by",
	"add",
	"sub",
	"mul",
	"div",
	"max",
	"min",
	"quantize",
	"mirror",
	"add random",
	"clip",
	"invert",
	"random",
	"lin. scale",
	"exp. scale"
}

Transformopname = function(x) if x < 0 then return " " else return Transformopnamen[x + 1] end end

SchlagAktion_Floatmodus = false

Schlagaktionname = function(x)
	if x < 0
	then return " "
	else
		if SchlagAktion_Floatmodus
		then return tostring(math.floor(40.0 * (x / 31.0)) / 10.0)
		else return tostring(x)
		end
	end
end

maxt = 480 * 4

TickAktion_Floatmodus = false

Tickaktionname = function(x)
	if x < 0
	then return " "
	else
		if TickAktion_Floatmodus
		then return tostring(math.floor(400.0 * (x / maxt)) / 100.0)
		else return tostring(x)
		end
	end
end

maxl = 480 * 64

LaengenAktion_Floatmodus = false

Laengenaktionname = function(x)
	if x < 0
	then return " "
	else
		if LaengenAktion_Floatmodus
		then return tostring(math.floor(400.0 * (x / maxl)) / 100.0)
		else return Zahlname(x)
		end
	end
end

TonAktion_Controllermodus        = false
TonAktion_Tonmodus               = false
TonAktion_Floatmodus             = false

Tonaktionname = function(x)
	if x < 0
	then return " "
	else
		if TonAktion_Controllermodus
		then return ControllernameKurz(x)
		else
			if TonAktion_Tonmodus
			then return Tonname(x)
			else
				if TonAktion_Floatmodus
				then return tostring(math.floor(40.0 * (x / 127.0)) / 10.0)
				else return Zahlname(x)
				end
			end
		end
	end
end

WertAktion_Floatmodus = false
WertAktion_GMIModus = false

Wertaktionname = function(x)
	if x < 0
	then return " "
	else
		if WertAktion_GMIModus
		then return Programmname(x)
		else
			if TonAktion_Floatmodus
			then return tostring(math.floor(40.0 * (x / 127.0)) / 10.0)
			else return Zahlname(x)
			end
		end
	end
end

*/
