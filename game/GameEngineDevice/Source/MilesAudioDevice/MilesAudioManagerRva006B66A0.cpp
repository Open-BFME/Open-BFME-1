// ?rva006B66A0@Rva006B66A0AudioOwner@@QAE_NPAVRva006B66A0AudioHolder@@HH@Z
// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Retail 0x006B66A0, 495 bytes: queues a sound request for the Miles update.
// A sound that cannot play now is moved to its next loop first, or refused.
// Open BFME 2 (e2e99959) has the same body as MilesAudioManager::addAudioEventSound,
// Code/GameEngineDevice/Source/MilesAudioDevice/MilesAudioMultisound.cpp at 0x0005D57B.
// That name is a donor lead only, so the owner, record and method stay named by address.
//
// Holding canPlayNow's result in a local gives retail's registers: the owner in EBX
// and the record spilled into the first parameter's slot. Testing the call directly
// spills the owner instead.

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *value);

struct Rva006B66A0List;

namespace _STL
{
template <bool Threads, int Inst>
class __node_alloc
{
	friend struct ::Rva006B66A0List;

	static void *_M_allocate(unsigned int size);
};
}

extern float g_bfmeElapsedScale;	// 0x0111BB98
extern float g_Va0112E8B0;

// ILT thunk to the still-unnamed record allocator at 0x006955C0.
extern void j_00023f79();

class Rva006B66A0RefBase
{
public:
	virtual ~Rva006B66A0RefBase();

	void addRef() { InterlockedIncrement(&m_refCount); }
	void releaseRef()
	{
		long count = InterlockedDecrement(&m_refCount);
		if (count <= 0)
			delete this;
	}

	long m_refCount;
};

struct Rva006B66A0AudioInfo
{
	int soundType() const { return m_soundType; }

	unsigned char m_pad00[0x84];
	int m_soundType;
};

class Rva006B66A0EventData
{
public:
	virtual void eventSlot00();

	void *m_filename;
	Rva006B66A0AudioInfo *m_eventInfo;
	unsigned char m_pad0c[0x1c];
	unsigned int m_viewType;
	unsigned char m_pad2c[0x18];
	bool m_flag44;
	bool m_flag45;
	bool m_flag46;
	bool m_flag47;
	unsigned char m_pad48[0x0c];
	float m_delay;
	unsigned char m_pad58[0x18];
};

class AudioEventRTS : public Rva006B66A0EventData, public Rva006B66A0RefBase
{
public:
	bool hasMoreLoops() const;
	void bfmeGenerateFilename();
	void advanceNextPlayPortion();
	unsigned int getSoundClass() const;

	Rva006B66A0AudioInfo *getEventInfo() const { return m_eventInfo; }
	float getDelay() const { return m_delay; }
	unsigned int getViewType() const { return m_viewType; }
	void setFlag47(bool value) { m_flag47 = value; }
};

class Gen_000B2860
{
public:
	void bfmeClamp(float first, float second);
};

class SoundManager
{
public:
	bool canPlayNow(AudioEventRTS *event);
};

class Rva006B66A0AudioHolder
{
public:
	Rva006B66A0AudioHolder &operator=(const Rva006B66A0AudioHolder &other)
	{
		if (this != &other)
		{
			if (other.m_pointer)
				other.m_pointer->addRef();
			if (m_pointer)
				m_pointer->releaseRef();
			m_pointer = other.m_pointer;
		}
		return *this;
	}
	AudioEventRTS *operator->() const { return m_pointer; }
	AudioEventRTS *get() const { return m_pointer; }

	AudioEventRTS *m_pointer;
};

class AudioEventRef
{
public:
	AudioEventRTS *ptr;
};

class Gen006BA220;

class Rva006910F0Handle
{
public:
	~Rva006910F0Handle();

	Gen006BA220 *m_receiver;
};

class Rva00691140Handle
{
public:
	Rva00691140Handle &operator=(const Rva00691140Handle &other);

	Gen006BA220 *m_receiver;
};

class Rva00694710AudioWorker
{
public:
	Rva006910F0Handle rva00694130(const AudioEventRef &event, int value);
};

