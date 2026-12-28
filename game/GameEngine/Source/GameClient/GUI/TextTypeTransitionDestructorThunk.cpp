// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??1TextTypeTransition@@UAE@XZ: game/GameEngine/Source/GameClient/GUI/GameWindowTransitionsStyles.cpp
// Open-BFME5: TextTypeTransition destructor lifted to clean C++.

#include "unicode_string.h"

// Retail inlines ~UnicodeString at every scope exit and calls
// StringBase<unsigned short>::releaseBuffer (0x008881D0) directly, never
// the 0x0005EEA0 jmp body the out-of-line declaration would bind to.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

class DisplayString;

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?init@TextTypeTransition@@UAEXPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@TextTypeTransition@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?copy@Rva005A0430@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?draw@TextTypeTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00489240Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invokeMemberEighth@VirtualSlot2MemberCallThunk@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00489250Body@@QBEHXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/DisplayStringManager.h
class DisplayStringManager
{
public:
	virtual void unused00();
	virtual void unused01();
	virtual void unused02();
	virtual void unused03();
	virtual void unused04();
	virtual void unused05();
	virtual void unused06();
	virtual void unused07();
	virtual void unused08();
	virtual void unused09();
	virtual void freeDisplayString(DisplayString *string);
};

extern DisplayStringManager *TheDisplayStringManager;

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
class TextTypeTransition : public CountUpTransitionBase
{
public:
	virtual ~TextTypeTransition();

private:
	unsigned char m_gap0[8];
	void *m_win;
	unsigned char m_gap1[0x1c];
	UnicodeString m_fullText;
	UnicodeString m_partialText;
	DisplayString *m_dStr;
public:
	BFME_TABLE_SLOT( countUpTransitionBaseSlot01, CountUpTransitionBase, "?init@TextTypeTransition@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot02, CountUpTransitionBase, "?update@TextTypeTransition@@UAEXH@Z" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot03, CountUpTransitionBase, "?copy@Rva005A0430@@QAEXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot04, CountUpTransitionBase, "?draw@TextTypeTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot05, CountUpTransitionBase, "?Rva00489240Noop@@YAXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot06, CountUpTransitionBase, "?invokeMemberEighth@VirtualSlot2MemberCallThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( countUpTransitionBaseSlot07, CountUpTransitionBase, "?body@Rva00489250Body@@QBEHXZ" )
};

// ??1TextTypeTransition@@UAE@XZ
TextTypeTransition::~TextTypeTransition()
{
	m_win = 0;
	if (m_dStr)
		TheDisplayStringManager->freeDisplayString(m_dStr);
	m_dStr = 0;
}
