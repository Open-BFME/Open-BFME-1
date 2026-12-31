// MilesAudioManager::processAmbientStreams (name not proven), 0x006B69F0, 3037 bytes.
// Picks the two loudest queued ambient events, fades out the streams that lost
// their place, and opens streams for the new ones.
//
// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <set>
#include <vector>
#include "ascii_string.h"

namespace _STL
{
template <> struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

// KW_ emits nothing. It only raises the use count of a value, which decides the
// register it gets.
extern "C" void __cdecl _WriteBarrier(void);
#pragma intrinsic(_WriteBarrier)
#define KW_(v) { if (v) _WriteBarrier(); else _WriteBarrier(); }

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *value);
extern "C" __declspec(dllimport) void *__stdcall AIL_open_stream(void *driver, const char *filename, int streamMemory);
extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_volume_pan(void *stream, float volume, float pan);

extern float g_bfmeElapsedScale;

// Audio event description; slot 1 returns the event's name.
class AudioEventInfo
{
public:
	virtual ~AudioEventInfo();
	virtual const AsciiString &getName() const;
};

class AudioEventRTS
{
public:
	AudioEventRTS(const AudioEventRTS &right);
	virtual ~AudioEventRTS();
	AudioEventRTS &operator=(const AudioEventRTS &right);

	void setIsLogicalAudio(bool isLogicalAudio);
	void setPlayingHandle(unsigned int handle);
	void bfmeGenerateFilename();
	void generatePlayInfo();
	AsciiString getFilename();
	float getVolume() const;
	float getVolumeShift() const;

	char m_pad04[4];
	AudioEventInfo *m_eventInfo;	// +0x08
	char m_pad0C[0x30 - 0x0C];
	int m_ownerType;				// +0x30
	char m_pad34[0x45 - 0x34];
	bool m_requestStop;				// +0x45
	char m_pad46[0x70 - 0x46];
};

class BfmeBaseASCa
{
public:
	BfmeBaseASCa() : m_refCount(0) {}
	virtual ~BfmeBaseASCa();

	void Add_Ref() { InterlockedIncrement(&m_refCount); }
	void Release_Ref() { if (InterlockedDecrement(&m_refCount) <= 0) delete this; }

private:
	long m_refCount;
};

class Rva006A1790Event : public AudioEventRTS, public BfmeBaseASCa
{
public:
	Rva006A1790Event(const AudioEventRTS &right) : AudioEventRTS(right) {}
};

class Rva006A1790EventRef
{
public:
	Rva006A1790EventRef &operator=(Rva006A1790Event *ptr)
	{
		if (ptr != m_ptr)
		{
			if (m_ptr)
			{
				m_ptr->Release_Ref();
				m_ptr = 0;
			}
			m_ptr = ptr;
			if (m_ptr)
				m_ptr->Add_Ref();
		}
		return *this;
	}
	Rva006A1790Event *operator->() const { return m_ptr; }
	Rva006A1790Event *get() const { return m_ptr; }

private:
	Rva006A1790Event *m_ptr;
};

class RefCountedPlayingAudio
{
public:
	virtual ~RefCountedPlayingAudio();

	void Add_Ref() { InterlockedIncrement(&m_refCount); }
	void Release_Ref() { long count = InterlockedDecrement(&m_refCount); if (count <= 0) delete this; }

private:
	long m_refCount;
};

class PlayingAudio : public RefCountedPlayingAudio
{
public:
	virtual ~PlayingAudio();

	void *m_stream;					// +0x08
	int m_type;						// +0x0C
	volatile int m_status;			// +0x10
	Rva006A1790EventRef m_event;	// +0x14
	char m_pad18[0x28 - 0x18];
	float m_framesFaded;			// +0x28
	char m_pad2C[0x34 - 0x2C];
	bool m_fadingOut;				// +0x34
	bool m_fadingIn;				// +0x35
};

