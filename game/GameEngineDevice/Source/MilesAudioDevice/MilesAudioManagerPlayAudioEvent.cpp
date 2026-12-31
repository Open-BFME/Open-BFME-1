// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <functional>

namespace _STL
{
template <>
struct less<AsciiString>
{
	bool operator()(const AsciiString &left, const AsciiString &right) const
	{
		return left.compare(right) < 0;
	}
};
}

#include <hash_map>
#include <list>
#include <set>
#include <vector>

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile *value);
extern "C" __declspec(dllimport) void *__stdcall AIL_open_stream(void *driver, const char *filename, int streamMemory);
extern "C" __declspec(dllimport) void __stdcall AIL_set_stream_volume_pan(void *stream, float volume, float pan);
extern "C" __declspec(dllimport) void __stdcall AIL_service_stream(void *stream, int fill);
extern "C" __declspec(dllimport) void __stdcall AIL_lock_mutex();
extern "C" __declspec(dllimport) void __stdcall AIL_unlock_mutex();

extern float g_bfmeElapsedScale;
extern float GetGameAudioRandomValueReal(float low, float high, char *file, int line);

class RefCounted
{
public:
	virtual ~RefCounted();

	void Add_Ref() { InterlockedIncrement(&m_refCount); }
	void Release_Ref() { if (InterlockedDecrement(&m_refCount) <= 0) delete this; }

private:
	long m_refCount;
};

struct SoundList
{
	bool empty() const { return m_begin == m_end; }
	void *m_begin;
	void *m_end;
	void *m_capacity;
};
class Rva000AF8A0FieldAddress { public: unsigned char *get(); };
class Rva000AF890 { public: void *fieldAt40() const; };
class Rva000AF8B0 { public: void *fieldAt60() const; };

class AudioEventInfo : public RefCounted
{
public:
	// A one-shot sound that has its control bit 0 set or is built from at least
	// two of the attack, sound and decay lists; the manager plays it through
	// streaming callback buffers. One shared assignment of the result and the
	// test of the first count decide the registers.
	__forceinline bool isTightlyCoupledSound() const
	{
		bool result = false;
		if (m_loopCount == 0)
		{
			do
			{
				if (!(m_control & 1))
				{
					int lists = 0;
					if (!getAttack()->empty())
					{
						++lists;
						if (lists == 1)
							result = false;
					}
					if (!getSounds()->empty())
						++lists;
					if (!getDecay()->empty())
						++lists;
					if (lists < 2)
						break;
				}
				result = true;
			} while (0);
		}
		return result;
	}
	const SoundList *getAttack() const { return (const SoundList *)((Rva000AF8A0FieldAddress *)this)->get(); }
	const SoundList *getSounds() const { return (const SoundList *)((const Rva000AF890 *)this)->fieldAt40(); }
	const SoundList *getDecay() const { return (const SoundList *)((const Rva000AF8B0 *)this)->fieldAt60(); }

	int getMinimumDistance() const { return m_minimumDistance; }
	char m_pad08[0x24 - 0x08];
	float m_playPercent;			// +0x24
	int m_loopCount;				// +0x28
	int m_minimumDistance;			// +0x2C
	char m_pad30[0x3C - 0x30];
	unsigned int m_control;			// +0x3C
	char m_pad40[0x84 - 0x40];
	int m_soundType;				// +0x84
};

class AudioEventInfoRef
{
public:
	AudioEventInfoRef(const AudioEventInfoRef &other) : m_ptr(other.m_ptr) { if (m_ptr) m_ptr->Add_Ref(); }
	~AudioEventInfoRef() { if (m_ptr) m_ptr->Release_Ref(); }
	AudioEventInfo *operator->() const { return m_ptr; }
	AudioEventInfo *get() const { return m_ptr; }

private:
	AudioEventInfo *m_ptr;
};

class AudioEventRTS
{
public:
	virtual ~AudioEventRTS();

	unsigned int getHandleToKill() const;
	void setIsLogicalAudio(bool isLogicalAudio);
	bool getIsLogicalAudio() const;
	AsciiString getFilename();
	bool isPositionalAudio() const;
	bool hasMoreLoops() const;

