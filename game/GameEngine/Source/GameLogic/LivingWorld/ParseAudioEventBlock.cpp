// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Open-BFME7: ParseAudioEventBlock (retail 0x003B7780 204 B; a gap claimed
// through its own exception text).  With no INI or instance it throws
// INIException(3 "ParseAudioEventBlock::Invalid data passed in."); otherwise
// a 16-byte record of the Rva003B7740 class (defined below: a
// vtable a pad the ref-counted holder and a flag byte all zeroed by the
// inline constructor) is filled through INI::initFromINI with the table at
// VA 0x010ECDC8 and handed to the instance's add routine (0x00415DD4 thunk)
// before the inline destructor releases the held reference.

#include "../../../Include/Common/ScalarTypes.h"

#include "../../../Include/Common/FieldParse.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement( long volatile *lpAddend );

class INIException
{
public:
	INIException( Int code, const char *msg, ... );
	INIException( const INIException &other );
	~INIException();

private:
	Int m_code;
	const char *m_msg;
};

class INI
{
public:
	void initFromINI( void *what, const FieldParse *parseTable );
};

class RefCountedThing
{
public:
	virtual ~RefCountedThing();
	void Release_Ref( void )
	{
		if( InterlockedDecrement( &m_refCount ) <= 0 )
			delete this;
	}
	long m_refCount;
};

class BfmeReleaseHolder
{
public:
	BfmeReleaseHolder() : m_ptr( 0 ) {}
	~BfmeReleaseHolder()
	{
		if( m_ptr )
			m_ptr->Release_Ref();
	}
	RefCountedThing *m_ptr;
};

class Rva003B7740
{
public:
	Rva003B7740() : m_pad( 0 ), m_summaryEvent( false ) {}
	virtual ~Rva003B7740() {}

private:
	void *m_pad;
	BfmeReleaseHolder m_hold;
	bool m_summaryEvent;
};

extern const FieldParse Rva003B7780FieldParseTable[];

class Rva003B7780Owner
{
public:
	void addAudioEvent( Rva003B7740 *record );
};
// Nothing defines this name; its pin is the five-byte ILT ?j_00015dd4@@YAXXZ
// (game/gen_small/gthunks_023.cpp, matched gen-thunk, target 0x003B1A80), so bind it there.
#pragma comment(linker, "/alternatename:?addAudioEvent@Rva003B7780Owner@@QAEXPAVRva003B7740@@@Z=?j_00015dd4@@YAXXZ")

// ?ParseAudioEventBlock@@YAXPAVINI@@PAX1PBX@Z
void ParseAudioEventBlock( INI *ini, void *instance, void *, const void * )
{
	if( ini && instance )
	{
		Rva003B7740 record;
		ini->initFromINI( &record, Rva003B7780FieldParseTable );
		((Rva003B7780Owner *)instance)->addAudioEvent( &record );
	}
	else
		throw INIException( 3, "ParseAudioEventBlock::Invalid data passed in." );
}

// The table this TU's matched body pushes, at retail VA 0x010ECDC8: 3 FieldParse
// entries read out of .rdata (keyword pointer, decorated parser, userData 0, field
// offset) and closed by the all-zero 16-byte terminator, 64 B in all.

extern "C" void __identifier( "?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?j_00018e7b@@YAXXZ" )( INI *, void *, void *, const void * );
extern "C" void __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" )( INI *, void *, void *, const void * );

extern const FieldParse Rva003B7780FieldParseTable[] =
{
	{ "DelayFromActStart", __identifier( "?parseSecondsToMillis@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0x4 },
	{ "Sound", __identifier( "?j_00018e7b@@YAXXZ" ), 0, 0x8 },
	{ "SummaryEvent", __identifier( "?parseBool@INI@@SAXPAV1@PAX1PBX@Z" ), 0, 0xC },
	{ 0, 0, 0, 0 }
};
