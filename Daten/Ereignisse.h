#pragma once

#include "../MIDI/Macros.h"

#include "Abstrakte.h"

class MIDIEREIGNIS : public EREIGNIS
{
private:
	bool selektiert = false;

protected:
	short status = 0x90;
	char kanal = 0;

public:
	virtual bool ist_Notenereignis() { return false; }

	MIDIEREIGNIS() {};

	short			ermittle_status()	{ return status; }
	virtual short	ermittle_val1()		{ return 0; }
	virtual short	ermittle_val2()		{ return 0; }

	bool ist_selektiert()
	{
		return selektiert;
	}

	void selektieren()
	{
		if (status != 0x0007) selektiert = true;
	}

	void deselektieren()
	{
		selektiert = false;
	}

	char ermittle_kanal()
	{
		return kanal;
	}

	void setze_kanal(char n) 
	{
		kanal = n;
	}

	virtual void setze_laenge(short) override {};

	virtual void setze_info(unsigned int) {};

	void versetzen(int zeitliche_versetzung) 
	{
		setze_reale_zeit(maximum(0, (ermittle_reale_zeit() - zeitliche_versetzung)));
	}

	DWORD vermerke_selektion(DWORD d)
	{
		if (selektiert) return 0x00808000 | d;
		return d;
	}
	
	virtual void generiere_ale_quadrupel(std::vector<ALE>*, std::vector<std::string>*, PROTOMIDIPART*) {};

	bool ist_metaereignis()
	{
		return (status < 0x0080) || (status >= 0x00F0);
	}
	
	bool ist_monoereignis()
	{
		return (status >= 0x00C0) && (status < 0x00F0);
	}
};

/*
class MIDIEREIGNIS

inherit
	EREIGNIS

feature {ANY}

	kopiere_midiereignis_attribute( me: MIDIEREIGNIS ) is
	do
		kopiere_ereignis_attribute( me )
		kanal := me.kanal
		status := me.status
		selektiert := me.selektiert
	end


	umschalten is
	do
		selektiert := not selektiert
	end

	setze_val1( n: INTEGER_16 ) is deferred	end
	setze_val2( n: INTEGER_16 ) is deferred	end

	ermittle_info: INTEGER_32 is
	do
		Result := 0
	end


	ermittle_text: STRING is
	do
		Result := Void
	end

	setze_deviation( n: INTEGER_32 ) is	deferred end
	setze_addens( n: INTEGER_32 ) is deferred end
	setze_multiplikator( r: REAL_32 ) is deferred end
	setze_stimmung( n: INTEGER_32 ) is deferred	end

	ermittle_deviation: INTEGER_32 is deferred end
	ermittle_addens: INTEGER_32 is deferred end
	ermittle_multiplikator: REAL_32 is deferred end
	ermittle_stimmung: INTEGER_32 is deferred end

	ermittle_botschaft: INTEGER_32 is
	local
		botschaft: INTEGER_32
	do
		botschaft := status.to_integer_32 | kanal.to_integer_32
		botschaft := botschaft | ermittle_val1.to_integer_32.bit_shift_left( 8 )
		botschaft := botschaft | ermittle_val2.to_integer_32.bit_shift_left( 16 )
		botschaft := botschaft | ermittle_addens.bit_shift_left( 24 )
		botschaft := vermerke_selektion( botschaft )
		Result := botschaft
	end

feature {ARRAYDATEN}


feature {PART, TRANSFORMATOR}

feature {ARRAYLESER, MIDIPART}

	kopiere( me: MIDIEREIGNIS ) is
		deferred
	end

end -- class MIDIEREIGNIS
*/

class NOTENEREIGNIS : public MIDIEREIGNIS
{
private:
	short laenge = 100;
	int deviation = 0;
	int addens = 0;
	short ton = 80;
	char velo = 127;
	char offvelo = 127;
	short flags = 0;
	int stimmung = 0;
	short notenlaenge = 100;
	float multiplikator = 1.0f;

public:
	virtual bool ist_Notenereignis() override { return true; }

