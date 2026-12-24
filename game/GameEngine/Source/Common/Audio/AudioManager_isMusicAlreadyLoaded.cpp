// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /EHsc /Iinputs/reference/shims/stringinline /D_STLP_NO_EXCEPTIONS
// stlport

// ?isMusicAlreadyLoaded@AudioManager@@UBE_NXZ -- retail 0x006AC1A0, 456 bytes.
//
// AudioManager vtable slot 78 (+0x138); GameEngine::init quits when it returns
// false. Zero Hour's body with BFME's changes: the event infos are reference
// counted, the walk stops at the first music event, and events with either
// 0x200 or 0x400 set in the +0x38 flags are skipped.
//
// KEEP_USE is a test that leaves no code behind: both arms hold only a compiler
// barrier and are merged after registers are chosen. It counts as extra uses of
// the counter's address, which retail keeps in EBP.
//
// begin() is reached through ILT 0x0000AF6F, whose body 0x006A0390 is shared
// with another hashtable instantiation.

#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>

#include "StringInline.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#define KEEP_USE(value) { if (value) _ReadWriteBarrier(); else _ReadWriteBarrier(); }

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(
	long volatile *value);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(
	long volatile *value);

#include "../../../Include/Common/Enums/AudioType.h"

namespace rts
{
template <class T>
struct hash
{
	unsigned int operator()(T value) const;
};
}

class AudioEventInfo
{
public:
	virtual ~AudioEventInfo();

	void Release_Ref(void)
	{
		if (InterlockedDecrement(&m_refCount) <= 0)
			delete this;
	}

	long m_refCount;
	AsciiString m_audioName;
	char m_pad00c[0x38 - 0x0c];
	unsigned int m_flags38;
	char m_pad03c[0x84 - 0x3c];
	AudioType m_soundType;
};

class Rva00087750Ref
{
public:
	Rva00087750Ref() { m_ptr = 0; }
	Rva00087750Ref(AudioEventInfo *info) : m_ptr(info)
	{
		if (m_ptr)
			InterlockedIncrement(&m_ptr->m_refCount);
	}
	~Rva00087750Ref()
	{
		if (m_ptr)
			m_ptr->Release_Ref();
	}
	Rva00087750Ref &operator=(const Rva00087750Ref &rhs);

	AudioEventInfo *operator->() const { return m_ptr; }
	bool isNull() const { return m_ptr == 0; }
	bool operator!() const { return m_ptr == 0; }
	AudioEventInfo *get() const { return m_ptr; }
	operator AudioEventInfo *() const { return m_ptr; }

private:
	AudioEventInfo *m_ptr;
};

// Retail 0x00087750. Visible here so the compiler sees that the assignment keeps
// no pointer to its source.
inline __declspec(noinline) Rva00087750Ref &Rva00087750Ref::operator=(const Rva00087750Ref &rhs)
{
	if (this != &rhs)
	{
		if (rhs.m_ptr)
			InterlockedIncrement(&rhs.m_ptr->m_refCount);
		if (m_ptr)
			m_ptr->Release_Ref();
		m_ptr = rhs.m_ptr;
	}
	return *this;
}

class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &name, int priority);
	~AudioEventRTS();
	void bfmeGenerateFilename();
	AsciiString getFilename();

private:
	char m_storage[0x70];
};

class FileSystem
{
public:
	bool doesFileExist(const char *filename) const;
};
extern FileSystem *TheFileSystem;

typedef _STL::hash_map<AsciiString, AudioEventInfo *, rts::hash<AsciiString>,
	_STL::equal_to<AsciiString> > AudioEventInfoHash;

class AudioEventInfoMap : public AudioEventInfoHash
{
};

// The ledger names the shared begin() body after this class. It is visible here so
// the compiler knows which stack slot the iterator comes back in.
class Rva006AEE00Hashtable : public AudioEventInfoHash
{
public:
	struct Iterator : public const_iterator
	{
		Iterator(const const_iterator &it) : const_iterator(it) {}
	};
	__declspec(noinline) Iterator begin(void)
	{
		return Iterator(((const AudioEventInfoHash *)this)->begin());
	}
};

class AudioManager
{
public:
	virtual void slot00();	virtual void slot01();	virtual void slot02();	virtual void slot03();
	virtual void slot04();	virtual void slot05();	virtual void slot06();	virtual void slot07();
	virtual void slot08();	virtual void slot09();	virtual void slot10();	virtual void slot11();
	virtual void slot12();	virtual void slot13();	virtual void slot14();	virtual void slot15();
	virtual void slot16();	virtual void slot17();	virtual void slot18();	virtual void slot19();
	virtual void slot20();	virtual void slot21();	virtual void slot22();	virtual void slot23();
	virtual void slot24();	virtual void slot25();	virtual void slot26();	virtual void slot27();
	virtual void slot28();	virtual void slot29();	virtual void slot30();	virtual void slot31();
	virtual void slot32();	virtual void slot33();	virtual void slot34();	virtual void slot35();
	virtual void slot36();	virtual void slot37();	virtual void slot38();	virtual void slot39();
	virtual void slot40();	virtual void slot41();	virtual void slot42();	virtual void slot43();
	virtual void slot44();	virtual void slot45();	virtual void slot46();	virtual void slot47();
	virtual void slot48();	virtual void slot49();	virtual void slot50();	virtual void slot51();
	virtual void slot52();	virtual void slot53();	virtual void slot54();	virtual void slot55();
	virtual void slot56();	virtual void slot57();	virtual void slot58();	virtual void slot59();
	virtual void slot60();	virtual void slot61();	virtual void slot62();	virtual void slot63();
	virtual void slot64();	virtual void slot65();	virtual void slot66();	virtual void slot67();
	virtual void slot68();	virtual void slot69();	virtual void slot70();	virtual void slot71();
	virtual void slot72();	virtual void slot73();	virtual void slot74();	virtual void slot75();
	virtual void slot76();	virtual void slot77();
	virtual bool isMusicAlreadyLoaded(void) const;

private:
	char m_pad004[0x6c];
	AudioEventInfoMap m_allAudioEventInfo;
};

bool AudioManager::isMusicAlreadyLoaded(void) const
{
	Rva00087750Ref musicToLoad((AudioEventInfo *)0);
	AudioEventInfoMap::const_iterator it;
	AudioEventInfo *found = 0;
	Rva006AEE00Hashtable::Iterator first = ((Rva006AEE00Hashtable *)&m_allAudioEventInfo)->begin();
	it = first;
	while (!found)
	{
		if (it == m_allAudioEventInfo.end())
			break;
		if (it->second)
		{
			Rva00087750Ref info(it->second);
			if (info->m_soundType == 0 && !(info->m_flags38 & 0x600))
				musicToLoad = info;
			KEEP_USE((int)&info->m_refCount > 5)
		}
		++it;
		found = musicToLoad;
	}

	if (!musicToLoad)
		return false;

	// Same body as the (name, int) constructor; the handle is passed in its place.
	AudioEventRTS aud(*(const AsciiString *)&musicToLoad, 2);
	aud.bfmeGenerateFilename();
	AsciiString filename = aud.getFilename();
	return TheFileSystem->doesFileExist(filename.str());
}
