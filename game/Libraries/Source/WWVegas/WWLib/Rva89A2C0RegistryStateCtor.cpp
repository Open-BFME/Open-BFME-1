// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Twin of Rva8CBC80RegistryStateCtor.cpp with kind=0x17 and state(8), retail 0x0089A2C0 (150 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva0089A3E0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva0089A4B0HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?CachedCallbackLookup008A6440@@YGPAVRva008A4630Item@@PAXPBUString008A6440@@@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A370Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A490Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A4A0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z")() throw(...);
extern "C" void __identifier("?bfmeTotal899410@BfmeThing899410@@QBEHXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?contains@Rva008994D0@@QAE_NPAI@Z")() throw(...);
extern "C" void __identifier("?copyLowByte@Rva008994B0@@QAEIPAI@Z")() throw(...);
extern "C" void __identifier("?field@Rva00899490FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?field@Rva0089A390FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?getBit8@Rva008993E0Owner@@QAEHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A380@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A3C0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A3D0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?notify@Q4Base00D35D68@@QAEXHH@Z")() throw(...);
extern "C" void __identifier("?process@Rva00899460Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?rva008A7B00@@YGPAURva00899560Value@@PAURva008A7B00Owner@@PBURva008A7B00String@@@Z")() throw(...);
extern "C" void __identifier("?setBit8@Rva008993E0Owner@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00899480True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008994A0True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A3A0True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A3B0True@@QBE_NXZ")() throw(...);

class BfmeBaseKind17;

struct BfmeRegistryKind17
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(BfmeBaseKind17 *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseKind17
{
public:
	__forceinline BfmeBaseKind17()
	{
		unsigned int flags = m_flags;
		flags &= 0xf0008017;
		flags |= 0x40008017;
		m_flags = flags;
		((BfmeRegistryKind17 *)g_rva01337810GcRoots)->addOrClear(this);
	}

	virtual ~BfmeBaseKind17() {}

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

protected:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind17, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseKind17, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind17, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind17, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseKind17, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseKind17, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind17, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind17, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKind17, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseKind17, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind17, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseKind17, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind17, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline void BfmeRegistryKind17::addOrClear(BfmeBaseKind17 *obj)
{
	int index = m_count;
	if (index >= m_capacity)
	{
		obj->clearRegistered();
		return;
	}

	m_entries[index] = obj;
	++m_count;
}

// 0x0089CC70, this destructor, is the jump that the row j_0089cc70 owns.
#pragma comment(linker, "/alternatename:??1Rva0089C860State@@QAE@XZ=??1Q3EhMember0089C900@@QAE@XZ")
// 0x0089C860 is the one body of this constructor; its row names it initialize().
#pragma comment(linker, "/alternatename:??0Rva0089C860State@@QAE@H@Z=?initialize@Rva0089C860State@@QAEPAV1@H@Z")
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

class Rva89A2C0Derived : public BfmeBaseKind17
{
public:
	Rva89A2C0Derived();

private:
	Rva0089C860State m_state;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind17, "?Rva0089A370Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseKind17, "?invoke@Rva0089A3C0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseKind17, "?invoke@Rva0089A3D0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind17, "?value@Rva0089A3B0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind17, "?field@Rva0089A390FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind17, "?value@Rva0089A3A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind17, "?CachedCallbackLookup008A6440@@YGPAVRva008A4630Item@@PAXPBUString008A6440@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind17, "??_GRva0089A3E0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind17, "?invoke@Rva0089A380@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot16, BfmeBaseKind17, "?Rva0089A490Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot17, BfmeBaseKind17, "?Rva0089A4A0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot18, BfmeBaseKind17, "?invoke@Rva00891810Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot19, BfmeBaseKind17, "?bfmeTotal899410@BfmeThing899410@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot20, BfmeBaseKind17, "?bfmeSub1224@BfmeA1224@@QAEPAVBfmeE1224@@H@Z" )
	BFME_TABLE_SLOT( tableSlot21, BfmeBaseKind17, "?value@Rva00899480True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot22, BfmeBaseKind17, "?field@Rva00899490FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot23, BfmeBaseKind17, "?getBit8@Rva008993E0Owner@@QAEHXZ" )
	BFME_TABLE_SLOT( tableSlot24, BfmeBaseKind17, "?setBit8@Rva008993E0Owner@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot25, BfmeBaseKind17, "?value@Rva008994A0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot26, BfmeBaseKind17, "?rva008A7B00@@YGPAURva00899560Value@@PAURva008A7B00Owner@@PBURva008A7B00String@@@Z" )
	BFME_TABLE_SLOT( tableSlot27, BfmeBaseKind17, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot28, BfmeBaseKind17, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot29, BfmeBaseKind17, "??_GRva0089A4B0HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot30, BfmeBaseKind17, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot31, BfmeBaseKind17, "?process@Rva00899460Object@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot32, BfmeBaseKind17, "?notify@Q4Base00D35D68@@QAEXHH@Z" )
	BFME_TABLE_SLOT( tableSlot33, BfmeBaseKind17, "?copyLowByte@Rva008994B0@@QAEIPAI@Z" )
	BFME_TABLE_SLOT( tableSlot34, BfmeBaseKind17, "?contains@Rva008994D0@@QAE_NPAI@Z" )
};

Rva89A2C0Derived::Rva89A2C0Derived() :
	m_state(8)
{
	m_flags &= ~0x3f80u;
	m_flags |= 0x0fff0040;
}