	NOTENEREIGNIS(int z, char k, char t, char v, char a, int s) 
	{
		status = 0x0090;
		setze_relative_zeit(z);
		setze_kanal(k);
		setze_ton(t);
	};

	virtual short	ermittle_val1() override { return ton; }
	virtual short	ermittle_val2() override { return (short) velo; }

	/*

	make(z: INTEGER_32; k: INTEGER_8; t: INTEGER_16; v: INTEGER_8; a: INTEGER_8; s: INTEGER_32) is
		require
		saencode_nicht_unbestimmt : a >= 0
		do
			status : = 0x0090
			setze_relative_zeit(z)
			setze_kanal(k)
			setze_ton(t)
			setze_velo(v)
			addens : = a
			stimmung : = s
			multiplikator : = { REAL_32 1.0 }
			end
*/

	void setze_ton(short n) 
	{
		assert(n >= 0);
		ton = n;
		addens = 0;
		stimmung = -1000;
	}

	virtual void setze_laenge(short n) override
	{
		assert((n >= 0) && (n <= 0x7FFF));
		multiplikator = 1.0f;
		laenge = n;
	}

	virtual short ermittle_laenge()
	{
		assert(multiplikator > 0.0f);
		return (short) maximum(10.0f, laenge * multiplikator);
	}

	void setze_flags(short f)
	{
		flags = f;
	}

	virtual void setze_info(unsigned int n) override
	{
		this->setze_laenge((short) (n & 0x00007FFF));
		this->setze_flags((short) (n >> 16));
	};

	virtual void ausdrucken(ZEITSPANNE* z) 
	{
		__super::ausdrucken(z);
		std::cout << "Ton: " << (int) ton << " Kanal: " << (int) kanal << " Laenge: " << (int) laenge << std::endl;
	}

	virtual void generiere_ale_quadrupel(std::vector<ALE>* ale_a, std::vector<std::string>* ale_s, PROTOMIDIPART* kontext) 
	{
		ALE a;
		a.__members._zeit = ermittle_absolute_zeit(kontext);
		int botschaft = (int) status | (int) kanal;
		botschaft |= (int) ton << 8;
		botschaft |= (int) velo << 16;
		/*
		botschaft: = status.to_integer_32 | kanal.to_integer_32
		w : = (ton.to_integer_32 + kontext.oktave * 12 + kontext.halbton).max(0).min(127)
		botschaft : = botschaft | w.bit_shift_left(8)
		w : = velo.to_integer_32
		f : = { REAL_32 1.0 } + (kontext.velobereich.to_real_32 / {REAL_32 64.0})
		f : = { REAL_32 64.0 } + f * (w - 64).to_real_32
		w : = (f.force_to_integer_32 + kontext.veloplus).max(0).min(127)
		botschaft : = botschaft | w.bit_shift_left(16)
		botschaft : = botschaft | addens.bit_shift_left(24)
		botschaft : = vermerke_selektion(botschaft) */
		a.__members._botschaft = botschaft;
		a.__members._aux = ermittle_laenge();
		a.__members._stimmung = 0;
		/*
		if kontext.ist_ein_spiegel then spiegelflag : = 0x80000000 else spiegelflag : = 0 end
			a.add_last(ermittle_laenge.to_integer_32 | ermittle_flags.to_integer_32.bit_shift_left(16) | spiegelflag)
			a.add_last(ermittle_stimmung)
			ensure
			waechst_in_quadrupeln : a.count = old a.count + 4
			end
		*/
		ale_a->push_back(a);
	};
};

