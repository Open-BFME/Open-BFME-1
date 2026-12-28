// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GScaleUpTransition@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?init@ScaleUpTransition@@UAEXPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@ScaleUpTransition@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?reverse@ButtonFlashTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?draw@ScaleUpTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00489240Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?invokeSix@VirtualSlot2IntCallThunk@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00489250Body@@QBEHXZ" )() throw( ... );

class BfmeAttackNuggetBase
{
public:
	BfmeAttackNuggetBase();
	virtual void handle() = 0;
public:
	virtual void bfmeAttackNuggetBaseSlot01() = 0;
	virtual void bfmeAttackNuggetBaseSlot02() = 0;
	virtual void bfmeAttackNuggetBaseSlot03() = 0;
	virtual void bfmeAttackNuggetBaseSlot04() = 0;
	virtual void bfmeAttackNuggetBaseSlot05() = 0;
	virtual void bfmeAttackNuggetBaseSlot06() = 0;
	virtual void bfmeAttackNuggetBaseSlot07() = 0;
	BFME_TABLE_BASE
};
// Nothing defines this name; its pin is the five-byte ILT ?j_0001b522@@YAXXZ
// (game/gen_small/thunks_012.cpp, matched gen-thunk, target 0x00889210), so bind it there.
#pragma comment(linker, "/alternatename:??0BfmeAttackNuggetBase@@QAE@XZ=?j_0001b522@@YAXXZ")

class Rva0059F210 : public BfmeAttackNuggetBase
{
	int m_04;
	char m_08;
	char m_09;
	int m_0C;
	char m_gap[0x10];
	int m_20;

public:
	Rva0059F210();
public:
	BFME_TABLE_SLOT( handle, BfmeAttackNuggetBase, "??_GScaleUpTransition@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot01, BfmeAttackNuggetBase, "?init@ScaleUpTransition@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot02, BfmeAttackNuggetBase, "?update@ScaleUpTransition@@UAEXH@Z" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot03, BfmeAttackNuggetBase, "?reverse@ButtonFlashTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot04, BfmeAttackNuggetBase, "?draw@ScaleUpTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot05, BfmeAttackNuggetBase, "?Rva00489240Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot06, BfmeAttackNuggetBase, "?invokeSix@VirtualSlot2IntCallThunk@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot07, BfmeAttackNuggetBase, "?body@Rva00489250Body@@QBEHXZ" )
};

Rva0059F210::Rva0059F210()
{
	m_04 = 6;
	m_0C = 0;
	m_20 = -1;
	m_09 = 1;
}
