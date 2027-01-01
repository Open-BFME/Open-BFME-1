// cl: /DNDEBUG /MD /EHsc
// The AptValue members that retail has out of line.
// Layout and slot evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "AptValue.h"

// RVA 0x008991B0, slot 0. The count is masked by hand, not declared as a
// bitfield: a bitfield store comes out as xor-and-xor instead of
// and-shift-or.
void AptValue::AddRef()
{
	unsigned int bits = m_flags;

	unsigned int count = ((bits >> 16) & 0xFFF) + 1;

	if (count > 0xFFF)
		count = 0xFFF;

	m_flags = (bits & 0xF000FFFF) | (count << 16);
}

// RVA 0x008991E0, slot 1. The twelve-bit reference count saturates on
// underflow; a transition to zero queues the value once in the release
// registry, or dispatches slot 2 when the registry is full.
// See targets/game/reverse/identity_evidence/008991e0-inline-root-pool.md.
void AptValue::Release()
{
	unsigned int bits;
	unsigned int index = m_flagsHigh;
	index &= 0xFFF;
	index--;

	unsigned int slot = index;
	if (index > 0xFFF)
		slot = 0xFFF;

	bits = m_flags;
	bits = (bits & 0xF000FFFF) | (slot << 16);
	m_flags = bits;

	if (index != 0)
		return;

	if ((unsigned char)(bits >> 30) & 1)
		return;

	bits |= 0x40000000;
	m_flags = bits;

	if (g_rva01337810GcRoots->m_count < g_rva01337810GcRoots->m_capacity)
		((AptReleaseRegistry *)g_rva01337810GcRoots)->queueIndexed(this);
	else
		slotAt08();
}

// RVA 0x00891810, slot 2.
void AptValue::slotAt08()
{
	slotAt38();
	slotAt3C();
	delete this;
}

// RVA 0x00891830, slot 5.
bool AptValue::slotAt14()
{
	return false;
}

// RVA 0x00891840, slot 6.
int AptValue::slotAt18()
{
	return 0;
}

// RVA 0x00891850, slot 7.
int AptValue::slotAt1C()
{
	return 0;
}

// RVA 0x00891860, slot 8.
void AptValue::slotAt20(int)
{
}

// RVA 0x00891870, slot 9.
bool AptValue::slotAt24()
{
	return false;
}

// RVA 0x00891880, slot 10.
int AptValue::slotAt28(int, int)
{
	return 0;
}

// RVA 0x00891890, slot 11.
bool AptValue::slotAt2C(int, int, int)
{
	return false;
}

// RVA 0x008918A0, slot 12.
void AptValue::slotAt30()
{
	delete this;
}

// RVA 0x008918B0, slot 14.
void AptValue::slotAt38()
{
}

// RVA 0x008918C0, slot 15.
void AptValue::slotAt3C()
{
}
