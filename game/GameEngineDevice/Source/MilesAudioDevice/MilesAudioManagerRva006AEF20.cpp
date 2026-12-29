// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/reference/shims/stringbaseunicode /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x006AEF20. Saves or loads one playing audio stream for
// MilesAudioManager::xfer (0x006B4D30). The vtable pair that owns that xfer is
// installed by the manager's matched constructor 0x006B0E00. On load the stream
// gets a new playing handle, any request still queued for a reused handle is
// deleted, and the file opens again at the saved position. Open BFME 2 has the
// same steps in MilesAudioManager.cpp at 0x0005B256; its name is not known there
// either, so this one keeps the address.
#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <hash_set>
#include <list>
#include <map>
#include <stddef.h>

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;
typedef float Real;

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement( long volatile *addend );
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement( long volatile *addend );
extern "C" __declspec(dllimport) void *__stdcall AIL_open_stream( void *driver, const char *filename, int stream );
extern "C" __declspec(dllimport) void __stdcall AIL_stream_ms_position( void *stream, Int *total, Int *current );
extern "C" __declspec(dllimport) Int __stdcall AIL_stream_loop_count( void *stream );

#define Rva01336E50EmptyString AsciiString::TheEmptyString

struct XferVersion
{
	unsigned char m_version;
	unsigned char m_currentVersion;
};

// Only the slots this file calls are named; the rest keep their index.
class Xfer
{
public:
	virtual void slot00();
	virtual Bool isLoading( void );
	virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09();
	virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13();
	virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
	virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21();
	virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25();
	virtual void slot26();
	virtual Xfer &xferReal( Real *value );
	virtual void slot28();
	virtual Xfer &xferUnsignedInt( UnsignedInt *value );
	virtual Xfer &xferInt( Int *value );
	virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34();
	virtual Xfer &xferBool( Bool *value );
};

struct Rva006B4D30Info
{
	char m_pad00[0x84];
	Int m_84;
};

extern "C" void __identifier("?bfmeGoAXB@BfmeThingAXB@@QAEXPAVBfmeSrcAXB@@@Z")() throw(...);
class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &eventName, int objectID );
	virtual ~AudioEventRTS();
	__forceinline void rva000B2B50( Xfer *xfer )
	{
		union { void (*symbol)(); void (AudioEventRTS::*member)( Xfer * ); } call;
		call.symbol = &__identifier("?bfmeGoAXB@BfmeThingAXB@@QAEXPAVBfmeSrcAXB@@@Z");
		(this->*call.member)( xfer );
	}
	void setPlayingHandle( UnsignedInt handle );
	void generatePlayInfo( void );
	void bfmeGenerateFilename( void );
	AsciiString getFilename( void );
	Rva006B4D30Info *getInfo( void ) const { return m_08; }

	char m_pad04[4];
	Rva006B4D30Info *m_08;
	UnsignedInt m_0c;			///< the playing handle
	char m_pad10[0x58];
	Int m_68;					///< loops still to play
	char m_pad6c[4];
};

// Counted base at +0x70 (Rva006A3200EntryList.cpp).
class BfmeBaseASCa
{
public:
	BfmeBaseASCa() : m_refCount( 0 ) {}
	virtual ~BfmeBaseASCa();
	long m_refCount;
};

class Rva006A1790Event : public AudioEventRTS, public BfmeBaseASCa
{
public:
	Rva006A1790Event( const AsciiString &eventName, int objectID ) : AudioEventRTS( eventName, objectID ) {}
};

class Rva006A1790EventRef
{
public:
	Rva006A1790EventRef &operator=( Rva006A1790Event *ptr );
	Rva006A1790Event *operator->( void ) const { return m_ptr; }
	Rva006A1790Event *get( void ) const { return m_ptr; }
	Rva006A1790Event *m_ptr;
};

