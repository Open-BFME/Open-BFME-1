// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
//
// 0x006B9500, a method of the Miles audio manager, adds an audio event, or resumes
// one by handle. Open BFME 2 (e2e99959)
// has the second as MilesAudioManager::addOrResumeAudioEvent,
// Code/GameEngineDevice/Source/MilesAudioDevice/MilesAudioMultisound.cpp at 0x0005D734.
// That name is a donor lead, and retail's thunk table rules out addAudioEventEx, so
// the method is named by address.
//
// 0x006B9500 matches only with 0x006B9320 in view. The compiler then
// sees that process006B9320 does not keep the address of `remove`. The local that
// holds the ready test's result also decides the registers of the whole body.

#include <list>
#include <map>
#include <set>
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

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

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
	void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseMutex(void *handle);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Ready test on the audio event info, retail 0x000874E0.
class Gen_000874E0
{
public:
	int bfmeReady() const;
};

class Rva006B9320AudioInfo
{
public:
	virtual void slot00();
	virtual const AsciiString &getAudioName() const;

	int getSoundType() const { return m_soundType; }

	char m_pad04[0x38];
	unsigned int m_control;
	char m_pad40[0x44];
	int m_soundType;
};

class AudioEventRTS
{
public:
	unsigned int getSoundClass() const;
	void advanceNextPlayPortion();
	void setIsLogicalAudio(bool isLogicalAudio);

	// An empty name has no buffer, or a buffer whose length is zero.
	bool hasNoName() const
	{
		return m_eventName.m_buffer == 0 || m_eventName.m_buffer->m_length == 0;
	}
	const AsciiString &getEventName() const
	{
		return reinterpret_cast<const AsciiString &>(m_eventName);
	}
	Rva006B9320AudioInfo *getAudioEventInfo() const { return m_eventInfo; }
	unsigned int getPlayingHandle() const { return m_playingHandle; }

	struct NameBuffer
	{
		int m_refCount;
		unsigned short m_length;
	};
	struct Name
	{
		NameBuffer *m_buffer;
	};

	void *m_vtable;
	void *m_filename;
	Rva006B9320AudioInfo *m_eventInfo;
	unsigned int m_playingHandle;
	unsigned int m_killThisHandle;
	Name m_eventName;
	char m_pad18[0x10];
	int m_viewType;
	char m_pad2c[0x17];
	bool m_localOverride;
	char m_pad44[0x1c];
	int m_nextPlayPortion;
};

// Counted event reference; the destructor is retail 0x00691200.
class Rva006A1790EventRef
{
public:
	~Rva006A1790EventRef();
	AudioEventRTS *operator->() const { return m_ptr; }
	AudioEventRTS *get() const { return m_ptr; }

	AudioEventRTS *m_ptr;
};

struct Rva006B9320AudioFile
{
	char m_pad00[0x41];
	bool m_ready;
	bool m_failed;
};

// Counted file reference: copied by 0x00691110 and released by 0x00691130.
class Rva006910F0Handle
{
public:
	~Rva006910F0Handle();

	bool isReady() const { return m_target == 0 || m_target->m_ready; }
	bool hasFailed() const { return m_target->m_failed; }

	Rva006B9320AudioFile *m_target;
};

class Rva00691110Handle : public Rva006910F0Handle
{
public:
	Rva00691110Handle(const Rva00691110Handle &other);
};

// The scoped mutex hold. Its three out-of-line parts are 0x006915E0 (destructor),
// 0x00691600 (release) and 0x00691620 (take another mutex).
class Rva00691600
{
public:
	__declspec(noinline) void release()
	{
		if (m_live)
		{
			ReleaseMutex(m_object);
			m_live = false;
		}
	}

	void *m_object;
	bool m_live;
};

class BfmeA1012
{
public:
	__declspec(noinline) void bfmeGo1012A(void *h, int t)
	{
		if (m_bfmeOn)
		{
			ReleaseMutex(m_bfmeHandle);
			m_bfmeOn = 0;
		}
		m_bfmeHandle = h;
		if (WaitForSingleObject(h, t) != 0x102)
			m_bfmeOn = 1;
	}

	void *m_bfmeHandle;
	char m_bfmeOn;
};

class ScopedMutex
{
public:
	ScopedMutex(void *mutex) : m_held(false)
	{
		m_mutex = mutex;
		if (WaitForSingleObject(m_mutex, 0xFFFFFFFFu) != 0x102u)
			m_held = true;
	}
	~ScopedMutex()
	{
		if (m_held)
		{
			ReleaseMutex(m_mutex);
			m_held = false;
		}
	}
	void release() { reinterpret_cast<Rva00691600 *>(this)->release(); }
	void acquire(void *mutex)
	{
		reinterpret_cast<BfmeA1012 *>(this)->bfmeGo1012A(mutex, -1);
	}

private:
	void *m_mutex;
	bool m_held;
};

