// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Twin of Rva89A2C0RegistryStateCtor.cpp with kind=0x19, retail 0x0089A6E0 (150 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva0089A800HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A790Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1024D@BfmeD1024@@QAEDHHH@Z")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?field@Rva0089A7B0FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A7A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A7E0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A7F0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?rva008D2AA0@Rva89A6E0Derived@@QAEHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A7C0True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A7D0True@@QBE_NXZ")() throw(...);

class BfmeBaseKind19;

struct BfmeRegistryKind19
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(BfmeBaseKind19 *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseKind19
{
public:
	__forceinline BfmeBaseKind19()
	{
		unsigned int flags = m_flags;
		flags &= 0xf0008019;
		flags |= 0x40008019;
		m_flags = flags;
		((BfmeRegistryKind19 *)g_rva01337810GcRoots)->addOrClear(this);
	}

	virtual ~BfmeBaseKind19() {}

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

protected:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind19, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseKind19, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind19, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind19, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseKind19, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseKind19, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind19, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind19, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKind19, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseKind19, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind19, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseKind19, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind19, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline void BfmeRegistryKind19::addOrClear(BfmeBaseKind19 *obj)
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

class Rva89A6E0Derived : public BfmeBaseKind19
{
public:
	Rva89A6E0Derived();

private:
	Rva0089C860State m_state;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind19, "?Rva0089A790Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseKind19, "?invoke@Rva0089A7E0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseKind19, "?invoke@Rva0089A7F0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind19, "?value@Rva0089A7D0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind19, "?field@Rva0089A7B0FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind19, "?value@Rva0089A7C0True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind19, "?rva008D2AA0@Rva89A6E0Derived@@QAEHHH@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKind19, "?bfmeGo1024D@BfmeD1024@@QAEDHHH@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind19, "??_GRva0089A800HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind19, "?invoke@Rva0089A7A0@@QAEXXZ" )
};

Rva89A6E0Derived::Rva89A6E0Derived() :
	m_state(8)
{
	m_flags &= ~0x3f80u;
	m_flags |= 0x0fff0040;
}
