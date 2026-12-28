// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Twin of Rva8CB530RegistryCtor.cpp with kind=0xB and no payload, retail 0x0089A150 (87 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A1C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeReportEAW@@YGDPAXPAVBfmeStrEAW@@PAVBfmeHostEAW@@@Z")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?destroyAndMaybeDelete@Rva89A110DeletingDestructorThunk@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A1D0Zero@@QBEHXZ")() throw(...);

class BfmeBaseKindB;

struct BfmeRegistryKindB
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline int add(BfmeBaseKindB *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseKindB
{
public:
	__forceinline BfmeBaseKindB()
	{
		unsigned int flags = m_flags;
		flags &= 0xf000800b;
		flags |= 0x4000800b;
		m_flags = flags;

		if (!((BfmeRegistryKindB *)g_rva01337810GcRoots)->add(this))
			return;
	}

	virtual ~BfmeBaseKindB();

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

protected:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKindB, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseKindB, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKindB, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKindB, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseKindB, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseKindB, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKindB, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKindB, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKindB, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseKindB, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKindB, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseKindB, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKindB, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline int BfmeRegistryKindB::add(BfmeBaseKindB *obj)
{
	int index = m_count;
	if (index >= m_capacity)
	{
		obj->clearRegistered();
		return 0;
	}

	m_entries[index] = obj;
	++m_count;
	return 1;
}

class BfmeDerivedKindB : public BfmeBaseKindB
{
public:
	BfmeDerivedKindB();
	virtual ~BfmeDerivedKindB();
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKindB, "?Rva0089A1C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseKindB, "?value@Rva0089A1D0Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseKindB, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKindB, "?bfmeReportEAW@@YGDPAXPAVBfmeStrEAW@@PAVBfmeHostEAW@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKindB, "?destroyAndMaybeDelete@Rva89A110DeletingDestructorThunk@@QAEPAXI@Z" )
};

BfmeDerivedKindB::BfmeDerivedKindB()
{
	m_flags |= 0x0fff0000;
}
