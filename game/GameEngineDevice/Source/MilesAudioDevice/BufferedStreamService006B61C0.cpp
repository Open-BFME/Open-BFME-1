// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// ?Rva006B61C0Pump@MilesAudioManager@@QAEXXZ
//
// Services the 0x40-byte buffered-stream slots in round-robin order, starting
// after the slot handled last. Each active slot is worked on under the manager's
// mutex; when the mutex is taken the pass ends. A stopped slot ends its sample, a
// finished attack portion opens the next file, and the play buffer is refilled up
// to the current play offset (transferBytesToPlayBuffer, 0x006B5A80), first to
// its end when the play offset wrapped around.

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);
extern "C" __declspec(dllimport) void __stdcall AIL_stop_3D_sample(void *);
extern "C" __declspec(dllimport) Int __stdcall AIL_3D_sample_status(void *);
extern "C" __declspec(dllimport) void __stdcall AIL_resume_3D_sample(void *);
extern "C" __declspec(dllimport) void __stdcall AIL_start_3D_sample(void *);
extern "C" __declspec(dllimport) UnsignedInt __stdcall AIL_3D_sample_offset(void *);
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_sample_loop_count(void *, Int);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Rva00691140Handle
{
public:
	Rva00691140Handle &operator=(const Rva00691140Handle &other);

	void *m_pointer;
};

class Rva006910F0Handle : public Rva00691140Handle
{
public:
	~Rva006910F0Handle();
};

enum PortionToPlay
{
	PP_Attack,
	PP_Sound,
	PP_Decay,
	PP_Done
};

class AudioEventRTS
{
public:
	void advanceNextPlayPortion();
	PortionToPlay getNextPlayPortion() const { return m_portionToPlayNext; }

	unsigned char pad00[0x45];
	Bool m_flag45;
	unsigned char pad46[0x60 - 0x46];
	PortionToPlay m_portionToPlayNext;
};

// The slot's +0x08 event reference.
class AudioEventRef
{
public:
	AudioEventRTS *operator->() const { return ptr; }

	AudioEventRTS *ptr;
};

// The +0xB00 worker.
class Rva00694710AudioWorker
{
public:
	Rva006910F0Handle rva00694130(const AudioEventRef &event, Int mode);
};

enum PlayingAudioType
{
	PAT_Sample,
	PAT_3DSample,
	PAT_Stream,
	PAT_Invalid
};

class PlayingAudio
{
public:
	virtual ~PlayingAudio();
	void Release_Ref()
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

	long m_refCount;
	void *m_milesHandle;
	PlayingAudioType m_type;
	unsigned char pad010[0x39 - 0x10];
	Bool m_requestStop;
	Bool m_systemRequestStop;
	Bool m_fadeRequestStop;
	Bool m_cleanupRequestStop;
};

class PlayingAudioRef
{
public:
	PlayingAudioRef(const PlayingAudioRef &other)
	{
		ptr = other.ptr;
		if (ptr)
			InterlockedIncrement(&ptr->m_refCount);
	}
	~PlayingAudioRef()
	{
		if (ptr)
			ptr->Release_Ref();
	}

	PlayingAudio *ptr;
};

struct StreamSlot006B7E70
{
	Bool m_active;
	Bool m_stop;
	void *m_request;
	AudioEventRef m_event;
	unsigned char pad0c[4];
	PlayingAudioRef m_playing;
	unsigned char *m_destination;
	UnsignedInt m_destinationLength;
	void *m_source;
	Rva00691140Handle m_handle20;
	Rva00691140Handle m_handle24;
	Int m_sourceEnd;
	Int m_sourcePosition;
	UnsignedInt m_destinationPosition;
	Int m_sampleRate;
	Int m_bitsPerSample;
	Bool m_complete;
	unsigned char pad3d[3];
};

typedef char StreamSlot006B7E70MustBe40[(sizeof(StreamSlot006B7E70) == 0x40) ? 1 : -1];

class TryMutex006B61C0
{
public:
	TryMutex006B61C0() : m_held(false) {}
	~TryMutex006B61C0()
	{
		if (m_held)
		{
			ReleaseMutex(m_mutex);
			m_held = false;
		}
	}
	Bool acquire(void *mutex)
	{
		if (WaitForSingleObject(m_mutex = mutex, 0) == 0x102)
			return false;
		m_held = true;
		return true;
	}

	void *m_mutex;
	Bool m_held;
};

