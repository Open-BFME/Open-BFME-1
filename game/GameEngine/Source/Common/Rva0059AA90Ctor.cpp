// cl: /O2 /Ob0

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GButtonFlashTransition@@MAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?init@ButtonFlashTransition@@UAEXPAVGameWindow@@@Z" )() throw( ... );
extern "C" void __identifier( "?update@ButtonFlashTransition@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0059aa70@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?draw@ButtonFlashTransition@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00489240Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?skip@ButtonFlashTransition@@UAEXXZ" )() throw( ... );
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

class Rva0059AA90 : public BfmeAttackNuggetBase
{
	int m_04;
	char m_08;
	char m_09;
	int m_0C;
	char m_gap[0x10];
	int m_20;
	int m_24;

public:
	Rva0059AA90();
public:
	BFME_TABLE_SLOT( handle, BfmeAttackNuggetBase, "??_GButtonFlashTransition@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot01, BfmeAttackNuggetBase, "?init@ButtonFlashTransition@@UAEXPAVGameWindow@@@Z" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot02, BfmeAttackNuggetBase, "?update@ButtonFlashTransition@@UAEXH@Z" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot03, BfmeAttackNuggetBase, "?m@Gen_0059aa70@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot04, BfmeAttackNuggetBase, "?draw@ButtonFlashTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot05, BfmeAttackNuggetBase, "?Rva00489240Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot06, BfmeAttackNuggetBase, "?skip@ButtonFlashTransition@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeAttackNuggetBaseSlot07, BfmeAttackNuggetBase, "?body@Rva00489250Body@@QBEHXZ" )
};

Rva0059AA90::Rva0059AA90()
{
	m_24 = 0;
	m_0C = 0;
	m_04 = 0x11;
	m_20 = -1;
	m_09 = 1;
}
