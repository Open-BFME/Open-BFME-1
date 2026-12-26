// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// Retail 0x006A3200, 71 bytes, between MilesAudioManager's sample-pool
// initialisers.  For kind >= 5 it passes its own `this` to ILT 0x00023F79
// (0x006955C0, ledger ?createVideoPlayer@W3DGameClient) for a fresh 0x18-byte
// entry, stamps +0x8 with the kind and +0x0 with 1, and
// push_backs it onto an STLport list at +0x4C.  No caller, vtable slot or
// string names the owner, so the names keep the address.  Retail's early
// ESI/EDI saves come from STLport list::push_back with exceptions off; a
// hand-written node insertion shrink-wraps them past the guard.

#define _STLP_NO_EXCEPTIONS 1
#include <list>

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds );
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex( void *handle );
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(
	long volatile *value );
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value );

class AsciiString;

extern const AsciiString Rva01336E50EmptyString;
// 0x01336E50 is the object Rva00C6DC10StaticInit.cpp defines without const.
#pragma comment(linker, "/alternatename:?Rva01336E50EmptyString@@3VAsciiString@@B=?Rva01336E50EmptyString@@3VAsciiString@@A")

class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &eventName, int objectID );
	AudioEventRTS( const AudioEventRTS &right );
	virtual ~AudioEventRTS();
	unsigned int getSoundClass( void ) const;
	void setIsLogicalAudio( bool isLogicalAudio );
	void setPlayingHandle( unsigned int handle );
	void bfmeGenerateFilename( void );
	void generatePlayInfo( void );

	char m_unmodelled04[ 0x28 - 4 ];
	int m_field28;
	char m_unmodelled2C[ 0x58 - 0x2C ];
	int m_field58;
	char m_unmodelled5C[ 0x64 - 0x5C ];
	int m_field64;
	char m_unmodelled68[ 0x70 - 0x68 ];
};

// The ledger's name for the 0x000B3BC0 getter of AudioEventRTS+0x58.
class BfmeThingDDE
{
public:
	int bfmeGoDDE( void );
};

// The ledger's name for the 0x000B21A0 setter of AudioEventRTS+0x28.
struct Rva000B21A0Object
{
	void setValue( unsigned int value );
};

// Counted base shared with PlayingAudio (PlayingAudioDestructor.cpp).
class BfmeBaseASCa
{
public:
	BfmeBaseASCa() : m_refCount( 0 ) {}
	virtual ~BfmeBaseASCa() {}

	void Add_Ref( void )
	{
		InterlockedIncrement( &m_refCount );
	}

	void Release_Ref( void )
	{
		if( InterlockedDecrement( &m_refCount ) <= 0 )
			delete this;
	}

private:
	long m_refCount;
};

// The counted base sits at +0x70, after the AudioEventRTS part that
// getSoundClass receives unadjusted.
class Rva006A1790Event : public AudioEventRTS, public BfmeBaseASCa
{
public:
	Rva006A1790Event( const AsciiString &eventName, int objectID ) :
		AudioEventRTS( eventName, objectID )
	{
	}

	Rva006A1790Event( const AudioEventRTS &right ) : AudioEventRTS( right )
	{
	}
};

class Rva006A1790EventRef
{
public:
	Rva006A1790EventRef( Rva006A1790Event *ptr ) : m_ptr( ptr )
	{
		if( m_ptr )
			m_ptr->Add_Ref();
	}

	Rva006A1790EventRef( const Rva006A1790EventRef &other ) : m_ptr( other.m_ptr )
	{
		if( m_ptr )
			m_ptr->Add_Ref();
	}

	~Rva006A1790EventRef( void )
	{
		if( m_ptr )
			m_ptr->Release_Ref();
	}

	Rva006A1790EventRef &operator=( const Rva006A1790EventRef &other )
	{
		if( this != &other )
		{
			if( other.m_ptr )
				other.m_ptr->Add_Ref();
			if( m_ptr )
				m_ptr->Release_Ref();
			m_ptr = other.m_ptr;
		}
		return *this;
	}

