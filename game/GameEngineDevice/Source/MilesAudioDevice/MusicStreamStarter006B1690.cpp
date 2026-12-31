// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x006B1690 (695 bytes, ret 4): the Miles audio manager member that
// starts a pushed music track. BFME 2 has the same member under the name
// processPushMusicRequest, but retail's thunk table does not confirm that
// name here, so the draft's address-named class stays. The request's track
// takes over its channel when its music system is higher than the active one,
// the file is opened as a Miles stream (a file that fails is reported once),
// and a track of the active system fades back in.
#define _STLP_NO_EXCEPTIONS 1
#include <set>
#include "../../../Libraries/Source/string/StringBase.h"
template<> inline const char *StringBase<char>::str() const { return m_data ? m_data->data : ""; }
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

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);
extern "C" __declspec(dllimport) void *__stdcall AIL_open_stream(void *driver, const char *filename, int memory);
extern void j_00016f86();

class Counted006B1690
{
public:
	virtual ~Counted006B1690();
	void addRef() { InterlockedIncrement(&refs); }
	void release()
	{
		long count = InterlockedDecrement(&refs);
		if (count <= 0)
			delete this;
	}

	long refs;
};

class AudioEventRTS
{
public:
	virtual ~AudioEventRTS();
	AsciiString getFilename();
	bool getIsLogicalAudio() const;
	void setIsLogicalAudio(bool logical);

	char pad04[0x24];
	int field28;
	char pad2c[0x38];
	int field64;
	char pad68[8];
};

class Event006B1690 : public AudioEventRTS, public Counted006B1690 {};

class EventRef006B1690
{
public:
	Event006B1690 *operator->() const { return ptr; }
	EventRef006B1690 &operator=(const EventRef006B1690 &other)
	{
		if (this == &other)
			return *this;
		if (other.ptr)
			other.ptr->addRef();
		if (ptr)
			ptr->release();
		ptr = other.ptr;
		return *this;
	}

	Event006B1690 *ptr;
};

class Playing006B1690 : public Counted006B1690
{
public:
	void *stream;
	int type;
	int field10;
	EventRef006B1690 event;
	char pad18[0x10];
	float fade;
	char pad2c[9];
	bool fading;
};

class PlayingAudioRef
{
public:
	PlayingAudioRef(const PlayingAudioRef &other) : ptr(other.ptr) { if (ptr) ptr->addRef(); }
	~PlayingAudioRef() { if (ptr) ptr->release(); }
	Playing006B1690 *operator->() const { return ptr; }

	Playing006B1690 *ptr;
};

struct Request006B1690
{
	int action;
	EventRef006B1690 event;
	char pad08[8];
	bool field10;
};

struct Settings006B1690
{
	char pad00[0x3c];
	int duration;
};

// Matched callees, each under the name its own file proves.
class Ref006AE2C0;
class MilesAudioManager
{
public:
	PlayingAudioRef allocatePlayingAudio();
	void start(const Ref006AE2C0 &audio, float fraction);
};
class Rva006AE610
{
	friend class MusicStreamStarter006B1690;
	void helper(int kind, void *keep);
};
class Rva006B15A0Owner
{
public:
	void add006B15A0(const AsciiString &name);
};

class BfmeAwakenLog {
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual BfmeAwakenLog *v38(const char *);
	virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual BfmeAwakenLog *v4c(int);
};
class BfmeAwakenDebug {
public:
	virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
	virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
	virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
	virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
	virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
	virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
	virtual void v64(); virtual void v68(); virtual BfmeAwakenLog *v6c(int,int);
};
// Existing owned pointer cell; the original singleton class type is unproven.
extern void *g_Rva00F36E5C;
extern bool _bfme_debugReportingEnabled();
extern void _bfme_debugRecordCallsite(int);

class MusicStreamStarter006B1690
{
public:
	void start(Request006B1690 *request);

private:
	// Only the first of the two calls goes through this wrapper: retail's
	// register use after it needs the extra inlined argument.
	void stop(int kind, int flag) { ((Rva006AE610 *)this)->helper(kind, (void *)flag); }
	void touch(const AsciiString &name) { ((Rva006B15A0Owner *)this)->add006B15A0(name); }
	void play(const PlayingAudioRef &audio, float fraction) { ((MilesAudioManager *)this)->start((const Ref006AE2C0 &)audio, fraction); }

	char pad00[12];
	Settings006B1690 *settings;
	char pad10[0x950];
	void *driver;
	char pad964[0x160];
	int indices[3];
};

void MusicStreamStarter006B1690::start(Request006B1690 *request)
{
	int kind = request->event->field28;
	int index = request->event->field64;
	if (index > indices[kind])
	{
		stop(kind, !request->field10);
		indices[kind] = index;
	}

	PlayingAudioRef audio = ((MilesAudioManager *)this)->allocatePlayingAudio();
	audio->event = request->event;
	AsciiString filename = audio->event->getFilename();
	audio->stream = AIL_open_stream(driver, filename.str(), 0);
	if (!audio->stream)
	{
		static _STL::set<AsciiString> failures;
		_STL::set<AsciiString>::iterator found = failures.find(filename);
		if (found == failures.end())
		{
			if (_bfme_debugReportingEnabled())
			{
				_bfme_debugRecordCallsite(1);
				reinterpret_cast<BfmeAwakenDebug *>(g_Rva00F36E5C)->v60();
				typedef BfmeAwakenLog *(__cdecl *Write)(BfmeAwakenLog *, const StringBase<char> &);
				reinterpret_cast<Write>(j_00016f86)(
					reinterpret_cast<BfmeAwakenDebug *>(g_Rva00F36E5C)->v6c(0, 0)->v38("Attempt to open streaming music file "),
					filename)->v38(" failed ")->v4c(2);
			}
			failures.insert(filename);
		}
	}
	else
		touch(filename);

	audio->type = 3;
	if (index == indices[kind])
	{
		((Rva006AE610 *)this)->helper(kind, (void *)(request->field10 == 0));
		if (audio->event->getIsLogicalAudio())
		{
			audio->fading = true;
			audio->fade = (float)settings->duration;
			audio->event->setIsLogicalAudio(false);
		}
	}
	if (audio->stream)
		play(audio, -1.0f);
}