	char m_pad04[4];
	AudioEventInfoRef m_eventInfo;	// +0x08
	char m_pad0C[0x28 - 0x0C];
	int m_view;						// +0x28
	char m_pad2C[0x43 - 0x2C];
	bool m_isAmbientTrack;			// +0x43
	bool m_isFading;				// +0x44
	char m_pad45[0x47 - 0x45];
	bool m_isShort;					// +0x47
	char m_pad48[0x64 - 0x48];
	int m_musicSystem;				// +0x64
};

class Open2696480Handle
{
public:
	Open2696480Handle &assign(const Open2696480Handle &other);
	Open2696480Handle &operator=(const Open2696480Handle &other) { return assign(other); }
	AudioEventRTS *operator->() const { return m_ptr; }
	AudioEventRTS *get() const { return m_ptr; }

private:
	AudioEventRTS *m_ptr;
};

class Rva00690FF0Handle
{
public:
	~Rva00690FF0Handle();
	void *m_target;
};
class Rva006911A0Handle
{
public:
	Rva00690FF0Handle construct();
	void *m_target;
};
class Rva00691040Handle
{
public:
	Rva00691040Handle &operator=(const Rva00691040Handle &other);
	void *m_target;
};

struct AudioRequest
{
	int m_request;
	Open2696480Handle m_pendingEvent;	// +0x04
	void *m_payload;
	Rva006911A0Handle m_file;			// +0x0C
};

class PlayingAudio : public RefCounted
{
public:
	virtual ~PlayingAudio();

	void *m_handle;					// +0x08
	int m_type;						// +0x0C
	volatile int m_status;			// +0x10
	Open2696480Handle m_event;		// +0x14
	Rva00691040Handle m_file;		// +0x18
	char m_pad1C[0x28 - 0x1C];
	float m_framesFaded;			// +0x28
	char m_pad2C[0x34 - 0x2C];
	bool m_fadingOut;				// +0x34
	bool m_fadingIn;				// +0x35
};

class Rva000877E0Ref { public: ~Rva000877E0Ref(); };
extern void b_006968a0();

class PlayingAudioRef
{
public:
	PlayingAudioRef() : m_ptr(0) {}
	PlayingAudioRef(const PlayingAudioRef &other) : m_ptr(other.m_ptr) { if (m_ptr) m_ptr->Add_Ref(); }
	~PlayingAudioRef() { if (m_ptr) m_ptr->Release_Ref(); }
	void clear()
	{
		typedef void (PlayingAudioRef::*Function)();
		union { void (*raw)(); Function member; } call;
		call.raw = b_006968a0;
		(this->*call.member)();
	}
	PlayingAudio *operator->() const { return m_ptr; }
	PlayingAudio *get() const { return m_ptr; }

private:
	PlayingAudio *m_ptr;
};

struct Rva0069FC00Element { PlayingAudio *m_playing; Rva0069FC00Element(); Rva0069FC00Element(const Rva0069FC00Element &); ~Rva0069FC00Element(); };
namespace _STL { template <> void list<Rva0069FC00Element, allocator<Rva0069FC00Element> >::push_back(const Rva0069FC00Element &playing); }	// 0x0069FC00
class Open269DC90List { public: void pop_back(); };
class PlayingAudioList
{
public:
	__forceinline void push_back(const PlayingAudioRef &playing) { ((_STL::list<Rva0069FC00Element> *)this)->push_back((const Rva0069FC00Element &)playing); }
	void pop_back() { ((Open269DC90List *)this)->pop_back(); }

private:
	void *m_node;
};

struct AudioSettings
{
	char m_pad00[0x3C];
	int m_fadeAudioFrames;			// +0x3C
};

class MilesMutexLock
{
public:
	MilesMutexLock() { AIL_lock_mutex(); m_locked = true; }
	~MilesMutexLock() { if (m_locked) AIL_unlock_mutex(); }

private:
	bool m_locked;
};