	// Retail 0x0069B4B0 (ILT 0x0003355F) leaves no result in eax, so there is
	// no return statement. The body stays visible: the callers' registers
	// depend on it.
#pragma warning( push )
#pragma warning( disable : 4716 )
	Rva006A1790EventRef &operator=( Rva006A1790Event *ptr )
	{
		if( ptr != m_ptr )
		{
			if( m_ptr )
			{
				m_ptr->Release_Ref();
				m_ptr = 0;
			}
			m_ptr = ptr;
			if( m_ptr )
				m_ptr->Add_Ref();
		}
	}
#pragma warning( pop )

	Rva006A1790Event *operator->( void ) const { return m_ptr; }

private:
	Rva006A1790Event *m_ptr;
};

struct Rva006A3200Entry
{
	unsigned int m_state;
	Rva006A1790EventRef m_event;
	unsigned int m_kind;
	unsigned char m_unmodelled0C[ 4 ];
	bool m_flag10;
	unsigned char m_unmodelled11;
	bool m_flag12;
	bool m_flag13;
	bool m_flag14;
	unsigned char m_unmodelled15[ 3 ];
};

class VideoPlayerInterface;

// The ILT target's ledger name.  Its constructor stores no vtable, so the
// returned object is modelled only by the fields this body writes.
class W3DGameClient
{
	friend class Rva006A3200Owner;

protected:
	virtual VideoPlayerInterface *createVideoPlayer();
};

class Rva006A3200Owner
{
public:
	bool pushEventEntry( const Rva006A1790EventRef &event, int mode );
	void pushNewEvent( unsigned int value28, int value64, int handle, int logical );
	void pushNewEvent2( unsigned int value28, int value64, int handle );
	void pushNewEvent5( unsigned int value28, int value64, int handle );
	void pushNewEvent6( unsigned int value28, int value64, int handle, int logical );
	void pushNewEvent7( unsigned int value28, int value64, int handle );
	Rva006A1790EventRef newEventCopy( const AudioEventRTS *source );

	void pushNewEntry( unsigned int kind );

private:
	char m_unmodelled[ 0x4C ];
	_STL::list<Rva006A3200Entry *> m_entries;
	char m_unmodelled50[ 0x84 - 0x50 ];
	unsigned int m_nextHandle;
	char m_unmodelled88[ 0x63C - 0x88 ];
	unsigned int m_classMask63C[ 3 ];
	unsigned int m_classMask648[ 3 ];
	char m_unmodelled654[ 0x95C - 0x654 ];
	void *m_mutex;
};

class Rva006A1890ScopedMutex
{
public:
	__forceinline Rva006A1890ScopedMutex( void *mutex )
	{
		m_held = 0;
		m_mutex = mutex;
		unsigned long status = WaitForSingleObject( m_mutex, 0xFFFFFFFFu );
		if( status != 0x102u )
			m_held = 1;
	}

	__forceinline ~Rva006A1890ScopedMutex( void )
	{
		if( m_held )
		{
			ReleaseMutex( m_mutex );
			m_held = 0;
		}
	}

private:
	void *m_mutex;
	unsigned char m_held;
};

// Retail 0x006A1790, 195 bytes: the same entry source and list as
// 0x006A3200, with the entry holding a counted event reference whose
// sound class is tested against two per-index masks.
bool Rva006A3200Owner::pushEventEntry( const Rva006A1790EventRef &event, int mode )
{
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_event = event;
	entry->m_state = 0;
	if( mode == 1 )
		entry->m_flag14 = true;
	unsigned int soundClass = event->getSoundClass();
	if( m_classMask63C[ event->m_field28 ] & soundClass )
		entry->m_flag12 = true;
	if( m_classMask648[ event->m_field28 ] & soundClass )
		entry->m_flag13 = true;
	m_entries.push_back( entry );
	return true;
}

