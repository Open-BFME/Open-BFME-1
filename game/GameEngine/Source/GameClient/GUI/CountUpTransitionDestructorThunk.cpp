// cl: /DNDEBUG /MD /EHsc
// readable body of ??1CountUpTransition@@UAE@XZ: game/GameEngine/Source/GameClient/GUI/GameWindowTransitionsStyles.cpp
// Open-BFME5: CountUpTransition dtor.
// Early derived vtbl, zero +0x0c, dual Buffer @+0x2c/+0x30, base dtor.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@CountUpTransition@@UAEXPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@CountUpTransition@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?reverse@CountUpTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_0059bcd0@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00489240Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSkip@Gen_0059bce0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00489250Body@@QBEHXZ" )() throw( ... );

class CountUpBuffer
{
public:
	~CountUpBuffer();
private:
	unsigned char m_pad[4];
};

class CountUpTransitionBase
{
public:
	virtual ~CountUpTransitionBase();
public:
	BFME_TABLE_BASE
	virtual void countUpTransitionBaseSlot01() = 0;
	virtual void countUpTransitionBaseSlot02() = 0;
	virtual void countUpTransitionBaseSlot03() = 0;
	virtual void countUpTransitionBaseSlot04() = 0;
	virtual void countUpTransitionBaseSlot05() = 0;
	virtual void countUpTransitionBaseSlot06() = 0;
	virtual void countUpTransitionBaseSlot07() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameWindowTransitions.h
class CountUpTransition : public CountUpTransitionBase
{
public:
	virtual ~CountUpTransition();
private:
	unsigned char m_gap[8]; // +0x04 .. +0x0b
	unsigned int m_zero; // +0x0c
	unsigned char m_gap2[0x1c]; // +0x10 .. +0x2b
	CountUpBuffer m_fullText; // +0x2c
	CountUpBuffer m_b; // +0x30
public:
	BFME_TABLE_SLOT( countUpTransitionBaseSlot01, CountUpTransitionBase, "?init@CountUpTransition@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot02, CountUpTransitionBase, "?update@CountUpTransition@@UAEXH@Z" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot03, CountUpTransitionBase, "?reverse@CountUpTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot04, CountUpTransitionBase, "?b_0059bcd0@@YAXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot05, CountUpTransitionBase, "?Rva00489240Noop@@YAXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot06, CountUpTransitionBase, "?bfmeSkip@Gen_0059bce0@@QAEXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot07, CountUpTransitionBase, "?body@Rva00489250Body@@QBEHXZ" )
};

// ??1CountUpTransition@@UAE@XZ
CountUpTransition::~CountUpTransition()
{
	m_zero = 0;
}