struct Gen_t_006aae70_p12cd { int a[3]; Gen_t_006aae70_p12cd(); Gen_t_006aae70_p12cd(const Gen_t_006aae70_p12cd &); ~Gen_t_006aae70_p12cd(); Gen_t_006aae70_p12cd &operator=(const Gen_t_006aae70_p12cd &); };
struct Gen_t_006aae40_p12cd { int a[3]; Gen_t_006aae40_p12cd(); Gen_t_006aae40_p12cd(const Gen_t_006aae40_p12cd &); ~Gen_t_006aae40_p12cd(); Gen_t_006aae40_p12cd &operator=(const Gen_t_006aae40_p12cd &); };
typedef _STL::hash_map<int, Gen_t_006aae70_p12cd, _STL::hash<int>, _STL::equal_to<int>, _STL::allocator<_STL::pair<const int, Gen_t_006aae70_p12cd> > > Sample3DMap;
typedef _STL::hash_map<int, Gen_t_006aae40_p12cd, _STL::hash<int>, _STL::equal_to<int>, _STL::allocator<_STL::pair<const int, Gen_t_006aae40_p12cd> > > SampleMap;
typedef _STL::pair<const int, PlayingAudio *> SampleEntry;

// The set lookup 0x0038C0E0 under its recorded alias; it cannot throw.
class Rva006AEE00Tree { public: void *find(void *key) throw(); };
class BfmeThingPG { public: void bfmeGoPG(int system, int view, void *skip); };
struct Rva006B07B0Argument;
class Rva006B07B0Owner { public: float compute(Rva006B07B0Argument *argument, void *full, int apply); };
class Rva006B2D80 { public: void method(); };
class Open269D8E0 { public: void *popFront(); };
class Open269D8A0 { public: void *popFront(); };
struct PlayingRef006B7E70;
class BufferedStreamStarter006B7E70 { public: bool start(PlayingRef006B7E70 *playing, unsigned int sample); };
struct PlayingRef006B4090;
class SampleStarter006B4090 { public: bool start3D(PlayingRef006B4090 *playing); };
struct Rva006B3E30PlayingRef;
class Rva006B3E30Owner { public: bool start(Rva006B3E30PlayingRef *playing); };
class Ref006AE2C0;
extern void j_00021ff3();

class Debug
{
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual Debug &v38(const char *);
	virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual Debug &v4c(int);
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
	virtual void v64(); virtual void v68(); virtual Debug &v6c(int, int);
};
extern "C" BfmeAwakenDebug *__identifier("?g_Rva00F36E5C@@3PAXA");
#define TheBfmeAwakenDebug __identifier("?g_Rva00F36E5C@@3PAXA")
extern bool _bfme_debugReportingEnabled();
extern void _bfme_debugRecordCallsite(int);

static inline Debug &operator<<(Debug &log, const char *text) { return log.v38(text); }
extern Debug &operator<<(Debug &log, const StringBase<char> &text);

// Report macro written as one conditional expression, so the temporary name
// in the message is destroyed only when the report ran.
#define DEBUG_REPORT(message) (_bfme_debugReportingEnabled() ? (_bfme_debugRecordCallsite(1), TheBfmeAwakenDebug->v60(), \
	(void)(TheBfmeAwakenDebug->v6c(0, 0) << message).v4c(2)) : (void)0)

class MilesAudioManager
{
public:
	virtual void vslot00(); virtual void vslot01(); virtual void vslot02(); virtual void vslot03();
	virtual void vslot04(); virtual void vslot05(); virtual void vslot06(); virtual void vslot07();
	virtual void vslot08(); virtual void vslot09(); virtual void vslot10(); virtual void vslot11();
	virtual void vslot12(); virtual void vslot13(); virtual void vslot14(); virtual void vslot15();
	virtual void vslot16(); virtual void vslot17(); virtual void vslot18(); virtual void vslot19();
	virtual bool killAudioEventImmediately(unsigned int handle);