void Rva006A3200Owner::pushNewEntry( unsigned int kind )
{
	if( kind < 5 )
		return;
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_kind = kind;
	entry->m_state = 1;
	m_entries.push_back( entry );
}

// Retail 0x006A1890, 360 bytes: under the +0x95C mutex, a type-4 entry
// takes a freshly built counted event (constructor as at 0x00694A00).
void Rva006A3200Owner::pushNewEvent( unsigned int value28, int value64, int handle, int logical )
{
	Rva006A1890ScopedMutex lock( m_mutex );
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_state = 4;
	entry->m_flag10 = handle == 0;
	entry->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
	entry->m_event->setIsLogicalAudio( logical == 0 );
	( (Rva000B21A0Object *)entry->m_event.operator->() )->setValue( value28 );
	entry->m_event->m_field64 = value64;
	m_entries.push_back( entry );
}

// Retail 0x006A1A60, 342 bytes: 0x006A1890 with entry type 2 and no logical flag.
void Rva006A3200Owner::pushNewEvent2( unsigned int value28, int value64, int handle )
{
	Rva006A1890ScopedMutex lock( m_mutex );
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_state = 2;
	entry->m_flag10 = handle == 0;
	entry->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
	( (Rva000B21A0Object *)entry->m_event.operator->() )->setValue( value28 );
	entry->m_event->m_field64 = value64;
	m_entries.push_back( entry );
}

// Retail 0x006A3410, 342 bytes: 0x006A1890 with entry type 5 and no logical flag.
void Rva006A3200Owner::pushNewEvent5( unsigned int value28, int value64, int handle )
{
	Rva006A1890ScopedMutex lock( m_mutex );
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_state = 5;
	entry->m_flag10 = handle == 0;
	entry->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
	( (Rva000B21A0Object *)entry->m_event.operator->() )->setValue( value28 );
	entry->m_event->m_field64 = value64;
	m_entries.push_back( entry );
}

// Retail 0x006A35C0, 360 bytes: 0x006A1890 with entry type 6, setting the
// +0x28 value before the logical flag.
void Rva006A3200Owner::pushNewEvent6( unsigned int value28, int value64, int handle, int logical )
{
	Rva006A1890ScopedMutex lock( m_mutex );
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_state = 6;
	entry->m_flag10 = handle == 0;
	entry->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
	( (Rva000B21A0Object *)entry->m_event.operator->() )->setValue( value28 );
	entry->m_event->setIsLogicalAudio( logical == 0 );
	entry->m_event->m_field64 = value64;
	m_entries.push_back( entry );
}

// Retail 0x006A3260, 342 bytes: 0x006A1890 with entry type 7 and no logical flag.
void Rva006A3200Owner::pushNewEvent7( unsigned int value28, int value64, int handle )
{
	Rva006A1890ScopedMutex lock( m_mutex );
	Rva006A3200Entry *entry = (Rva006A3200Entry *)
		( (W3DGameClient *)this )->W3DGameClient::createVideoPlayer();
	entry->m_state = 7;
	entry->m_flag10 = handle == 0;
	entry->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
	( (Rva000B21A0Object *)entry->m_event.operator->() )->setValue( value28 );
	entry->m_event->m_field64 = value64;
	m_entries.push_back( entry );
}

// Retail 0x0069A0D0, 269 bytes: copies the source into a new counted event,
// gives it the next handle from +0x84, and writes the copy's +0x58 value
// back into the source, as Zero Hour's addAudioEvent does inline.
Rva006A1790EventRef Rva006A3200Owner::newEventCopy( const AudioEventRTS *source )
{
	Rva006A1790EventRef event = new Rva006A1790Event( *source );
	event->setPlayingHandle( m_nextHandle++ );
	event->bfmeGenerateFilename();
	( (AudioEventRTS *)source )->m_field58 =
		( (BfmeThingDDE *)event.operator->() )->bfmeGoDDE();
	event->generatePlayInfo();
	return event;
}
