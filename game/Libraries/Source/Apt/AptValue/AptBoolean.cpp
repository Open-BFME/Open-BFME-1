// cl: /DNDEBUG /MD /EHsc
// The AptBoolean members that retail has out of line.
// Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "../AptValue.h"

// RVA 0x008D2A90, slot 2: back onto the free list.
void AptBoolean::slotAt08()
{
	m_next = (AptBoolean *)g_rva008D2A80;
	g_rva008D2A80 = (Rva008D2A80 *)this;
}

// RVA 0x00899650, slot 3.
int AptBoolean::slotAt0C()
{
	return 0;
}

// RVA 0x00899660, slot 4.
AptValue *AptBoolean::slotAt10(int)
{
	return 0;
}

// RVA 0x008D2A80, slot 12: back onto the free list.
void AptBoolean::slotAt30()
{
	m_next = (AptBoolean *)g_rva008D2A80;
	g_rva008D2A80 = (Rva008D2A80 *)this;
}
