// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System
// stlport

// MilesAudioManager::xferAudioHandle, retail 0x006A28D0, 502 bytes.
// The MilesAudioManager vtable at 0x0111C0C0 names this slot 82, and its thunk
// table position confirms the class and the Xfer reference.  The three
// address-derived helper declarations below retain the retail call contracts
// without claiming identities that are not present in the ledger.
//
// Retail keeps the resolved info and event pointers in ESI/EBP across the
// Xfer call and releases the info without a reload or a second null test.
// MSVC 7.1 does that only when the resolver 0x006A20D0 and the reference
// copy-assign 0x00696810 have visible bodies in the TU (retail shares the
// resolver's TU), so both are defined here, noinline; the resolver is matched
// here too.  The version record sits in its
// own block because retail reuses its slot for the info reference.
// Retail also keeps a zero in EBX for the pointer compares and the event in
// EBP. That needs one more test of the event ahead of its accept call, a test
// that leaves no code behind. checkEvent stands for it: both of its arms hold
// only a compiler barrier, so they merge and the test goes away.

#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <deque>
#include <list>
#include <vector>

enum ObjectID;
typedef unsigned int AudioHandle;
typedef unsigned char UnsignedByte;

#include "../../../../Libraries/Source/xfer/xfer.h"
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);

class AudioManagerMutex
{
public:
	__forceinline AudioManagerMutex(void *mutex)
	{
		m_held = 0;
		m_mutex = mutex;
		unsigned long status = WaitForSingleObject(m_mutex, 0xFFFFFFFFu);
		if (status != 0x102u)
			m_held = 1;
	}

	__forceinline ~AudioManagerMutex(void)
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

class AudioEventRTS
{
public:
	// Retail calls ILT 0x00025306, the (name, int) overload at 0x000B2CC0.
	AudioEventRTS(const AsciiString &eventName, int extra);
	virtual ~AudioEventRTS();

	// These two fields are the only AudioEventRTS members this body observes.
	// Keep the intervening layout faithful to the proven 0x70-byte object while
	// leaving its ownership fields opaque to this caller.
	unsigned char m_pad004[8];
	unsigned int m_playingHandle;
	unsigned char m_pad010[0x45 - 0x10];
	unsigned char m_flag45;
	unsigned char m_pad046[0x70 - 0x46];
};

class Rva006AInfo
{
public:
	virtual ~Rva006AInfo();

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

	long m_refCount;
	char m_pad008[0x34 - 0x08];
	unsigned char m_flag34;
};

class AudioInfo006A28D0Ref {
public:
 AudioInfo006A28D0Ref() : ptr(0) {}
 __forceinline ~AudioInfo006A28D0Ref() { if (ptr) ptr->Release_Ref(); }
 Rva006AInfo *ptr;
};

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(
	long volatile *value);

enum RequestType
{
	AR_Play
};

class AudioEventSlot006A20D0
{
public:
	AudioHandle getPlayingHandle(void) const { return m_playingHandle; }

private:
	char m_pad000[0xc];
	AudioHandle m_playingHandle;
	char m_pad010[0x78 - 0x10];
};

class RefCountedPlayingAudio
{
public:
	virtual ~RefCountedPlayingAudio();

	void Add_Ref(void) { InterlockedIncrement(&m_refCount); }

	void Release_Ref(void)
	{
		long n = InterlockedDecrement(&m_refCount);
		if (n <= 0)
			delete this;
	}

	long m_refCount;
};

class PlayingAudio : public RefCountedPlayingAudio
{
public:
	char m_pad008[0x14 - 8];
	AudioEventSlot006A20D0 *getEvent(void) const { return m_audioEventRTS; }
	AudioEventSlot006A20D0 *m_audioEventRTS;
};

class PlayingAudioRef
{
public:
	PlayingAudioRef(void) : m_pointer(0) {}
	void clear(void)
	{
		if (m_pointer)
		{
			m_pointer->Release_Ref();
			m_pointer = 0;
		}
	}
	~PlayingAudioRef(void)
	{
		if (m_pointer)
			m_pointer->Release_Ref();
	}

