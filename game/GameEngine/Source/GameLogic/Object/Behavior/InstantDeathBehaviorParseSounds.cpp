// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// INI field parser at retail RVA 0x00201960: reads the sound names on the line
// and appends each audio event reference to the module data's vector at +0x58.
// SlowDeathBehavior_parseSound.cpp reads the same element type.

#include <vector>
#include "ascii_string.h"

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement( long volatile *addend );
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement( long volatile *addend );

class INI
{
public:
	const char *getNextToken( const char *seps = 0 );
	const char *getNextTokenOrNull( const char *seps = 0 );
};

class AudioEventInfo
{
public:
	virtual ~AudioEventInfo();
	long m_refCount;
	void AddRef() { InterlockedIncrement( &m_refCount ); }
	void Release()
	{
		if( InterlockedDecrement( &m_refCount ) <= 0 )
			delete this;
	}
};

struct Rva000BD3B0Element
{
	Rva000BD3B0Element() : m_held( 0 ) {}
	Rva000BD3B0Element( const Rva000BD3B0Element &other ) : m_held( other.m_held )
	{
		if( other.m_held ) other.m_held->AddRef();
	}
	~Rva000BD3B0Element()
	{
		if( m_held ) m_held->Release();
	}
	AudioEventInfo *m_held;
};

class Rva0051D690Audio
{
public:
	// Slots 0 to 69 are not called from here.
	virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04();
	virtual void slot05(); virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24();
	virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
	virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34();
	virtual void slot35(); virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43(); virtual void slot44();
	virtual void slot45(); virtual void slot46(); virtual void slot47(); virtual void slot48(); virtual void slot49();
	virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53(); virtual void slot54();
	virtual void slot55(); virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
	virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64();
	virtual void slot65(); virtual void slot66(); virtual void slot67(); virtual void slot68(); virtual void slot69();
	virtual Rva000BD3B0Element findAudioEventInfo( const AsciiString &name ) = 0;
};
extern "C" Rva0051D690Audio *__identifier("?TheAudio@@3PAVAudioManager@@A");
#define TheAudioClientUpdate __identifier("?TheAudio@@3PAVAudioManager@@A")
typedef _STL::vector<Rva000BD3B0Element> SoundVec;
class InstantDeathBehaviorModuleData
{
public:
	unsigned char m_unmodelled[ 0x58 ];
	SoundVec m_sounds;
};

// ?parseInstantDeathSounds@@YAXPAVINI@@PAX1PBX@Z
void parseInstantDeathSounds( INI *ini, void *instance, void *, const void * )
{
	InstantDeathBehaviorModuleData *self = (InstantDeathBehaviorModuleData *)instance;
	for( const char *token = ini->getNextToken(); token != 0; token = ini->getNextTokenOrNull() )
	{
		Rva000BD3B0Element info = TheAudioClientUpdate->findAudioEventInfo( AsciiString( token ) );
		self->m_sounds.push_back( info );
	}
}
