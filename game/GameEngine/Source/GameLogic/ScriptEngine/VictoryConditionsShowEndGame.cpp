// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Retail 0x0035F600 (295 bytes, ret 0x10): slot 18 of the VictoryConditions
// vtable 0x010E8D90.  Shows the end-of-game screen once: puts the title text
// into the ":VictoryDefeat" field, raises the "ShowEndGame" event with the
// evil flag, the cheer sound and the screen name, then records the time.
//
// The body follows VictoryConditions::rva00420254 in open-bfme-2.  The
// one-pass switch is that body's early-exit form.  With a plain early return
// the compiler puts the fetched text into titleKey's dead argument slot, and
// retail gives it a stack slot of its own.
//
// The thunk table refutes the method names tried so far, so the name is
// address-derived.

typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

#include "ascii_string.h"
#include "unicode_string.h"
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->clear(); }
template<> inline bool StringBase<char>::isNotEmpty() const { return m_data && m_data->length != 0; }

class GameTextInterface
{
public:
	virtual void slot00() = 0;
	virtual void slot04() = 0;
	virtual void slot08() = 0;
	virtual void slot0c() = 0;
	virtual void slot10() = 0;
	virtual void slot14() = 0;
	virtual void slot18() = 0;
	virtual void slot1c() = 0;
	virtual void slot20() = 0;
	virtual UnicodeString fetch(AsciiString label, Bool *exists = 0) = 0;
};

extern "C" void __identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z")() throw(...);
class WindowManager
{
public:
	void bfme_setAptText(const AsciiString &name, const UnicodeString &text);
	__forceinline void unidentified_00015235(Int movie, const char *eventName, Int argCount, const void *p1, const void *p2, const void *p3, const void *p4, const void *p5)
	{
		union { void (*symbol)(); void (WindowManager::*member)(Int, const char *, Int, const void *, const void *, const void *, const void *, const void *); } call;
		call.symbol = &__identifier("?bfmeBuildAN@BfmeLevelAN@@QAEPADIHHHHHHH@Z");
		(this->*call.member)(movie, eventName, argCount, p1, p2, p3, p4, p5);
	}
};

class Display
{
public:
	void setUnidentified13c(Bool value) { m_pad13c = value; }

private:
	char m_pad[0x13c];
	Bool m_pad13c;
};

extern GameTextInterface *TheGameText;
extern "C" WindowManager *__identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A");
#define g_theWindowManager __identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A")
extern Display *TheDisplay;
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

class VictoryConditions
{
public:
	virtual void rva0035F600(const AsciiString &titleKey, Bool evil,
		const AsciiString &cheerSound, const AsciiString &screenName);

private:
	AsciiString m_name;
	Int m_victoryConditions;
	Bool m_endGameShowing;
	char m_pad0d[3];
	UnsignedInt m_endGameShowTime;
};

void VictoryConditions::rva0035F600(const AsciiString &titleKey, Bool evil,
	const AsciiString &cheerSound, const AsciiString &screenName)
{
	switch (1)
	{
	case 1:
		if (!g_theWindowManager || m_endGameShowing)
			break;
		{
			AsciiString fieldName(":VictoryDefeat");
			g_theWindowManager->bfme_setAptText(fieldName, TheGameText->fetch(titleKey));
		}

		const char *screen = screenName.isNotEmpty() ? screenName.str() : "";
		const char *side = evil ? "0" : "1";
		g_theWindowManager->unidentified_00015235(0xb, "ShowEndGame", 3,
			side, cheerSound.str(), screen, 0, 0);
		m_endGameShowing = true;
		m_endGameShowTime = timeGetTime();
		TheDisplay->setUnidentified13c(false);
	}
}