// PlayingAudio as MilesAudioManagerAllocatePlayingAudio.cpp models it, plus
// the fields the save code reads and writes.
class PlayingAudio
{
public:
	virtual ~PlayingAudio();
	void Add_Ref( void ) { InterlockedIncrement( &m_refCount ); }
	void Release_Ref( void )
	{
		if ( InterlockedDecrement( &m_refCount ) <= 0 )
			delete this;
	}

	long m_refCount;
	void *m_milesHandle;
	Int m_type;
	Int m_status;
	Rva006A1790EventRef m_event;
	char m_pad18[0x21];
	Bool m_39;
	char m_pad3a[2];
	Bool m_3c;
	char m_pad3d[3];
};

class PlayingAudioRef
{
public:
	PlayingAudioRef( void ) : m_ptr( 0 ) {}
	PlayingAudioRef( const PlayingAudioRef &that ) : m_ptr( that.m_ptr )
	{
		if ( m_ptr )
			m_ptr->Add_Ref();
	}
	~PlayingAudioRef( void )
	{
		if ( m_ptr )
			m_ptr->Release_Ref();
	}
	PlayingAudioRef &assign00696810( const PlayingAudioRef &that );	///< the counted assignment
	void clear( void )
	{
		if ( m_ptr )
		{
			m_ptr->Release_Ref();
			m_ptr = 0;
		}
	}
	PlayingAudio *operator->( void ) const { return m_ptr; }
	PlayingAudio *m_ptr;
};

class Rva006AD590Owner { public: void bfmeAdjustPriorityAndVolume( AudioEventRTS *event ); };
class Ref006AE2C0;

// Destructor of a queued request, retail 0x006912A0.
class BfmeHostESG { public: ~BfmeHostESG( void ); };

// The +0x4C request list and +0x50 pointer-keyed request set, as in
// RequestFlags006A6B40.cpp.
struct AudioRequest006A6B40
{
	unsigned int dword00;
	AudioEventRTS *event04;
	unsigned int hash08;
};
struct RequestHash006A6B40
{
	unsigned int operator()( const AudioRequest006A6B40 *p ) const
	{
		if ( !p )
			return 0;
		return p->hash08;
	}
};
class RequestTable006A6B40 : public _STL::hash_set<AudioRequest006A6B40 *, RequestHash006A6B40>
{
public:
	iterator findHandle( UnsignedInt handle );
};
typedef _STL::list<AudioRequest006A6B40 *> RequestList006A6B40;

struct Rva006A4630Value { UnsignedInt m_handle; };
typedef _STL::map<UnsignedInt, Rva006A4630Value> HandleMap006A4630;

class MilesAudioManager
{
public:
	virtual void slot00( void ); virtual void slot04( void ); virtual void slot08( void ); virtual void slot0C( void );
	virtual void slot10( void ); virtual void slot14( void ); virtual void slot18( void ); virtual void slot1C( void );
	virtual void slot20( void ); virtual void slot24( void ); virtual void slot28( void ); virtual void slot2C( void );
	virtual void slot30( void ); virtual void slot34( void ); virtual void slot38( void ); virtual void slot3C( void );
	virtual void slot40( void ); virtual void slot44( void ); virtual void slot48( void ); virtual void slot4C( void );
	virtual void slot50( void ); virtual void slot54( void ); virtual void slot58( void ); virtual void slot5C( void );
	virtual void slot60( void ); virtual void slot64( void ); virtual void slot68( void ); virtual void slot6C( void );
	virtual void slot70( void ); virtual void slot74( void ); virtual void slot78( void ); virtual void slot7C( void );
	virtual void slot80( void ); virtual void slot84( void ); virtual void slot88( void ); virtual void slot8C( void );
	virtual void slot90( void ); virtual void slot94( void ); virtual void slot98( void ); virtual void slot9C( void );
	virtual void slotA0( void ); virtual void slotA4( void ); virtual void slotA8( void );
	virtual void slot0AC( AudioEventRTS *event );

