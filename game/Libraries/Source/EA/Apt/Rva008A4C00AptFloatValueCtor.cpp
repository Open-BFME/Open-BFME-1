// ??0Rva008A4C00Value@@QAE@M@Z
#include "../../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A4C90SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D29A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D29B0Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A4C70Zero@@QBEHXZ")() throw(...);

// cl: /DNDEBUG /MD /EHsc
// Open-BFME7: Apt script value constructor (101 B): the base constructor
// (0x00899560, defined in-class so it inlines with a constant type) sets the
// type bits and hands the value to the GC-root pool, whose addPooled clears
// the pooled bit when full; then the derived class stores its payload.
struct Rva00899560Value;
struct Rva00899560Pool {
	int m_capacity; int m_count; Rva00899560Value** m_items;
	void addPooled(Rva00899560Value* v);
};
// Retail RVA 0x008A4C1C reads VA 0x01337810, the verified pointer
// owned by Apt.cpp; use its canonical symbol in this inlined constructor.
extern Rva00899560Pool* g_rva01337810GcRoots;
struct Rva00899560Value {
	virtual ~Rva00899560Value();
	unsigned int m_flags;
	Rva00899560Value(int type)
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
inline void Rva00899560Pool::addPooled(Rva00899560Value* v)
{
	int& count = m_count;
	if (count >= m_capacity) {
		v->m_flags &= 0xBFFFFFFF;
		return;
	}
	m_items[count] = v;
	count++;
}
struct Rva008A4C00Value : Rva00899560Value {
	float m_value;
	Rva008A4C00Value(float value);
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D29B0Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A4C70Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D29A0@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A4C90SizedDeleting@@UAEPAXI@Z" )
};
Rva008A4C00Value::Rva008A4C00Value(float value)
	: Rva00899560Value(6), m_value(value)
{
}
