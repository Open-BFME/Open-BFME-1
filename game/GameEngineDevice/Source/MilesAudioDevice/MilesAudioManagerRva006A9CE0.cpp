// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport

#include <list>
#include <deque>
#include <vector>
#include <hash_set>
#include "ascii_string.h"

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(
	long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value);

enum RequestType
{
	AR_Play
};

class AudioEventInfo
{
public:
	virtual void slot00();
	virtual const AsciiString &getAudioName() const;
};

// This unit's AudioEventRTS view emits an inline getEventName that differs from
// retail's 0x00087400; rename it so only retail-equal copies carry the
// name in the link. The calls in this file are unchanged.
#define getEventName getEventName_LocalView
class AudioEventRTS
{
public:
	AudioEventRTS &operator=(const AudioEventRTS &other);
	~AudioEventRTS();
	const AsciiString &getEventName(void) const { return m_info->getAudioName(); }
	int getAudioType(void) const { return m_audioType; }

private:
	char m_pad000[8];
	AudioEventInfo *m_info;
	char m_pad00c[0x28 - 0xc];
	int m_audioType;
	char m_pad02c[0x78 - 0x2c];
};

class Rva00698DD0Base
{
private:
	char m_pad[0x70];
};

class Rva0069C9D0Element : public Rva00698DD0Base
{
public:
	Rva0069C9D0Element &operator=(const Rva0069C9D0Element &other)
	{
		reinterpret_cast<AudioEventRTS *>(this)->operator=(
			*reinterpret_cast<const AudioEventRTS *>(&other));
		m_word70 = other.m_word70;
		m_byte74 = other.m_byte74;
		return *this;
	}
	~Rva0069C9D0Element() { ((AudioEventRTS *)this)->~AudioEventRTS(); }
	const AsciiString &getEventName(void) const
	{
		return ((const AudioEventRTS *)this)->getEventName();
	}

private:
	unsigned int m_word70;
	unsigned char m_byte74;
	char m_pad75[3];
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

struct AudioRequest006A6B40
{
	int m_request;
	AudioEventRTS *m_event;
	unsigned int m_hash;
};

struct RequestHash006A6B40
{
	unsigned int operator()(const AudioRequest006A6B40 *p) const
	{
		if (!p)
			return 0;
		return p->m_hash;
	}
};

// Same body as the STLport one, declared inline: retail expands it in both
// iterator steps below.
namespace _STL
{
template <>
inline _Hashtable_node<AudioRequest006A6B40 *> *_Hashtable_iterator<
	AudioRequest006A6B40 *, AudioRequest006A6B40 *, RequestHash006A6B40,
	_Identity<AudioRequest006A6B40 *>, equal_to<AudioRequest006A6B40 *>,
	allocator<AudioRequest006A6B40 *> >::_M_skip_to_next()
{
	size_t count;
	size_t bucket = _M_ht->_M_bkt_num(_M_cur->_M_val);
	count = this->_M_ht->bucket_count();
	_Node *node = 0;
	while (node == 0 && ++bucket < count)
		node = (_Node *)_M_ht->_M_buckets[bucket];
	return node;
}
}

typedef _STL::hash_set<AudioRequest006A6B40 *, RequestHash006A6B40> RequestTable;
typedef _STL::vector<Rva0069C9D0Element> EventVector;
typedef _STL::list<AudioRequest006A6B40 *> AudioRequestList;
typedef _STL::list<PlayingAudioRef> PlayingAudioList;
typedef _STL::deque<PlayingAudioRef> PlayingAudioDeque;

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

class MilesAudioManager
{
public:
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual void v05();
	virtual void v06();
	virtual void v07();
	virtual void v08();
	virtual void v09();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void rva006A9CE0(const AsciiString &eventName, int audioType);
	void rva006A59F0(PlayingAudio *release);

private:
	char m_pad004[0x4c - 4];
	AudioRequestList m_audioRequests;
	RequestTable m_requestTable050;
	char m_pad064[0x94 - 0x64];
	EventVector m_events[3];
	char m_pad0b8[0x95c - 0xb8];
	void *m_mutex;
	char m_pad960[0x9c8 - 0x960];
	PlayingAudioList m_playingSounds;
	PlayingAudioList m_playing3DSounds;
	PlayingAudioList m_playingStreams;
	PlayingAudioDeque m_deques9d4[3][2];
};

// Retail 0x006A9CE0 (ILT 0x000474AB, vtable 0x0111C0C0 slot 18): drop every
// trace of the named event for one audio type.  It releases the matching
// entries of the 2D, 3D and stream lists, empties them out of that type's two
// deques and event vector, then removes the pending requests that carry the
// event from the pointer-keyed table at +0x50 and from the list at +0x4C.
// The method name is unproven, so it keeps an address-derived one.
void MilesAudioManager::rva006A9CE0(const AsciiString &eventName, int audioType)
{
	MilesAudioScopedMutex guard(m_mutex);

	PlayingAudioRef playing;
	PlayingAudioList::iterator it;
	for (PlayingAudioList::iterator it = m_playingSounds.begin(); it != m_playingSounds.end(); )
	{
		playing = *it;
		if (playing && playing->getEvent()->getEventName().compare(eventName) == 0 &&
			playing->getEvent()->getAudioType() == audioType)
		{
			rva006A59F0(playing);
			it = m_playingSounds.erase(it);
		}
		else
			++it;
	}

	for (it = m_playing3DSounds.begin(); it != m_playing3DSounds.end(); )
	{
		playing = *it;
		if (playing && playing->getEvent()->getEventName().compare(eventName) == 0 &&
			playing->getEvent()->getAudioType() == audioType)
		{
			rva006A59F0(playing);
			it = m_playing3DSounds.erase(it);
		}
		else
			++it;
	}

	for (it = m_playingStreams.begin(); it != m_playingStreams.end(); )
	{
		playing = *it;
		if (playing && playing->getEvent()->getEventName().compare(eventName) == 0 &&
			playing->getEvent()->getAudioType() == audioType)
		{
			rva006A59F0(playing);
			it = m_playingStreams.erase(it);
		}
		else
			++it;
	}

	for (int j = 0; j < 2; ++j)
	{
		PlayingAudioDeque &queue = m_deques9d4[audioType][j];
		for (PlayingAudioDeque::iterator qit = queue.begin(); qit != queue.end(); )
		{
			playing = *qit;
			if (playing && playing->getEvent()->getEventName().compare(eventName) == 0 &&
				playing->getEvent()->getAudioType() == audioType)
				qit = queue.erase(qit);
			else
				++qit;
		}
	}

	for (EventVector::iterator eit = m_events[audioType].begin(); eit != m_events[audioType].end(); )
	{
		if (eit->getEventName().compare(eventName) == 0)
			eit = m_events[audioType].erase(eit);
		else
			++eit;
	}

	for (RequestTable::iterator rit = m_requestTable050.begin(); rit != m_requestTable050.end(); )
	{
		if ((*rit)->m_event && (*rit)->m_event->getEventName().compare(eventName) == 0)
		{
			RequestTable::iterator old = rit;
			++rit;
			AudioRequest006A6B40 *removed = *old;
			m_requestTable050.erase(old);
			delete (BfmeHostESG *)removed;
		}
		else
			++rit;
	}

	AudioRequestList::iterator ait;
	for (ait = m_audioRequests.begin(); ait != m_audioRequests.end(); )
	{
		AudioRequest006A6B40 *request = *ait;
		if (request->m_request == AR_Play && request->m_event &&
			request->m_event->getEventName().compare(eventName) == 0)
			ait = m_audioRequests.erase(ait);
		else
			++ait;
	}
}
