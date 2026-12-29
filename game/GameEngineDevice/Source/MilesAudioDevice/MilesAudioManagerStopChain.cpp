// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB
// stlport
//
// MilesAudioManager bodies 0x006ABDA0..0x006AFD00 and 0x006B2230, kept in one TU in retail
// address order. Retail compiled them together: 0x006AFD00 passes the address
// of its local PlayingAudioRef to 0x006ADD50, which forwards it to 0x006ABFD0
// and 0x006ABDA0, and still keeps the ref pointer in ESI across the call; VC7.1
// only does that when every body that receives the address is visible here.
//
// Owner layout: MilesAudioManagerConstructor.cpp (+0x0C AudioSettings, +0x4C
// request list, +0x50 request set, +0x94 three vectors, +0x624 flag word,
// +0x9C8/+0x9CC/+0x9D0 PlayingAudioRef lists, +0x9D4 six deques, +0xAD0 three
// refs, +0xB00 worker). PlayingAudio/PlayingAudioRef copy the matched stopAudio
// sibling (MilesAudioManagerStopAudio.cpp). Method names stay address-derived.
//
// The +0x624 affect mask is a plain word; 0x006ADD50 clears its bit through a
// reference alias, as the matched sibling MilesAudioManagerRva006B86D0.cpp
// clears +0x61C/+0x624. That keeps retail's test-in-memory then reload.
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <vector>
#include <deque>

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *value);

// Callees whose ledger rows still carry placeholder owners are reached through
// their ILT thunks, as the matched siblings (SubmitAudioEvent006AD790.cpp,
// MilesAudioManagerRva006AF840.cpp) do.
extern void j_00023f79();
extern void j_000256cb();
extern void j_00005a42();
extern void j_0000fa1f();
extern void j_0004066f();
extern void j_00049c01();
extern void j_0003aa6c();
extern void j_000311bf();
extern void j_00001b77();
extern void j_00023911();
extern void j_0001ee7a();
extern void j_00023a38();
extern void j_00002f13();


extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_loop_count(void *stream, int count);
extern "C" __declspec(dllimport) void __stdcall AIL_start_stream(void *stream);
extern "C" __declspec(dllimport) void __stdcall AIL_pause_stream(void *stream, int onoff);
extern "C" __declspec(dllimport) void __stdcall AIL_lock_mutex(void);
extern "C" __declspec(dllimport) void __stdcall AIL_unlock_mutex(void);

// Loop count for a stream (Rva006990E0Weight.cpp): the request pointer is in EDX.
struct Rva006990E0Request;
int __fastcall rva006990E0(int unused, Rva006990E0Request *request);

class Rva006ABDA0Call
{
};

template <class Function>
__forceinline Function thunk006ABDA0(void (*raw)())
{
	union { void (*raw)(); Function member; } fn;
	fn.raw = raw;
	return fn.member;
}

// A by-value call through a thunk has to be written at the call site: VC7.1
// does not inline a wrapper that returns an object with a destructor.
#define THUNK_CALL006ABDA0(object, Function, raw) \
	(reinterpret_cast<Rva006ABDA0Call *>(object)->*thunk006ABDA0<Function>(raw))

template <typename T>
class StringBase
{
public:
	int compareNoCase(const StringBase<T> &other) const throw();
	bool isEmpty(void) const { return m_data == 0 || m_data->length == 0; }
	~StringBase() { releaseBuffer(); }

private:
	void releaseBuffer();

	struct Header
	{
		int references;
		unsigned short length;
		unsigned short capacity;
		T data[1];
	};

	Header *m_data;
};

class AsciiString : public StringBase<char>
{
};

extern "C" AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50EmptyString __identifier("?TheEmptyString@AsciiString@@2V1@A")
// Retail VA 0x0112E8B0 is the IEEE binary32 +infinity bits 0x7F800000.
// VC7.1 cannot spell this float with a literal. Its supported union-punning
// behavior lets consumers load the float view of a statically initialized
// four-byte object; both TUs declare the same object type, with no alias.
union Rva0112E8B0Value
{
    unsigned int bits;
    float value;
};
extern const Rva0112E8B0Value g_Va0112E8B0;
// Retail VA 0x0111BB98: bytes 55 55 05 42. The fcomp dword in
// RVA 0x006ABDA0 + 0xF9 proves this four-byte delay threshold.
float g_bfmeElapsedScale = 33.333332061767578125f;

// Refcounted base the event carries at +0x70 (Rva0069B4B0HandleAssignPtr.cpp).
class RefCountedEvent0070
{
public:
	virtual ~RefCountedEvent0070();

	void Add_Ref(void) { InterlockedIncrement(&m_refCount); }

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

private:
	long m_refCount;
};

struct Rva006B2FC0Sample
{
	char m_pad0[4];
	void *m_sample3D;
	char m_pad8[0x38];
};
struct Rva006B2FC0Volume
{
	char m_data[0x1c4];
};

struct AudioEventInfo
{
	char pad0[0x18];
	float m_18;					// +0x18
	char pad1c[0x34 - 0x1c];
	int m_priority;				// +0x34
	unsigned char m_type;		// +0x38
	char pad39[0x3c - 0x39];
	unsigned char m_control;	// +0x3c, bit 0 loops
	char pad3d[0x70 - 0x3d];
	float m_70;					// +0x70
	char pad74[0x7c - 0x74];
	float m_7c;					// +0x7c
	char pad80[0x84 - 0x80];
	int m_soundType;			// +0x84
};

class AudioEventRTS
{
public:
	void setIsLogicalAudio(bool value);
	bool isPositionalAudio(void) const;
	bool hasMoreLoops(void) const;
	void advanceNextPlayPortion(void);
	void bfmeGenerateFilename(void);

	// 0x000B2860 via ILT 0x00001B77.
	void rva000B2860(float low, float high)
	{
		typedef void (Rva006ABDA0Call::*Function)(float, float);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00001b77))(low, high);
	}
	// 0x000B21F0 via ILT 0x00023911: stores the next play portion.
	void rva000B21F0(int portion)
	{
		typedef void (Rva006ABDA0Call::*Function)(int);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00023911))(portion);
	}

	// ?clamp@AudioEventRTS@@QAEXMM@Z absent-from-retail
	void clamp(float low, float high)
	{
		typedef void (Rva006ABDA0Call::*Function)(float, float);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00001b77))(low, high);
	}

	int getViewType(void) const { return category28; }
	const AudioEventInfo *getAudioEventInfo(void) const { return m_eventInfo; }

	char pad0[8];
	AudioEventInfo *m_eventInfo;	// +0x08
	unsigned int m_playingHandle;	// +0x0c
	char pad10[0x28 - 0x10];
	int category28;					// +0x28
	char pad2c[0x44 - 0x2c];
	union { bool m_44; bool m_flag; };					// +0x44
	bool flag45;				// +0x45
	char pad46[0x54 - 0x46];
	float m_delay;					// +0x54
	char m_pad58[0x60 - 0x58];
	int portion60;						// +0x60, play portion
	int m_64;						// +0x64
	int loops68;						// +0x68
	AsciiString m_6c;				// +0x6c

	RefCountedEvent0070 *refCounted(void) { return reinterpret_cast<RefCountedEvent0070 *>(pad0 + 0x70); }
};


class AudioEventRef
{
public:
	AudioEventRef &operator=(const AudioEventRef &other)
	{
		if (this != &other)
		{
			if (other.ptr)
				other.ptr->refCounted()->Add_Ref();
			if (ptr)
				ptr->refCounted()->Release_Ref();
			ptr = other.ptr;
		}
		return *this;
	}

	AudioEventRTS *operator->(void) const { return ptr; }

	AudioEventRTS *get(void) const { return ptr; }
	AudioEventRTS *ptr;
};

struct Rva006910F0Target
{
	AsciiString m_name;
};

// PlayingAudio +0x18 / request +0x0C file handle; its bodies are reached
// through their ILT thunks (their ledger rows carry placeholder owners).
class Rva006910F0Handle
{
public:
	~Rva006910F0Handle(void);										// 0x00691130
	// 0x00691140 via ILT 0x0004066F.
	Rva006910F0Handle &operator=(const Rva006910F0Handle &other)
	{
		typedef Rva006910F0Handle &(Rva006ABDA0Call::*Function)(const Rva006910F0Handle &);
		return (reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_0004066f))(other);
	}


	// 0x00691080 via ILT 0x000311BF: drops the file.
	void rva00691080(void)
	{
		typedef void (Rva006ABDA0Call::*Function)();
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_000311bf))();
	}

	const AsciiString &getName(void) const
	{
		return m_file ? m_file->m_name : Rva01336E50EmptyString;
	}

	Rva006910F0Target *m_file;
};


