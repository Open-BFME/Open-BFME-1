// Open-BFME5 conversions.

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?rva0044f410@Rva0044F4D0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva0090c570@Rva0090C570Outer@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo937B@BfmeThing937B@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva0044F360Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva0090C5F0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva0090C600Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo911E@BfmeThing911E@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )() throw( ... );
#include "../../Include/Common/bfme_deleting_body.h"
BFME_DELETING_BODY( Rva0044F3D0Deleting, "??1Rva0090D090@@UAE@XZ" )
extern "C" void __identifier( "?destroy@?$Rva0044F3D0Deleting@$0A@@@QAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?ready@Rva009EB940Receiver@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0044F320VirtualChain@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0044f300@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?bytes@Rva0090C5C0TextureBytes@@QBEIXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva0090C610@@QAEXI@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva0044F310False@@QAE_NXZ" )() throw( ... );

struct BfmeHeadJA
{
	char m_bfmePad[0x108];
	int m_bfmeVal;
};

struct BfmeSlotJA;

class BfmeHookJA
{
public:
	BfmeSlotJA *bfmeCallJA();
};

struct BfmeSlotJA
{
	int m_bfmePad;
	BfmeHookJA *m_bfmeHook;
};

class BfmeThingJA
{
public:
	int bfmeGoJA();
	int m_bfmePad;
	BfmeSlotJA *m_bfmeSlot;
	char m_bfmePad2[0xf4];
	BfmeHeadJA *m_bfmeHead;
};

int BfmeThingJA::bfmeGoJA()
{
	BfmeHeadJA *h = m_bfmeHead;
	if (h)
		return h->m_bfmeVal;
	BfmeSlotJA *s = m_bfmeSlot;
	if (!s)
		return 0x60;
	BfmeSlotJA *r = s;
	if (s->m_bfmeHook)
		r = s->m_bfmeHook->bfmeCallJA();
	return (int)r + 0x60;
}

extern "C" void __identifier("?isLocallyControlled@Object@@QBE_NXZ")() throw(...);
class BfmeTargetJB
{
public:
	__forceinline bool bfmeTailJB()
	{
		union { void (*symbol)(); bool (BfmeTargetJB::*member)(); } call;
		call.symbol = &__identifier("?isLocallyControlled@Object@@QBE_NXZ");
		return (this->*call.member)();
	}
};

struct BfmeItemJB
{
	char m_bfmePad[0xfc];
	BfmeTargetJB *m_bfmeTarget;
};

struct BfmeListJB
{
	BfmeListJB *m_bfmeHead;
	char m_bfmePad[4];
	BfmeItemJB *m_bfmeItem;
};

struct BfmeHolderJB
{
	BfmeListJB *m_bfmeList;
};

class BfmeGlobJB
{
public:
	virtual void bfmeSlotJB00();
	virtual void bfmeSlotJB01();
	virtual void bfmeSlotJB02();
	virtual void bfmeSlotJB03();
	virtual void bfmeSlotJB04();
	virtual void bfmeSlotJB05();
	virtual void bfmeSlotJB06();
	virtual void bfmeSlotJB07();
	virtual void bfmeSlotJB08();
	virtual void bfmeSlotJB09();
	virtual void bfmeSlotJB10();
	virtual void bfmeSlotJB11();
	virtual void bfmeSlotJB12();
	virtual void bfmeSlotJB13();
	virtual void bfmeSlotJB14();
	virtual void bfmeSlotJB15();
	virtual void bfmeSlotJB16();
	virtual void bfmeSlotJB17();
	virtual void bfmeSlotJB18();
	virtual void bfmeSlotJB19();
	virtual void bfmeSlotJB20();
	virtual void bfmeSlotJB21();
	virtual void bfmeSlotJB22();
	virtual void bfmeSlotJB23();
	virtual void bfmeSlotJB24();
	virtual void bfmeSlotJB25();
	virtual void bfmeSlotJB26();
	virtual void bfmeSlotJB27();
	virtual void bfmeSlotJB28();
	virtual void bfmeSlotJB29();
	virtual void bfmeSlotJB30();
	virtual void bfmeSlotJB31();
	virtual void bfmeSlotJB32();
	virtual void bfmeSlotJB33();
	virtual void bfmeSlotJB34();
	virtual void bfmeSlotJB35();
	virtual void bfmeSlotJB36();
	virtual void bfmeSlotJB37();
	virtual void bfmeSlotJB38();
	virtual void bfmeSlotJB39();
	virtual void bfmeSlotJB40();
	virtual void bfmeSlotJB41();
	virtual void bfmeSlotJB42();
	virtual void bfmeSlotJB43();
	virtual void bfmeSlotJB44();
	virtual void bfmeSlotJB45();
	virtual void bfmeSlotJB46();
	virtual void bfmeSlotJB47();
	virtual void bfmeSlotJB48();
	virtual void bfmeSlotJB49();
	virtual void bfmeSlotJB50();
	virtual void bfmeSlotJB51();
	virtual void bfmeSlotJB52();
	virtual void bfmeSlotJB53();
	virtual void bfmeSlotJB54();
	virtual void bfmeSlotJB55();
	virtual void bfmeSlotJB56();
	virtual void bfmeSlotJB57();
	virtual void bfmeSlotJB58();
	virtual void bfmeSlotJB59();
	virtual void bfmeSlotJB60();
	virtual void bfmeSlotJB61();
	virtual void bfmeSlotJB62();
	virtual BfmeHolderJB *bfmeGetJB();
};