	void rva006B8A60(AudioRequest *request, int deferService);
	PlayingAudioRef allocatePlayingAudio();
	void start(const Ref006AE2C0 &ref, float fraction);
	void rva006A5F20();
	bool rva006B2230(AudioEventRTS *event);
	void rva006AE250(PlayingAudioRef *playing);

private:
	void rva006B15A0(const AsciiString &filename)
	{
		typedef void (MilesAudioManager::*Function)(const AsciiString &);
		union { void (*raw)(); Function member; } call;
		call.raw = j_00021ff3;
		(this->*call.member)(filename);
	}
	void moveUpMusicSystems(int system, int view) { ((BfmeThingPG *)this)->bfmeGoPG(system, view, 0); }
	float compute(PlayingAudioRef &playing) { return ((Rva006B07B0Owner *)this)->compute((Rva006B07B0Argument *)&playing, (void *)1, 1); }
	void startPendingMusicTracks() { ((Rva006B2D80 *)this)->method(); }
	void *getFirst3DSample() { return ((Open269D8E0 *)this)->popFront(); }
	void *getFirst2DSample() { return ((Open269D8A0 *)this)->popFront(); }
	bool playTightlyCoupled(PlayingAudioRef &playing, void *sample) { return ((BufferedStreamStarter006B7E70 *)this)->start((PlayingRef006B7E70 *)&playing, (unsigned int)sample); }
	bool playSample3D(PlayingAudioRef &playing) { return ((SampleStarter006B4090 *)this)->start3D((PlayingRef006B4090 *)&playing); }
	bool playSample(PlayingAudioRef &playing) { return ((Rva006B3E30Owner *)this)->start((Rva006B3E30PlayingRef *)&playing); }

	char m_pad004[0x0C - 0x04];
	AudioSettings *m_audioSettings;			// +0x00C
	char m_pad010[0x610 - 0x10];
	int m_num2DSamplesPlaying;				// +0x610
	int m_num3DSamplesPlaying;				// +0x614
	char m_pad618[0x624 - 0x618];
	unsigned int m_ambientTrackViews;		// +0x624
	char m_pad628[0x960 - 0x628];
	void *m_digitalDriver;					// +0x960
	char m_pad964[0x9C8 - 0x964];
	PlayingAudioList m_playingSounds;		// +0x9C8
	PlayingAudioList m_playing3DSounds;		// +0x9CC
	char m_pad9D0[0xAC4 - 0x9D0];
	int m_activeMusicSystem[3];				// +0xAC4
	char m_padAD0[0xB08 - 0xAD0];
	char m_sampleMap[0x14];					// +0xB08
	char m_3DSampleMap[0x14];				// +0xB1C
};