class RefCountedPlayingAudio
{
public:
	virtual ~RefCountedPlayingAudio();

	void Add_Ref(void) { InterlockedIncrement(&m_refCount); }

	void Release_Ref(void)
	{
		long count = InterlockedDecrement(&m_refCount);
		if (count <= 0)
			delete this;
	}

private:
	long m_refCount;
};

class PlayingAudio : public RefCountedPlayingAudio
{
public:
	bool isPaused(void) const { return m_39 || m_3a || m_3b || m_3c; }
	bool &flag36(void) { return *(bool *)&pad36[0]; }
	bool &flag37(void) { return *(bool *)&pad36[1]; }
	bool &flag38(void) { return *(bool *)&pad36[2]; }
	void *m_milesHandle;			// +0x08
	int m_type;						// +0x0c
	volatile int m_status;			// +0x10
	AudioEventRef m_audioEventRTS;	// +0x14
	Rva006910F0Handle m_file;			// +0x18
	char m_pad1c[0x28 - 0x1c];
	float m_28;						// +0x28
	char pad2c[0x34 - 0x2c];
	bool m_34;						// +0x34
	bool m_35;						// +0x35
	char pad36[0x39 - 0x36];
	bool m_39;						// +0x39
	bool m_3a;						// +0x3a
	bool m_3b;						// +0x3b
	bool m_3c;						// +0x3c
	bool m_3d;						// +0x3d
};

class PlayingAudioRef
{
public:
	PlayingAudioRef(void) : ptr(0) {}
	PlayingAudioRef(const PlayingAudioRef &other) : ptr(other.ptr)
	{
		if (ptr)
			ptr->Add_Ref();
	}
	~PlayingAudioRef(void)
	{
		if (ptr)
			ptr->Release_Ref();
	}
	PlayingAudioRef &operator=(const PlayingAudioRef &other)
	{
		if (this != &other)
		{
			if (other.ptr)
				other.ptr->Add_Ref();
			if (ptr)
				ptr->Release_Ref();
			ptr = other.ptr;
		}
		return *this;
	}
	void clear(void)
	{
		if (ptr)
		{
			ptr->Release_Ref();
			ptr = 0;
		}
	}
	operator PlayingAudio *(void) const { return ptr; }
	PlayingAudio *operator->(void) const { return ptr; }

private:
	PlayingAudio *ptr;
};

struct AudioRequest006A6B40
{
	int m_request;					// +0x00
	AudioEventRef m_pendingEvent;	// +0x04
	unsigned int m_handleToInteractOn;	// +0x08
	Rva006910F0Handle m_file;			// +0x0c
	char m_10;
	bool m_11;
	bool m_12;
	bool m_13;
	int m_14;

	bool matches(unsigned int handle) const
	{
		if (m_pendingEvent.ptr)
			return m_pendingEvent.ptr->m_playingHandle == handle;
		return m_handleToInteractOn == handle;
	}
};

class BfmeHostESG
{
public:
	~BfmeHostESG(void);		// 0x006912A0, the request destructor
};

// 0x78-byte element of the three +0x94 vectors.
struct InlineEvent006AFD00
{
	char pad0[0xc];
	unsigned int m_handle;		// +0x0c
	char pad10[0x74 - 0x10];
	bool byte_74;					// +0x74
	char pad75[3];
};

// Result of the handle lookup 0x006A1650 in the +0x50 set.
struct Node006AFD00
{
	Node006AFD00 *m_next;
	AudioRequest006A6B40 *value;
};

struct SelfPair006A1650
{
	Node006AFD00 *m_node;
	void *m_table;
};

struct Rva006A0730InsertResult
{
	void *m_node;
	void *m_table;
	bool m_inserted;
};

// The +0x50 pointer-keyed request set; resize and insert_unique_noresize are
// reached through their ILT thunks.
class Rva006A43D0RequestTable
{
public:
	void insert(AudioRequest006A6B40 *const &value)
	{
		rva006A43D0(m_numElements + 1);
		Rva006A0730InsertResult result;
		rva006A0730(&result, value);
	}

	// resize, 0x006A43D0 via ILT 0x000256CB
	void rva006A43D0(unsigned int hint)
	{
		typedef void (Rva006ABDA0Call::*Function)(unsigned int);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_000256cb))(hint);
	}

	// insert_unique_noresize, 0x006A0730 via ILT 0x00005A42
	void rva006A0730(Rva006A0730InsertResult *result, AudioRequest006A6B40 *const &request)
	{
		typedef void (Rva006ABDA0Call::*Function)(Rva006A0730InsertResult *, AudioRequest006A6B40 *const &);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00005a42))(result, request);
	}

	// 0x006A1650 via ILT 0x0001EE7A: find the request for a handle.
	void rva006A1650(SelfPair006A1650 *found, unsigned int handle)
	{
		typedef void (Rva006ABDA0Call::*Function)(SelfPair006A1650 *, unsigned int);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_0001ee7a))(found, handle);
	}

	// 0x006A0810 via ILT 0x00023A38: erase the found node.
	void rva006A0810(SelfPair006A1650 *found)
	{
		typedef void (Rva006ABDA0Call::*Function)(SelfPair006A1650 *);
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00023a38))(found);
	}

private:
	char m_functors[4];
	void *m_buckets[3];
	unsigned int m_numElements;
};


// list<PlayingAudioRef>::erase stays out of line: 0x0069DBE0 via ILT 0x00020D24.
#pragma comment(linker, "/alternatename:?erase@?$list@VPlayingAudioRef@@V?$allocator@VPlayingAudioRef@@@_STL@@@_STL@@QAE?AU?$_List_iterator@VPlayingAudioRef@@U?$_Nonconst_traits@VPlayingAudioRef@@@_STL@@@2@U32@@Z=?j_00020d24@@YAXXZ")

// 0x0069D620 via ILT 0x0001815B: the playing audio in group `group` with handle `inner`.
struct Rva0069F740Ref { _STL::_List_node<PlayingAudioRef> *m_node; };
class Rva0069F740Owner
{
public:
	Rva0069F740Ref getSlot(int group, int inner);
};

class AudioSettings
{
public:
	char pad0[0x3c];
	int m_fadeAudioFrames;
	char pad40[0x7c - 0x40];
	float m_7c;						// +0x7c
};

class Rva00694710AudioWorker
{
public:
};


// Retail callers use ILT 0x0002669D -> 0x006A59F0, a thiscall with one
// PlayingAudio pointer. The old member declaration had no linked provider.
extern void j_0002669d();
template <class Function>
__forceinline Function rva006A59F0Thunk()
{
    union { void (*raw)(); Function member; } fn;
    fn.raw = j_0002669d;
    return fn.member;
}

class MilesMutexLock
{
public:
	MilesMutexLock(void)
	{
		AIL_lock_mutex();
		m_locked = true;
	}
	~MilesMutexLock(void)
	{
		if (m_locked)
			AIL_unlock_mutex();
	}

private:
	bool m_locked;
};

class MilesAudioManager
{
public:
	void rva006ABDA0(PlayingAudioRef *playing);
	bool rva006ABFD0(PlayingAudioRef *playing);
	void rva006ADD50(PlayingAudioRef *playing);
	void rva006ADEE0(void);
	void rva0069F5D0(int index, int flag);
	void rva006AE250(PlayingAudioRef *playing);
	void rva006AFD00(unsigned int handle);
	bool rva006B2230(AudioEventRTS *event);
	void resume3D(PlayingAudioRef *playingRef);
	// The level and the settings are named in separate statements: retail loads the
	// settings only after the level is on the x87 stack, so they reuse its register.
	__forceinline bool isAudible(AudioEventRTS *event)
	{
		if ((event->getAudioEventInfo()->m_type & 8) || event->getAudioEventInfo()->m_priority == 4)
			return true;
		float level = event->getAudioEventInfo()->m_18;
		const AudioSettings *settings = m_audioSettings;
		if (level >= settings->m_7c)
			return true;
		return false;
	}
	__forceinline void changeA(PlayingAudioRef &audio)
	{
		if (audio->m_3c && !m_637)
		{
			audio->m_3c = false;
			if (m_638 == 0)
			{
				audio->m_35 = true;
				audio->m_28 = (float)m_audioSettings->m_fadeAudioFrames;
			}
		}
	}
	__forceinline void changeB(PlayingAudioRef &audio)
	{
		int view = audio->m_audioEventRTS->getViewType();
		if (view != 2 && view != m_604)
			audio->m_3b = true;
		else
			audio->m_3b = false;
	}
	void rva006B2FC0(_STL::list<PlayingAudioRef>::iterator *streams);


private:
	friend class Rva006B0630Owner;
	void setHardwareAccelerated(unsigned char accelerated);

