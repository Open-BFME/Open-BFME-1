// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
//
// Same registry insert as Rva8CB600RegistryCtor.cpp but kind=0x14, this in esi
// under an SEH frame, shared if/else tail, then the 16-byte subobject at +8 is
// constructed with Rva0089C860State(4) (landed as initialize at 0x0089C860).
// Final vptr 0x011372C0. Overflow clears bit 0x40000000; jl to the insert.

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008CBD70HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?field@Rva008CBD30FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva008CBD10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva008CBD50@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva008CBD60@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008CBD20True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008CBD40True@@QBE_NXZ")() throw(...);

class BfmeBaseKind14;

struct BfmeRegistryKind14
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(BfmeBaseKind14 *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseKind14
{
public:
	__forceinline BfmeBaseKind14()
	{
		unsigned int flags = m_flags;
		flags &= 0xf0008014;
		flags |= 0x40008014;
		m_flags = flags;
		((BfmeRegistryKind14 *)g_rva01337810GcRoots)->addOrClear(this);
	}

	virtual ~BfmeBaseKind14() {}

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

private:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind14, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseKind14, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind14, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind14, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseKind14, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseKind14, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind14, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind14, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKind14, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseKind14, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind14, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseKind14, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind14, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline void BfmeRegistryKind14::addOrClear(BfmeBaseKind14 *obj)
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

class Rva8CBC80Derived : public BfmeBaseKind14
{
public:
	Rva8CBC80Derived();

private:
	Rva0089C860State m_state;
public:
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseKind14, "?invoke@Rva008CBD50@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseKind14, "?invoke@Rva008CBD60@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind14, "?value@Rva008CBD20True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind14, "?field@Rva008CBD30FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind14, "?value@Rva008CBD40True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind14, "??_GRva008CBD70HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind14, "?invoke@Rva008CBD10@@QAEXXZ" )
};

Rva8CBC80Derived::Rva8CBC80Derived() :
	m_state(4)
{
}