class PlayingAudioRef
{
public:
	PlayingAudioRef() : m_ptr(0) {}
	PlayingAudioRef(const PlayingAudioRef &other) : m_ptr(other.m_ptr)
	{
		if (m_ptr)
			m_ptr->Add_Ref();
	}
	~PlayingAudioRef()
	{
		if (m_ptr)
			m_ptr->Release_Ref();
	}
	PlayingAudio *operator->() const { return m_ptr; }

private:
	PlayingAudio *m_ptr;
};
typedef _STL::list<PlayingAudioRef> PlayingAudioList;

// A queued ambient event: how long it has been expiring, in frames.
struct QueuedAudioEvent
{
	AudioEventRTS m_event;
	float m_framesExpired;			// +0x70
	bool m_expiring;				// +0x74
};
typedef _STL::vector<QueuedAudioEvent> QueuedAudioEvents;

struct AudioSettings
{
	char m_pad00[0x3C];
	int m_fadeAudioFrames;			// +0x3C
	int m_ambientStreamHysteresisVolume;	// +0x40
	char m_pad44[0x7C - 0x44];
	float m_minVolume;				// +0x7C
};

class Rva006AE150Argument;
class Rva006AE150Owner { public: float compute(Rva006AE150Argument *argument, int apply); };
class Rva0069B040Owner { public: float getAttenuation(AudioEventRTS *event); };
class Rva006AE150Entry { public: float adjust(Rva006AE150Argument *argument); char m_data[0x1C4]; };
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

// ?bfmePickYX@BfmeThingYX_LocalView@@QBEHPAUBfmeBoxYX@@@Z absent-from-retail
inline int BfmeThingYX_LocalView::bfmePickYX(BfmeBoxYX *box) const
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
class Ref006AE2C0;
extern void j_00021ff3();

class DebugLog
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual DebugLog &v38(const char *);
	virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual DebugLog &v4c(int);
};
class BfmeAwakenDebug
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
	virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
	virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
	virtual void v64(); virtual void v68(); virtual DebugLog &v6c(int, int);
};
extern "C" BfmeAwakenDebug *__identifier("?g_Rva00F36E5C@@3PAXA");
#define TheBfmeAwakenDebug __identifier("?g_Rva00F36E5C@@3PAXA")
extern bool _bfme_debugReportingEnabled();
extern void _bfme_debugRecordCallsite(int);

static inline DebugLog &operator<<(DebugLog &log, const char *text) { return log.v38(text); }
static inline DebugLog &operator<<(DebugLog &log, const AsciiString &text) { log.v38(text.str()); return log; }

class MilesAudioManager
{
public:
	virtual void vslot00(); virtual void vslot01(); virtual void vslot02(); virtual void vslot03();
	virtual void vslot04(); virtual void vslot05(); virtual void vslot06(); virtual void vslot07();
	virtual void vslot08(); virtual void vslot09(); virtual void vslot10(); virtual void vslot11();
	virtual void vslot12(); virtual void vslot13(); virtual void vslot14(); virtual void vslot15();
	virtual void vslot16(); virtual void vslot17(); virtual void vslot18(); virtual void vslot19();
	virtual void vslot20(); virtual void vslot21(); virtual void vslot22(); virtual void vslot23();
	virtual void vslot24(); virtual void vslot25(); virtual void vslot26(); virtual void vslot27();
	virtual void vslot28(); virtual void vslot29(); virtual void vslot30(); virtual void vslot31();
	virtual void vslot32(); virtual void vslot33(); virtual void vslot34(); virtual void vslot35();
	virtual void vslot36(); virtual void vslot37(); virtual void vslot38(); virtual void vslot39();
	virtual void vslot40(); virtual void vslot41(); virtual void vslot42(); virtual void vslot43();
	virtual void vslot44(); virtual void vslot45(); virtual bool isOn(unsigned int affect) const;

