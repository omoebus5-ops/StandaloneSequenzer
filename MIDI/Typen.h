#pragma once

#include <windows.h>

/*
typedef union
{
	long long ll;
	int i[2];
} LLo2I;

typedef union
{
	struct
	{
		unsigned char control;
		unsigned char chan;
		unsigned char sub;
		unsigned char num;
	};
	int i;
} MxParam;

#define MXPC_MASTER 0
#define MXPC_AUX 1
#define MXPC_EQ 2

*/

typedef void 	(*Prozess) (void*);
typedef void  	(*Aktion) (void);
typedef void  	(*Sendeaktion)(int, int);
typedef void  	(*Paketsendeaktion)(char*, int, int);
/*
typedef void  	(*Pluginaktion)(double*, const int);
typedef void  	(*Streameraktion)(void*);
typedef void* (*Lieferaktion)(int, int, int);
typedef void 	(*Tippaktion)(char*);
typedef void 	(*Druckaktion)(const char*);
typedef float 	(*Valfunc) (float, float, void*);
typedef void	(*Rahmenfunc) (int*, int*);
typedef const char* (*Stringermittlungsfunktion) (unsigned int, unsigned int);
typedef void    (*Tastendeuteaktion) (int, int*, DWORD*, float*);

typedef void* pBoxmanager;

typedef struct
{
	int     Port;
	int     Kanal;
	int     Taste1, Vel1;
	int     Taste2, Vel2;
	int     Bar0;
} MetronomOptionen;

typedef struct
{
	double* Puffer[6];
} IACPBlock;

typedef void (*Mischaktion)(IACPBlock*, const int, const int);

typedef void (*StartaktionOffline) (long long);
typedef void (*LeseaktionOffline) (int*);
typedef void (*SchreibaktionOffline) (int*);

typedef struct
{
	StartaktionOffline starten;
	LeseaktionOffline auslesen;
	SchreibaktionOffline einschreiben;
} SamplelesungOffline;

typedef struct
{
	short* buf;
	int num;
} Sampleauslesung;

typedef struct
{
	long long von;
	long long bis;
	void* mehr;
} Sampleselektion;

typedef struct
{
	int im_Fenster;
	int gesamt;
} Geoinfo;

typedef struct
{
	int     Port;
	int     Kanal;
	int     Taste1, Vel1;
	int     Taste2, Vel2;
	BOOL    Bar0;
	int     Numerator;
	int     Denominator;
	double  naechste_MIDIClock;
	int     MIDIClocks_pro_Klick;
	int     Zaehler;
} MetronomInfo;

typedef struct
{
	double MasterL;
	double MasterR;
	double SpitzenL;
	double SpitzenR;
	double MittelL;
	double MittelR;
	double DCL;
	double DCR;
} VUMeter;

typedef struct
{
	char Key;
	char Ton;
	float Cents;
	int TkNummer;
	int Stufennummer;
	int Alterationsnummer;
} Stimmungseintrag;

typedef struct
{
	float   Stimmung[128];
	char    Keymap[128];
	char    Tonklassennummernmap[128];
	char    Stufennummernmap[128];
	char    Alterationsnummernmap[128];
	char    Tonverteilung[128];
	int		Genusnummer;
	int		Modusnummer;
	int		Grundtonnummer;
} Skaleninfo;

// ---------------------------------------------- 32-to-32-Handler ---------------------------------------------------

typedef struct
{
	char (*neue_Stimmung_errechnen) (int, int, int, Stimmungseintrag*);
	int (*Anzahl_Stimmungen) (void);
	int (*Anzahl_Modi) (void);
	char (*Stimmung_testen) (int, int, int);
	int (*ermittle_Anzahl_Toene_im_Modus) (int);
	int (*AkkordischerModus) (int);
	int (*TraditionellWestlicherModus) (int);
	int (*JazzModus) (int);
	int (*ModernerModus) (int);
	int (*Tonklassennummer_schaetzen) (int);
	int (*Tonklassennummer_aus_Info_errechnen) (int);
	int (*ermittle_Temperatur_aus_ID) (int);
	int (*ermittle_Reinstimmung_aus_ID) (int);
	int (*ermittle_Skala_aus_ID) (int);
	void (*ermittle_ID_als_Temperatur) (int, int*);
	void (*ermittle_ID_als_Reinstimmung) (int, int*);
	void (*ermittle_ID_als_Skala) (int, int*);
	int (*Stufendistanz_aus_Tonklassennummern) (int, int);
} Skalenhandler;

typedef struct
{
	void (*installiere_Typographen) (int, int);
	void (*deinstalliere_Typographen) (void);
	void (*installiere_Liedtextfont) (HGDIOBJ);
	void (*deinstalliere_Liedtextfont) (void);
	void (*setze_Notenstift) (HPEN);
	void (*setze_Strichelstift) (HPEN);
	void (*setze_Starttakt) (int);
	void (*setze_NotenDC) (HDC);
	void (*setze_Notenblattmasse) (RECT*);
	void (*setze_Notenfont) (HGDIOBJ);
	void (*setze_Textfont) (HGDIOBJ);
	int (*zeichne_Doppelsystem) (void*, void*, Prozess, int);
	void (*finde_Note) (int, int, int*, int*, int*, char*);
	void (*finde_Pause_oder_Note) (int, int, int*, int*);
	void (*finde_Pause) (int, int, int*, int*);
	void* (*finde_Partiturelement) (int, int, char);
	void (*finde_Notenelementticks) (int, int, int*, int*, int*, int*);
	int (*Y_zu_Stufe_Violinschluessel) (int);
	int (*Y_zu_Stufe_Bassschluessel) (int);
	int (*Violinschluessel_Stufe_zu_Taste) (const int);
	int (*Bassschluessel_Stufe_zu_Taste) (const int);
	int (*Blattmitte) (void);
	int (*ermittle_XPosition_des_Ticks) (int);
	int (*identifiziere_Taktstrich) (void*);
	int (*identifiziere_Schluessel) (void*);
	int (*identifiziere_Taktwechsel) (void*);
	int (*identifiziere_Vorzeichenwechsel) (void*);
	void (*Elementiteratoren_beginnen) (void);
	void (*naechste_Note_im_Rahmen) (RECT*, int*, int*, int*, char*);
	void (*Elementiteratoren_beenden) (void);
	void (*ermittle_Rect_fuer_Note) (int, int, RECT*);
} Notenhandler;

typedef struct
{
	void (*Taste_zu_Note_umdeuten) (int, int*, DWORD*, float*);
	int (*Note_diatonisch_erhoehen) (int, float*);
	int (*Note_diatonisch_erniedrigen) (int, float*);
	int (*Note_chromatisch_erhoehen) (int, float*);
	int (*Note_chromatisch_erniedrigen) (int, float*);
	int (*Tastennummer_fuer_Note) (int);
	int (*Stufennummer_fuer_Note) (int);
	int (*Alterationsnummer_fuer_Note) (int);
	int (*Taste_um_x_Stufen_erniedrigen) (int, int, DWORD*, float*);
	int (*Taste_um_x_Stufen_erhoehen) (int, int, DWORD*, float*);
} Tastaturhandler;

typedef struct
{
	const char* (*ermittle_letzten_Undonamen) (void);
	const char* (*ermittle_letzten_Redonamen) (void);
	void (*Undostufe_anlegen) (char*);
	void (*Undo_ausfuehren) (void);
} Ensemblehandler;

typedef struct
{
	void* (*erster_Part) (int);
	void* (*naechster_Part) (void*, int);
	void (*Partgrenzen) (void*, int*, int*);
	const char* (*ermittle_Partnamen) (void*);
	int (*ermittle_Audiolink) (void*);
	char (*ist_Part_selektiert) (void*);
	char (*ist_Part_fokussiert) (void*);
	char (*ist_Part_ein_Spiegel) (void*);
	int (*Spuranzahl) (void);
	const char* (*Spurnamen) (int);
	char* (*ALENamen) (int);
	int (*Fokusspurnummer) (void);
	double (*ermittle_Partstart_in_Msec) (void*);
	double (*ermittle_Partstopp_in_Msec) (void*);
	void* (*Fokuspart) (void);
} Parthandler;

// ---------------------------------------------- 32-to-64-Handler ---------------------------------------------------

typedef struct
{
	void (*setze_aktiven_linken_Lokator) (int);
	void (*setze_aktiven_rechten_Lokator) (int);
	int (*ermittle_linken_Lokator) (void);
	int (*ermittle_rechten_Lokator) (void);
	Aktion Lokatoren_abschalten;
	void (*KeyOn_auf_Port_ausgeben) (int, int, unsigned char, unsigned char);
	void (*KeyOff_auf_Port_ausgeben) (int, int, unsigned char, unsigned char);
	char (*MIDITastenmonitor_auslesen) (int, int);
	void (*Sequenzer_versetzen) (int);
	BOOL(*folgt_Tempomaster) (void);
	void (*Tempomaster_einschalten) (void);
	void (*Tempomaster_ausschalten) (void);
	BOOL(*spielt_in_Schleife) (void);
	void (*Schleife_einschalten) (void);
	void (*Schleife_ausschalten) (void);
	int (*ermittle_Metronomzaehler) (void);
} Sequenzerhandler;

typedef struct
{
	void (*NeuerWert) (PLUGHANDLE, int, int, int);
	int (*AlterWert) (PLUGHANDLE, int, int);
	int (*Defaultwert) (PLUGHANDLE, int, int);
	char (*AlteMatrix) (PLUGHANDLE, int, int, char*);
	char (*HatEigenenEditor) (PLUGHANDLE);
	void (*Editorfenstermasse) (PLUGHANDLE, int*, int*);
	void (*Editorzeichnung) (PLUGHANDLE, HWND);
	void (*Editorauffrischung) (PLUGHANDLE);
	void (*Einbaupresetmenue) (PLUGHANDLE, HMENU, int);
	void (*Programmwahl) (PLUGHANDLE, int);
	const char* (*Programmname) (PLUGHANDLE);
	const char* (*ProgrammnameIndiziert) (PLUGHANDLE, int);
	void (*Programmumbenennung) (PLUGHANDLE, const char*);
	int (*Komponenten) (PLUGHANDLE);
	int (*MaxZeilenlaenge) (PLUGHANDLE, int);
	int (*Anzahl) (PLUGHANDLE, int);
	PLUGHANDLE(*Kontext) (PLUGHANDLE, int, int);
	int (*Feldhoehe) (PLUGHANDLE, int, int);
	int (*Feldbreite) (PLUGHANDLE, int, int);
	const char* (*Paramname) (PLUGHANDLE, int, int);
	int (*Maximalwert) (PLUGHANDLE, int, int);
	int (*Minimalwert) (PLUGHANDLE, int, int);
	unsigned int (*Spezial) (PLUGHANDLE, int, int);
	const char* (*Masseinheit) (PLUGHANDLE, int, int);
	int (*Nachkommastellen) (PLUGHANDLE, int, int);
	Stringermittlungsfunktion(*Funktion) (PLUGHANDLE, int, int);
	int (*Analysebreite) (PLUGHANDLE);
	void (*PufferUebergeben) (PLUGHANDLE, double*);
	char (*IstAnalysator) (PLUGHANDLE);
	void (*SetzeSnapshot) (PLUGHANDLE, int);
	void (*SetzeHVCModus) (PLUGHANDLE, int);
	int (*ErmittleHVCModus) (PLUGHANDLE);
	const char* (*ermittle_Kontextnamen) (PLUGHANDLE);
	COLORREF(*ermittle_Kontextfarbe) (PLUGHANDLE);
	char (*HatHVCSteuerung) (PLUGHANDLE);
	const char* (*Name) (PLUGHANDLE);
	const char* (*Username) (PLUGHANDLE);
	void (*NeuerUsername) (PLUGHANDLE, const char*);
	float (*Koordinate) (PLUGHANDLE, int);
	void (*NeuerGruppenreglerwert) (PLUGHANDLE, int, int, int, int);
	void (*NeuerMatrizenwert) (PLUGHANDLE, int, int, int, int);
	void (*Params_laden) (PLUGHANDLE, const char*);
	void (*Params_speichern) (PLUGHANDLE, const char*);
	int (*AnzahlStereoOuts) (PLUGHANDLE, int);
} Pluginhandler;

typedef struct
{
	const char* (*ermittle_Generatornamen) (int);
	const double (*ermittle_Generatorenbenchmark) (int);
	const double (*ermittle_Submixeffektbenchmark) (int);
	const char* (*ermittle_Kanaleffektnamen) (int);
	int (*ermittle_Anzahl_VSTPlugins) (void);
	char (*VSTPlugin_ist_VSTi) (int);
	int (*Eingaenge_des_VSTPlugin) (int);
	int (*Ausgaenge_des_VSTPlugin) (int);
	const char* (*ermittle_VSTPlugin_Namen) (int);
	void (*Kettenbox_zeichnen) (HDC, int, RECT*);
	int (*frageBoxmanagerNachKettenboxnummer) (pBoxmanager, int);
	void (*zerstoereBoxmanager) (pBoxmanager);
	pBoxmanager(*erzeugeBoxmanagerFuerPlugin) (PLUGHANDLE);
	int (*frageBoxmanagerNachBoxanzahl) (pBoxmanager);
	void (*Kettenbox_erzeugt_Modul) (int, int, int, int, int, PLUGHANDLE);
	void (*Kettenbox_loescht_Modul) (int, PLUGHANDLE, void*);
	void* (*Kettenbox_linksklicken) (int, int, int);
	void* (*Kettenbox_Plugin_ermitteln) (void*);
	void (*Kettenbox_mausbewegen) (HDC, int, int, int, int, int);
	void* (*Kettenbox_linksentklicken) (int, int, int, int, int);
	void* (*Kettenbox_rechtsklicken) (int, int, int);
	int (*ermittle_Anzahl_Pluginrepraesentanten) (void);
	void (*ermittle_Plugininfo_durch_Repraesentanten) (Plugininfo*, int);
	int (*ermittle_PluginID_durch_Repraesentanten) (int);
	void (*Generator_ausfuehren) (double*, int, int);
	void (*Mixer_sperren) (void);
	void (*Mixer_oeffnen) (void);
} Mixerhandler;

typedef struct
{
	void* (*Renderkontext_erzeugen) (void);
	void (*Sequenzerkontext_vorspulen) (void*, int);
	void (*Sequenzerkontext_zum_aktuellen_Zeitpunkt_auslesen) (void*);
	void (*Sequenzerkontext_x_Frames_weiterschalten) (void*, double);
	void (*loesche_Sequenzerkontext) (void*);
	void (*Sequenzerkontext_ausdrucken) (void*);
} Renderhandler;

typedef struct
{
	const char* (*ermittle_Clipnamen) (int);
	int (*ermittle_Samplerate) (int);
	long long (*ermittle_Groesse) (int);
	void (*linear_interpolierend_int_als_int_auslesen) (int, double, int*, int*);
} Cliphandler;

typedef struct
{
	int (*ermittle_Samplerate) (void*);
	void* (*Effekt_erzeugen) (int, int);
	void* (*Effekt_anwenden) (void*, void*, Druckaktion);
	void* (*Effekt_testen) (void*, void*, Druckaktion);
	int (*paramAnzahl) (void*);
	int (*paramMaximalwert) (void*, int);
	int (*paramMinimalwert) (void*, int);
	const char* (*paramName) (void*, int);
	const char* (*paramMasseinheit) (void*, int);
	int (*paramNachkomma) (void*, int);
	int (*paramSpezial) (void*, int);
	int (*paramAlterWert) (void*, int);
	void (*paramNeuerWert) (void*, int, int);
	void* (*paramErmittleBreakpointlink) (void*, int);
	void (*paramLoescheBreakpointlink) (void*, int);
	void (*paramSetzeBreakpointlink) (void*, int, void*);
	int (*paramMaxZeilenlaenge) (void*);
	void (*Effekt_zerstoeren) (void*);
	void (*Clipwiedergabe_deaktivieren) (void);
	void (*Clipwiedergabe_reaktivieren) (void);
	void (*aendere_Samplerate) (void*, int);
} Effekthandler;

typedef struct
{
	int (*ermittle_Samplerate) (DATAHANDLE);
	int (*Anzahl_HDClips) (void);
	const char* (*HDClips_aufzaehlen) (int);
	void (*HDClips_assoziieren) (int, int);
	void* (*suche_HDClip) (int);
	int (*Anzahl_Audioclips) (void);
	const char* (*Audioclips_aufzaehlen) (int);
	void (*Audioclips_assoziieren) (int, int);
	void* (*suche_Audioclip) (int);
	int (*Anzahl_Audioinstrumente) (void);
	const char* (*Audioinstrumente_aufzaehlen) (int);
	char (*Audioinstrumente_assoziieren) (int, int);
	int (*Anzahl_Audiosamples) (int);
	const char* (*Audiosamples_aufzaehlen) (int, int);
	char (*Audiosamples_assoziieren) (int, int, int);
	void* (*suche_Audiosample) (int);
	void* (*suche_Audioinstrument) (int);
	void (*Audiodaten_loeschen) (void*);
	long long (*ermittle_Anzahl_Audioframes) (DATAHANDLE);
	int (*ermittle_Basisnote) (DATAHANDLE);
	int (*ermittle_Lowkey) (DATAHANDLE);
	int (*ermittle_Highkey) (DATAHANDLE);
	int (*ermittle_Verstimmung) (DATAHANDLE);
	int (*ermittle_Lowvelo) (DATAHANDLE);
	int (*ermittle_Highvelo) (DATAHANDLE);
} Audiodatenhandler;


*/







































