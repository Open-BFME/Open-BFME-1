// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// ?DoXfer@MilesAudioManager@@MAEXAAVXfer@@@Z @0x006B4D30: saves and loads the
// audio state: view types, active music systems, trigger areas, reverb room,
// playing music streams and the music stacks. The steps follow Open BFME 2,
// MilesAudioManager::xfer (0x0005E3E5). Snapshot slot 3, reached through the
// +0x08 subobject.
//
// The compiler keeps the local ThingRef in a register across the
// per-stream call, so it saw that no callee keeps the reference's address. The
// bodies of rva006AEF20, start and the counted assignment are therefore in this
// file, inside the classes and out of line.
#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <deque>
#include <hash_set>
#include <list>
#include <map>
#include <stddef.h>
#include <vector>

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;
typedef float Real;

class UnicodeString : private StringBase<unsigned short>
{
public:
	UnicodeString(void) : StringBase<unsigned short>() {}
	UnicodeString(const UnicodeString &source) : StringBase<unsigned short>(source) {}
	UnicodeString &operator=(const UnicodeString &source) { set(source); return *this; }
	~UnicodeString(void) {}
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);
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
	virtual bool isLoading(void);
	virtual void slot02();
	virtual bool isCRC(void);
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual Xfer &xferVersion(XferVersion &version);
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual Xfer &xferReal(float &value);
	virtual void slot28();
	virtual Xfer &xferUnsignedInt(unsigned int &value);
	virtual Xfer &xferInt(int &value);
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual Xfer &xferBool(bool &value);
	virtual Xfer &xferUser(const char *name, void *value, int size);
};

struct Rva006B4D30Info
{
	char m_pad00[0x3c];
	UnsignedInt m_control;
	char m_pad40[0x7c - 0x40];
	Real m_7c;
	Real m_80;
	Int m_84;
	char m_pad88[4];
	void *m_8c;
	void *m_90;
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
	char m_pad10[0x18];
	Int m_28;
	char m_pad2c[0x1d];
	Bool m_49;
	char m_pad4a[0x1a];
	Int m_64;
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
		int left = InterlockedDecrement( &m_refCount );
		if ( left <= 0 )
			delete this;
	}
	Bool paused( void ) const { return m_39 || m_3a || m_3b || m_3c; }

	long m_refCount;
	void *m_milesHandle;
	Int m_type;
	Int m_status;
	Rva006A1790EventRef m_event;
	char m_pad18[0x1c];
	Bool m_34;
	char m_pad35[4];
	Bool m_39;
	Bool m_3a;
	Bool m_3b;
	Bool m_3c;
	char m_pad3d[3];
};

// Counted reference to a PlayingAudio, under the element name the ledger has for
// the deque append at 0x006A7DF0.
class ThingRef
{
public:
	ThingRef( void ) : m_ptr( 0 ) {}
	ThingRef( const ThingRef &that ) : m_ptr( that.m_ptr )
	{
		if ( m_ptr )
			m_ptr->Add_Ref();
	}
	~ThingRef( void ) { set( 0 ); }

	void set( PlayingAudio *p )
	{
		if ( p )
			p->Add_Ref();
		if ( m_ptr )
			m_ptr->Release_Ref();
		m_ptr = p;
	}
	/// the counted assignment, retail 0x00696810
	__declspec(noinline) ThingRef &rva00696810( const ThingRef &that )
	{
		if ( this != &that )
		{
			if ( that.m_ptr )
				that.m_ptr->Add_Ref();
			if ( m_ptr )
				m_ptr->Release_Ref();
			m_ptr = that.m_ptr;
		}
		return *this;
	}
	void clear( void )
	{
		if ( m_ptr )
		{
			m_ptr->Release_Ref();
			m_ptr = 0;
		}
	}
	PlayingAudio *get( void ) const { return m_ptr; }
	operator PlayingAudio *( void ) const { return m_ptr; }
	PlayingAudio *operator->( void ) const { return m_ptr; }
	PlayingAudio *m_ptr;
};

class Rva006AD590Owner { public: void bfmeAdjustPriorityAndVolume( AudioEventRTS *event ); };
// The name the start pin at 0x006AE2C0 uses for the same reference.
class Ref006AE2C0
{
public:
	const ThingRef &get( void ) const { return *(const ThingRef *)this; }
	void *m_ptr;
};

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
extern "C" void __identifier("?make@Rva006A1650Maker@@QAEPAUSelfPair006A1650@@PAU2@PAX@Z")() throw(...);
class RequestTable006A6B40 : public _STL::hash_set<AudioRequest006A6B40 *, RequestHash006A6B40>
{
public:
	__forceinline iterator findHandle( UnsignedInt handle )
	{
		union { void (*symbol)(); iterator (RequestTable006A6B40::*member)( UnsignedInt ); } call;
		call.symbol = &__identifier("?make@Rva006A1650Maker@@QAEPAUSelfPair006A1650@@PAU2@PAX@Z");
		return (this->*call.member)( handle );
	}
};
typedef _STL::list<AudioRequest006A6B40 *> RequestList006A6B40;