// The global at retail 0x012F148C is InGameUI *TheInGameUI, defined once in
// game/GameEngine/Source/GameClient/InGameUI.cpp.  Only the linked name may be
// referenced here; BfmeGlobJB above stays as this TU's local view of the
// pointee, so the use casts.
#include "../../Include/Common/ScalarTypes.h"

class InGameUI
{
public:
	Bool areSelectedObjectsControllable() const;
};

extern InGameUI *TheInGameUI;

Bool InGameUI::areSelectedObjectsControllable() const
{
	BfmeListJB *l = ((BfmeGlobJB *)TheInGameUI)->bfmeGetJB()->m_bfmeList;
	if (l->m_bfmeHead != l)
		return l->m_bfmeHead->m_bfmeItem->m_bfmeTarget->bfmeTailJB();
	return false;
}

class BfmeBaseJC
{
public:
	BfmeBaseJC(void *a);
	virtual ~BfmeBaseJC();
	char m_bfmePad[0x2c];
	int m_bfme30;
	char m_bfmePad2[4];
	int m_bfme38;
public:
	BFME_TABLE_BASE
	virtual void bfmeBaseJCSlot01() = 0;
	virtual void bfmeBaseJCSlot02() = 0;
	virtual void bfmeBaseJCSlot03() = 0;
	virtual void bfmeBaseJCSlot04() = 0;
	virtual void bfmeBaseJCSlot05() = 0;
	virtual void bfmeBaseJCSlot06() = 0;
	virtual void bfmeBaseJCSlot07() = 0;
	virtual void bfmeBaseJCSlot08() = 0;
	virtual void bfmeBaseJCSlot09() = 0;
	virtual void bfmeBaseJCSlot10() = 0;
	virtual void bfmeBaseJCSlot11() = 0;
	virtual void bfmeBaseJCSlot12() = 0;
	virtual void bfmeBaseJCSlot13() = 0;
	virtual void bfmeBaseJCSlot14() = 0;
	virtual void bfmeBaseJCSlot15() = 0;
	virtual void bfmeBaseJCSlot16() = 0;
};

class BfmeThingJC : public BfmeBaseJC
{
public:
	BfmeThingJC(void *a);
	virtual ~BfmeThingJC();
public:
	BFME_TABLE_SLOT( bfmeBaseJCSlot01, BfmeBaseJC, "?rva0044f410@Rva0044F4D0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot02, BfmeBaseJC, "?rva0090c570@Rva0090C570Outer@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot03, BfmeBaseJC, "?bfmeGo937B@BfmeThing937B@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot04, BfmeBaseJC, "?body@Rva0044F360Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot05, BfmeBaseJC, "?Rva0090C5F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot06, BfmeBaseJC, "?Rva0090C600Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot07, BfmeBaseJC, "?bfmeGo911E@BfmeThing911E@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot08, BfmeBaseJC, "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot09, BfmeBaseJC, "?destroy@?$Rva0044F3D0Deleting@$0A@@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot10, BfmeBaseJC, "?ready@Rva009EB940Receiver@@QAE_NXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot11, BfmeBaseJC, "?invoke@Rva0044F320VirtualChain@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot12, BfmeBaseJC, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot13, BfmeBaseJC, "?m@Gen_0044f300@@QAEIXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot14, BfmeBaseJC, "?bytes@Rva0090C5C0TextureBytes@@QBEIXZ" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot15, BfmeBaseJC, "?invoke@Rva0090C610@@QAEXI@Z" )
	BFME_TABLE_SLOT( bfmeBaseJCSlot16, BfmeBaseJC, "?value@Rva0044F310False@@QAE_NXZ" )
};

BfmeThingJC::BfmeThingJC(void *a) : BfmeBaseJC(a)
{
	m_bfme30 = 1;
	m_bfme38 = 1;
}