	// 0x006955C0 via ILT 0x00023F79: a new 0x18-byte request.
	AudioRequest006A6B40 *rva006955C0(void)
	{
		typedef AudioRequest006A6B40 *(Rva006ABDA0Call::*Function)();
		return (reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00023f79))();
	}

	char m_pad000[0xc];
	AudioSettings *m_audioSettings;		// +0x00c
	char m_pad010[0x4c - 0x10];
	_STL::list<AudioRequest006A6B40 *> m_requests;	// +0x04c
	Rva006A43D0RequestTable m_requestTable;	// +0x050
	char m_pad064[0x94 - 0x64];
	_STL::vector<InlineEvent006AFD00> m_vectors094[3];	// +0x094
	Rva006B2FC0Volume m_volumes[3];	// +0x0b8
	int m_604;							// +0x604
	char m_pad608[0x624 - 0x608];
	unsigned int flags624;				// +0x624, affect mask
	// 0x006A5570 via ILT 0x00002F13.
	void rva006A5570(void)
	{
		typedef void (Rva006ABDA0Call::*Function)();
		(reinterpret_cast<Rva006ABDA0Call *>(this)->*thunk006ABDA0<Function>(j_00002f13))();
	}

	// 0x006B1FC0 via ILT 0x000280F6: ZH findLowestPrioritySound, the playing event of lowest priority.
	AudioEventRTS *findLowestPrioritySound(AudioEventRTS *event);

	char m_pad628[0x631 - 0x628];
	bool m_631;							// +0x631
	char m_pad632[2];
	bool m_634;							// +0x634
	bool m_635;							// +0x635
	bool m_636;							// +0x636
	bool m_637;							// +0x637
	int m_638;							// +0x638
	char m_pad63c[0x9c4 - 0x63c];
	_STL::list<void *> m_list9c4;				// +0x9c4
	_STL::list<PlayingAudioRef> m_list9c8;		// +0x9c8
	_STL::list<PlayingAudioRef> m_list9cc;		// +0x9cc
	_STL::list<PlayingAudioRef> m_list9d0;		// +0x9d0
	_STL::deque<PlayingAudioRef> m_queues[3][2];	// +0x9d4
	unsigned int m_ac4[3];						// +0xac4
	PlayingAudioRef m_ad0[3];					// +0xad0
	char m_padadc[0xb00 - 0xadc];
	Rva00694710AudioWorker *m_worker;	// +0xb00
	_STL::list<PlayingAudioRef> m_listb04;		// +0xb04
};


// 0x0069F5D0: stops slot `index`.  A reference still waiting in m_ad0 is only
// dropped; otherwise the playing audio is marked for stopping, or paused and
// faded out at once when `flag` is set.
void MilesAudioManager::rva0069F5D0(int index, int flag)
{
	unsigned int current = m_ac4[index];
	if (m_ad0[index])
	{
		m_ad0[index].clear();
		return;
	}
	_STL::list<PlayingAudioRef>::iterator it;
	{
		Rva0069F740Ref found = reinterpret_cast<Rva0069F740Owner *>(this)->getSlot(index, current);
		it._M_node = found.m_node;
	}
	if (it == m_list9d0.end())
		return;
	PlayingAudioRef playing = *it;
	playing->m_35 = false;
	if (!flag)
	{
		playing->m_34 = true;
	}
	else
	{
		playing->m_34 = false;
		AIL_pause_stream(playing->m_milesHandle, 1);
		playing->m_28 = (float)m_audioSettings->m_fadeAudioFrames;
		m_list9d0.erase(it);
	}
}

void MilesAudioManager::rva006ABDA0(PlayingAudioRef *playing)
{
	(*playing)->m_status = 1;
	AudioRequest006A6B40 *request = rva006955C0();
	request->m_request = 0;
	AudioRequest006A6B40 *queued = request;
	request->m_pendingEvent = (*playing)->m_audioEventRTS;
	request->m_11 = true;
	if ((*playing)->m_audioEventRTS->getAudioEventInfo()->m_soundType == 2)
	{
		// 0x000B3BF0 (ILT 0x0000FA1F): the event's file name for this play portion.
		typedef AsciiString (Rva006ABDA0Call::*FileName)();
		// 0x006910A0 (ILT 0x00049C01): a copy of the playing file handle.
		typedef Rva006910F0Handle (Rva006ABDA0Call::*CopyHandle)();
		// 0x00694130 (ILT 0x0003AA6C): the worker opens a handle for the event.
		typedef Rva006910F0Handle (Rva006ABDA0Call::*OpenHandle)(const AudioEventRef &, int);
		if (THUNK_CALL006ABDA0(request->m_pendingEvent.ptr, FileName, j_0000fa1f)().compareNoCase((*playing)->m_file.getName()) == 0)
			request->m_file = THUNK_CALL006ABDA0(&(*playing)->m_file, CopyHandle, j_00049c01)();
		else
			request->m_file = THUNK_CALL006ABDA0(m_worker, OpenHandle, j_0003aa6c)(request->m_pendingEvent, request->m_pendingEvent->m_delay >= g_bfmeElapsedScale ? 0 : 1);
	}
	request->m_12 = (*playing)->m_39;
	request->m_13 = (*playing)->m_3a;
	if ((*playing)->m_28 >= m_audioSettings->m_fadeAudioFrames)
		request->m_pendingEvent->setIsLogicalAudio(true);
	request->m_handleToInteractOn = request->m_pendingEvent->m_playingHandle;
	m_requestTable.insert(queued);
}

// 0x006ABFD0: restart a finished loop unless the audio is a stream.
bool MilesAudioManager::rva006ABFD0(PlayingAudioRef *playing)
{
	if ((*playing)->m_type != 2)
	{
		(*playing)->m_file.rva00691080();
		if ((*playing)->m_audioEventRTS->hasMoreLoops())
		{
			(*playing)->m_audioEventRTS->bfmeGenerateFilename();
			rva006ABDA0(playing);
			return true;
		}
	}
	return false;
}

// 0x006ADD50: a playing audio reached the end of its current portion.
void MilesAudioManager::rva006ADD50(PlayingAudioRef *playing)
{
	if (!*playing)
		return;
	unsigned int bit = 1 << (*playing)->m_audioEventRTS->category28;
	unsigned int &bits = flags624;
	if ((flags624 & bit) && (*playing)->m_audioEventRTS->getAudioEventInfo()->m_soundType == 1)
		bits &= ~bit;
	if ((*playing)->m_audioEventRTS->getAudioEventInfo()->m_control & 1)
	{
		if ((*playing)->m_audioEventRTS->portion60 == 0)
			(*playing)->m_audioEventRTS->rva000B21F0(1);
		if ((*playing)->m_audioEventRTS->portion60 == 1 && rva006ABFD0(playing))
			return;
	}
	(*playing)->m_audioEventRTS->advanceNextPlayPortion();
	PlayingAudio *audio = *playing;
	AudioEventRTS *event = audio->m_audioEventRTS.ptr;
	if (event->portion60 != 3 && audio->m_type != 3)
	{
		event->bfmeGenerateFilename();
		rva006ABDA0(playing);
		return;
	}
	if (audio->m_type == 3 && !event->flag45)
	{
		bool loops;
		switch (event->getAudioEventInfo()->m_soundType)
		{
		case 0:
			loops = event->loops68 == -1;
			break;
		case 1:
		case 4:
			loops = (event->getAudioEventInfo()->m_control & 1) != 0;
			break;
		case 3:
			loops = true;
			break;
		default:
			loops = false;
			break;
		}
		if (loops)
		{
			AIL_set_stream_loop_count(audio->m_milesHandle, rva006990E0((int)event, (Rva006990E0Request *)event));
			AIL_start_stream((*playing)->m_milesHandle);
			return;
		}
	}
	if (!event->flag45 && !event->m_6c.isEmpty())
		audio->m_3d = true;
	(*playing)->m_status = 1;
}