// Destructor of a queued request, retail 0x006912A0.
class BfmeHostESG
{
public:
	~BfmeHostESG();
};

// The manager's other methods, under the owners their matched files give them.
class Rva006AD590Owner
{
public:
	void bfmeAdjustPriorityAndVolume(AudioEventRTS *event);
	unsigned int rva006AD660(const AudioEventRTS *source);
};

class Rva006A3200Owner
{
public:
	bool pushEventEntry(const Rva006A1790EventRef &event, int mode);
	Rva006A1790EventRef newEventCopy(const AudioEventRTS *source);
};

class Rva006B66A0AudioHolder;

class Rva006B66A0AudioOwner
{
public:
	bool rva006B66A0(Rva006B66A0AudioHolder *holder, int requestType, int append);
};

// Mapped type of the unsigned-keyed tree at 0x006A4630.
struct Rva006A4630Value
{
	char m_body[4];
};

struct Rva006B9320Field
{
	char m_pad00[0x28];
	int m_field28;
	char m_pad2c[0x18];
	unsigned char m_flag44;
	char m_pad45[0x1f];
	int m_field64;
	bool check() const;
	void refresh();
	char test() const;
};

struct Rva006B9320Request
{
	int m_action;
	Rva006B9320Field *m_field;
	void *m_payload;
	Rva00691110Handle m_file;
	unsigned char m_flag10;
	unsigned char m_flag11;
};

extern void j_00037ac9();
extern void j_0000cd01();
extern void j_00036aa7();
extern void j_00011fcc();
extern void j_00046a33();
extern void j_000147f9();
extern void j_0002d17d();
extern void j_00012c4c();
extern void j_00015fc3();
extern void j_0000578b();
extern void j_00037ce5();
extern void j_000046ab();
extern void j_0003b930();
extern void j_00017e5e();

class Rva006B9320Owner
{
public:
	void process006B9320(Rva006B9320Request *request,
		unsigned char *result, int value);

private:
	bool validate(Rva006B9320Request *request);
	void reject(Rva006B9320Request *request);
	bool skip(Rva006B9320Request *request);
	void case0(Rva006B9320Request *request, int value);
	void case1(void *payload);
	void case2(Rva006B9320Request *request);
	void case3(Rva006B9320Request *request);
	void case4(Rva006B9320Request *request);
	void case5(int field28, int field64, int inverted);
	void case6(int field28, int field64, int inverted, int fieldState);
	void case7(int field28, int field64, int inverted);
};

