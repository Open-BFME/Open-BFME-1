// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Twin of Rva89A150RegistryCtor.cpp with kind=3 plus a 0x8000 clear, retail 0x0089A070 (93 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A0E0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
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
extern "C" void __identifier("?value@Rva0089A0F0Zero@@QBEHXZ")() throw(...);

class BfmeBaseKind3;

struct BfmeRegistryKind3
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline int add(BfmeBaseKind3 *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseKind3
{
public:
	__forceinline BfmeBaseKind3()
	{
		unsigned int flags = m_flags;
		flags &= 0xf0008003;
		flags |= 0x40008003;
		m_flags = flags;

		if (!((BfmeRegistryKind3 *)g_rva01337810GcRoots)->add(this))
			return;
	}

	virtual ~BfmeBaseKind3();

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

protected:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind3, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseKind3, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind3, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind3, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseKind3, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseKind3, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind3, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind3, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKind3, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseKind3, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind3, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseKind3, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind3, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline int BfmeRegistryKind3::add(BfmeBaseKind3 *obj)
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

class BfmeDerivedKind3 : public BfmeBaseKind3
{
public:
	BfmeDerivedKind3();
	virtual ~BfmeDerivedKind3();
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind3, "?Rva0089A0E0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseKind3, "?value@Rva0089A0F0Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseKind3, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind3, "?destroyAndMaybeDelete@Rva89A110DeletingDestructorThunk@@QAEPAXI@Z" )
};

BfmeDerivedKind3::BfmeDerivedKind3()
{
	m_flags &= ~0x8000u;
	m_flags |= 0x0fff0000;
}