struct Rva006A4630Value { UnsignedInt m_handle; };
typedef _STL::map<UnsignedInt, Rva006A4630Value> HandleMap006A4630;

class Rva006ABC60
{
public:
	void xfer(Xfer *xfer);
	char m_bytes[0x1c4];
};

class Rva00695AB0Owner { public: void setRoomType(int type); };
class Rva006B2D80 { public: void method(void); };

Xfer *xferTree(Xfer *xfer, void *tree);
Xfer *xferUnicodeStringVector(Xfer *xfer, _STL::vector<UnicodeString> *strings);
Xfer *xferAsciiStringVector(Xfer *xfer, _STL::vector<AsciiString> *strings);

// Element of the vector whose insert is retail 0x006A7400.
struct Rva006A7400VolumePair { int m_id; float m_volume; };
struct VolumeGroup { char m_pad00[0xc]; int m_id; };
struct GroupVolumePair { VolumeGroup *m_group; float m_volume; };
struct NameTree { char m_bytes[0xc]; };

// Open BFME 2 has these four out of line at 0x00050C61 to 0x00050E81.
inline void XferAudioViewType(Xfer *xfer, void *value) { xfer->xferUser("AudioViewType", value, 4); }
inline void XferAudioViewTypeBits(Xfer *xfer, void *value) { xfer->xferUser("AudioViewTypeBits", value, 4); }
inline void XferMusicSystem(Xfer *xfer, void *value) { xfer->xferUser("MusicSystem", value, 4); }
inline void XferAudioAffect(Xfer *xfer, void *value) { xfer->xferUser("AudioAffect", value, 4); }

inline Xfer &operator==(Xfer &xfer, XferVersion &value) { return xfer.xferVersion(value); }
inline Xfer &operator==(Xfer &xfer, float &value) { return xfer.xferReal(value); }
inline Xfer &operator==(Xfer &xfer, unsigned int &value) { return xfer.xferUnsignedInt(value); }
inline Xfer &operator==(Xfer &xfer, int &value) { return xfer.xferInt(value); }
inline Xfer &operator==(Xfer &xfer, bool &value) { return xfer.xferBool(value); }

struct Rva006990E0Kind
{
	unsigned char m_pad0[0x3c];
	unsigned char m_flag;
	unsigned char m_pad3d[0x84 - 0x3d];
	unsigned int m_kind;
};

struct Rva006990E0Request
{
	unsigned char m_pad0[8];
	Rva006990E0Kind *m_kind;
	unsigned char m_pad0c[0x68 - 0xc];
	int m_value;
};

// Retail 0x006990E0, as in StartAudioStream006AE2C0.cpp.
static __declspec(noinline) int streamLoopCount006990E0(Rva006990E0Request *request)
{
	Rva006990E0Kind *kind = request->m_kind;
	if (kind == 0)
		return 1;

	switch (kind->m_kind)
	{
	case 0:
		{
			int value = request->m_value;
			if (value == -1)
				goto full;
			if (value >= 1)
				return value;
			return 1;
		}
	case 1:
	case 4:
		return (kind->m_flag & 1) ? 1000000 : 1;
	case 3:
full:
		return 1000000;
	default:
		return 1;
	}
}

extern "C" {
__declspec(dllimport) void __stdcall AIL_lock_mutex();
__declspec(dllimport) void __stdcall AIL_unlock_mutex();
__declspec(dllimport) void __stdcall AIL_set_stream_loop_count(void *, int);
__declspec(dllimport) void *__stdcall AIL_register_stream_callback(void *, void (__stdcall *)(void *));
__declspec(dllimport) void __stdcall AIL_set_stream_reverb_levels(void *, float, float);
__declspec(dllimport) void __stdcall AIL_set_stream_ms_position(void *, int);
__declspec(dllimport) void __stdcall AIL_pause_stream(void *, int);
}
extern void Gen_006a37b0(void);
extern void j_000071b7();
int GetGameClientRandomValue(int, int, char *, int);
class Rva006A8210Owner { public: void dispatch(int, int); };

