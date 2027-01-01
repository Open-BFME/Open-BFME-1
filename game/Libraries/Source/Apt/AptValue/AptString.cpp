// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// The AptString members that retail has out of line.
// Evidence: targets/game/reverse/identity_evidence/aptvalue-layout.md.
#include "AptString.h"

// The 16-byte member at 0x0089E1E0: whether the string's capacity is above
// its argument. Its own name is not known; it is called through this view.
class Rva0089E1E0 { public: unsigned char cmp(int n); };

// RVA 0x008A9B00. The base constructor and the string's are inline.
AptString::AptString() : AptValue(1), m_next(0)
{
}

// RVA 0x008A9830; the deleting form at 0x008A9B60 is the compiler's.
AptString::~AptString()
{
}

// RVA 0x008A9BE0, slot 2: back onto the free list. A string that grew
// past 0x21 characters of capacity is dropped for the shared empty one.
void AptString::slotAt08()
{
	m_next = (AptString *)g_rva01338478NodeHead;
	g_rva01338478NodeHead = (Rva008C3B60Node *)this;
	if (((Rva0089E1E0 *)&m_string)->cmp(0x21))
	{
		EAStringData *old = m_string.data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_string.data = (EAStringData *)&g_rva012D5298Empty;
		++((EAStringData *)&g_rva012D5298Empty)->refCount;
	}
}

// RVA 0x008A9890, slot 3.
int AptString::slotAt0C()
{
	return 0;
}

// RVA 0x008A98A0, slot 4.
AptValue *AptString::slotAt10(int)
{
	return 0;
}

// RVA 0x008A9B90, slot 12: the same body as slot 2.
void AptString::slotAt30()
{
	m_next = (AptString *)g_rva01338478NodeHead;
	g_rva01338478NodeHead = (Rva008C3B60Node *)this;
	if (((Rva0089E1E0 *)&m_string)->cmp(0x21))
	{
		EAStringData *old = m_string.data;
		if (--old->refCount == 0)
			g_rva01337A30AllocPair->free(old);
		m_string.data = (EAStringData *)&g_rva012D5298Empty;
		++((EAStringData *)&g_rva012D5298Empty)->refCount;
	}
}
