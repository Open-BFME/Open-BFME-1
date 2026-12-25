// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// BFME's pauseAudio (0x006A8540, vtable 0x0111C0C0 slot +0x2C) and resumeAudio
// (0x006A8970, slot +0x30) and the private Miles helper at 0x0069A920 both
// call.  The callers pass the manager in ECX and the address of their
// PlayingAudioRef local as the sole stack argument; the helper returns with
// ret 4.  Its body must be visible here: retail does not reload the local
// after the call.
//
// This is a BFME helper, not the one-argument Zero Hour resumeAudio method.
// The extra handle-state table and four pause flags are the BFME layout seen
// in the matched MilesAudioManager stopAudio sibling.  The arguments of
// pauseAudio and resumeAudio are the affected lists, a mask over the event
// index at +0x28, and whether the per-index states stay as they are.
// Retail's thunk table contradicts both names with every argument type tried,
// so the two members keep address-derived names.

#include <list>

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);
extern "C" __declspec(dllimport) void __stdcall AIL_stop_sample(void *sample);
extern "C" __declspec(dllimport) void __stdcall AIL_stop_3D_sample(void *sample);
extern "C" __declspec(dllimport) void __stdcall AIL_pause_stream(
	void *stream, int pause);
extern "C" __declspec(dllimport) void __stdcall AIL_resume_sample(void *sample);
extern "C" __declspec(dllimport) int __stdcall AIL_3D_sample_status(void *sample);
extern "C" __declspec(dllimport) void __stdcall AIL_resume_3D_sample(void *sample);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(
	long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value);

enum AudioAffect
{
	AudioAffect_Music = 0x01,
	AudioAffect_Sound = 0x02,
	AudioAffect_Sound3D = 0x04,
	AudioAffect_Speech = 0x08,
	AudioAffect_Bit10 = 0x10,
	AudioAffect_Bit20 = 0x20
};

enum PlayingAudioType
{
	PAT_Sample,
	PAT_3DSample,
	PAT_Stream,
	PAT_Invalid
};

enum PlayingStatus
{
	PS_Playing,
	PS_Stopped,
	PS_Paused
};

class AudioEventRTS
{
public:
	unsigned int getSoundClass(void) const;
	unsigned int getAffectIndex(void) const { return m_affectIndex; }

private:
	char m_prefix[0x28];
	unsigned int m_affectIndex;
};

class RefCountedPlayingAudio
{
public:
	virtual ~RefCountedPlayingAudio();

	void Add_Ref(void)
	{
		InterlockedIncrement(&m_refCount);
	}

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

private:
	long m_refCount;
};

class PlayingAudio : public RefCountedPlayingAudio
{
public:
	void *m_milesHandle;
	PlayingAudioType m_type;
	PlayingStatus m_status;
	AudioEventRTS *m_audioEventRTS;
	char m_pad018[0x39 - 0x18];
	bool m_requestStop;
	bool m_systemRequestStop;
	bool m_fadeRequestStop;
	bool m_cleanupRequestStop;

	bool isPaused(void) const
	{
		return m_requestStop || m_systemRequestStop || m_fadeRequestStop || m_cleanupRequestStop;
	}
};

class PlayingAudioRef
{
	friend class MilesAudioManager;
public:
	PlayingAudioRef(void) : m_ptr(0) {}

	~PlayingAudioRef(void)
	{
		if (m_ptr)
			m_ptr->Release_Ref();
	}

	PlayingAudioRef &operator=(const PlayingAudioRef &other)
	{
		if (this != &other)
		{
			if (other.m_ptr)
				other.m_ptr->Add_Ref();
			if (m_ptr)
				m_ptr->Release_Ref();
			m_ptr = other.m_ptr;
		}
		return *this;
	}

	operator PlayingAudio *(void) const { return m_ptr; }
	PlayingAudio *operator->(void) const { return m_ptr; }

private:
	PlayingAudio *m_ptr;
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

typedef _STL::list<PlayingAudioRef> PlayingAudioList;

class MilesAudioManager
{
public:
	virtual void rva006A8540(AudioAffect which, int affectMask, int keepStates);
	virtual void rva006A8970(AudioAffect which, int affectMask, int keepStates);
	void resume3D(PlayingAudioRef *playingRef);

private:
	char m_pad004[0x61c - 4];
	unsigned int m_audioAffects;
	unsigned int m_systemAffects;
	char m_pad624[0x63c - 0x624];
	unsigned int m_audioStates[3];
	unsigned int m_systemStates[3];
	char m_pad654[0x95c - 0x654];
	void *m_mutex;
	char m_pad960[0x9c8 - 0x960];
	PlayingAudioList m_playingSounds;
	PlayingAudioList m_playing3DSounds;
	PlayingAudioList m_playingStreams;
	char m_pad9d4[0xb44 - 0x9d4];
	unsigned char *m_handleState;
};

// The request flags at 0x006A6B40 take the manager itself as receiver.
class RequestFlags006A6B40
{
public:
	void apply(unsigned int classes, unsigned int types, bool value);
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in BufferedStreamService006B61C0.cpp,
// MilesAudioManagerStopChain.cpp.
inline __declspec(noinline) void MilesAudioManager::resume3D(PlayingAudioRef *playingRef)
{
	PlayingAudio *playing = playingRef->m_ptr;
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
			sample = *(void **)(m_handleState + handle * 64 + 4);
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
			unsigned char *state = m_handleState + handle * 64;
			if (state[1])
				return;
			if (AIL_3D_sample_status(*(void **)(state + 4)) == 8)
				return AIL_resume_3D_sample(*(void **)(state + 4));
		}
		else if (AIL_3D_sample_status(playingRef->m_ptr->m_milesHandle) == 8)
			return AIL_resume_3D_sample(playingRef->m_ptr->m_milesHandle);

