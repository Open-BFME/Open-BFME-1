// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Twin of Rva8CB600RegistryCtor.cpp with kind=4, retail 0x008CB530 (101 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008CB5C0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008CB5A0Zero@@QBEHXZ")() throw(...);

class BfmeBaseVN4;

struct BfmeRegistryVN4
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline int add(BfmeBaseVN4 *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseVN4
{
public:
	__forceinline BfmeBaseVN4(unsigned int kind)
	{
		unsigned int flags = m_flags;
		flags &= 0xf0008000 | kind;
		flags |= 0x40008000 | kind;
		m_flags = flags;

		if (!((BfmeRegistryVN4 *)g_rva01337810GcRoots)->add(this))
			return;
	}

	virtual ~BfmeBaseVN4();

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

private:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseVN4, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseVN4, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseVN4, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseVN4, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseVN4, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseVN4, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseVN4, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseVN4, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseVN4, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseVN4, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseVN4, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseVN4, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseVN4, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline int BfmeRegistryVN4::add(BfmeBaseVN4 *obj)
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

class BfmeDerivedVN4 : public BfmeBaseVN4
{
public:
	BfmeDerivedVN4(int value);
	virtual ~BfmeDerivedVN4();

private:
	int m_value;
public:
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseVN4, "?value@Rva008CB5A0Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseVN4, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseVN4, "??_GRva008CB5C0SizedDeleting@@UAEPAXI@Z" )
};

BfmeDerivedVN4::BfmeDerivedVN4(int value) :
	BfmeBaseVN4(4),
	m_value(value)
{
}