/*
class NOTENEREIGNIS

inherit
	MIDIEREIGNIS
	redefine 	ermittle_laenge, ermittle_reale_laenge, ermittle_info,
				ermittle_absolute_zeit, ermittle_absolute_stoppzeit, setze_absolute_zeit, ermittle_relative_zeit,
				ermittle_relative_stoppzeit, setze_laenge, ausdrucken end

creation {ANY}
	make_empty, make_empty_keyoff, make

feature {}


feature {ANY}

	ermittle_absolute_zeit( kontext: ZEITSPANNE ): INTEGER_32 is
	do
		Result := ( ( zeit + deviation ) + kontext.ermittle_startzeit ).max( 0 )
	end

	ermittle_absolute_stoppzeit( kontext: ZEITSPANNE ): INTEGER_32 is
	do
		Result := ermittle_absolute_zeit( kontext ) + ermittle_laenge
	end

	setze_absolute_zeit( n: INTEGER_32; kontext: ZEITSPANNE ) is
	do
		deviation := 0
		zeit := n - kontext.ermittle_startzeit
	end

	ermittle_relative_zeit: INTEGER_32 is
	do
		Result := ( zeit + deviation ).max( 0 )
	end

	ermittle_relative_stoppzeit: INTEGER_32 is
	do
		Result := ermittle_relative_zeit + ermittle_laenge
	end

	make_empty is
	do
		status := 0x0090
		multiplikator := 1.0.force_to_real_32
		deviation := 0
		addens := 0
	end

	make_empty_keyoff is
	do
		status := 0x0080
		multiplikator := 1.0.force_to_real_32
		deviation := 0
		addens := 0
	end

	kopiere( me: MIDIEREIGNIS ) is
	require
		status = me.status
	do
		kopiere_midiereignis_attribute( me )
		setze_val1( me.ermittle_val1 )
		setze_val2( me.ermittle_val2 )
		setze_laenge( me.ermittle_reale_laenge )
		setze_deviation( me.ermittle_deviation )
		setze_addens( me.ermittle_addens )
		setze_stimmung( me.ermittle_stimmung )
		setze_multiplikator( me.ermittle_multiplikator )
	ensure
		saencode_nicht_unbestimmt: addens >= 0
	end

	setze_deviation( n: INTEGER_32 ) is do deviation := n end
	setze_addens( n: INTEGER_32 ) is require saencode_nicht_unbestimmt: n >= 0 do addens := n end
	setze_stimmung( n: INTEGER_32 ) is do stimmung := n end
	setze_multiplikator( r: REAL_32 ) is do multiplikator := r end


	ermittle_reale_laenge: INTEGER_16 is
	do
		Result := laenge
	end

	ermittle_flags: INTEGER_16 is
	do
		Result := flags
	end

	setze_velo( n: INTEGER_8 ) is
	require
		n >= 0
	do
		velo := n
	end

	setze_offvelo( n: INTEGER_8 ) is
	require
		n >= 0
	do
		offvelo := n
	end

	setze_val1( v1: INTEGER_16 ) is
	do
		setze_ton( v1 )
	end

	setze_val2( v2: INTEGER_16 ) is
	do
		setze_velo( v2.to_integer_8 )
	end

	ermittle_info: INTEGER_32 is
	do
		Result := ermittle_reale_laenge.to_integer_32 | ermittle_flags.to_integer_32.bit_shift_left( 16 )
	end

	ermittle_deviation: INTEGER_32 is do Result := deviation end
	ermittle_addens: INTEGER_32 is do Result := addens ensure saencode_nicht_unbestimmt: Result >= 0 end
	ermittle_stimmung: INTEGER_32 is do Result := stimmung end
	ermittle_multiplikator: REAL_32 is do Result := multiplikator end

	laden( file: BINARY_FILE_READ; kontext: ZEITSPANNE ): BOOLEAN is
	local
		c: INTEGER_32
	do
		file.read_integer_32_little_endian
		c := file.last_integer_32
		if
			c = 10
		then
			file.read_integer_32_little_endian
			setze_reale_zeit( file.last_integer_32 )
			file.read_integer_32_little_endian
			setze_kanal( file.last_integer_32.to_integer_8 )
			file.read_integer_32_little_endian
			setze_val1( file.last_integer_32.to_integer_16 )
			file.read_integer_32_little_endian
			setze_val2( file.last_integer_32.to_integer_16 )
			file.read_integer_32_little_endian
			setze_info( file.last_integer_32 )
			file.read_integer_32_little_endian
			deviation := file.last_integer_32
			file.read_integer_32_little_endian
			addens := file.last_integer_32
			file.read_integer_32_little_endian
			multiplikator := file.last_integer_32.to_real_32 / 10000.0.force_to_real_32
			file.read_integer_32_little_endian
			offvelo := file.last_integer_32.to_integer_8
			file.read_integer_32_little_endian
			stimmung := file.last_integer_32
			Result := True
		else
			Result := False
		end
	end

	speichern( file: BINARY_FILE_WRITE; kontext: ZEITSPANNE ) is
	do
		file.put_integer_32_little_endian( status.to_integer_32 )
		file.put_integer_32_little_endian( 10 )
		file.put_integer_32_little_endian( ermittle_reale_zeit )
		file.put_integer_32_little_endian( kanal )
		file.put_integer_32_little_endian( ermittle_val1 )
		file.put_integer_32_little_endian( ermittle_val2 )
		file.put_integer_32_little_endian( ermittle_info )
		file.put_integer_32_little_endian( deviation )
		file.put_integer_32_little_endian( addens )
		file.put_integer_32_little_endian( ( multiplikator * 10000.0 ).force_to_integer_32 )
		file.put_integer_32_little_endian( offvelo )
		file.put_integer_32_little_endian( stimmung )
	end

end -- class NOTENEREIGNIS
*/