struct BfmeHashValue { unsigned key; PlayingAudio *value; };
struct BfmeInsertResultE { void *node, *table; bool inserted; };
class Gen_006A0D50 { public: BfmeInsertResultE bfmeInsertUnique(const BfmeHashValue *); };
struct Table006AE2C0
{
	char data[0x10];
	unsigned count;
	void insert(const BfmeHashValue &entry)
	{
		resize(count + 1);
		((Gen_006A0D50 *)this)->bfmeInsertUnique(&entry);
	}
	void resize(unsigned n)
	{
		typedef void (Table006AE2C0::*Fn)(unsigned);
		union { void (__cdecl *raw)(); Fn member; } call;
		call.raw = j_000071b7;
		(this->*call.member)(n);
	}
};
class MilesLock006AE2C0
{
	bool locked;
public:
	MilesLock006AE2C0() { AIL_lock_mutex(); locked = true; }
	~MilesLock006AE2C0() { if (locked) AIL_unlock_mutex(); }
};

class MilesAudioScopedMutex
{
public:
	__forceinline MilesAudioScopedMutex(void *mutex)
	{
		m_held = 0;
		m_mutex = mutex;
		if (WaitForSingleObject(m_mutex, 0xFFFFFFFFu) != 0x102u)
			m_held = 1;
	}
	__forceinline ~MilesAudioScopedMutex(void)
	{
		if (m_held)
		{
			ReleaseMutex(m_mutex);
			m_held = 0;
		}
	}

private:
	void *m_mutex;
	unsigned char m_held;
};

// The list of the same references. Its clear is retail 0x0069E7A0; the thunk table
// contradicts ThingRef and PlayingAudioRef as the element name.
class Rva0069E7A0AudioRef
{
public:
	Rva0069E7A0AudioRef( void ) : m_ptr( 0 ) {}
	Rva0069E7A0AudioRef( const Rva0069E7A0AudioRef &that ) : m_ptr( that.m_ptr )
	{
		if ( m_ptr )
			m_ptr->Add_Ref();
	}
	~Rva0069E7A0AudioRef( void ) { set( 0 ); }

	void set( PlayingAudio *p )
	{
		if ( p )
			p->Add_Ref();
		if ( m_ptr )
			m_ptr->Release_Ref();
		m_ptr = p;
	}
	void clear( void )
	{
		if ( m_ptr )
		{
			m_ptr->Release_Ref();
			m_ptr = 0;
		}
	}
	PlayingAudio *get( void ) const { return m_ptr; }
	operator PlayingAudio *( void ) const { return m_ptr; }
	PlayingAudio *operator->( void ) const { return m_ptr; }
	PlayingAudio *m_ptr;
};
typedef _STL::list<Rva0069E7A0AudioRef> PlayingAudioList;
typedef _STL::deque<ThingRef> PlayingAudioDeque;

class SnapshotPart
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual const char *getName(void);
	virtual void DoXfer(Xfer &transfer) = 0;
};

class AudioManagerPart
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

	int m_004;
};

class MilesAudioManager : public AudioManagerPart, public SnapshotPart
{
public:
	ThingRef allocatePlayingAudio( void );
	/// retail 0x006AE2C0, exact in StartAudioStream006AE2C0.cpp
	__declspec(noinline) void start( const Ref006AE2C0 &audio, Real fraction )
	{
		const ThingRef &ref = audio.get();
		Rva006A1790Event *&event = ref->m_event.m_ptr;
		void *stream = ref->m_milesHandle;
		Rva006B4D30Info *&info = event->m_08;
		{
			MilesLock006AE2C0 lock;
			BfmeHashValue entry = {(unsigned)stream, ref.m_ptr};
			m_tableb30.insert(entry);
		}
		AIL_set_stream_loop_count(stream, streamLoopCount006990E0((Rva006990E0Request *)(AudioEventRTS *)event));
		AIL_register_stream_callback(stream, (void (__stdcall *)(void *))Gen_006a37b0);
		if (m_633) AIL_set_stream_reverb_levels(ref->m_milesHandle, ref->m_event->m_08->m_80, ref->m_event->m_08->m_7c);
		else AIL_set_stream_reverb_levels(ref->m_milesHandle, 1.0f, 0.0f);
		int position;
		if (fraction >= 0.0f && fraction <= 1.0f) {
			int length = -1; AIL_stream_ms_position(stream, &length, 0);
			position = (int)(length * fraction);
			if (length - position < 6000) { position = length - 6000; if (position < 0) position = 0; }
			AIL_set_stream_ms_position(stream, position);
		} else if (info->m_control & 4) {
			int length = -1; AIL_stream_ms_position(stream, &length, 0);
			position = GetGameClientRandomValue(0, length - 1, "F:\\bfme\\Code\\gameenginedevice\\Source\\MilesAudioDevice\\MilesAudioManager.cpp", 0x2a50);
			AIL_set_stream_ms_position(stream, position);
		} else AIL_set_stream_ms_position(stream, 0);
		if (ref->m_event->m_28 != 2 && ref->m_event->m_28 != m_audioViewType) ref->m_3b = true;
		else ref->m_3b = false;
		if (info->m_84 == 0) {
			int index = event->m_28;
			int sub = event->m_64;
			if (sub == m_musicSystem[index]) {
				m_ad0[index].rva00696810(ref);
			} else m_deques9d4[index][sub].push_back(ref);
			return;
		}
		if (info->m_8c != info->m_90) ((Rva006A8210Owner *)this)->dispatch((int)&info, event->m_28);
		m_playingStreams.push_back((const Rva0069E7A0AudioRef &)ref);
		AIL_pause_stream(stream, ref->paused());
	}

