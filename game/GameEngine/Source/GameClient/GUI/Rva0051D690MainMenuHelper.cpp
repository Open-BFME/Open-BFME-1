// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/campaignmanagerascii /Iinputs/reference/shims/stringbaseunicode /Igame/Libraries/Source/WWVegas/WWLib
//
// Apt main-menu helper at 0x0051D690: clear this+0x25b, optionally restore
// Shell audio through TheAudio vslot +0x6c, then GameWindowTransitionsHandler
// reverse on 0x012F3330 with an AsciiString temporary.  Shell predicates
// 0x0057F250 checks the shell music handle. 0x0057F130 restores shell music.

#include <wchar.h>
#include "Common/AsciiString.h"

class Rva0051D690Shell
{
public:
	void restore();

private:
	char m_padding[0x64];
	unsigned int m_musicHandle;
};

// ILT 0x0002000E reaches the matched int-returning predicate at 0x0057F250.
class BfmeThingMC
{
public:
	int bfmeGoMC();
};

typedef unsigned int AudioHandle;

// Retail constructs and destroys this 0x70-byte AudioEventRTS (the MiscAudio
// sound at +0xD90) through the incremental-link thunks 0x00047b27 and
// 0x00026f35, so the two calls are written against the thunks themselves.
extern "C" void __identifier("??0AudioEventRTS@@QAE@ABV0@@Z")() throw(...);
extern "C" void __identifier("??1AudioEventRTS@@UAE@XZ")() throw(...);
#define j_00026f35 __identifier("??1AudioEventRTS@@UAE@XZ")

// EA's AudioEventRTS is defined in
// game/GameEngine/Source/Common/Audio/AudioEventRTSCopyAndLifetime.cpp and no
// header on this TU's include path declares it, so only the pointer that
// Rva0051D690Audio::addAudioEvent takes names it here.
class AudioEventRTS;

// The local event's storage and lifetime.  Its constructor and destructor
// bodies are the two thunk calls retail makes, spelled on unnamed members, so
// this object defines and references no name of the real class.
class Rva0051D690EventStorage
{
public:
	__forceinline Rva0051D690EventStorage(const Rva0051D690EventStorage &source)
	{
		union { void (*plain)(); void (Rva0051D690EventStorage::*call)(const Rva0051D690EventStorage &); }
			target = { __identifier("??0AudioEventRTS@@QAE@ABV0@@Z") };
		(this->*target.call)(source);
	}
	__forceinline ~Rva0051D690EventStorage()
	{
		union { void (*plain)(); void (Rva0051D690EventStorage::*call)(); } target = { j_00026f35 };
		(this->*target.call)();
	}

	// Retail's AudioEventRTS is 0x70 bytes and its slot 0 holds the vtable
	// pointer; nothing here dispatches through it, so the whole object, vptr
	// included, is carried as opaque padding.
	char m_padding[0x70];
};

class Rva000B21A0Object
{
public:
	void setValue(unsigned int value);
};

class Rva0051D690Audio
{
public:
	virtual void slot00(); virtual void slot04();
	virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual void slot38(); virtual void slot3C();
	virtual void slot40();
	virtual AudioHandle addAudioEvent(AudioEventRTS *event);
	virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54();
	virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64();
	virtual void slot68();
	virtual void slot6c(int a, int b, int c);
	virtual void slot70(); virtual void slot74();
	virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84();
	virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94();
	virtual void slot98(); virtual void slot9C();
	virtual void slotA0(); virtual void slotA4();
	virtual void slotA8(); virtual void slotAC();
	virtual bool isCurrentlyPlaying(AudioHandle handle);
	virtual void slotB4(); virtual void slotB8();
	virtual void slotBC(); virtual void slotC0();
	virtual void slotC4(); virtual void slotC8();
	virtual void slotCC(); virtual void slotD0();
	virtual void slotD4(); virtual void slotD8();
	virtual void slotDC(); virtual void slotE0();
	virtual void slotE4(); virtual void slotE8();
	virtual void slotEC(); virtual void slotF0();
	virtual void slotF4(); virtual void slotF8();
	virtual void slotFC(); virtual void slot100();
	virtual void slot104(); virtual void slot108();
	virtual void slot10C(); virtual void slot110();
	virtual void slot114(); virtual void slot118();
	virtual void slot11C(); virtual void slot120();
	virtual void *getMiscAudio();
};

class Rva0051D690GlobalData
{
public:
	char m_padding[0xBB4];
	bool m_noShellAudio;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowTransitions.h
class GameWindowTransitionsHandler
{
public:
	void reverse(AsciiString name);
};

// Retail's global at 0x012F4B58 is EA's shell singleton, `Shell *TheShell`
// (?TheShell@@3PAVShell@@A), defined once in
// game/GameEngine/Source/GameClient/GUI/Shell/Shell.cpp.  Rva0051D690Shell above
// is this TU's view of the pointee, so the global is forward declared with its
// real type and the casts at the uses are the whole translation.
class Shell;
extern Shell *TheShell;

class AudioManager;
extern AudioManager *TheAudio;
// Retail's global at 0x012ED5C8 is EA's `GlobalData *TheWritableGlobalData`,
// defined once in Common/GlobalData.cpp.  Rva0051D690GlobalData above is this
// TU's view of the pointee, so the canonical global is forward declared and the
// cast at the use is the whole translation.
class GlobalData;
extern GlobalData *TheWritableGlobalData;
// Retail 0x012F3330 is EA's GameWindowTransitionsHandler *TheTransitionHandler.
extern GameWindowTransitionsHandler *TheTransitionHandler;

class Rva0051D690
{
public:
	void apply();

private:
	char m_unmodelled[0x25b];
	char m_flag25b;
};

void Rva0051D690::apply()
{
	m_flag25b = 0;
	if (TheShell && !static_cast<unsigned char>(reinterpret_cast<BfmeThingMC *>(TheShell)->bfmeGoMC()))
	{
		reinterpret_cast<Rva0051D690Audio *>(TheAudio)->slot6c(2, 1, 0);
		((Rva0051D690Shell *)TheShell)->restore();
	}
	TheTransitionHandler->reverse(AsciiString("MainMenuToSubMenu"));
}

void Rva0051D690Shell::restore()
{
	if (TheWritableGlobalData && !((Rva0051D690GlobalData *)TheWritableGlobalData)->m_noShellAudio)
	{
		if (reinterpret_cast<Rva0051D690Audio *>(TheAudio) && reinterpret_cast<Rva0051D690Audio *>(TheAudio)->getMiscAudio() &&
			!reinterpret_cast<Rva0051D690Audio *>(TheAudio)->isCurrentlyPlaying(m_musicHandle))
		{
			reinterpret_cast<Rva0051D690Audio *>(TheAudio)->slot6c(2, 1, 0);
			Rva0051D690EventStorage event(*reinterpret_cast<Rva0051D690EventStorage *>(
				reinterpret_cast<char *>(reinterpret_cast<Rva0051D690Audio *>(TheAudio)->getMiscAudio()) + 0xD90));
			reinterpret_cast<Rva000B21A0Object *>(&event)->setValue(2);
			m_musicHandle = reinterpret_cast<Rva0051D690Audio *>(TheAudio)->addAudioEvent(
				reinterpret_cast<AudioEventRTS *>(&event));
		}
	}
}