// 0x006ADEE0: handles every playing audio the Miles callbacks queued at +0xb04.
// The queue is locked only while an entry is taken out.
void MilesAudioManager::rva006ADEE0(void)
{
	for (;;)
	{
		PlayingAudioRef playing;
		{
			MilesMutexLock lock;
			if (m_listb04.empty())
				return;
			playing = m_listb04.front();
			m_listb04.pop_front();
		}
		rva006ADD50(&playing);
	}
}

// 0x006AE250
void MilesAudioManager::rva006AE250(PlayingAudioRef *playing)
{
	(*playing)->m_audioEventRTS->bfmeGenerateFilename();
	if ((*playing)->m_audioEventRTS->hasMoreLoops())
	{
		(*playing)->m_audioEventRTS->advanceNextPlayPortion();
		(*playing)->m_audioEventRTS->rva000B2860(34.3333321f, g_Va0112E8B0.value);
		(*playing)->m_audioEventRTS->m_44 = true;
		rva006ABDA0(playing);
	}
}

// 0x006AFD00: stop everything playing, queued or requested for one handle.
void MilesAudioManager::rva006AFD00(unsigned int handle)
{
	if (handle < 5)
		return;
	for (_STL::list<PlayingAudioRef>::iterator it = m_list9d0.begin(); it != m_list9d0.end(); ++it)
	{
		PlayingAudioRef audio = *it;
		if (!audio)
			continue;
		if (audio->m_audioEventRTS->m_playingHandle == handle)
		{
			audio->m_audioEventRTS->flag45 = true;
			if (!(audio->m_audioEventRTS->getAudioEventInfo()->m_control & 0x10))
				rva006ADD50(&audio);
			break;
		}
	}
	for (_STL::list<PlayingAudioRef>::iterator it = m_list9c8.begin(); it != m_list9c8.end(); ++it)
	{
		PlayingAudioRef audio = *it;
		if (!audio)
			continue;
		if (audio->m_audioEventRTS->m_playingHandle == handle)
		{
			audio->m_audioEventRTS->flag45 = true;
			break;
		}
	}
	for (_STL::list<PlayingAudioRef>::iterator it = m_list9cc.begin(); it != m_list9cc.end(); ++it)
	{
		PlayingAudioRef audio = *it;
		if (!audio)
			continue;
		if (audio->m_audioEventRTS->m_playingHandle == handle)
		{
			audio->m_audioEventRTS->flag45 = true;
			break;
		}
	}
	for (int i = 0; i < 3; ++i)
	{
		for (_STL::vector<InlineEvent006AFD00>::iterator it = m_vectors094[i].begin(); it != m_vectors094[i].end(); ++it)
		{
			if (it->m_handle == handle)
			{
				it->byte_74 = true;
				break;
			}
		}
		if (m_ad0[i] && m_ad0[i]->m_audioEventRTS->m_playingHandle == handle)
			m_ad0[i].clear();
		for (int j = 0; j < 2; ++j)
		{
			for (_STL::deque<PlayingAudioRef>::iterator it = m_queues[i][j].begin(); it != m_queues[i][j].end(); ++it)
			{
				if (*it && (*it)->m_audioEventRTS->m_playingHandle == handle)
				{
					m_queues[i][j].erase(it);
					break;
				}
			}
		}
	}
	{
		SelfPair006A1650 found;
		m_requestTable.rva006A1650(&found, handle);
		if (found.m_node)
		{
			AudioRequest006A6B40 *request = found.m_node->value;
			SelfPair006A1650 copy = found;
			m_requestTable.rva006A0810(&copy);
			delete (BfmeHostESG *)request;
		}
	}
	for (_STL::list<AudioRequest006A6B40 *>::iterator it = m_requests.begin(); it != m_requests.end(); )
	{
		AudioRequest006A6B40 *request = *it;
		if (request && request->m_request == 0 && request->matches(handle))
		{
			delete (BfmeHostESG *)request;
			it = m_requests.erase(it);
		}
		else
			++it;
	}
}

// 0x006B2230: make room for an event by stopping the lowest-priority sound
// (Zero Hour killLowestPrioritySoundImmediately twin, plus the +0x9C4 check).
bool MilesAudioManager::rva006B2230(AudioEventRTS *event)
{
	if (event->isPositionalAudio())
	{
		rva006A5570();
		if (!m_list9c4.empty())
			return true;
	}
	AudioEventRTS *lowest = findLowestPrioritySound(event);
	if (lowest)
	{
		_STL::list<PlayingAudioRef>::iterator it;
		if (event->isPositionalAudio())
		{
			for (it = m_list9cc.begin(); it != m_list9cc.end(); ++it)
			{
				PlayingAudioRef playing = *it;
				if (!playing)
					continue;
				if (playing->m_audioEventRTS.ptr == lowest)
				{
					if (playing->m_audioEventRTS->hasMoreLoops())
						rva006AE250(&playing);
					(this->*rva006A59F0Thunk<void (MilesAudioManager::*)(PlayingAudio *)>())(playing);
					m_list9cc.erase(it);
					return true;
				}
			}
		}
		else
		{
			for (it = m_list9c8.begin(); it != m_list9c8.end(); ++it)
			{
				PlayingAudioRef playing = *it;
				if (!playing)
					continue;
				if (playing->m_audioEventRTS.ptr == lowest)
				{
					if (playing->m_audioEventRTS->hasMoreLoops())
						rva006AE250(&playing);
					(this->*rva006A59F0Thunk<void (MilesAudioManager::*)(PlayingAudio *)>())(playing);
					m_list9c8.erase(it);
					return true;
				}
			}
		}
	}
	return false;
}

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);
class Rva006ABFD0Event
{
public:
	bool hasMoreLoops() const;
	void advance();
	void advanceNextPlayPortion();
	void clamp(float low, float high);
	char m_pad[0x44];
	unsigned char m_flag;
};

typedef _STL::list<PlayingAudioRef> PlayingAudioList;
typedef char PlayingAudioListMustBeFourBytes[
	(sizeof(PlayingAudioList) == 4) ? 1 : -1];

class Rva006ABFD0Playing
{
public:
	char m_pad00[0x0c];
	int m_type;
	char m_pad10[4];
	Rva006ABFD0Event *m_event;
};

class Rva006ABFD0Slot
{
public:
	Rva006ABFD0Playing *m_playing;
};

class Rva006ABFD0
{
public:
	friend class Rva006B0630Owner;

private:
	void add(Rva006ABFD0Slot *slot);
};

class Rva0069AB70Owner
{
public:
	void closeProvider();
};

class BfmeOwnerVOB
{
public:
	void bfmeClearVOB();
};

class Rva00695AB0Owner
{
public:
	void setRoomType(int room);
};

class Rva006B0630Owner
{
public:
	void rva006B0410(unsigned char enabled);
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0C();
	virtual void slot10();
	virtual void slot14();
	char m_pad04[0x954];
	int m_selectedProvider;
	void *m_mutex;
	char m_pad960[0x6c];
	PlayingAudioList m_playingAudio;
	char m_padListEnd[0xB54 - 0x9cc - sizeof(PlayingAudioList)];
	int m_roomType;
};

class Rva006B0410MutexGuard
{
public:
	Rva006B0410MutexGuard(void *handle)
	{
		m_owned = false;
		m_handle = handle;
		if (WaitForSingleObject(m_handle, 0xffffffffu) != 0x102u)
			m_owned = true;
	}
	~Rva006B0410MutexGuard()
	{
		if (m_owned)
		{
			ReleaseMutex(m_handle);
			m_owned = false;
		}
	}
	void *m_handle;
	bool m_owned;
};