struct Rva006B66A0Record
{
	int m_value00;
	Rva006B66A0AudioHolder m_event;
	int m_state;
	Rva00691140Handle m_file;
	bool m_flag10;
	bool m_flag11;
	bool m_flag12;
	bool m_flag13;
	bool m_flag14;
};

struct Rva006B66A0Link
{
	Rva006B66A0Link *m_next;
	Rva006B66A0Link *m_prev;
	Rva006B66A0Record *m_value;
};

struct Rva006B66A0List
{
	void push_back(Rva006B66A0Record *const &value) { insert(m_node, value); }
	void insert(Rva006B66A0Link *position, Rva006B66A0Record *const &value)
	{
		Rva006B66A0Link *node = createNode(value);
		Rva006B66A0Link *previous = position->m_prev;
		node->m_next = position;
		node->m_prev = previous;
		previous->m_next = node;
		position->m_prev = node;
	}
	Rva006B66A0Link *createNode(Rva006B66A0Record *const &value)
	{
		Rva006B66A0Link *node = (Rva006B66A0Link *)
			_STL::__node_alloc<true, 0>::_M_allocate(sizeof(Rva006B66A0Link));
		Rva006B66A0Record **slot = &node->m_value;
		if (slot)
			*slot = value;
		return node;
	}

	Rva006B66A0Link *m_node;
};

class Rva006B66A0AudioOwner
{
public:
	virtual void ownerSlot00();
	bool rva006B66A0(Rva006B66A0AudioHolder *event, int requestType, int allowLocal);

private:
	Rva006B66A0Record *allocateRecord()
	{
		typedef Rva006B66A0Record *(Rva006B66A0AudioOwner::*Allocate)();
		union
		{
			void (__cdecl *freeFunction)();
			Allocate memberFunction;
		} allocate;
		allocate.freeFunction = ::j_00023f79;
		return (this->*allocate.memberFunction)();
	}

	unsigned char m_pad04[0x48];
	Rva006B66A0List m_requests;
	unsigned char m_pad50[0x63c - 0x50];
	unsigned int m_viewFlags63C[3];
	unsigned int m_viewFlags648[3];
	unsigned char m_pad654[0xb00 - 0x654];
	Rva00694710AudioWorker *m_worker;
};

bool Rva006B66A0AudioOwner::rva006B66A0(
	Rva006B66A0AudioHolder *event, int requestType, int allowLocal)
{
	bool available = reinterpret_cast<SoundManager *>(this)->canPlayNow(event->get());
	if (!available)
	{
		if ((*event)->getDelay() < g_bfmeElapsedScale && (*event)->hasMoreLoops())
		{
			(*event)->bfmeGenerateFilename();
			if ((*event)->hasMoreLoops())
			{
				(*event)->advanceNextPlayPortion();
				(*event)->m_flag44 = true;
				reinterpret_cast<Gen_000B2860 *>(event->get())->bfmeClamp(34.3333321f, g_Va0112E8B0);
			}
		}
		if (!((*event)->getDelay() >= g_bfmeElapsedScale) && !(*event)->hasMoreLoops())
			return false;
	}

	Rva006B66A0Record *record = allocateRecord();
	record->m_event = *event;
	record->m_value00 = 0;
	if (requestType == 1)
	{
		record->m_event->setFlag47(false);
		record->m_flag14 = true;
	}

	unsigned int soundClass = (*event)->getSoundClass();
	if (m_viewFlags63C[(*event)->getViewType()] & soundClass)
		record->m_flag12 = true;
	if (m_viewFlags648[(*event)->getViewType()] & soundClass)
		record->m_flag13 = true;

	if ((*event)->getEventInfo()->soundType() == 2)
	{
		int priority = (*event)->getDelay() >= g_bfmeElapsedScale ? 0 : 1;
		if ((*event)->getDelay() < g_bfmeElapsedScale && !allowLocal)
			priority = 2;
		record->m_file = reinterpret_cast<const Rva00691140Handle &>(
			m_worker->rva00694130(*reinterpret_cast<const AudioEventRef *>(event), priority));
	}

	m_requests.push_back(record);
	return true;
}