	// The deque copy bodies at retail 0x0069F1C0/0x0069CC60 retain the
	// incoming reference before releasing the old one (with self-assign guard).
	// Keep this shared element contract consistent with the verified erase TU.
	PlayingAudioRef &operator=(const PlayingAudioRef &other)
	{
		if (this != &other)
		{
			if (other.m_pointer)
				other.m_pointer->Add_Ref();
			if (m_pointer)
				m_pointer->Release_Ref();
			m_pointer = other.m_pointer;
		}
		return *this;
	}

	// Out-of-line copy of the same assignment, retail 0x00696810.
	__declspec(noinline) PlayingAudioRef &rva00696810(const PlayingAudioRef &other)
	{
		if (this != &other)
		{
			if (other.m_pointer)
				other.m_pointer->Add_Ref();
			if (m_pointer)
				m_pointer->Release_Ref();
			m_pointer = other.m_pointer;
		}
		return *this;
	}

	operator PlayingAudio *(void) const { return m_pointer; }
	PlayingAudio *operator->(void) const { return m_pointer; }

private:
	PlayingAudio *m_pointer;
};

// The AudioRequest destructor at 0x006912A0 carries this ledger name.
class BfmeHostESG
{
public:
	~BfmeHostESG();
};

struct AudioRequest : public BfmeHostESG
{
	RequestType m_request;
	AudioEventSlot006A20D0 *m_event;
	AudioHandle m_handleToInteractOn;
};

// Handle-keyed request table at +0x50; its find is 0x006A1650.
struct Rva006A0810Node
{
	Rva006A0810Node *m_next;
	AudioRequest *m_request;
};

struct SelfPair006A1650
{
	Rva006A0810Node *m_value;
	void *m_owner;
};

class Rva006A1650Maker
{
public:
	SelfPair006A1650 *make(SelfPair006A1650 *result, void *argument);
};

typedef _STL::vector<AudioEventSlot006A20D0> EventVector;
typedef _STL::list<AudioRequest *> AudioRequestList;
typedef _STL::list<PlayingAudioRef> PlayingAudioList;
typedef _STL::deque<PlayingAudioRef> PlayingAudioDeque;

class MilesAudioManager
{
public:
	virtual void slot00();
	virtual void xferAudioHandle(Xfer &xfer, AudioHandle *handle);
	bool rva006A20D0(unsigned int handle, void *eventOut, void *playingOut);

private:
	char m_pad004[0x4c - 4];
	AudioRequestList m_audioRequests;
	Rva006A1650Maker m_requestTable050;
	char m_pad051[0x94 - 0x51];
	EventVector m_events[3];
	char m_pad0b8[0x95c - 0xb8];
	void *m_mutex;
	char m_pad960[0x9c8 - 0x960];
	PlayingAudioList m_playingSounds;
	PlayingAudioList m_playing3DSounds;
	PlayingAudioList m_playingStreams;
	PlayingAudioDeque m_deques9d4[3][2];
};

// Retail 0x006A20D0 (ILT 0x00008549): resolve an audio handle to the event that
// carries it and to the playing audio, if any.  Handles below 5 are the
// reserved AHSV_* values.  The lookup order is the 2D, 3D and stream lists,
// then per slot the event vector at +0x94 and the two deques at +0x9d4, then
// the pending requests, then the handle-keyed request table at +0x50.
__declspec(noinline) bool MilesAudioManager::rva006A20D0(unsigned int handle, void *eventOut, void *playingOut)
{
	AudioEventSlot006A20D0 **event = (AudioEventSlot006A20D0 **)eventOut;
	PlayingAudioRef *ref = (PlayingAudioRef *)playingOut;
	if (event)
		*event = 0;
	if (ref)
		ref->clear();
	if (handle < 5)
		return false;

	PlayingAudioRef playing;
	for (PlayingAudioList::iterator it = m_playingSounds.begin(); it != m_playingSounds.end(); ++it)
	{
		playing = *it;
		if (playing && playing->getEvent()->getPlayingHandle() == handle)
		{
			if (event)
				*event = playing->getEvent();
			if (ref)
				ref->rva00696810(playing);
			return true;
		}
	}

	for (PlayingAudioList::iterator it = m_playing3DSounds.begin(); it != m_playing3DSounds.end(); ++it)
	{
		playing = *it;
		if (playing && playing->getEvent()->getPlayingHandle() == handle)
		{
			if (event)
				*event = playing->getEvent();
			if (ref)
				*ref = playing;
			return true;
		}
	}

	for (PlayingAudioList::iterator it = m_playingStreams.begin(); it != m_playingStreams.end(); ++it)
	{
		playing = *it;
		if (playing && playing->getEvent()->getPlayingHandle() == handle)
		{
			if (event)
				*event = playing->getEvent();
			if (ref)
				*ref = playing;
			return true;
		}
	}

	{
		for (int i = 0; i < 3; ++i)
		{
			EventVector &events = m_events[i];
			for (EventVector::iterator eit = events.begin(); eit != events.end(); ++eit)
			{
				if (eit->getPlayingHandle() == handle)
				{
					if (event)
						*event = &*eit;
					return true;
				}
			}

			for (int j = 0; j < 2; ++j)
			{
				PlayingAudioDeque &queue = m_deques9d4[i][j];
				const PlayingAudioDeque::iterator qend = queue.end();
				for (PlayingAudioDeque::iterator qit = queue.begin(); qit != qend; ++qit)
				{
					playing = *qit;
					if (playing && playing->getEvent()->getPlayingHandle() == handle)
					{
						if (event)
							*event = playing->getEvent();
						if (ref)
							*ref = playing;
						return true;
					}
				}
			}
		}
	}

	for (AudioRequestList::iterator ait = m_audioRequests.begin(); ait != m_audioRequests.end(); ++ait)
	{
		AudioRequest *req = *ait;
		if (req && req->m_event && req->m_event->getPlayingHandle() == handle)
		{
			if (event)
				*event = req->m_event;
			return true;
		}
	}

	{
		SelfPair006A1650 found;
		m_requestTable050.make(&found, (void *)handle);
		if (found.m_value)
		{
			AudioRequest *req = found.m_value->m_request;
			if (event)
				*event = req->m_event;
			return true;
		}
	}

	return false;
}

extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class BfmeSeedTarget;

class BfmeSubAccept_0002C41C
{
public:
	void bfmeAccept(BfmeSeedTarget *target);

private:
	char m_bfmePad0[0xC];
	void *m_bfmeField;
};

extern void j_00008549(void);
// VA 0x01336E50 is AsciiString::TheEmptyString.
#define TheBfmeCrateNameDefault AsciiString::TheEmptyString

#pragma comment(linker, "/alternatename:??1AudioEventRTS@@QAE@XZ=?j_00026f35@@YAXXZ")


static __forceinline void checkEvent(const AudioEventRTS *event)
{
	if (event)
		_ReadWriteBarrier();
	else
		_ReadWriteBarrier();
}

void MilesAudioManager::xferAudioHandle(Xfer &xfer, AudioHandle *handle)
{
	{
		Xfer::Version version;
		version.data[0] = 1;
		version.data[1] = 1;
		xfer == version;
	}
	if (xfer.IsCRC())
		return;

	if (xfer.IsStoring())
	{
		AudioManagerMutex guard(m_mutex);
		bool accepted;
		AudioInfo006A28D0Ref info;
		AudioEventRTS *event;
		accepted = rva006A20D0(*handle, &event, &info);

		if (accepted)
		{
			if (event == 0 || event->m_flag45)
				accepted = false;
			if (info.ptr != 0 && info.ptr->m_flag34)
				accepted = false;
		}

		xfer == accepted;
		if (accepted)
		{
			checkEvent(event);
			reinterpret_cast<BfmeSubAccept_0002C41C *>(event)->bfmeAccept(
				reinterpret_cast<BfmeSeedTarget *>(&xfer));
		}
	}
	else
	{
		AudioManagerMutex guard(m_mutex);
		bool hasEvent;
		xfer == hasEvent;
		if (hasEvent)
		{
			AudioEventRTS event(TheBfmeCrateNameDefault, 0);
			reinterpret_cast<BfmeSubAccept_0002C41C *>(&event)->bfmeAccept(
				 reinterpret_cast<BfmeSeedTarget *>(&xfer));
			*handle = event.m_playingHandle;
		}
		else
		{
			*handle = 1;
		}
	}
}
