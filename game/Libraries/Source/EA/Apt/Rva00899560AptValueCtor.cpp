// ??0Rva00899560Value@@QAE@H@Z
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);

// Open-BFME7: Apt script value base constructor (118 B): stores the type in
// the low six bits, clears the transient bits, sets bit 15, and for types
// other than 10 and 28 marks the value pooled (bit 30) and hands it to the
// GC-root pool, whose addPooled clears the pooled bit when it is full.
// The failure path living inside the pool method is what places the
// success block after the failure block.
struct Rva00899560Value { virtual __declspec( noinline ) ~Rva00899560Value() {} unsigned int m_flags; Rva00899560Value(int type); Rva00899560Value(int type, int unused);
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, Rva00899560Value, "?release@Rva00899560Value@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?invoke@Rva00891810Object@@QAEXXZ" )
	virtual void tableSlot03() = 0;
	virtual void tableSlot04() = 0;
	BFME_TABLE_SLOT( tableSlot05, Rva00899560Value, "?value@Rva00891830False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot06, Rva00899560Value, "?value@Rva00891840Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot07, Rva00899560Value, "?value@Rva00891850Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot08, Rva00899560Value, "?body@Rva00891860Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( tableSlot09, Rva00899560Value, "?value@Rva00891870False@@QBE_NXZ" )
	BFME_TABLE_SLOT( tableSlot10, Rva00899560Value, "?Init@CComModule@@QAEJPAX0@Z" )
	BFME_TABLE_SLOT( tableSlot11, Rva00899560Value, "?returnFalse@Rva00891890Object@@QAE_NHHH@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008918A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GMemoryPoolObject@@MAEPAXI@Z" )
	BFME_TABLE_SLOT( tableSlot14, Rva00899560Value, "?Rva008918B0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot15, Rva00899560Value, "?Rva008918C0Noop@@YAXXZ" )
};
struct Rva00899560Pool {
	int m_capacity; int m_count; Rva00899560Value** m_items;
	bool add(Rva00899560Value* v) { if (m_count < m_capacity) { m_items[m_count] = v; m_count++; return true; } return false; }
	void addPooled(Rva00899560Value* v) { int& count = m_count; if (count >= m_capacity) { v->m_flags &= 0xBFFFFFFF; return; } m_items[count] = v; count++; }
};
// Retail RVA 0x00899598 reads VA 0x01337810, the verified pointer
// owned by Apt.cpp; keep its existing canonical declaration.
extern Rva00899560Pool* g_rva01337810GcRoots;
Rva00899560Value::Rva00899560Value(int type)
{
	unsigned int flags = (((m_flags & ~0x3f) | type) & 0xF000803F) | 0x8000;
	m_flags = flags;
	if (type != 0x1c && type != 0xa) {
		m_flags = flags | 0x40000000;
		g_rva01337810GcRoots->addPooled(this);
	} else {
		m_flags = flags & 0xBFFFFFFF;
	}
}

// ??0Rva00899560Value@@QAE@HH@Z
// 0x008928D0 (38 B, unreferenced): the two-argument form, ret 8 with the second
// argument never read. Same type packing, but the mask also clears the pooled
// bit (0xB000803F) and nothing is handed to the GC-root pool.
Rva00899560Value::Rva00899560Value(int type, int unused)
{
	m_flags = (((m_flags & ~0x3f) | type) & 0xB000803F) | 0x8000;
}