// Retail 0x006B8A60: starts the event of a play request. The event that this one
// interrupts is stopped first. Music, streams and dialogue open a stream (a file
// that fails to open is reported once); a sound effect rolls its play chance and
// takes a free 3D or 2D sample, or steals one from a lower priority sound. An
// event that could not start but has loops left is queued again.
// Donor: Open BFME 2 MilesAudioManager.cpp, MilesAudioManager::playAudioEvent;
// retail's thunk table refuses that name with these argument types.
void MilesAudioManager::rva006B8A60(AudioRequest *request, int deferService)
{
	Open2696480Handle &event = request->m_pendingEvent;
	AudioEventInfoRef info(event->m_eventInfo);
	if (!info.get())
		return;
	PlayingAudioRef replaced;	// never set; retail keeps its slot
	unsigned int handleToKill = event->getHandleToKill();
	PlayingAudioRef playing = allocatePlayingAudio();
	playing->m_event.assign(event);
	if (event->m_isShort && event->m_eventInfo->getMinimumDistance() < g_bfmeElapsedScale)
		event->setIsLogicalAudio(true);
	event->m_isShort = false;
	if (event->getIsLogicalAudio())
	{
		playing->m_fadingIn = true;
		playing->m_framesFaded = m_audioSettings->m_fadeAudioFrames;
		event->setIsLogicalAudio(false);
	}
	event->m_isFading = false;
	switch (info->m_soundType)
	{
	case 0:
	case 1:
	case 4:
	{
		if (info->m_soundType == 1 && event->m_isAmbientTrack)
			rva006A5F20();
		else if (info->m_soundType == 0)
		{
			int system = event->m_musicSystem;
			int view = event->m_view;
			if (system > m_activeMusicSystem[view])
				moveUpMusicSystems(system, view);
		}
		void *stream;
		if (handleToKill && !killAudioEventImmediately(handleToKill))
			stream = 0;
		else
		{
			stream = AIL_open_stream(m_digitalDriver, event->getFilename().str(), 0);
			if (!stream)
			{
				static _STL::set<AsciiString> s_failures;
				if (((Rva006AEE00Tree &)s_failures).find(&event->getFilename()) == *(void **)&s_failures)
				{
					DEBUG_REPORT("Attempt to open streaming audio file " << event->getFilename() << " failed ");
					s_failures.insert(event->getFilename());
				}
			}
			else
				rva006B15A0(event->getFilename());
		}
		playing->m_handle = stream;
		playing->m_type = 3;
		if (stream)
		{
			if (info->m_soundType == 1 && event->m_isAmbientTrack)
				m_ambientTrackViews |= 1 << event->m_view;
			float volume = compute(playing);
			AIL_set_stream_volume_pan(stream, volume, 0.5f);
			start((const Ref006AE2C0 &)playing, -1.0f);
			if (!deferService)
			{
				if (info->m_soundType == 0)
					startPendingMusicTracks();
				AIL_service_stream(stream, 1);
			}
			playing.clear();
		}
		break;
	}
	case 2:
	{
		float playPercent = info->m_playPercent;
		if (GetGameAudioRandomValueReal(1e-7f, 1.0f, "F:\\bfme\\Code\\gameenginedevice\\Source\\MilesAudioDevice\\MilesAudioManager.cpp", 6125) > playPercent)
			break;
		if (event->isPositionalAudio())
		{
			bool killed = false;
			if (handleToKill)
				killed = killAudioEventImmediately(handleToKill);
			void *sample;
			if (!handleToKill || killed)
			{
				sample = getFirst3DSample();
				if (!sample && rva006B2230(event.get()))
					sample = getFirst3DSample();
			}
			else
				sample = 0;
			playing->m_handle = sample;
			playing->m_file = (const Rva00691040Handle &)request->m_file.construct();
			playing->m_type = 1;
			m_playing3DSounds.push_back(playing);
			if (sample)
			{
				{
					MilesMutexLock lock;
					SampleEntry entry((int)sample, playing.get());
					_STL::pair<Sample3DMap::iterator, bool> result;
					result = ((Sample3DMap *)m_3DSampleMap)->insert(*(const Sample3DMap::value_type *)&entry);
				}
				bool tightlyCoupled = info->isTightlyCoupledSound();
				++m_num3DSamplesPlaying;
				if (tightlyCoupled)
				{
					if (playTightlyCoupled(playing, sample))
						playing.clear();
					else
					{
						m_playing3DSounds.pop_back();
						if (playing->m_event->hasMoreLoops())
						{
							rva006AE250(&playing);
							playing.clear();
						}
					}
				}
				else if (playSample3D(playing))
					playing.clear();
				else
					m_playing3DSounds.pop_back();
			}
			else
			{
				m_playing3DSounds.pop_back();
				if (playing->m_event->hasMoreLoops())
				{
					rva006AE250(&playing);
					playing.clear();
				}
			}
		}
		else
		{
			bool killed = false;
			if (handleToKill)
				killed = killAudioEventImmediately(handleToKill);
			void *sample;
			if (!handleToKill || killed)
			{
				sample = getFirst2DSample();
				if (!sample && rva006B2230(event.get()))
					sample = getFirst2DSample();
			}
			else
				sample = 0;
			playing->m_handle = sample;
			playing->m_file = (const Rva00691040Handle &)request->m_file.construct();
			playing->m_type = 0;
			m_playingSounds.push_back(playing);
			if (sample)
			{
				{
					MilesMutexLock lock;
					SampleEntry entry((int)sample, playing.get());
					_STL::pair<SampleMap::iterator, bool> result;
					result = ((SampleMap *)m_sampleMap)->insert(*(const SampleMap::value_type *)&entry);
				}
				++m_num2DSamplesPlaying;
				if (playSample(playing))
					playing.clear();
				else
					m_playingSounds.pop_back();
			}
			else
			{
				m_playingSounds.pop_back();
				if (playing->m_event->hasMoreLoops())
				{
					rva006AE250(&playing);
					playing.clear();
				}
			}
		}
		break;
	}
	}
	if (playing.get() && playing->m_event->hasMoreLoops())
		rva006AE250(&playing);
}