// ?rva006B0410@Rva006B0630Owner@@QAEXE@Z
void Rva006B0630Owner::rva006B0410(unsigned char enabled)
{
	if (m_selectedProvider != -1)
	{
		Rva006B0410MutexGuard guard(m_mutex);
		for (PlayingAudioList::iterator it = m_playingAudio.begin();
			it != m_playingAudio.end(); )
		{
			PlayingAudioRef local(*it);
			PlayingAudio *audio = local;
			Rva006ABFD0Playing *playing =
				reinterpret_cast<Rva006ABFD0Playing *>(audio);
			if (audio->m_audioEventRTS->hasMoreLoops())
			{
				audio->m_audioEventRTS->bfmeGenerateFilename();
				if (audio->m_audioEventRTS->hasMoreLoops())
				{
					audio->m_audioEventRTS->advanceNextPlayPortion();
					audio->m_audioEventRTS->clamp(34.3333321f, g_Va0112E8B0.value);
					audio->m_audioEventRTS->m_flag = 1;
					((MilesAudioManager *)this)->rva006ABDA0(&local);
				}
			}
			(((MilesAudioManager *)this)->*rva006A59F0Thunk<void (MilesAudioManager::*)(PlayingAudio *)>())(audio);
			it = m_playingAudio.erase(it);
		}
		((BfmeOwnerVOB *)this)->bfmeClearVOB();
		((Rva0069AB70Owner *)this)->closeProvider();
	}
	((MilesAudioManager *)this)->setHardwareAccelerated(enabled);
	if (m_selectedProvider != -1)
	{
		((Rva00695AB0Owner *)this)->setRoomType(m_roomType);
		slot14();
	}
}

// The 3D sample table at +0xb44, one 64-byte entry per handle.
#define SAMPLES (*(Rva006B2FC0Sample **)((char *)this + 0xb44))

extern const float g_rva01075350;

class Rva0069ACE0Obj
{
public:
	char m_pad0[0x28];
	float m_t;
	char m_pad1[0x34 - 0x2c];
	unsigned char m_f34;
	unsigned char m_f35;
	unsigned char m_f36;
	unsigned char m_f37;
	unsigned char m_f38;
	unsigned char m_f39;
	unsigned char m_f3a;
	unsigned char m_pad3b;
	unsigned char m_f3c;
};

class Rva0069ACE0Limit
{
public:
	char m_pad[0x3c];
	int m_limit;
};

class Rva0069ACE0Owner
{
public:
	unsigned char advance(Rva0069ACE0Obj **pp);

	char m_pad0[0xc];
	Rva0069ACE0Limit *m_lim;
	char m_pad1[0x44 - 0x10];
	float m_step;
};

inline __declspec(noinline) unsigned char Rva0069ACE0Owner::advance(Rva0069ACE0Obj **pp)
{
	Rva0069ACE0Obj *o = *pp;
	if (o->m_f39)
		return 0;
	if (o->m_f3a)
		return 0;
	if (o->m_f3c)
		return 0;

	if (!o->m_f34 && !o->m_f36)
	{
		if (!o->m_f35 && !o->m_f37)
			return 0;

		o->m_t = o->m_t - m_step;
		Rva0069ACE0Obj *decayed = *pp;
		if (decayed->m_t <= g_rva01075350)
		{
			decayed->m_t = 0.0f;
			(*pp)->m_f35 = 0;
			(*pp)->m_f37 = 0;
		}
		return 1;
	}

	o->m_t = m_step + o->m_t;
	{
		Rva0069ACE0Obj *raised = *pp;
		float lim = (float)m_lim->m_limit;
		if (lim <= raised->m_t)
		{
			raised->m_t = lim;
			Rva0069ACE0Obj *held = *pp;
			if (!held->m_f34)
				held->m_f38 = 1;
			(*pp)->m_f34 = 0;
			(*pp)->m_f36 = 0;
			(*pp)->m_f35 = 0;
			(*pp)->m_f37 = 0;
		}
	}
	return 1;
}

typedef void *HSAMPLE;
typedef void *H3DSAMPLE;
typedef void *HSTREAM;

extern "C" __declspec(dllimport) void __stdcall AIL_sample_volume_pan(
	HSAMPLE sample, float *volume, float *pan);
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_volume_pan(
	HSAMPLE sample, float volume, float pan);
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_sample_volume(
	H3DSAMPLE sample, float volume);
extern "C" __declspec(dllimport) void __stdcall AIL_stream_volume_pan(
	HSTREAM stream, float *volume, float *pan);
extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_volume_pan(
	HSTREAM stream, float volume, float pan);

#define Rva006B1B40One (1.0f)
#define Rva006B1B40Zero (0.0f)

class Rva006B1B40AudioEvent;

class Rva006B1B40RefCountClass
{
public:
	virtual ~Rva006B1B40RefCountClass();

private:
	volatile long m_refCount;
};

class Rva006B1B40PlayingAudio : public Rva006B1B40RefCountClass
{
public:
	HSAMPLE m_sample;
	int m_type;
	int m_status;
	Rva006B1B40AudioEvent *m_event;
	void *m_file;
	char m_pad1c[0x0c];
	float m_fadeFrame;
};

class Rva006B1B40PlayingAudioRef
{
public:
	Rva006B1B40PlayingAudio *m_ptr;
	Rva006B1B40PlayingAudio *operator->(void) const
	{
		return m_ptr;
	}
};

struct Rva006B1B40AudioSettings
{
	char m_pad00[0x3c];
	int m_fadeAudioFrames;
};

class Rva006AE150Argument;
class Rva006AE150Owner
{
public:
	virtual void rva006AE150UnusedVirtual(void) {}
	float compute(Rva006AE150Argument *argument, int apply);

private:
	char m_basePad[8];
};

struct Rva006B1A00TableEntry
{
	char m_pad0[4];
	void *m_slot;
	char m_pad8[0x38];
};

class Rva006B1B40MilesAudioManager : public Rva006AE150Owner
{
public:
	void rva006B1A00(Rva006B1B40PlayingAudioRef *playingRef);

private:
	Rva006B1B40AudioSettings *m_audioSettings;
	char m_pad10[0xb34];
	Rva006B1A00TableEntry *m_slotTable;
};

inline __declspec(noinline) void Rva006B1B40MilesAudioManager::rva006B1A00(
	Rva006B1B40PlayingAudioRef *playingRef)
{
	Rva006B1B40AudioEvent *event = playingRef->m_ptr->m_event;
	float volume = compute((Rva006AE150Argument *)event, 1);
	float fade = 1.0f - ((float)playingRef->m_ptr->m_fadeFrame /
		(float)m_audioSettings->m_fadeAudioFrames);
	if (fade < Rva006B1B40Zero)
		fade = Rva006B1B40Zero;
	else if (fade > Rva006B1B40One)
		fade = Rva006B1B40One;
	volume = volume * fade;

	float pan;
	int type = playingRef->m_ptr->m_type;
	if (type == 0)
	{
		HSAMPLE sample = playingRef->m_ptr->m_sample;
		AIL_sample_volume_pan(sample, 0, &pan);
		sample = playingRef->m_ptr->m_sample;
		AIL_set_sample_volume_pan(sample, volume, pan);
		return;
	}

	if (type == 1 || type == 2)
	{
		H3DSAMPLE sample3D;
		switch (type)
		{
		case 1:
			sample3D = (H3DSAMPLE)playingRef->m_ptr->m_sample;
			break;
		case 2:
		{
			int index = (int)(long)playingRef->m_ptr->m_sample;
			sample3D = m_slotTable[index].m_slot;
			break;
		}
		default:
			return;
		}
		if (sample3D)
			AIL_set_3D_sample_volume(sample3D, volume);
		return;
	}

	if (type == 3)
	{
		HSTREAM stream = (HSTREAM)playingRef->m_ptr->m_sample;
		AIL_stream_volume_pan(stream, 0, &pan);
		stream = (HSTREAM)playingRef->m_ptr->m_sample;
		AIL_set_stream_volume_pan(stream, volume, pan);
	}
}

extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_reverb_levels(
	int handle, float dry, float wet);
extern "C" __declspec(dllimport) void __stdcall AIL_set_sample_reverb_levels(
	int handle, float dry, float wet);
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_sample_effects_level(
	int handle, float level);

struct Rva0069A6F0AudioInfo
{
	char m_pad[0x7c];
	float m_wet;
	float m_dry;
};

struct Rva0069A6F0AudioEvent
{
	char m_pad[8];
	Rva0069A6F0AudioInfo *m_info;
};

struct Rva0069A6F0Playing
{
	char m_pad00[8];
	int m_handle;
	int m_type;
	char m_pad10[4];
	Rva0069A6F0AudioEvent *m_event;
	char m_pad18[0x2c - 0x18];
	float m_effectsScale;
};

// The playing-handle lookup at retail 0x00699E50, address-named
// BfmeThingYX::bfmePickYX: a reading chosen by the sort of playing handle.
// setReverb keeps ECX live across the call, so the body sits in this TU.
// This inline copy stays off the owner's name (Rva0069A6F0SetReverb.cpp).
struct BfmeSlotYX
{
	int m_bfmeFirst;			// 0x00
	int m_bfmeSecond;			// 0x04
	unsigned char m_bfmeBody[0x38];		// 0x08
};

