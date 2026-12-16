// cl: /DNDEBUG /MD /EHsc /O2 /Ob2
//
// Open-BFME5: the AIFollowWaypointPathState constructor at retail 0x0017FA10, 83 bytes.
// Same family as 0x00185700: the state name goes into the by-value argument
// the base initialiser takes.

// The by-value argument the base initialiser takes is the retail AsciiString:
// 0x00888BC0 and 0x00887940 hold StringBase<char>'s C-string constructor and
// destructor, both recovered in game/Libraries/Source/String/StringBase.cpp,
// so the local base class is spelled with the header's own name instead of a
// second, unreferenced StringBaseNarrowBA.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class AsciiStringBA : public AsciiString
{
public:
	AsciiStringBA(const char *text) throw() : AsciiString(text)
	{
	}

	AsciiStringBA(const AsciiStringBA &other) throw() : AsciiString(other)
	{
	}

	~AsciiStringBA(void) throw()
	{
	}
};

// The constructor installs the AIFollowWaypointPathState vtable (VA 0x0109A7B0),
// pinned as ??_7AIFollowWaypointPathState@@6B@ (symbols.csv).
extern "C" void *__identifier("??_7AIFollowWaypointPathState@@6B@")[];

class BfmeStateBA
{
public:
	BfmeStateBA(void *owner, char first, char second);

	void bfmeBaseInitBA(void *owner, AsciiStringBA name) throw();
// Nothing defines this name; its pin is the five-byte ILT ?j_00032182@@YAXXZ, a
// matched gen-thunk that pin_consistency routes to the base initialiser the state
// constructor at 0x0017FA10 calls, so bind it there.
#pragma comment(linker, "/alternatename:?bfmeBaseInitBA@BfmeStateBA@@QAEXPAXVAsciiStringBA@@@Z=?j_00032182@@YAXXZ")

	void *volatile m_bfmeVfptrBA;
	char m_bfmePadBA[0x4c];
	volatile int m_bfmeABA;
	volatile int m_bfmeBBA;
	volatile int m_bfmeCBA;
	volatile int m_bfmeDBA;
	volatile int m_bfmeEBA;
	volatile int m_bfmeFBA;
	volatile char m_bfmeGBA;
	volatile char m_bfmeHBA;
	volatile char m_bfmeIBA;
};

BfmeStateBA::BfmeStateBA(void *owner, char first, char second)
{
	bfmeBaseInitBA(owner, AsciiStringBA("AIFollowWaypointPathState"));

	m_bfmeVfptrBA = __identifier("??_7AIFollowWaypointPathState@@6B@");

	m_bfmeABA = 0;
	m_bfmeBBA = 0;
	m_bfmeCBA = 0;
	m_bfmeDBA = 0;
	m_bfmeEBA = 0;
	m_bfmeFBA = 0;

	m_bfmeGBA = 0;
	m_bfmeHBA = first;
	m_bfmeIBA = second;
}