	/// retail 0x006AEF20: saves or loads one playing stream
	__declspec(noinline) void rva006AEF20( Xfer *xfer, ThingRef *audio, XferVersion * /*version*/ )
	{
		if ( xfer->isLoading() )
		{
			audio->rva00696810( allocatePlayingAudio() );
			(*audio)->m_event = new Rva006A1790Event( Rva01336E50EmptyString, 0 );
		}
		(*audio)->m_event->rva000B2B50( xfer );
		xfer->xferBool( (*audio)->m_39 );

		if ( xfer->isLoading() )
		{
			slot0AC( (*audio)->m_event.get() );
			((Rva006AD590Owner *)this)->bfmeAdjustPriorityAndVolume( (*audio)->m_event.get() );

			Real position;
			Int loops;
			UnsignedInt handle;
			xfer->xferReal( position );
			xfer->xferInt( loops );
			xfer->xferUnsignedInt( handle );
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
			AIL_stream_ms_position( (*audio)->m_milesHandle,  &length, &current );
			Real position;
			if ( length <= 0 )
				position = 0.0f;
			else
				position = (Real)current / length;
			xfer->xferReal( position );
			Int loops = AIL_stream_loop_count( (*audio)->m_milesHandle );
			xfer->xferInt( loops );
			UnsignedInt handle = (*audio)->m_event->m_0c;
			xfer->xferUnsignedInt( handle );
		}
	}

protected:
	virtual void DoXfer( Xfer &transfer );

private:
	char m_pad00c[0x44 - 0xc];
	float m_44;
	unsigned int m_48;
	RequestList006A6B40 m_requests;
	RequestTable006A6B40 m_requestTable;
	char m_pad064[0x84 - 0x64];
	Int m_084;
	char m_pad088[0xb8 - 0x88];
	Rva006ABC60 m_music[3];
	int m_audioViewType;
	char m_pad608[0x61c - 0x608];
	int m_audioViewTypeBits;
	char m_pad620[0x631 - 0x620];
	bool m_631;
	char m_632;
	bool m_633;
	char m_634[2];
	bool m_636;
	bool m_637;
	int m_638;
	int m_audioAffect[3];
	char m_pad648[0x95c - 0x648];
	void *m_mutex;
	void *m_digitalHandle960;
	char m_pad964[0x980 - 0x964];
	_STL::vector<UnicodeString> m_980;
	_STL::vector<AsciiString> m_98c;
	NameTree m_998[3];
	char m_pad9bc[0x9d0 - 0x9bc];
	PlayingAudioList m_playingStreams;
	PlayingAudioDeque m_deques9d4[3][2];
	void *getMutex( void ) { return m_mutex; }
	int m_musicSystem[3];
	ThingRef m_ad0[3];
	_STL::vector<GroupVolumePair> m_adc;
	_STL::vector<Rva006A7400VolumePair> m_ae8;
	HandleMap006A4630 m_mapaf4;
	char m_padb00[0xb30 - 0xb00];
	Table006AE2C0 m_tableb30;
	char m_padb44[0xb54 - 0xb44];
	int m_roomType;
	char m_padb58[0xb70 - 0xb58];
	bool m_b70;
};