class MilesAudioManager
{
public:
	void Rva006B61C0Pump();
	void resume3D(PlayingAudioRef *playingRef);
	void transferBytesToPlayBuffer(StreamSlot006B7E70 *slot, UnsignedInt end);

private:
	__forceinline void openNextFile(StreamSlot006B7E70 *slot)
	{
		if (slot->m_event->m_flag45 && !slot->m_handle24.m_pointer && slot->m_event->getNextPlayPortion() == PP_Sound)
		{
			slot->m_event->advanceNextPlayPortion();
			if (slot->m_event->getNextPlayPortion() == PP_Decay)
				slot->m_handle24 = m_worker->rva00694130(slot->m_event, 1);
		}
	}

	__forceinline void refill(StreamSlot006B7E70 *slot)
	{
		UnsignedInt offset = AIL_3D_sample_offset(slot->m_request);
		if (offset >= slot->m_destinationLength)
			offset = 0;
		Bool wasComplete = slot->m_complete;
		if (offset > slot->m_destinationPosition)
		{
			// Keeps this call apart from the one after the wrap-around below.
			_ReadWriteBarrier();
			transferBytesToPlayBuffer(slot, offset);
		}
		else if (offset < slot->m_destinationPosition)
		{
			transferBytesToPlayBuffer(slot, slot->m_destinationLength);
			if (slot->m_source == 0 && slot->m_event->getNextPlayPortion() == PP_Done)
			{
				AIL_set_3D_sample_loop_count(slot->m_request, 1);
				slot->m_active = false;
				return;
			}
			transferBytesToPlayBuffer(slot, offset);
		}
		if (slot->m_complete && !wasComplete)
		{
			AIL_start_3D_sample(slot->m_request);
			PlayingAudioRef playing = slot->m_playing;
			resume3D(&playing);
		}
	}

	unsigned char pad000[0x95c];
	void *m_streamMutex;
	unsigned char pad960[0xb00 - 0x960];
	Rva00694710AudioWorker *m_worker;
	unsigned char padb04[0xb44 - 0xb04];
	StreamSlot006B7E70 *m_streams;
	Int m_streamCount;
};

static Int s_lastStream;

// Matched on its own at 0x0069A920 (MilesAudioManagerResume3D.cpp). Its body is
// visible here because retail keeps registers across the call that it leaves alone.
inline __declspec(noinline) void MilesAudioManager::resume3D(PlayingAudioRef *playingRef)
{
	PlayingAudio *playing = playingRef->ptr;
	PlayingAudioType type = playing->m_type;
	void *sample;

	switch (type)
	{
		case PAT_3DSample:
			sample = playing->m_milesHandle;
			break;
		case PAT_Stream:
		{
			unsigned int handle = (unsigned int)playing->m_milesHandle;
			sample = m_streams[handle].m_request;
			break;
		}
		default:
			return;
	}

	if (!sample)
		return;

	do
	{
		if (playing->m_requestStop)
			break;
		if (playing->m_systemRequestStop)
			break;
		if (playing->m_fadeRequestStop)
			break;
		if (playing->m_cleanupRequestStop)
			break;
		goto resumePlaying;
	}
	while (false);

	if (AIL_3D_sample_status(sample) != 2)
		AIL_stop_3D_sample(sample);
	return;

resumePlaying:
	{
		if (type == PAT_Stream)
		{
			unsigned int handle = (unsigned int)playing->m_milesHandle;
			StreamSlot006B7E70 *state = m_streams + handle;
			if (state->m_stop)
				return;
			if (AIL_3D_sample_status(state->m_request) == 8)
				return AIL_resume_3D_sample(state->m_request);
		}
		else if (AIL_3D_sample_status(playingRef->ptr->m_milesHandle) == 8)
			return AIL_resume_3D_sample(playingRef->ptr->m_milesHandle);

		return;
	}
}

void MilesAudioManager::Rva006B61C0Pump()
{
	Int index = s_lastStream;
	Int start = index;
	do
	{
		if (++index >= m_streamCount)
			index = 0;
		StreamSlot006B7E70 *slot = &m_streams[index];
		if (slot->m_active)
		{
			TryMutex006B61C0 guard;
			if (!guard.acquire(m_streamMutex))
				return;
			s_lastStream = index;
			if (!slot->m_active)
				continue;
			if (slot->m_stop)
			{
				AIL_stop_3D_sample(slot->m_request);
				slot->m_active = false;
				continue;
			}
			openNextFile(slot);
			refill(slot);
		}
	} while (index != start);
}
