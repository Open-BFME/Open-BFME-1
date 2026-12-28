// ??0Rva89ACB0Holder@@QAE@PAVBfmeHeld99CB0@@@Z
// cl: /DNDEBUG /MD /EHsc

// 0x0089CC70, this destructor, is the jump that the row j_0089cc70 owns.
#pragma comment(linker, "/alternatename:??1Rva0089C860State@@QAE@XZ=??1Q3EhMember0089C900@@QAE@XZ")
// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
extern "C" void __identifier("?m@Gen_00122d40@@QAEXXZ")() throw(...);
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeRelease99DD0@Rva00899DD0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00891810Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?next@Rva00899D70@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo929D@BfmeThing929D@@QAEHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00899d60@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva00899D40@Rva89ACB0Holder@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?value@Rva00891850Zero@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva00891860Body@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00899D50True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?Init@CComModule@@QAEJPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )() throw( ... );
extern "C" void __identifier( "?apply@Rva008918A0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?Rva008918B0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo1035B@BfmeB1035@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeBump@Gen_008991B0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?release@Rva00899560Value@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva00899480True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?field@Rva00899490FieldAddress@@QAEPAHXZ" )() throw( ... );
extern "C" void __identifier( "?getBit8@Rva008993E0Owner@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?setBit8@Rva008993E0Owner@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?value@Rva008994A0True@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )() throw( ... );
extern "C" void __identifier( "??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z" )() throw( ... );
extern "C" void __identifier( "?process@Rva00899460Object@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?notify@Q4Base00D35D68@@QAEXHH@Z" )() throw( ... );
extern "C" void __identifier( "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )() throw( ... );
extern "C" void __identifier( "?contains@Rva008994D0@@QAE_NPAI@Z" )() throw( ... );

class Rva0089C860State
{
public:
	Rva0089C860State(int value);
	~Rva0089C860State();

private:
	int m_value;
	int m_first;
	int m_second;
	int m_third;
};

class BfmeHeld99CB0
{
public:
	virtual void addref();
};

class __declspec(novtable) BfmeBase99CB0
{
public:
	__forceinline BfmeBase99CB0()
	{
		unsigned int flags = m_flags;
		flags &= 0xb000801c;
		flags |= 0x0000801c;
		m_flags = flags;
	}

	__forceinline virtual ~BfmeBase99CB0() { union { void (*raw)(); void (BfmeBase99CB0::*call)(); } u; u.raw = __identifier("?m@Gen_00122d40@@QAEXXZ"); (this->*u.call)(); }

protected:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	virtual void bfmeBase99CB0Slot01() = 0;
	virtual void bfmeBase99CB0Slot02() = 0;
	virtual void bfmeBase99CB0Slot03() = 0;
	virtual void bfmeBase99CB0Slot04() = 0;
	virtual void bfmeBase99CB0Slot05() = 0;
	virtual void bfmeBase99CB0Slot06() = 0;
	virtual void bfmeBase99CB0Slot07() = 0;
	virtual void bfmeBase99CB0Slot08() = 0;
	virtual void bfmeBase99CB0Slot09() = 0;
	virtual void bfmeBase99CB0Slot10() = 0;
	virtual void bfmeBase99CB0Slot11() = 0;
	virtual void bfmeBase99CB0Slot12() = 0;
	virtual void bfmeBase99CB0Slot13() = 0;
	virtual void bfmeBase99CB0Slot14() = 0;
	virtual void bfmeBase99CB0Slot15() = 0;
	virtual void bfmeBase99CB0Slot16() = 0;
	virtual void bfmeBase99CB0Slot17() = 0;
	virtual void bfmeBase99CB0Slot18() = 0;
	virtual void bfmeBase99CB0Slot19() = 0;
	virtual void bfmeBase99CB0Slot20() = 0;
	virtual void bfmeBase99CB0Slot21() = 0;
	virtual void bfmeBase99CB0Slot22() = 0;
	virtual void bfmeBase99CB0Slot23() = 0;
	virtual void bfmeBase99CB0Slot24() = 0;
	virtual void bfmeBase99CB0Slot25() = 0;
	virtual void bfmeBase99CB0Slot26() = 0;
	virtual void bfmeBase99CB0Slot27() = 0;
	virtual void bfmeBase99CB0Slot28() = 0;
	virtual void bfmeBase99CB0Slot29() = 0;
	virtual void bfmeBase99CB0Slot30() = 0;
	virtual void bfmeBase99CB0Slot31() = 0;
	virtual void bfmeBase99CB0Slot32() = 0;
	virtual void bfmeBase99CB0Slot33() = 0;
	virtual void bfmeBase99CB0Slot34() = 0;
};

class Rva89ACB0Holder : public BfmeBase99CB0
{
public:
	Rva89ACB0Holder(BfmeHeld99CB0 *held);
	virtual ~Rva89ACB0Holder();

private:
	Rva0089C860State m_state;
	BfmeHeld99CB0 *m_held;
public:
	BFME_TABLE_SLOT( bfmeBase99CB0Slot01, BfmeBase99CB0, "?bfmeRelease99DD0@Rva00899DD0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot02, BfmeBase99CB0, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot03, BfmeBase99CB0, "?next@Rva00899D70@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot04, BfmeBase99CB0, "?bfmeGo929D@BfmeThing929D@@QAEHH@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot05, BfmeBase99CB0, "?m@Gen_00899d60@@QAE_NXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot06, BfmeBase99CB0, "?rva00899D40@Rva89ACB0Holder@@QAEPAXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot07, BfmeBase99CB0, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot08, BfmeBase99CB0, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot09, BfmeBase99CB0, "?value@Rva00899D50True@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot10, BfmeBase99CB0, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot11, BfmeBase99CB0, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot12, BfmeBase99CB0, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot13, BfmeBase99CB0, "??_GRva00899E80HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot14, BfmeBase99CB0, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot15, BfmeBase99CB0, "?bfmeGo1035B@BfmeB1035@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot16, BfmeBase99CB0, "?bfmeBump@Gen_008991B0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot17, BfmeBase99CB0, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot18, BfmeBase99CB0, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot19, BfmeBase99CB0, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot20, BfmeBase99CB0, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot21, BfmeBase99CB0, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot22, BfmeBase99CB0, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot23, BfmeBase99CB0, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot24, BfmeBase99CB0, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot25, BfmeBase99CB0, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot26, BfmeBase99CB0, "?bfmeFallback1015@BfmeM1015@@QAEHHPAPBD@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot27, BfmeBase99CB0, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot28, BfmeBase99CB0, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot29, BfmeBase99CB0, "??_GRva00899FE0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot30, BfmeBase99CB0, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot31, BfmeBase99CB0, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot32, BfmeBase99CB0, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot33, BfmeBase99CB0, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( bfmeBase99CB0Slot34, BfmeBase99CB0, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

Rva89ACB0Holder::Rva89ACB0Holder(BfmeHeld99CB0 *held) :
	m_state(8)
{
	m_held = held;
	if (held)
		held->addref();
}
