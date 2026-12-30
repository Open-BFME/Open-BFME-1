// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Twelve record copy bodies over one shape: a struct whose members include an
// AsciiString, copied either by its own copy constructor (__thiscall, `ret 4`,
// returning the receiver) or through STLport's `_Construct` (__cdecl over
// place and value, guarded by the null test placement new leaves behind).
//
// Every layout below was read off its own body's load/store pairs by a
// symbolic walk over the disassembly: registers are tracked as DEST- or
// SOURCE-relative addresses, so a copy through `lea esi,[eax+4]` reads the
// same as one through a direct displacement.  A layout is a CLAIM, not a
// transcription -- it fixes every member's offset and width, and a wrong width
// or a missed member fails the byte check on its own row.
//
// Only what these bodies reach is declared.  StringBase's copy constructor is
// private in the real header and the ledger holds the private mangling at
// 0x00887B60, so it is spelled private here with AsciiString as its friend.

// A gap between two copied members is layout, not data: retail's copy skips
// it, so it is spelled as a type whose copy constructor is empty.  A char
// array here is a member like any other and gets copied.
template <int N>
class Open2Gap
{
public:
	Open2Gap() {}
	Open2Gap( const Open2Gap<N> & ) {}
	char m_bytes[ N ];
};

// A pointer whose new owner takes a reference: retail copies the dword, tests
// it, and falls into `inc dword ptr [reg+N]` past the same `je` the outer
// guard uses.  The counter offset varies between records, so it is a
// parameter.
template <int COUNTER>
class Open2RefAt
{
public:
	Open2RefAt( const Open2RefAt<COUNTER> &other ) : m_held( other.m_held )
	{
		if( m_held )
			++*(int *)( (char *)m_held + COUNTER );
	}

	void *m_held;
};

#include "string_base.h"

#include "ascii_string.h"

inline void *operator new( unsigned int, void *place ) { return place; }
inline void operator delete( void *, void * ) {}

// -------------------------------------------------------------------------
// 0x00134500 -- 105 bytes, ctor
class Open2Rec134500
{
public:
	Open2Rec134500( const Open2Rec134500 &other );
	AsciiString m_at00;
	AsciiString m_at04;
	int m_at08;
	int m_at0c;
	unsigned char m_at10;
	unsigned char m_at11;
};

// @??0Open2Rec134500@@QAE@ABV0@@Z 0x00134500
Open2Rec134500::Open2Rec134500( const Open2Rec134500 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 ), m_at11( other.m_at11 )
{
}

// -------------------------------------------------------------------------
// 0x0014BBC0 -- 79 bytes, construct
class Open2Rec14BBC0
{
public:
	AsciiString m_at00;
	int m_at04;
};

// @?Open2Construct14BBC0@@YAXPAVOpen2Rec14BBC0@@ABV1@@Z 0x0014BBC0
void Open2Construct14BBC0( Open2Rec14BBC0 *place, const Open2Rec14BBC0 &value )
{
	new ( place ) Open2Rec14BBC0( value );
}

// -------------------------------------------------------------------------
// 0x003A4420 -- 103 bytes, ctor
class Open2Rec3A4420
{
public:
	Open2Rec3A4420( const Open2Rec3A4420 &other );
	int m_at00;
	int m_at04;
	AsciiString m_at08;
	AsciiString m_at0c;
	int m_at10;
};

// @??0Open2Rec3A4420@@QAE@ABV0@@Z 0x003A4420
Open2Rec3A4420::Open2Rec3A4420( const Open2Rec3A4420 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 )
{
}

// -------------------------------------------------------------------------
// 0x00439370 -- 81 bytes, ctor
class Open2Rec439370
{
public:
	Open2Rec439370( const Open2Rec439370 &other );
	AsciiString m_at00;
	AsciiString m_at04;
};

// @??0Open2Rec439370@@QAE@ABV0@@Z 0x00439370
Open2Rec439370::Open2Rec439370( const Open2Rec439370 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 )
{
}

// -------------------------------------------------------------------------
// 0x004F1120 -- 158 bytes, ctor: PlayerInfo's copy constructor. The ILT
// oracle confirms ??0PlayerInfo@@QAE@ABV0@@Z at this address, and the 52-byte
// layout (three AsciiStrings, profile ID at +0x14) is the BFME PlayerInfo
// that matched PlayerInfo::isIgnored (PlayerInfoIsIgnored.cpp) reads.
// Evidence: targets/game/reverse/identity_evidence/004f1120-playerinfo-copy-ctor.md
class PlayerInfo
{
public:
	__declspec(noinline) PlayerInfo( const PlayerInfo &other );
	AsciiString m_name;
	AsciiString m_at04;
	AsciiString m_at08;
	int m_at0c;
	int m_at10;
	int m_profileID;
	int m_at18;
	int m_at1c;
	int m_at20;
	int m_at24;
	int m_at28;
	int m_at2c;
	int m_at30;
};

// Inline (select-any), not a strong definition: every TU that copies a
// PlayerInfo emits the implicit copy constructor as a select-any COMDAT, and a
// strong definition here collides with them (LNK2005). This object comes first
// in link order, so its retail copy is the one the linker keeps.
// @??0PlayerInfo@@QAE@ABV0@@Z 0x004F1120
inline PlayerInfo::PlayerInfo( const PlayerInfo &other )
	: m_name( other.m_name ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 ), m_profileID( other.m_profileID ), m_at18( other.m_at18 ), m_at1c( other.m_at1c ), m_at20( other.m_at20 ), m_at24( other.m_at24 ), m_at28( other.m_at28 ), m_at2c( other.m_at2c ), m_at30( other.m_at30 )
{
}

