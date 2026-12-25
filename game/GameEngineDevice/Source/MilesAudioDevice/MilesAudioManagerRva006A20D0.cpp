// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#include <list>
#include <deque>
#include <vector>

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(
	long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value);

typedef unsigned int AudioHandle;

enum RequestType
{
	AR_Play
};

class AudioEventRTS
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
	AudioEventRTS *getEvent(void) const { return m_audioEventRTS; }
	AudioEventRTS *m_audioEventRTS;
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
	AudioEventRTS *m_event;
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

typedef _STL::vector<AudioEventRTS> EventVector;
typedef _STL::list<AudioRequest *> AudioRequestList;
typedef _STL::list<PlayingAudioRef> PlayingAudioList;
typedef _STL::deque<PlayingAudioRef> PlayingAudioDeque;

class MilesAudioManager
{
public:
	virtual void slot00();
	bool rva006A20D0(unsigned int handle, void *eventOut, void *playingOut);

private:
	char m_pad004[0x4c - 4];
	AudioRequestList m_audioRequests;
	Rva006A1650Maker m_requestTable050;
	char m_pad051[0x94 - 0x51];
	EventVector m_events[3];
	char m_pad0b8[0x9c8 - 0xb8];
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
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in MilesAudioManagerXferAudioHandle.cpp.
inline __declspec(noinline) bool MilesAudioManager::rva006A20D0(unsigned int handle, void *eventOut, void *playingOut)
{
	AudioEventRTS **event = (AudioEventRTS **)eventOut;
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

// ?forceMilesAudioManagerRva006A20D0@@YAPAXXZ absent-from-retail
void *forceMilesAudioManagerRva006A20D0()
{
	bool (MilesAudioManager::*function)(unsigned int handle, void *eventOut, void *playingOut) = &MilesAudioManager::rva006A20D0;
	return *(void **)&function;
}
