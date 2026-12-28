// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A9B60SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008AB0E0StringProperties@@YGPAXPAVRva8CD130Value@@PAUString008AB0E0@@@Z")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeAttach@Bfme5AttachNodeA@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeAttach@Bfme5AttachNodeB@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A9890Zero@@QBEHXZ")() throw(...);

class Rva008A9B00Base;

struct BfmeRegistryKind1
{
	int m_capacity;
	int m_count;
	void **m_entries;

	__forceinline void addOrClear(Rva008A9B00Base *obj);
};

struct Rva00899560Pool;
extern Rva00899560Pool *g_rva01337810GcRoots;

struct Rva00891B80Block
{
	unsigned short m_ref;
};

class EAStringC { public: class StringDataC; };
extern EAStringC::StringDataC g_rva012D5298Empty;	// shared empty string block 0x012D5298

class Rva008A9B00Base
{
public:
	__forceinline Rva008A9B00Base(unsigned int kind)
	{
		unsigned int flags = m_flags;
		flags &= 0xf0008000 | kind;
		flags |= 0x40008000 | kind;
		m_flags = flags;
		((BfmeRegistryKind1 *)g_rva01337810GcRoots)->addOrClear(this);
	}

	virtual ~Rva008A9B00Base() {}

	__forceinline void clearRegistered()
	{
		m_flags &= ~0x40000000;
	}

private:
	unsigned int m_flags;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva008A9B00Base, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva008A9B00Base, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva008A9B00Base, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva008A9B00Base, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva008A9B00Base, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva008A9B00Base, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva008A9B00Base, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva008A9B00Base, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva008A9B00Base, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva008A9B00Base, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva008A9B00Base, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva008A9B00Base, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva008A9B00Base, "?Rva008918C0Noop@@YAXXZ" )
};

__forceinline void BfmeRegistryKind1::addOrClear(Rva008A9B00Base *obj)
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

class Rva008A9B00String
{
public:
	Rva008A9B00String()
	{
		m_block = (Rva00891B80Block *)&g_rva012D5298Empty;
		++(*(Rva00891B80Block *)&g_rva012D5298Empty).m_ref;
	}

private:
	Rva00891B80Block *m_block;
};

class Rva008A9B00 : public Rva008A9B00Base
{
public:
	Rva008A9B00();

private:
	Rva008A9B00String m_string;
	int m_extra;
public:
	BFME_TABLE_SLOT( tableSlot02, Rva008A9B00Base, "?bfmeAttach@Bfme5AttachNodeB@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva008A9B00Base, "?value@Rva008A9890Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva008A9B00Base, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot10, Rva008A9B00Base, "?Rva008AB0E0StringProperties@@YGPAXPAVRva8CD130Value@@PAUString008AB0E0@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva008A9B00Base, "?bfmeAttach@Bfme5AttachNodeA@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva008A9B00Base, "??_GRva008A9B60SizedDeleting@@UAEPAXI@Z" )
};

Rva008A9B00::Rva008A9B00() :
	Rva008A9B00Base(1),
	m_extra(0)
{
}