// ?bfme_force_playerinfo_copy_emission@@YAXPAXABVPlayerInfo@@@Z absent-from-retail
// Emits the select-any copy constructor COMDAT above; nothing calls it.
void bfme_force_playerinfo_copy_emission( void *place, const PlayerInfo &other )
{
	new ( place ) PlayerInfo( other );
}

// -------------------------------------------------------------------------
// 0x00582090 -- 104 bytes, ctor
class Open2Rec582090
{
public:
	Open2Rec582090( const Open2Rec582090 &other );
	AsciiString m_at00;
	AsciiString m_at04;
	AsciiString m_at08;
	int m_at0c;
};

// @??0Open2Rec582090@@QAE@ABV0@@Z 0x00582090
Open2Rec582090::Open2Rec582090( const Open2Rec582090 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c )
{
}

// -------------------------------------------------------------------------
// 0x005822D0 -- 87 bytes, ctor
class Open2Rec5822D0
{
public:
	Open2Rec5822D0( const Open2Rec5822D0 &other );
	AsciiString m_at00;
	AsciiString m_at04;
	int m_at08;
};

// @??0Open2Rec5822D0@@QAE@ABV0@@Z 0x005822D0
Open2Rec5822D0::Open2Rec5822D0( const Open2Rec5822D0 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 )
{
}

// -------------------------------------------------------------------------
// 0x006270C0 -- 155 bytes, ctor
class Open2Rec6270C0
{
public:
	Open2Rec6270C0( const Open2Rec6270C0 &other );
	AsciiString m_at00;
	AsciiString m_at04;
	AsciiString m_at08;
	AsciiString m_at0c;
	AsciiString m_at10;
	AsciiString m_at14;
	unsigned char m_at18;
};

// @??0Open2Rec6270C0@@QAE@ABV0@@Z 0x006270C0
Open2Rec6270C0::Open2Rec6270C0( const Open2Rec6270C0 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 ), m_at14( other.m_at14 ), m_at18( other.m_at18 )
{
}

// -------------------------------------------------------------------------
// 0x0074A060 -- 79 bytes, ctor
class Open2Rec74A060
{
public:
	Open2Rec74A060( const Open2Rec74A060 &other );
	int m_at00;
	int m_at04;
	int m_at08;
	int m_at0c;
	int m_at10;
	AsciiString m_at14;
	int m_at18;
	int m_at1c;
	int m_at20;
	int m_at24;
};

// @??0Open2Rec74A060@@QAE@ABV0@@Z 0x0074A060
Open2Rec74A060::Open2Rec74A060( const Open2Rec74A060 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 ), m_at14( other.m_at14 ), m_at18( other.m_at18 ), m_at1c( other.m_at1c ), m_at20( other.m_at20 ), m_at24( other.m_at24 )
{
}

// -------------------------------------------------------------------------
// 0x00764FA0 -- 121 bytes, construct
class Open2Rec764FA0
{
public:
	AsciiString m_at00;
	unsigned char m_at04;
	Open2Gap< 0x3 > m_pad0;
	int m_at08;
	int m_at0c;
	int m_at10;
	int m_at14;
	int m_at18;
	int m_at1c;
	unsigned char m_at20;
};

// @?Open2Construct764FA0@@YAXPAVOpen2Rec764FA0@@ABV1@@Z 0x00764FA0
void Open2Construct764FA0( Open2Rec764FA0 *place, const Open2Rec764FA0 &value )
{
	new ( place ) Open2Rec764FA0( value );
}

// -------------------------------------------------------------------------
// 0x00767F60 -- 56 bytes, ctor
class Open2Rec767F60
{
public:
	Open2Rec767F60( const Open2Rec767F60 &other );
	int m_at00;
	int m_at04;
	int m_at08;
	AsciiString m_at0c;
	Open2RefAt< 0x28 > m_at10;
};

// @??0Open2Rec767F60@@QAE@ABV0@@Z 0x00767F60
Open2Rec767F60::Open2Rec767F60( const Open2Rec767F60 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 )
{
}

// -------------------------------------------------------------------------
// 0x0081C6B0 -- 122 bytes, ctor
class Open2Rec81C6B0
{
public:
	Open2Rec81C6B0( const Open2Rec81C6B0 &other );
	AsciiString m_at00;
	AsciiString m_at04;
	AsciiString m_at08;
	unsigned char m_at0c;
	Open2Gap< 0x3 > m_pad0;
	int m_at10;
	unsigned char m_at14;
	Open2Gap< 0x3 > m_pad1;
	int m_at18;
};

// @??0Open2Rec81C6B0@@QAE@ABV0@@Z 0x0081C6B0
Open2Rec81C6B0::Open2Rec81C6B0( const Open2Rec81C6B0 &other )
	: m_at00( other.m_at00 ), m_at04( other.m_at04 ), m_at08( other.m_at08 ), m_at0c( other.m_at0c ), m_at10( other.m_at10 ), m_at14( other.m_at14 ), m_at18( other.m_at18 )
{
}

// Other files register or call this body under the names below. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "??0Open2Rec6270C0@@QAE@ABV0@@Z" )();
// ??0BfmeErasedValue_00627200@@QAE@ABV0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0BfmeErasedValue_00627200@@QAE@ABV0@@Z" )()
{
	__identifier( "??0Open2Rec6270C0@@QAE@ABV0@@Z" )();
}

extern "C" void __cdecl __identifier( "??0Open2Rec134500@@QAE@ABV0@@Z" )();
// ??0Open2Elem138090@@QAE@ABV0@@Z absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0Open2Elem138090@@QAE@ABV0@@Z" )()
{
	__identifier( "??0Open2Rec134500@@QAE@ABV0@@Z" )();
}