void MilesAudioManager::DoXfer(Xfer &transfer)
{
	Xfer *xfer = &transfer;
	if (xfer->isCRC())
		return;

	MilesAudioScopedMutex guard(getMutex());
	if (xfer->isLoading())
	{
		m_637 = true;
		m_638 = 0;
	}

	XferVersion version;
	version.m_version = 1;
	version.m_currentVersion = 4;
	*xfer == version;

	int audioViewType = m_audioViewType;
	XferAudioViewType(xfer, &m_audioViewType);
	if (audioViewType != m_audioViewType)
		m_631 = true;
	XferAudioViewTypeBits(xfer, &m_audioViewTypeBits);
	*xfer == m_633;

	int i;
	for (i = 0; i < 3; ++i)
	{
		if (i == 2 && version.m_currentVersion >= 3 && !m_b70)
			continue;
		int *musicSystem = &m_musicSystem[i];
		XferMusicSystem(xfer, musicSystem);
		m_music[i].xfer(xfer);
		xferTree(xfer, &m_998[i]);
		if (version.m_currentVersion >= 4)
		{
			int *audioAffect = &m_audioAffect[i];
			XferAudioAffect(xfer, audioAffect);
		}
	}

	if (xfer->isLoading())
	{
		m_ae8.clear();
		int count;
		*xfer == count;
		while (count)
		{
			Rva006A7400VolumePair pair;
			*xfer == pair.m_id;
			*xfer == pair.m_volume;
			m_ae8.push_back(pair);
			--count;
		}
		m_636 = true;
	}
	else
	{
		int count = m_adc.size();
		*xfer == count;
		for (_STL::vector<GroupVolumePair>::iterator it = m_adc.begin(); it != m_adc.end(); ++it)
		{
			int id = it->m_group->m_id;
			*xfer == id;
			float volume = it->m_volume;
			*xfer == volume;
		}
	}

	*xfer == m_roomType;
	if (xfer->isLoading())
		((Rva00695AB0Owner *)this)->setRoomType(m_roomType);
	if (version.m_currentVersion >= 2)
		*xfer == m_48;
	else
		m_48 = (unsigned int)-1;
	m_44 = 0;

	if (xfer->isLoading())
	{
		int count;
		*xfer == count;
		for (int n = 0; n < count; ++n)
		{
			ThingRef playing;
			rva006AEF20(xfer, &playing, &version);
			((Rva006B2D80 *)this)->method();
			// No effect on behavior; it settles the operand order of the copy loop above.
			if (playing)
				continue;
		}

		for (i = 0; i < 3; ++i)
		{
			if (i == 2 && version.m_currentVersion >= 3 && !m_b70)
				continue;
			for (int j = 0; j < 2; ++j)
			{
				int oldSize = m_deques9d4[i][j].size();
				int queueCount;
				*xfer == queueCount;
				for (int n = 0; n < queueCount; ++n)
				{
					ThingRef playing;
					rva006AEF20(xfer, &playing, &version);
					if (playing.get() && m_deques9d4[i][j].size() == oldSize)
						m_deques9d4[i][j].push_back(playing);
					oldSize = m_deques9d4[i][j].size();
				}
			}
		}

		for (i = 0; i < 3; ++i)
		{
			if (i == 2 && version.m_currentVersion >= 3 && !m_b70)
				continue;
			m_ad0[i].clear();
		}
		m_980.clear();
		m_98c.clear();
	}
	else
	{
		PlayingAudioList selected;
		for (PlayingAudioList::iterator it = m_playingStreams.begin(); it != m_playingStreams.end(); ++it)
		{
			Rva0069E7A0AudioRef &playing = *it;
			if (playing && playing->m_event.get() &&
				(playing->m_event->getInfo()->m_84 == 0 || playing->m_event->getInfo()->m_84 == 1) &&
				(playing->m_event->m_28 != 2 || m_b70) &&
				!playing->m_34 && !playing->m_event->m_49)
				selected.push_back(playing);
		}

		int count = selected.size();
		*xfer == count;
		for (it = selected.begin(); it != selected.end(); ++it)
		{
			ThingRef &playing = (ThingRef &)*it;
			rva006AEF20(xfer, &playing, &version);
		}

		for (i = 0; i < 3; ++i)
		{
			if (i == 2 && version.m_currentVersion >= 3 && !m_b70)
				continue;
			for (int j = 0; j < 2; ++j)
			{
				PlayingAudioDeque &queue = m_deques9d4[i][j];
				int queueCount = queue.size();
				*xfer == queueCount;
				for (PlayingAudioDeque::iterator it = queue.begin(); it != queue.end(); ++it)
				{
					ThingRef playing = *it;
					rva006AEF20(xfer, &playing, &version);
				}
			}
		}
	}

	xferUnicodeStringVector(xfer, &m_980);
	xferAsciiStringVector(xfer, &m_98c);
}