class PSEUDOMIDIEREIGNIS : public MIDIEREIGNIS 
{
};

/*
class PSEUDOMIDIEREIGNIS

	inherit
	MIDIEREIGNIS

	feature {
	ANY
}
ermittle_val1: INTEGER_16 is
do
Result : = 0
end

ermittle_val2 : INTEGER_16 is
do
Result : = 0
end

setze_val1(dummy : INTEGER_16) is do end
setze_val2(dummy : INTEGER_16) is do end

setze_deviation(n: INTEGER_32) is	do end
setze_addens(n: INTEGER_32) is do end
setze_multiplikator(r: REAL_32) is do end
setze_stimmung(n: INTEGER_32) is do end

ermittle_deviation : INTEGER_32 is do Result : = 0 end
ermittle_addens : INTEGER_32 is do Result : = 0 end
ermittle_multiplikator : REAL_32 is do Result : = { REAL_32 0.0 } end
ermittle_stimmung : INTEGER_32 is do Result : = 0 end

generiere_ale_quadrupel(a : FAST_ARRAY[INTEGER_32]; s: STRING; kontext: PROTOMIDIPART) is deferred end

end-- class PSEUDOMIDIEREIGNIS
*/

class TEMPOEREIGNIS : public PSEUDOMIDIEREIGNIS 
{
protected:
	double bpm = 108.0f; 

public:
	TEMPOEREIGNIS(int z, double t)
	{
		status = 0x0051;
		setze_relative_zeit(z);
		setze_bpm(t);
	}

	void setze_bpm(double t)
	{
		bpm = maximum(1.0f, minimum(960.0f, t));
	}

	virtual void generiere_ale_quadrupel(std::vector<ALE>* ale_a, std::vector<std::string>* ale_s, PROTOMIDIPART* kontext)
	{
		ALE a;
		a.__members._zeit = ermittle_absolute_zeit(kontext);
		a.__members._botschaft = vermerke_selektion(status);
		a.__members._aux = (int) (bpm * 1000);
		a.__members._stimmung = 0;
		ale_a->push_back(a);
	}
};