	void processAmbientStreamsRva006B69F0(PlayingAudioList::iterator *streams);
	PlayingAudioRef allocatePlayingAudio();
	void start(const Ref006AE2C0 &ref, float fraction);

private:
	void rva006B15A0(const AsciiString &filename)
	{
		typedef void (MilesAudioManager::*Function)(const AsciiString &);
		union { void (*raw)(); Function member; } call;
		call.raw = j_00021ff3;
		(this->*call.member)(filename);
	}
	float compute(AudioEventRTS *event, int apply) { return ((Rva006AE150Owner *)this)->compute((Rva006AE150Argument *)event, apply); }
	float getAttenuation(AudioEventRTS *event) { return ((Rva0069B040Owner *)this)->getAttenuation(event); }
	void setReverb(PlayingAudioRef &playing) { ((Rva0069A6F0Owner *)this)->setReverb((Rva0069A6F0Playing **)&playing); }
	float adjust(AudioEventRTS *event) { return m_volumes[m_currentView].adjust((Rva006AE150Argument *)event); }
	float getFade(float frames) const
	{
		float fade = 1.0f - frames / m_audioSettings->m_fadeAudioFrames;
		return fade < 0.0f ? 0.0f : (fade > 1.0f ? 1.0f : fade);
	}

	char m_pad004[0x0C - 0x04];
	AudioSettings *m_audioSettings;			// +0x00C
	char m_pad010[0x44 - 0x10];
	float m_framesElapsed;					// +0x044
	char m_pad048[0x84 - 0x48];
	unsigned int m_nextHandle;				// +0x084
	char m_pad088[0x94 - 0x88];
	QueuedAudioEvents m_queuedEvents[3];	// +0x094
	Rva006AE150Entry m_volumes[3];			// +0x0B8
	int m_currentView;						// +0x604
	char m_pad608[0x61C - 0x608];
	unsigned int m_pausedViews;				// +0x61C
	unsigned int m_stoppedViews;			// +0x620
	char m_pad624[0x628 - 0x624];
	unsigned short m_maxAmbientStreams;		// +0x628
	char m_pad62A[0x634 - 0x62A];
	bool m_reverbChanged;					// +0x634
	char m_pad635[0x960 - 0x635];
	void *m_digitalDriver;					// +0x960
	char m_pad964[0x9D0 - 0x964];
	PlayingAudioList m_playingStreams;		// +0x9D0
	char m_pad9D4[0xB5C - 0x9D4];
	unsigned int m_viewsResetSinceUpdate;	// +0xB5C
};

static inline bool sameNameCall(const AudioEventInfo *a, const AudioEventInfo *b)
{
	const AsciiString &name = a->getName();
	const AsciiString &other = b->getName();
	return static_cast<const StringBase<char> &>(other).compare(name) == 0;
}
static inline bool sameName(const AudioEventInfo *b, const AudioEventInfo *a)
{
	const AsciiString &name = a->getName();
	const AsciiString &other = b->getName();
	return other.compare(name) == 0;
}