struct BfmeItemYX
{
	unsigned char m_bfmeHead[8];		// 0x0
	int m_bfmeValue;			// 0x8
	int m_bfmeKind;				// 0xc
};

struct BfmeBoxYX
{
	BfmeItemYX *m_bfmeItem;			// 0x0
};

class BfmeThingYX_LocalView
{
public:
	int bfmePickYX(BfmeBoxYX *box) const;

private:
	unsigned char m_bfmeHead[0xb44];	// 0x000
	BfmeSlotYX *m_bfmeTable;		// 0xb44
};

inline __declspec(noinline) int BfmeThingYX_LocalView::bfmePickYX(BfmeBoxYX *box) const
{
	BfmeItemYX *item = box->m_bfmeItem;

	switch (item->m_bfmeKind)
	{
		case 1:
			return item->m_bfmeValue;

		case 2:
			return m_bfmeTable[item->m_bfmeValue].m_bfmeSecond;

		case 4:
			return 0;
	}

	return 0;
}

class Rva0069A6F0Owner
{
public:
	void setReverb(Rva0069A6F0Playing **pp);

	char m_bytes[0xb44];
	char *m_samplePool;
};

inline __declspec(noinline) void Rva0069A6F0Owner::setReverb(Rva0069A6F0Playing **pp)
{
	Rva0069A6F0Playing *p = *pp;
	switch (p->m_type)
	{
	case 3:
		if (m_bytes[0x633])
		{
			Rva0069A6F0AudioInfo *info = p->m_event->m_info;
			AIL_set_stream_reverb_levels(p->m_handle, info->m_dry, info->m_wet);
		}
		else
			AIL_set_stream_reverb_levels(p->m_handle, 1.0f, 0.0f);
		return;
	case 0:
		if (m_bytes[0x633])
		{
			Rva0069A6F0AudioInfo *info = p->m_event->m_info;
			AIL_set_sample_reverb_levels(p->m_handle, info->m_dry, info->m_wet);
		}
		else
			AIL_set_sample_reverb_levels(p->m_handle, 1.0f, 0.0f);
		return;
	case 1:
	case 2:
	{
		int handle = reinterpret_cast<const BfmeThingYX_LocalView *>(this)->bfmePickYX((BfmeBoxYX *)pp);
		if (handle)
		{
			float level;
			if (m_bytes[0x633])
				level = p->m_event->m_info->m_wet * p->m_effectsScale;
			else
				level = 0.0f;
			AIL_set_3D_sample_effects_level(handle, level);
		}
		return;
	}
	}
}

extern "C" __declspec(dllimport) int __stdcall AIL_3D_sample_status(void *sample);
extern "C" __declspec(dllimport) void __stdcall AIL_stop_3D_sample(void *sample);
extern "C" __declspec(dllimport) void __stdcall AIL_resume_3D_sample(void *sample);
inline __declspec(noinline) void MilesAudioManager::resume3D(PlayingAudioRef *playingRef)
{
	PlayingAudio *playing = *playingRef;
	int type = playing->m_type;
	void *sample;

	switch (type)
	{
		case 1:
			sample = playing->m_milesHandle;
			break;
		case 2:
		{
			unsigned int handle = (unsigned int)playing->m_milesHandle;
			sample = *(void **)(((unsigned char *)SAMPLES) + handle * 64 + 4);
			break;
		}
		default:
			return;
	}

	if (!sample)
		return;

	do
	{
		if (playing->m_39)
			break;
		if (playing->m_3a)
			break;
		if (playing->m_3b)
			break;
		if (playing->m_3c)
			break;
		goto resumePlaying;
	}
	while (false);

	if (AIL_3D_sample_status(sample) != 2)
		AIL_stop_3D_sample(sample);
	return;

resumePlaying:
	{
		if (type == 2)
		{
			unsigned int handle = (unsigned int)playing->m_milesHandle;
			unsigned char *state = ((unsigned char *)SAMPLES) + handle * 64;
			if (state[1])
				return;
			if (AIL_3D_sample_status(*(void **)(state + 4)) == 8)
				return AIL_resume_3D_sample(*(void **)(state + 4));
		}
		else if (AIL_3D_sample_status((*(PlayingAudio **)playingRef)->m_milesHandle) == 8)
			return AIL_resume_3D_sample((*(PlayingAudio **)playingRef)->m_milesHandle);

		return;
	}
}

extern void j_00001ece();
extern void j_0000a7db();
extern void j_0000d6ed();
extern void j_00010343();
extern void j_0001f253();
struct Rva006A1C60Coord {
	float x,y,z;
};
struct Rva006A1C60Event {
	char pad[0x28];
	int field28;
	unsigned objectID;
	int ownerType;
	unsigned rva000B2280() {
		typedef unsigned (Rva006A1C60Event::*Fn)();
		union {void (*p)();
			Fn f;} u;
		u.p=j_00010343;
		return (this->*u.f)();
	}
};
struct Rva006A1C60Region {
	bool rva0018FA20(Rva006A1C60Coord &p) const {
		typedef bool (Rva006A1C60Region::*Fn)(Rva006A1C60Coord &)const;
		union {void (*p)();
			Fn f;} u;
		u.p=j_0000a7db;
		return (this->*u.f)(p);
	}
};
struct Rva006A1C60Object {
	bool rva001BEA90(const Rva006A1C60Region *p) const {
		typedef bool (Rva006A1C60Object::*Fn)(const Rva006A1C60Region *)const;
		union {void (*p)();
			Fn f;} u;
		u.p=j_0000d6ed;
		return (this->*u.f)(p);
	}
};
struct Rva006A1C60Logic {
	Rva006A1C60Object *rva0009A510(unsigned id) {
		typedef Rva006A1C60Object *(Rva006A1C60Logic::*Fn)(unsigned);
		union {void (*p)();
			Fn f;} u;
		u.p=j_0001f253;
		return (this->*u.f)(id);
	}
};
class GameLogic;
extern GameLogic *TheGameLogic;
struct Rva006A1C60Inner {
	char pad[0x14];
	Rva006A1C60Event *event;
	int pad18;
	Rva006A1C60Coord pos;
	int pad28;
	float volume;
	int index;
	char pad34[10];
	bool hasPos;
};
struct Rva006A1C60Wrapper {
	Rva006A1C60Inner *inner;
};
struct Rva006A1C60Settings {
	char pad[0x78];
	float range;
};
struct Rva006A1C60Pair {
	Rva006A1C60Region *region;
	float value;
};
class Rva006A1C60 {
	char pad0[12];
	Rva006A1C60Settings *settings;
	char pad10[0x626];
	bool changed;
	char pad637[0x4a5];
	_STL::vector<Rva006A1C60Pair> regions;

	public:

	void body(Rva006A1C60Wrapper *w, unsigned char *out);
	Rva006A1C60Coord *rva00695F80(Rva006A1C60Coord *p,Rva006A1C60Event *e,bool *v) {
		typedef Rva006A1C60Coord *(Rva006A1C60::*Fn)(Rva006A1C60Coord *,Rva006A1C60Event *,bool *);
		union {void (*p)();
			Fn f;} u;
		u.p=j_00001ece;
		return (this->*u.f)(p,e,v);
	}
};
// Ported from Open BFME 2 Code/GameEngineDevice/Source/MilesAudioDevice/MilesAudioManager.cpp.
// ?rva006A1C10@@YA_NAAURva006A1C60Wrapper@@PBURva006A1C60Coord@@PAURva006A1C60Region@@@Z
static bool rva006A1C10(Rva006A1C60Wrapper &playing, const Rva006A1C60Coord *pos, Rva006A1C60Region *trigger)
{
    if (playing.inner->event->ownerType == 2 && TheGameLogic) {
        Rva006A1C60Object *object = ((Rva006A1C60Logic *)TheGameLogic)->rva0009A510(playing.inner->event->rva000B2280());
        if (object)
            return object->rva001BEA90(trigger);
    }
    return trigger->rva0018FA20(*(Rva006A1C60Coord *)pos);
}
inline __declspec(noinline) void Rva006A1C60::body(Rva006A1C60Wrapper *w,unsigned char *out) {
	if(regions.empty()) {
		*out = w->inner->volume != 1.0f ? 1 : 0;
		w->inner->volume=1.0f;
		return;
	}
	if(w->inner->event->field28) {
		*out=w->inner->volume!=0.0f ? 1 : 0;
		w->inner->volume=0.0f;
		return;
	}
	bool valid;
	Rva006A1C60Coord pos;
	rva00695F80(&pos,w->inner->event,&valid);
	if(!valid) {
		if(!w->inner->hasPos) {
			*out=w->inner->volume!=1.0f ? 1 : 0;
			w->inner->volume=1.0f;
			return;
		}
		if(!changed) {
			*out=0;
			return;
		}
		pos=w->inner->pos;

	}
	else if(!changed) {
		float x=pos.x-w->inner->pos.x;
		float y=pos.y-w->inner->pos.y;
		float range=settings->range;
		if(x<=range && x>=-range && y<=range && y>=-range) {
			*out=0;
			return;
		}

	}
	w->inner->pos=pos;
	w->inner->hasPos=true;
	int start=w->inner->index;
	if(start<0) start=0;
	else if((unsigned)start>=regions.size()) start=regions.size()-1;
	int i=start;
	int best=start;
	float value=1.0f;
	do {
		if(regions[i].value<value) {
			Rva006A1C60Region *region=regions[i].region;
			bool contains;
			contains=rva006A1C10(*w, &pos, region);
			if(contains) {
				value=regions[i].value;
				best=i;
			}

		}
		if(i==0) i=regions.size();
		--i;

	}while(i!=start);
	*out=value!=w->inner->volume ? 1 : 0;
	w->inner->volume=value;
	w->inner->index=best;
}

#define Rva006B07B0Zero 0.0f
#define Rva006B07B0One 1.0f

struct Rva006B07B0Data
{
	char m_pad00[0x14];
	void *m_slot14;
	char m_pad18[0x10];
	float m_value;
};

struct Rva006B07B0Argument
{
	Rva006B07B0Data *m_data;
};

struct Rva006B07B0Value
{
	char m_pad00[0x3c];
	int m_value;
};

extern void j_0002918b();

class Rva006B07B0Owner
{
public:
	float compute(Rva006B07B0Argument *argument, void *second, int mode);

private:
	char m_pad00[0x0c];
	Rva006B07B0Value *m_value;
};

inline __declspec(noinline) float Rva006B07B0Owner::compute(
	Rva006B07B0Argument *argument, void *second, int mode)
{
	void *slot = argument->m_data->m_slot14;
	typedef float (Rva006B07B0Owner::*Callback)(void *, void *);
	union
	{
		void (*freeCallback)();
		Callback memberCallback;
	} callback;
	callback.freeCallback = ::j_0002918b;
	float result = (this->*callback.memberCallback)(slot, second);
	if (mode != 1)
		return result;

	float multiplier = Rva006B07B0One -
		argument->m_data->m_value / (float)m_value->m_value;
	if (multiplier < Rva006B07B0Zero)
	{
		multiplier = Rva006B07B0Zero;
	}
	else
	{
		if (multiplier > Rva006B07B0One)
			multiplier = Rva006B07B0One;
	}
	return result * multiplier;
}

class Rva000AF8C0CachedMode
{
public:
	int getMode(void);

	char m_padding0[0x38];
	unsigned char m_flags;
	char m_padding39[0x4b];
	unsigned int m_kind;
	int m_cachedMode;
	int m_first;
	int m_second;
};

class Rva00699580Owner
{
public:
	bool flagAt(int mode, int channel, int phase) const { return m_grid[mode][channel][phase] != 0; }
	bool at(int i) const { return ((const unsigned char *)this)[i] != 0; }
	bool ats(int i) const { return m_state[i] != 0; }
	bool isDirtyInline(Rva000AF8C0CachedMode **mode, int channel);
	bool isDirty(Rva000AF8C0CachedMode **mode, int channel);

private:
	char m_pad[0x188];
	union { unsigned char m_state[48]; unsigned char m_grid[6][2][4]; };
};

__forceinline bool Rva00699580Owner::isDirtyInline(Rva000AF8C0CachedMode **mode, int channel)
{
	Rva000AF8C0CachedMode *cached = *mode;
	int first = cached->m_first;
	int second = cached->m_second;
	int phase = 0;
	if (first == second)
		phase = 2;

	int modeIndex = cached->getMode();
	if (flagAt(modeIndex, channel, phase)) return true;
	phase |= 1;
	if (flagAt(modeIndex, channel, phase)) return true;
	return false;}

extern "C" __declspec(dllimport) void __stdcall AIL_stop_sample(void *sample);
extern "C" __declspec(dllimport) void __stdcall Rva0135961COff(void *sample);
extern "C" __declspec(dllimport) void __stdcall AIL_pause_stream(void *stream, int pause);
extern "C" __declspec(dllimport) void __stdcall AIL_register_3D_EOS_callback(void *sample, void *callback);
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_sample_occlusion(void *sample, float occlusion);
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_position(void *sample, float x, float y, float z);

extern void j_00012256();
class Rva006B2FC0Slots
{
public:
	virtual void v000();
	virtual void v004();
	virtual void v008();
	virtual void v00C();
	virtual void v010();
	virtual void v014();
	virtual void v018();
	virtual void v01C();
	virtual void v020();
	virtual void v024();
	virtual void v028();
	virtual void v02C();
	virtual void v030();
	virtual void v034();
	virtual void v038();
	virtual void v03C();
	virtual void v040();
	virtual void v044();
	virtual void v048();
	virtual void v04C();
	virtual void v050();
	virtual void v054();
	virtual void v058();
	virtual void v05C();
	virtual void v060();
	virtual void v064();
	virtual void v068();
	virtual void v06C();
	virtual void v070();
	virtual void v074();
	virtual void v078();
	virtual void v07C();
	virtual void v080();
	virtual void v084();
	virtual void v088();
	virtual void v08C();
	virtual void v090();
	virtual void v094();
	virtual void v098();
	virtual void v09C();
	virtual void v0A0();
	virtual void v0A4();
	virtual void v0A8();
	virtual void v0AC();
	virtual void v0B0();
	virtual void v0B4();
	virtual void v0B8();
	virtual void v0BC();
	virtual void v0C0();
	virtual void v0C4();
	virtual void v0C8();
	virtual void v0CC();
	virtual void v0D0();
	virtual void v0D4();
	virtual void v0D8();
	virtual void v0DC();
	virtual void v0E0();
	virtual void v0E4();
	virtual void v0E8();
	virtual void v0EC();
	virtual void v0F0();
	virtual void v0F4();
	virtual void v0F8();
	virtual void v0FC();
	virtual void v100();
	virtual void v104();
	virtual void v108();
	virtual void v10C();
	virtual void v110();
	virtual void v114();
	virtual void v118();
	virtual void v11C();
	virtual void v120();
	virtual void v124();
	virtual void v128();
	virtual void v12C();
	virtual void v130();
	virtual void v134();
	virtual void v138();
	virtual void v13C();
	virtual void v140();
	virtual void v144();
	virtual void v148();
	virtual void v14C();
	virtual void v150();
	virtual void v154();
	virtual void v158();
	virtual void v15C();
	virtual void v160();
	virtual void v164();
	virtual void v168();
	virtual void v16C();
	virtual void v170();
	virtual void v174();
	virtual void v178();
	virtual void v17C();
	virtual void v180();
	virtual bool v184(const Rva006A1C60Coord *position);
	virtual bool v188(AudioEventRTS *event);
};

struct Rva006B2FC0Event
{
	bool isDead() const
	{
		typedef bool (Rva006ABDA0Call::*Function)();
		return (reinterpret_cast<Rva006ABDA0Call *>(const_cast<Rva006B2FC0Event *>(this))->*thunk006ABDA0<Function>(j_00012256))();
	}
};


#define FADE_DONE (audio->m_28 >= (float)m_audioSettings->m_fadeAudioFrames && !audio->m_35 && !audio->flag37())

#define VIEW_CHANGE changeA(playing); changeB(playing);