// The same body as in Rva006B9320RequestDispatch.cpp, which owns the ledger row.
// It is repeated as a pick-any copy because 0x006B9500 needs it in view.
inline __declspec(noinline) void Rva006B9320Owner::process006B9320(
	Rva006B9320Request *request, unsigned char *result, int value)
{
	typedef bool (Rva006B9320Owner::*Validate)(Rva006B9320Request *);
	union
	{
		void (__cdecl *freeFunction)();
		Validate memberFunction;
	} validateCall;
	validateCall.freeFunction = ::j_00037ac9;
	if (!(this->*validateCall.memberFunction)(request))
	{
		typedef void (Rva006B9320Owner::*Reject)(Rva006B9320Request *);
		union
		{
			void (__cdecl *freeFunction)();
			Reject memberFunction;
		} rejectCall;
		rejectCall.freeFunction = ::j_0000cd01;
		(this->*rejectCall.memberFunction)(request);
		*result = 0;
		return;
	}

	if (request->m_flag11)
	{
		typedef bool (Rva006B9320Owner::*Skip)(Rva006B9320Request *);
		union
		{
			void (__cdecl *freeFunction)();
			Skip memberFunction;
		} skipCall;
		skipCall.freeFunction = ::j_00036aa7;
		if (!(this->*skipCall.memberFunction)(request))
		{
			if (request->m_action != 0 || request->m_field == 0)
				return;
			typedef bool (Rva006B9320Field::*Check)() const;
			union
			{
				void (__cdecl *freeFunction)();
				Check memberFunction;
			} checkCall;
			checkCall.freeFunction = ::j_00011fcc;
			if (!(request->m_field->*checkCall.memberFunction)())
				return;
			typedef void (Rva006B9320Field::*Refresh)();
			union
			{
				void (__cdecl *freeFunction)();
				Refresh memberFunction;
			} refreshCall;
			refreshCall.freeFunction = ::j_00046a33;
			(request->m_field->*refreshCall.memberFunction)();
			if (!(request->m_field->*checkCall.memberFunction)())
				return;
			*result = 0;
			request->m_field->m_flag44 = 1;
			return;
		}
	}

	dispatch:
	switch (request->m_action)
	{
	case 0:
	{
		typedef void (Rva006B9320Owner::*Case0)(Rva006B9320Request *, int);
		union { void (__cdecl *freeFunction)(); Case0 memberFunction; } call;
		call.freeFunction = ::j_000147f9;
		(this->*call.memberFunction)(request, value);
		break;
	}
	case 1:
	{
		typedef void (Rva006B9320Owner::*Case1)(void *);
		union { void (__cdecl *freeFunction)(); Case1 memberFunction; } call;
		call.freeFunction = ::j_0002d17d;
		(this->*call.memberFunction)(request->m_payload);
		break;
	}
	case 2:
	{
		typedef void (Rva006B9320Owner::*Case2)(Rva006B9320Request *);
		union { void (__cdecl *freeFunction)(); Case2 memberFunction; } call;
		call.freeFunction = ::j_00012c4c;
		(this->*call.memberFunction)(request);
		break;
	}
	case 3:
	{
		typedef void (Rva006B9320Owner::*Case3)(Rva006B9320Request *);
		union { void (__cdecl *freeFunction)(); Case3 memberFunction; } call;
		call.freeFunction = ::j_00015fc3;
		(this->*call.memberFunction)(request);
		break;
	}
	case 4:
	{
		typedef void (Rva006B9320Owner::*Case4)(Rva006B9320Request *);
		union { void (__cdecl *freeFunction)(); Case4 memberFunction; } call;
		call.freeFunction = ::j_0000578b;
		(this->*call.memberFunction)(request);
		break;
	}
	case 5:
	{
		Rva006B9320Field *field = request->m_field;
		typedef void (Rva006B9320Owner::*Case5)(int, int, int);
		union { void (__cdecl *freeFunction)(); Case5 memberFunction; } call;
		call.freeFunction = ::j_00037ce5;
		(this->*call.memberFunction)(field->m_field28, field->m_field64,
			!request->m_flag10);
		break;
	}
	case 6:
	{
		Rva006B9320Field *field = request->m_field;
		register int field64 = field->m_field64;
		register int field28 = field->m_field28;
		typedef char (Rva006B9320Field::*Test)() const;
		union { void (__cdecl *freeFunction)(); Test memberFunction; } testCall;
		testCall.freeFunction = ::j_000046ab;
		typedef void (Rva006B9320Owner::*Case6)(int, int, int, int);
		union { void (__cdecl *freeFunction)(); Case6 memberFunction; } caseCall;
		caseCall.freeFunction = ::j_0003b930;
		(this->*caseCall.memberFunction)(field28, field64,
			!request->m_flag10, !((field->*testCall.memberFunction)()));
		break;
	}
	case 7:
	{
		Rva006B9320Field *field = request->m_field;
		typedef void (Rva006B9320Owner::*Case7)(int, int, int);
		union { void (__cdecl *freeFunction)(); Case7 memberFunction; } call;
		call.freeFunction = ::j_00017e5e;
		(this->*call.memberFunction)(field->m_field28, field->m_field64,
			!request->m_flag10);
		break;
	}
	}
	return;
}

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameAudio.h
class AudioManager
{
public:
	virtual void slot00();
	virtual void slot01();
	virtual void slot02();
	virtual void slot03();
	virtual void slot04();
	virtual void slot05();
	virtual void slot06();
	virtual void slot07();
	virtual void slot08();
	virtual void slot09();
	virtual void slot10();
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
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void getInfoForAudioEvent(const AudioEventRTS *event) const;	// +0xAC
	virtual void slot44();
	virtual void slot45();
	virtual bool isOn(unsigned int soundClass) const;	// +0xB8

	unsigned int rva006B9500(const AudioEventRTS *event, int requestType,
		int append, int resumeHandle);

protected:
	virtual bool shouldPlayLocally(const AudioEventRTS *audioEvent);

private:
	typedef _STL::list<Rva006B9320Request *> RequestList;
	typedef _STL::map<unsigned int, Rva006A4630Value> ResumeHandleMap;
	typedef _STL::pair<const unsigned int, unsigned int> ResumeHandle;