		return;
	}
}

void MilesAudioManager::rva006A8540(AudioAffect which, int affectMask, int keepStates)
{
	MilesAudioScopedMutex guard(m_mutex);
	PlayingAudioList::iterator it;
	PlayingAudioRef playing;

	if (which & AudioAffect_Sound)
	{
		for (it = m_playingSounds.begin(); it != m_playingSounds.end(); ++it)
		{
			playing = *it;
			if (playing.m_ptr)
			{
				const AudioEventRTS &event = *playing->m_audioEventRTS;
				if (affectMask & (1 << event.getAffectIndex()))
				{
					if (which & AudioAffect_Bit20)
						playing->m_systemRequestStop = true;
					else
						playing->m_requestStop = true;
					if (playing->isPaused())
						AIL_stop_sample(playing->m_milesHandle);
					else
						AIL_resume_sample(playing->m_milesHandle);
				}
			}
		}
	}

	if (which & AudioAffect_Sound3D)
	{
		for (it = m_playing3DSounds.begin(); it != m_playing3DSounds.end(); ++it)
		{
			playing = *it;
			if (playing.m_ptr)
			{
				const AudioEventRTS &event = *playing->m_audioEventRTS;
				if (affectMask & (1 << event.getAffectIndex()))
				{
					if (which & AudioAffect_Bit20)
						playing->m_systemRequestStop = true;
					else
						playing->m_requestStop = true;
					resume3D(&playing);
				}
			}
		}
	}

	for (it = m_playingStreams.begin(); it != m_playingStreams.end(); ++it)
	{
		playing = *it;
		if (playing.m_ptr && (affectMask & (1 << playing->m_audioEventRTS->getAffectIndex()))
			&& (which & playing->m_audioEventRTS->getSoundClass()))
		{
			if (which & AudioAffect_Bit20)
				playing->m_systemRequestStop = true;
			else
				playing->m_requestStop = true;
			AIL_pause_stream(playing->m_milesHandle, playing->isPaused());
		}
	}

	if (which & AudioAffect_Bit10)
	{
		if (which & AudioAffect_Bit20)
			m_systemAffects |= affectMask;
		else
			m_audioAffects |= affectMask;
	}

	((RequestFlags006A6B40 *)this)->apply(which, affectMask, true);

	if (!keepStates)
	{
		for (int i = 0; i < 3; ++i)
		{
			if (affectMask & (1 << i))
			{
				if (which & AudioAffect_Bit20)
					m_systemStates[i] |= which & ~AudioAffect_Bit20;
				else
					m_audioStates[i] |= which;
			}
		}
	}
}

void MilesAudioManager::rva006A8970(AudioAffect which, int affectMask, int keepStates)
{
	MilesAudioScopedMutex guard(m_mutex);
	PlayingAudioList::iterator it;
	PlayingAudioRef playing;

	if (which & AudioAffect_Sound)
	{
		for (it = m_playingSounds.begin(); it != m_playingSounds.end(); ++it)
		{
			playing = *it;
			if (playing.m_ptr)
			{
				const AudioEventRTS &event = *playing->m_audioEventRTS;
				if (affectMask & (1 << event.getAffectIndex()))
				{
					if (which & AudioAffect_Bit20)
						playing->m_systemRequestStop = false;
					else
						playing->m_requestStop = false;
					if (playing->isPaused())
						AIL_stop_sample(playing->m_milesHandle);
					else
						AIL_resume_sample(playing->m_milesHandle);
				}
			}
		}
	}

	if (which & AudioAffect_Sound3D)
	{
		for (it = m_playing3DSounds.begin(); it != m_playing3DSounds.end(); ++it)
		{
			playing = *it;
			if (playing.m_ptr)
			{
				const AudioEventRTS &event = *playing->m_audioEventRTS;
				if (affectMask & (1 << event.getAffectIndex()))
				{
					if (which & AudioAffect_Bit20)
						playing->m_systemRequestStop = false;
					else
						playing->m_requestStop = false;
					resume3D(&playing);
				}
			}
		}
	}

	for (it = m_playingStreams.begin(); it != m_playingStreams.end(); ++it)
	{
		playing = *it;
		if (playing.m_ptr && (affectMask & (1 << playing->m_audioEventRTS->getAffectIndex()))
			&& (which & playing->m_audioEventRTS->getSoundClass()))
		{
			if (which & AudioAffect_Bit20)
				playing->m_systemRequestStop = false;
			else
				playing->m_requestStop = false;
			AIL_pause_stream(playing->m_milesHandle, playing->isPaused());
		}
	}

	if (which & AudioAffect_Bit10)
	{
		if (which & AudioAffect_Bit20)
			m_systemAffects &= ~affectMask;
		else
			m_audioAffects &= ~affectMask;
	}

	((RequestFlags006A6B40 *)this)->apply(which, affectMask, false);

	if (!keepStates)
	{
		for (int i = 0; i < 3; ++i)
		{
			if (affectMask & (1 << i))
			{
				if (which & AudioAffect_Bit20)
					m_systemStates[i] &= ~(which & ~AudioAffect_Bit20);
				else
					m_audioStates[i] &= ~which;
			}
		}
	}
}

// ?forceMilesAudioManagerResume3D@@YAPAXXZ absent-from-retail
void *forceMilesAudioManagerResume3D()
{
	void (MilesAudioManager::*function)(PlayingAudioRef *playingRef) = &MilesAudioManager::resume3D;
	return *(void **)&function;
}