// 0x006B2FC0 (2571 bytes, ret 4).  The per-frame pass over the three playing lists:
// 2D samples, 3D samples, then streams.  It drops finished or faded sounds, restarts
// looping ones, updates occlusion, reverb, position and volume, and hands up to two
// music streams of the current view back through `streams`.
// The matched bodies above are repeated in this file because retail keeps the local
// PlayingAudioRef in a register across calls that receive its address.
void MilesAudioManager::rva006B2FC0(_STL::list<PlayingAudioRef>::iterator *streams)
{
	PlayingAudioRef playing;
	_STL::list<PlayingAudioRef>::iterator it;
	it = m_list9c8.begin();
	while (it != m_list9c8.end())
	{
		playing = *it;
		PlayingAudio *audio = playing;
		if (!audio)
		{
			it = m_list9c8.erase(it);
			continue;
		}
		if (m_631 || (audio->m_3c && !m_637))
		{
			VIEW_CHANGE
			if (audio->isPaused())
				AIL_stop_sample(audio->m_milesHandle);
			else
				Rva0135961COff(audio->m_milesHandle);
		}
		if (((Rva006B2FC0Event *)audio->m_audioEventRTS.ptr)->isDead())
			audio->m_audioEventRTS->flag45 = true;
		if (audio->m_audioEventRTS->flag45 && (audio->m_audioEventRTS->getAudioEventInfo()->m_control & 0x10))
			audio->m_34 = true;
		unsigned char fading = ((Rva0069ACE0Owner *)this)->advance((Rva0069ACE0Obj **)&playing);
		bool done = FADE_DONE;
		if (done && audio->flag38())
		{
			if (audio->m_audioEventRTS->hasMoreLoops())
				rva006AE250(&playing);
			it = m_list9c8.erase(it);
		}
		else if (audio->m_status == 1 || done)
		{
			AIL_stop_sample(audio->m_milesHandle);
			it = m_list9c8.erase(it);
		}
		else
		{
			if (((Rva00699580Owner *)&m_volumes[audio->m_audioEventRTS->getViewType()])->isDirtyInline((Rva000AF8C0CachedMode **)&audio->m_audioEventRTS->m_eventInfo, 0)
				|| m_631 || fading)
				((Rva006B1B40MilesAudioManager *)this)->rva006B1A00((Rva006B1B40PlayingAudioRef *)&playing);
			if (m_634)
				((Rva0069A6F0Owner *)this)->setReverb((Rva0069A6F0Playing **)&playing);
			++it;
		}
	}

	it = m_list9cc.begin();
	if (it != m_list9cc.end())
	do
	{
		playing = *it;
		PlayingAudioRef &audio = playing;
		if (!audio)
		{
			it = m_list9cc.erase(it);
			continue;
		}
		if (m_631 || (audio->m_3c && !m_637))
		{
			VIEW_CHANGE
			resume3D(&playing);
		}
		if (((Rva006B2FC0Event *)audio->m_audioEventRTS.ptr)->isDead())
			audio->m_audioEventRTS->flag45 = true;
		if (audio->m_audioEventRTS->flag45 && (audio->m_audioEventRTS->getAudioEventInfo()->m_control & 0x10))
			audio->m_34 = true;
		((Rva0069ACE0Owner *)this)->advance((Rva0069ACE0Obj **)&playing);
		bool done = FADE_DONE;
		void *sample3D;
		switch (audio->m_type)
		{
		case 1:
			sample3D = audio->m_milesHandle;
			break;
		case 2:
			sample3D = SAMPLES[(int)audio->m_milesHandle].m_sample3D;
			break;
		default:
			sample3D = 0;
			break;
		}
		if (done && audio->flag38())
		{
			if (audio->m_audioEventRTS->hasMoreLoops())
				rva006AE250(&playing);
			it = m_list9cc.erase(it);
		}
		else if (audio->m_status == 1 || done)
		{
			if (sample3D)
				AIL_stop_3D_sample(sample3D);
			it = m_list9cc.erase(it);
		}
		else if (!sample3D)
		{
			++it;
		}
		else
		{
			bool valid;
			Rva006A1C60Coord pos;
			((Rva006A1C60 *)this)->rva00695F80(&pos, (Rva006A1C60Event *)audio->m_audioEventRTS.ptr, &valid);
			if (valid)
			{
				if (((Rva006B2FC0Slots *)this)->v188(audio->m_audioEventRTS.operator->()))
				{
					audio->flag36() = true;
					audio->flag37() = false;
				}
				else if (audio->flag36())
				{
					audio->flag36() = false;
					audio->flag37() = true;
				}
				float volume = ((Rva006AE150Owner *)this)->compute((Rva006AE150Argument *)audio->m_audioEventRTS.ptr, 0);
				AudioEventRTS *event = audio->m_audioEventRTS.ptr;
				bool audible = isAudible(audio->m_audioEventRTS.ptr);
				if (volume < m_audioSettings->m_7c && !audible)
				{
					if (event->hasMoreLoops())
						rva006AE250(&playing);
					AIL_register_3D_EOS_callback(sample3D, 0);
					it = m_list9cc.erase(it);
					continue;
				}
				if (event->getAudioEventInfo()->m_70 > 0.0f)
				{
					if (((Rva006B2FC0Slots *)this)->v184(&pos))
						AIL_set_3D_sample_occlusion(sample3D, 0.0f);
					else
					{
						float occlusion = audio->m_audioEventRTS->getAudioEventInfo()->m_70;
						AIL_set_3D_sample_occlusion(sample3D, 1.0f - occlusion);
					}
				}
				bool retest = false;
				if (m_635 && audio->m_audioEventRTS->getAudioEventInfo()->m_7c > 0.0f)
					((Rva006A1C60 *)this)->body((Rva006A1C60Wrapper *)&playing, (unsigned char *)&retest);
				if (m_634 || retest)
					((Rva0069A6F0Owner *)this)->setReverb((Rva0069A6F0Playing **)&playing);
				float level = ((Rva006B07B0Owner *)this)->compute((Rva006B07B0Argument *)&playing, (void *)1, 1);
				AIL_set_3D_position(sample3D, pos.x, pos.y, -pos.z);
				AIL_set_3D_sample_volume(sample3D, level);
				++it;
			}
			else
			{
				if (audio->m_audioEventRTS->hasMoreLoops())
					rva006AE250(&playing);
				AIL_register_3D_EOS_callback(sample3D, 0);
				it = m_list9cc.erase(it);
			}
		}
	}
	while (it != m_list9cc.end());

	int count = 0;
	it = m_list9d0.begin();
	while (it != m_list9d0.end())
	{
		playing = *it;
		PlayingAudio *audio = playing;
		if (!audio)
		{
			it = m_list9d0.erase(it);
			continue;
		}
		if (m_631 || (audio->m_3c && !m_637))
		{
			VIEW_CHANGE
			AIL_pause_stream(audio->m_milesHandle, (unsigned char)(audio->isPaused()));
		}
		if (((Rva006B2FC0Event *)audio->m_audioEventRTS.ptr)->isDead())
			audio->m_audioEventRTS->flag45 = true;
		if (audio->m_audioEventRTS->getAudioEventInfo()->m_soundType == 3)
		{
			if (audio->m_audioEventRTS->getViewType() == m_604)
				streams[count++] = it;
			++it;
			continue;
		}
		if (audio->m_audioEventRTS->flag45)
		{
			if (audio->m_audioEventRTS->getAudioEventInfo()->m_control & 0x10)
				audio->m_34 = true;
			else
				audio->m_status = 1;
		}
		unsigned char fading = ((Rva0069ACE0Owner *)this)->advance((Rva0069ACE0Obj **)&playing);
		bool done = FADE_DONE;
		if (done && audio->flag38())
		{
			if (audio->m_audioEventRTS->hasMoreLoops())
				rva006AE250(&playing);
			AIL_pause_stream(audio->m_milesHandle, 1);
			it = m_list9d0.erase(it);
		}
		else if (audio->m_status == 1 || done)
		{
			AIL_pause_stream(audio->m_milesHandle, 1);
			it = m_list9d0.erase(it);
		}
		else
		{
			if (m_634)
				((Rva0069A6F0Owner *)this)->setReverb((Rva0069A6F0Playing **)&playing);
			if (((Rva00699580Owner *)&m_volumes[audio->m_audioEventRTS->getViewType()])->isDirty((Rva000AF8C0CachedMode **)&audio->m_audioEventRTS->m_eventInfo, 0)
				|| fading || m_631)
				((Rva006B1B40MilesAudioManager *)this)->rva006B1A00((Rva006B1B40PlayingAudioRef *)&playing);
			++it;
		}
	}
	for (; count < 2; ++count)
		streams[count] = m_list9d0.end();
}