	Rva006A3200Owner *entries() { return reinterpret_cast<Rva006A3200Owner *>(this); }
	Rva006AD590Owner *queues() { return reinterpret_cast<Rva006AD590Owner *>(this); }

	char m_pad04[0x48];
	RequestList m_requests;	// +0x4C
	char m_pad50[0x624 - 0x50];
	unsigned int m_activeViews;	// +0x624
	char m_pad628[0x95c - 0x628];
	void *m_mutex;	// +0x95C
	char m_pad960[0x998 - 0x960];
	_STL::set<AsciiString> m_mutedNames[3];	// +0x998, one per view type
	char m_pad9bc[0xaf4 - 0x9bc];
	ResumeHandleMap m_resumeHandles;	// +0xAF4
};

// Retail 0x006B9500, 1,071 bytes. Returns the playing handle, or 0 to 4 when the
// event is not added.
unsigned int AudioManager::rva006B9500(const AudioEventRTS *event,
	int requestType, int append, int resumeHandle)
{
	ScopedMutex guard(m_mutex);
	if (event->hasNoName() || event->getEventName().compareNoCase("NoSound") == 0)
		return 1;
	if (!event->getAudioEventInfo())
	{
		getInfoForAudioEvent(event);
		if (!event->getAudioEventInfo())
			return 0;
	}
	int view = event->m_viewType;
	if (m_mutedNames[view].count(event->getAudioEventInfo()->getAudioName()) > 0)
		return 1;
	if (event->getAudioEventInfo()->getSoundType() == 3)
		return queues()->rva006AD660(event);
	if (!isOn(event->getSoundClass()))
		return 1;
	if (event->getAudioEventInfo()->m_soundType == 1
		&& (m_activeViews & (1 << event->m_viewType)) != 0)
		return 1;

	Rva006A1790EventRef playing = entries()->newEventCopy(event);
	if (requestType == 1)
	{
		AudioEventRTS *resumed = playing.get();
		char ready = (char)reinterpret_cast<const Gen_000874E0 *>(
			resumed->m_eventInfo)->bfmeReady();
		if (!ready)
			return 4;
		if (resumed->m_nextPlayPortion == 0)
		{
			resumed->advanceNextPlayPortion();
			resumed = playing.get();
		}
		_STL::pair<ResumeHandleMap::iterator, bool> inserted = m_resumeHandles.insert(
			reinterpret_cast<const ResumeHandleMap::value_type &>(
				static_cast<const ResumeHandle &>(
					ResumeHandle(resumeHandle, resumed->getPlayingHandle()))));
		if (!inserted.second)
			return reinterpret_cast<const unsigned int &>(inserted.first->second);
	}
	queues()->bfmeAdjustPriorityAndVolume(playing.get());
	if (!playing->m_localOverride && !AudioManager::shouldPlayLocally(playing.get()))
		return 3;
	if (playing->getAudioEventInfo()->m_control & 0x20)
		playing->setIsLogicalAudio(true);

	bool added;
	if (event->getAudioEventInfo()->m_soundType == 0)
		added = entries()->pushEventEntry(playing, requestType);
	else
		added = reinterpret_cast<Rva006B66A0AudioOwner *>(this)->rva006B66A0(
			reinterpret_cast<Rva006B66A0AudioHolder *>(&playing), requestType, append);
	if (added)
	{
		unsigned int handle = playing->getPlayingHandle();
		if (!append)
		{
			// Start the new request now. A request whose file is still loading is
			// waited for with the mutex released, and then the search starts again.
			bool retry = true;
			while (retry)
			{
				retry = false;
				RequestList::reverse_iterator it = m_requests.rbegin();
				RequestList::reverse_iterator end = m_requests.rend();
				while (!retry && it != end)
				{
					if ((*it)->m_action == 0
						&& reinterpret_cast<AudioEventRTS *>((*it)->m_field) == playing.get())
					{
						unsigned char remove = 1;
						if ((*it)->m_file.m_target)
						{
							Rva00691110Handle file((*it)->m_file);
							guard.release();
							while (!file.isReady() && !file.hasFailed())
								Sleep(1);
							guard.acquire(m_mutex);
							retry = true;
						}
						else
						{
							reinterpret_cast<Rva006B9320Owner *>(this)->process006B9320(
								*it, &remove, 0);
							if (remove)
							{
								Rva006B9320Request *request = *it;
								RequestList::iterator node = it.base();
								--node;
								m_requests.erase(node);
								delete reinterpret_cast<BfmeHostESG *>(request);
							}
							return handle;
						}
					}
					if (!retry)
						++it;
				}
			}
		}
		return handle;
	}
	return 1;
}