static inline bool sameEventName(const QueuedAudioEvent *queued, const PlayingAudioRef &p) { const AudioEventInfo *a = queued->m_event.m_eventInfo; return sameNameCall(a, p->m_event->m_eventInfo); }
static inline bool isFadingOut(const PlayingAudioRef &playing) { return playing->m_fadingOut; }
static inline QueuedAudioEvent *copyDown(QueuedAudioEvent *first, QueuedAudioEvent *last, QueuedAudioEvent *result)
{
	KW_((int)first) KW_((int)first == 1) KW_((int)first != 3)
	for (int n = last - first; n > 0; --n) {
		*result = *first;
		++first;
		++result;
	}
	return result;
}
static inline QueuedAudioEvents::iterator eraseEvent(QueuedAudioEvents &events, QueuedAudioEvents::iterator it)
{
	if (it + 1 != events.end())
		copyDown(it + 1, events.end(), it);
	events.pop_back();
	return it;
}
void MilesAudioManager::processAmbientStreamsRva006B69F0(PlayingAudioList::iterator *streams)
{
	unsigned int view = 1 << m_currentView;
	if ((m_pausedViews & view) || (m_stoppedViews & view) || !isOn(16))
		return;

	QueuedAudioEvents &events = m_queuedEvents[m_currentView];

	PlayingAudioList::iterator streamEnd = m_playingStreams.end();

	QueuedAudioEvents::iterator eventEnd = events.end();

	float minimum = m_audioSettings->m_minVolume;

	int fadeTime = m_audioSettings->m_fadeAudioFrames;

	float bestVolume[2];

	QueuedAudioEvents::iterator sameEvent[2];

	QueuedAudioEvents::iterator bestEvent[2];

	float oldVolume[2];

	for (int init = 0; init < 2; ++init)
	{

		sameEvent[init] = eventEnd;

		oldVolume[init] = 0;

		bestEvent[init] = eventEnd;

		bestVolume[init] = minimum;

	}

	bool hasExpired = false;

	for (QueuedAudioEvents::iterator it = events.begin(); it != eventEnd; ++it)
	{

		float volume = compute(&it->m_event, 0);

		if (volume > 0.0f)
			volume *= getAttenuation(&it->m_event);

		float limit = it->m_event.getVolume();

		if (volume < limit)
			volume = limit;

		if (it->m_expiring)
		{

			it->m_framesExpired += m_framesElapsed;

			if (it->m_framesExpired >= fadeTime)
			{

				hasExpired = true;

				continue;
			}

			volume *= 1.0f - it->m_framesExpired / fadeTime;

		}

		if (volume >= minimum)
		{

			bool found = false;

			for (int i = 0; !found && i < 2; ++i)
			{

				if (streams[i] != streamEnd)
				{

					PlayingAudioRef playing = *streams[i];

					if (sameEventName(it, playing))
					{

						found = true;

						if (volume > oldVolume[i])
						{

							oldVolume[i] = volume;

							sameEvent[i] = it;

						}

					}

				}

			}

			if (!found)
			{

				for (int i = 0; i < 2; ++i)
				{
					if (bestEvent[i] == eventEnd)
						break;

					if (sameName(bestEvent[i]->m_event.m_eventInfo, it->m_event.m_eventInfo))
					{

						if (volume > bestVolume[i])
						{

							for (int j = i; j < 1; ++j)
							{

								bestEvent[j] = bestEvent[j + 1];

								bestVolume[j] = bestVolume[j + 1];

							}

							bestEvent[1] = eventEnd;

							bestVolume[1] = minimum;

							break;
						}
						else
							found = true;

					}

				}

			}

			if (!found)
			{

				for (int k = 0; k < 2; ++k)
				{

					if (volume > bestVolume[k])
					{

						for (int j = 1; j > k; --j)
						{

							bestEvent[j] = bestEvent[j - 1];

							bestVolume[j] = bestVolume[j - 1];

						}

						bestEvent[k] = it;

						bestVolume[k] = volume;

						break;
					}

				}

			}

		}

	}

	bool stop[2];

	int used = 0;

	for (int i = 0; i < 2; ++i)
	{

		if (streams[i] != streamEnd)
		{

			++used;

			stop[i] = false;

		}
		else
			stop[i] = true;

	}

	int available = (int)m_maxAmbientStreams - used;

	bool done = false;

	while (used > 0 && !done)
	{

		int weakest = -1;

		float low = 3.402823466e38f;

		for (int i = 0; i < 2; ++i)
		{

			if (stop[i])
				continue;
			{

				float value = oldVolume[i];

				if (value > 0.0f && !isFadingOut(*streams[i]))
					value += m_audioSettings->m_ambientStreamHysteresisVolume * 0.01f;

				if (value < low)
				{

					low = value;

					weakest = i;

				}

			}

		}

		if (weakest == -1)
			break;
		if (available < 0 || low < bestVolume[available])
		{

			stop[weakest] = true;

			++available;

			--used;

		}
		else
			done = true;

	}

	for (int i = 0; i < 2; ++i)
	{

		if (streams[i] != streamEnd)
		{

			PlayingAudioRef playing(*streams[i]);

			playing->m_fadingOut = stop[i];

			if (stop[i])
				playing->m_framesFaded += m_framesElapsed;
			else
			{

				playing->m_framesFaded -= m_framesElapsed;

				if (playing->m_framesFaded < 0.0f)
				{

					playing->m_framesFaded = 0;

					playing->m_fadingIn = false;

				}
				else
					playing->m_fadingIn = true;

			}

		}

	}

	for (int i = 0; i < 2; ++i)
	{

		if (streams[i] != streamEnd)
		{

			const PlayingAudioRef &source = *streams[i];

			PlayingAudioRef playing = source;

			float volume = playing->m_event->getVolumeShift() * oldVolume[i];

			if (playing->m_fadingOut)
				volume *= getFade(playing->m_framesFaded);

			if (volume < minimum)
			{

				playing->m_status = 1;

				playing->m_event->m_requestStop = true;

				m_playingStreams.erase(streams[i]);

				streams[i] = streamEnd;

			}
			else
			{

				if (!playing->m_fadingOut)
					volume *= getFade(playing->m_framesFaded);

				volume *= adjust(playing->m_event.get());

				AIL_set_stream_volume_pan(playing->m_stream, volume, 0.5f);

				if (m_reverbChanged)
					setReverb(playing);

			}

		}

	}

	int candidate = 0;

	for (int slot = 0; available > 0 && candidate < 2 && bestEvent[candidate] != eventEnd && slot < 2; ++slot)
	{

		if (streams[slot] == streamEnd)
		{

			PlayingAudioRef playing = allocatePlayingAudio();

			playing->m_event = new Rva006A1790Event(bestEvent[candidate]->m_event);

			playing->m_event->m_ownerType = 4;

			playing->m_event->setPlayingHandle(m_nextHandle++);

			playing->m_event->generatePlayInfo();

			playing->m_event->bfmeGenerateFilename();

			playing->m_event->setIsLogicalAudio(false);

			AsciiString filename = playing->m_event->getFilename();

			void *stream = AIL_open_stream(m_digitalDriver, filename.str(), 0);

			playing->m_stream = stream;

			playing->m_type = 3;

float faded = fadeTime;
			faded -= g_bfmeElapsedScale;
			playing->m_framesFaded = faded;

			if (m_viewsResetSinceUpdate & (1 << m_currentView))
			{

				playing->m_framesFaded = 0;

				playing->m_fadingIn = false;

			}
			else
				playing->m_fadingIn = true;

			if (stream)
			{

				rva006B15A0(filename);

				float volume = getFade(playing->m_framesFaded) * bestVolume[candidate];

				volume *= adjust(playing->m_event.get());

				volume *= playing->m_event->getVolumeShift();

				AIL_set_stream_volume_pan(stream, volume, 0.5f);

				setReverb(playing);

				start((const Ref006AE2C0 &)playing, -1.0f);

				--available;

			}
			else
			{

				static _STL::set<AsciiString> s_failures;

				_STL::set<AsciiString>::iterator found = s_failures.find(filename);

				if (found == s_failures.end())
				{

					if (_bfme_debugReportingEnabled())
					{

						_bfme_debugRecordCallsite(1);

						TheBfmeAwakenDebug->v60();

						(TheBfmeAwakenDebug->v6c(0, 0) << "Could not start streaming ambient audio file " << filename << ": open failed").v4c(2);

					}

					s_failures.insert(filename);

				}

			}

			++candidate;

		}

	}

	if (hasExpired)
	{

		for (QueuedAudioEvents::iterator it = events.begin(); it != eventEnd; )
		{

			if (it->m_framesExpired >= fadeTime)
			{

				it = eraseEvent(events, it);

				eventEnd = events.end();

			}
			else
				++it;

		}

	}

	m_viewsResetSinceUpdate &= ~(1 << m_currentView);

}
