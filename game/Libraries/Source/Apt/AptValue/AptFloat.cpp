// cl: /DNDEBUG /MD /EHsc
// The AptFloat members that retail has out of line.
// Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "../AptValue.h"

// RVA 0x008D29B0, slot 2: back onto the free list.
void AptFloat::slotAt08()
{
	m_next = (AptFloat *)g_rva008D29A0;
	g_rva008D29A0 = (Rva008D29A0 *)this;
}

// RVA 0x008A4C70, slot 3.
int AptFloat::slotAt0C()
{
	return 0;
}

// RVA 0x008A4C80, slot 4.
AptValue *AptFloat::slotAt10(int)
{
	return 0;
}

// RVA 0x008D29A0, slot 12: back onto the free list.
void AptFloat::slotAt30()
{
	m_next = (AptFloat *)g_rva008D29A0;
	g_rva008D29A0 = (Rva008D29A0 *)this;
}
