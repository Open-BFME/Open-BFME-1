// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Twin of Rva89A2C0RegistryStateCtor.cpp with kind=0x1F, retail 0x0089A540 (150 bytes).

#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva0089A660HeaderedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0089A5F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?field@Rva0089A610FieldAddress@@QAEPAHXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A600@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A640@@QAEXXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0089A650@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?rva008A7270@@YGPAXPAXPAPAX@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A620True@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva0089A630True@@QBE_NXZ")() throw(...);

class BfmeBaseKind1F;

struct BfmeRegistryKind1F
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(BfmeBaseKind1F *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

class BfmeBaseKind1F
{
public:
	__forceinline BfmeBaseKind1F()
	{
		unsigned int flags = m_flags;
		flags &= 0xf000801f;
		flags |= 0x4000801f;
		m_flags = flags;
		((BfmeRegistryKind1F *)g_rva01337810GcRoots)->addOrClear(this);
	}

	virtual ~BfmeBaseKind1F() {}

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

protected:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind1F, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeBaseKind1F, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind1F, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind1F, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, BfmeBaseKind1F, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, BfmeBaseKind1F, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind1F, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind1F, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, BfmeBaseKind1F, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, BfmeBaseKind1F, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind1F, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, BfmeBaseKind1F, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind1F, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline void BfmeRegistryKind1F::addOrClear(BfmeBaseKind1F *obj)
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

class Rva89A540Derived : public BfmeBaseKind1F
{
public:
	Rva89A540Derived();

private:
	Rva0089C860State m_state;
public:
	BFME_TABLE_SLOT( tableSlot01, BfmeBaseKind1F, "?Rva0089A5F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeBaseKind1F, "?invoke@Rva0089A640@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, BfmeBaseKind1F, "?invoke@Rva0089A650@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, BfmeBaseKind1F, "?value@Rva0089A630True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, BfmeBaseKind1F, "?field@Rva0089A610FieldAddress@@QAEPAHXZ" )
	BFME_TABLE_SLOT( tableSlot09, BfmeBaseKind1F, "?value@Rva0089A620True@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, BfmeBaseKind1F, "?rva008A7270@@YGPAXPAXPAPAX@Z" )
	BFME_TABLE_SLOT( tableSlot13, BfmeBaseKind1F, "??_GRva0089A660HeaderedDeleting@@UAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot15, BfmeBaseKind1F, "?invoke@Rva0089A600@@QAEXXZ" )
};

Rva89A540Derived::Rva89A540Derived() :
	m_state(8)
{
	m_flags &= ~0x3f80u;
	m_flags |= 0x0fff0040;
}
