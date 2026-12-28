// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib
//
// Open-BFME5: the two-string constructor at retail 0x00491580, 119 bytes.
//
// The linked-object base's table store (0x010F9AD8) is written explicitly in
// Rva00490350BaseView's constructor, while this class's vfptr store is the
// compiler's own initialisation -- which is what puts each member receiver ahead
// of its pushed argument. The direct base's table store is suppressed via
// __declspec(novtable).

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGo1020G@BfmeG1020@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1082A@BfmeQ1082@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeShowJV@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeShowJW@@YGXHH@Z")() throw(...);
extern "C" void __identifier("?bfmeShowJX@@YGXH@Z")() throw(...);
extern "C" void __identifier("?bfmeShowJY@@YGXHH@Z")() throw(...);
extern "C" void __identifier("?isAllowed@Rva004910C0AudioEvent@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?returnTrue@Rva00490460VirtualBool@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?rva004916D0@Gen_00491580@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?rva00491A40@Gen_00491880@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@LoadScreen@@UAEXH@Z")() throw(...);

class Rva00490350Base;

// Retail 0x012F3350: use the existing data owner; retain the local pointee view.
extern class Gen_004902A0 *g_bfmeHeadCA;			// retail 0x012F3350

// Retail copies and destroys each string member through StringBase<char>'s
// own bodies: the copy constructor 0x00887B60 and releaseBuffer 0x00887940.
// ascii_string.h's inline AsciiString members reach exactly those.  The
// constructors' parameter type keeps its AsciiStringVX spelling.
#include "ascii_string.h"

class AsciiStringVX;

class BfmeStrVX : private AsciiString
{
public:
	BfmeStrVX(const AsciiStringVX &other)
		: AsciiString(reinterpret_cast<const AsciiString &>(other)) {}
	~BfmeStrVX(void) {}
};

class GameLogic
{
private:
	char m_bfmePrefix[0x74];

public:
	unsigned char m_bfmeResetFlag;
};

class Display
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
	virtual void slot40(); virtual void slot44();
	virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54();
	virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64();
	virtual void slot68(); virtual void slot6C();
	virtual void slot70(); virtual void slot74();
	virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84();
	virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94();
	virtual void slot98(); virtual void slot9C();
	virtual void slotA0(); virtual void slotA4();
	virtual void slotA8(); virtual void slotAC();
	virtual void slotB0(); virtual void slotB4();
	virtual void slotB8(); virtual void slotBC();
	virtual void slotC0(); virtual void slotC4();
	virtual void slotC8(); virtual void slotCC();
	virtual void slotD0(); virtual void slotD4();
	virtual void slotD8(); virtual void slotDC();
	virtual void slotE0(); virtual void slotE4();
	virtual void slotE8(); virtual void slotEC();

	void bfmeStopMovie(void);
};

extern GameLogic *TheGameLogic;
extern Display *TheDisplay;

extern "C" const void *__identifier("??_7Rva00490350Base@@6B@")[];
// Rva00490470's vfptr store is suppressed via `__declspec(novtable)` (it does
// not reference a vtable).

class __declspec(novtable) Rva00490350BaseView
{
public:
	__forceinline Rva00490350BaseView(void)
	{
		*(const void ***)this = __identifier("??_7Rva00490350Base@@6B@");
		m_bfmeNext = reinterpret_cast<Rva00490350Base *>(g_bfmeHeadCA);

		g_bfmeHeadCA = reinterpret_cast<Gen_004902A0 *>(this);

		m_bfmeCount = 0;
		m_bfmeArmed = true;
	}

	virtual ~Rva00490350BaseView(void);

	Rva00490350Base *m_bfmeNext;				// +0x04
	int m_bfmeCount;					// +0x08
	bool m_bfmeArmed;					// +0x0C
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
};

// Its destructor is 0x00490470, which ~Gen_00491580 (0x00491620) ends by calling.
class __declspec(novtable) Rva00490470 : public Rva00490350BaseView
{
public:
	virtual ~Rva00490470(void);
	BFME_TABLE_SLOT( tableSlot01, Rva00490350BaseView, "?update@LoadScreen@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00490350BaseView, "?returnTrue@Rva00490460VirtualBool@@UAE_NXZ" )
};

class Gen_00491580 : public Rva00490470
{
public:
	Gen_00491580(const AsciiStringVX &first, const AsciiStringVX &second);

	virtual ~Gen_00491580(void);

	BfmeStrVX m_bfmeFirst;					// +0x10
	BfmeStrVX m_bfmeSecond;					// +0x14
	BFME_TABLE_SLOT( tableSlot01, Rva00490350BaseView, "?bfmeShowJV@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva00490350BaseView, "?rva004916D0@Gen_00491580@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00490350BaseView, "?bfmeGo1020G@BfmeG1020@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00490350BaseView, "?bfmeShowJW@@YGXHH@Z" )
};

// ??0Gen_00491580@@QAE@ABVAsciiStringVX@@0@Z
Gen_00491580::Gen_00491580(const AsciiStringVX &first,
	const AsciiStringVX &second)
	: m_bfmeFirst(first), m_bfmeSecond(second)
{
}

// ??1Gen_00491580@@UAE@XZ
Gen_00491580::~Gen_00491580(void)
{
	TheGameLogic->m_bfmeResetFlag = 0;

	TheDisplay->slotEC();
	TheDisplay->bfmeStopMovie();
}

class Gen_00491880 : public Rva00490470
{
public:
	Gen_00491880(const AsciiStringVX &first, const AsciiStringVX &second,
		const AsciiStringVX &third);

	virtual ~Gen_00491880(void);

	BfmeStrVX m_bfmeFirst;					// +0x10
	BfmeStrVX m_bfmeSecond;					// +0x14
	BfmeStrVX m_bfmeThird;					// +0x18
	int m_bfmeCount;					// +0x1C
	int m_bfmeLimit;					// +0x20
	BFME_TABLE_SLOT( tableSlot01, Rva00490350BaseView, "?bfmeShowJX@@YGXH@Z" )
	BFME_TABLE_SLOT( tableSlot02, Rva00490350BaseView, "?rva00491A40@Gen_00491880@@UAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot03, Rva00490350BaseView, "?bfmeGo1082A@BfmeQ1082@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00490350BaseView, "?bfmeShowJY@@YGXHH@Z" )
	BFME_TABLE_SLOT( tableSlot05, Rva00490350BaseView, "?isAllowed@Rva004910C0AudioEvent@@QAE_NXZ" )
};

// ??0Gen_00491880@@QAE@ABVAsciiStringVX@@00@Z
Gen_00491880::Gen_00491880(const AsciiStringVX &first,
	const AsciiStringVX &second, const AsciiStringVX &third)
	: m_bfmeFirst(first), m_bfmeSecond(second), m_bfmeThird(third),
	  m_bfmeCount(1), m_bfmeLimit(1)
{
}