/*
class TEMPOEREIGNIS

	inherit
	PSEUDOMIDIEREIGNIS
	redefine ermittle_info end

	creation {
	ANY
}
make_empty, make

feature{}

feature{ ANY }

make_empty is
do
status : = 0x0051
bpm : = 120.0
end


darstellbar(t : REAL_64) : BOOLEAN is
do
Result : = t.in_range(1.0, 960.0)
end

kopiere(me : MIDIEREIGNIS) is
require
status = me.status
do
kopiere_midiereignis_attribute(me)
setze_info(me.ermittle_info)
end

ermittle_info : INTEGER_32 is
do
Result : = (bpm * 1000.0).force_to_integer_32
end

setze_info(i : INTEGER_32) is
do
setze_bpm(i.to_real_64 / 1000.0)
end

laden(file : BINARY_FILE_READ; kontext: ZEITSPANNE) : BOOLEAN is
local
c : INTEGER_32
do
file.read_integer_32_little_endian
c : = file.last_integer_32
if
c = 2
then
file.read_integer_32_little_endian
setze_absolute_zeit(file.last_integer_32, kontext)
file.read_integer_32_little_endian
setze_info(file.last_integer_32)
Result : = True
else
Result : = False
end
end

speichern(file : BINARY_FILE_WRITE; kontext: ZEITSPANNE) is
do
file.put_integer_32_little_endian(status.to_integer_32)
file.put_integer_32_little_endian(2)
file.put_integer_32_little_endian(ermittle_absolute_zeit(kontext))
file.put_integer_32_little_endian((bpm * 1000.0).force_to_integer_32)
end

end-- class TEMPOEREIGNIS
*/

class TAKTARTEREIGNIS : public PSEUDOMIDIEREIGNIS
{
protected:
	int wert = 0x0402;

public:
	TAKTARTEREIGNIS(int z, int w)
	{
		status = 0x0058;
		setze_relative_zeit(z);
		setze_wert(w);
	}

	void setze_wert(int w)
	{
		wert = w;
	}

	virtual void generiere_ale_quadrupel(std::vector<ALE>* ale_a, std::vector<std::string>* ale_s, PROTOMIDIPART* kontext)
	{
		ALE a;
		a.__members._zeit = ermittle_absolute_zeit(kontext);
		a.__members._botschaft = vermerke_selektion(status);
		a.__members._aux = wert;
		a.__members._stimmung = 0;
		ale_a->push_back(a);
	}

};

/*
class TAKTARTEREIGNIS

	inherit
	PSEUDOMIDIEREIGNIS
	redefine ermittle_info end

	creation {
	ANY
}
make_empty, make

feature{}

wert: INTEGER_32

setze_wert(w : INTEGER_32) is
do
wert : = w
end

feature{ ANY }

make_empty is
do
status : = 0x0058
end

make(z : INTEGER_32; w: INTEGER_32) is
do
status : = 0x0058
setze_relative_zeit(z)
setze_wert(w)
end

kopiere(me : MIDIEREIGNIS) is
require
status = me.status
do
kopiere_midiereignis_attribute(me)
setze_info(me.ermittle_info)
end

setze_info(w: INTEGER_32) is
do
wert : = w
end

ermittle_info : INTEGER_32 is
do
Result : = wert
end

generiere_ale_quadrupel(a : FAST_ARRAY[INTEGER_32]; s: STRING; kontext: PROTOMIDIPART) is
do
a.add_last(ermittle_absolute_zeit(kontext))
a.add_last(vermerke_selektion(status.to_integer_32))
a.add_last(wert)
a.add_last(0)
ensure
waechst_in_quadrupeln : a.count = old a.count + 4
end

laden(file : BINARY_FILE_READ; kontext: MIDIPART) : BOOLEAN is
local
c : INTEGER_32
do
file.read_integer_32_little_endian
c : = file.last_integer_32
if
c = 2
then
file.read_integer_32_little_endian
setze_absolute_zeit(file.last_integer_32, kontext)
file.read_integer_32_little_endian
setze_wert(file.last_integer_32)
Result : = True
else
Result : = False
end
end

speichern(file : BINARY_FILE_WRITE; kontext: MIDIPART) is
do
file.put_integer_32_little_endian(status.to_integer_32)
file.put_integer_32_little_endian(2)
file.put_integer_32_little_endian(ermittle_absolute_zeit(kontext))
file.put_integer_32_little_endian(wert)
end

end-- class TAKTARTEREIGNIS

*/