	void rva006AEF20( Xfer *xfer, PlayingAudioRef *audio, XferVersion *version );
	PlayingAudioRef allocatePlayingAudio( void );
	void start( const Ref006AE2C0 &audio, Real position );

private:
	char m_pad004[0x48];
	RequestList006A6B40 m_requests;			///< +0x04c
	RequestTable006A6B40 m_requestTable;	///< +0x050
	char m_pad064[0x20];
	Int m_084;								///< the next playing handle
	char m_pad088[0x8d8];
	void *m_digitalHandle960;				///< +0x960
	char m_pad964[0x190];
	HandleMap006A4630 m_mapaf4;				///< saved handle to new handle
};

void MilesAudioManager::rva006AEF20( Xfer *xfer, PlayingAudioRef *audio, XferVersion * /*version*/ )
{
	if ( xfer->isLoading() )
	{
		audio->assign00696810( allocatePlayingAudio() );
		(*audio)->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
	}
	(*audio)->m_event->rva000B2B50( xfer );
	xfer->xferBool( &(*audio)->m_39 );

	if ( xfer->isLoading() )
	{
		slot0AC( (*audio)->m_event.get() );
		((Rva006AD590Owner *)this)->bfmeAdjustPriorityAndVolume( (*audio)->m_event.get() );

		Real position;
		Int loops;
		UnsignedInt handle;
		xfer->xferReal( &position );
		xfer->xferInt( &loops );
		xfer->xferUnsignedInt( &handle );
		if ( !(*audio)->m_event->m_08 )
		{
			audio->clear();
			return;
		}
		if ( (*audio)->m_event->getInfo()->m_84 == 0 && (*audio)->m_event->m_68 != -1 && loops > 0 )
			(*audio)->m_event->m_68 = loops;
		(*audio)->m_3c = true;

		UnsignedInt id = m_084++;
		Rva006A4630Value value;
		value.m_handle = id;
		_STL::pair<HandleMap006A4630::iterator, bool> result =
			m_mapaf4.insert( HandleMap006A4630::value_type( handle, value ) );
		if ( !result.second )
		{
			// The saved handle already has a new one: drop what is queued for it.
			id = result.first->second.m_handle;
			for ( RequestList006A6B40::iterator it = m_requests.begin(); it != m_requests.end(); )
			{
				AudioRequest006A6B40 *request = *it;
				// Read through the iterator so deletion retains its null guard.
				AudioEventRTS *event = (*it)->event04;
				if ( event && event->m_0c == id )
				{
					it = m_requests.erase( it );
					delete (BfmeHostESG *)request;
				}
				else
					++it;
			}
			RequestTable006A6B40::iterator found = m_requestTable.findHandle( id );
			if ( found != m_requestTable.end() )
			{
				typedef BfmeHostESG Removed;	// the request's destructor
				Removed *removed = reinterpret_cast<Removed *>( *found );
				m_requestTable.erase( found );
				delete removed;
			}
		}

		(*audio)->m_event->setPlayingHandle( id );
		(*audio)->m_event->generatePlayInfo();
		(*audio)->m_event->bfmeGenerateFilename();
		AsciiString filename = (*audio)->m_event->getFilename();
		(*audio)->m_milesHandle = AIL_open_stream( m_digitalHandle960, filename.str(), 0 );
		(*audio)->m_type = 3;
		start( *(const Ref006AE2C0 *)audio, position );
	}
	else
	{
		Int length;
		Int current;
		AIL_stream_ms_position( (*audio)->m_milesHandle, &length, &current );
		Real position;
		if ( length <= 0 )
			position = 0.0f;
		else
			position = (Real)current / length;
		xfer->xferReal( &position );
		Int loops = AIL_stream_loop_count( (*audio)->m_milesHandle );
		xfer->xferInt( &loops );
		UnsignedInt handle = (*audio)->m_event->m_0c;
		xfer->xferUnsignedInt( &handle );
	}
}
