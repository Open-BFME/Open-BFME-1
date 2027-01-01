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

// RVA 0x008A4CD0, the factory. Its name is the placeholder its callers use;
// the statements are those of createInline in the header, which changes the
// prologue when called from here.
AptValue *__cdecl Rva008A4EA0MakeFloat(float value)
{
	AptFloat *object = (AptFloat *)g_rva008D29A0;
	if (object != 0)
	{
		g_rva008D29A0 = (Rva008D29A0 *)object->m_next;
		object->queueRelease();
		object->m_value = value;
		return object;
	}
	return new AptFloat(value);
}

// RVA 0x008A4C00 is an out-of-line copy of the constructor, which the header
// defines inline: retail had at least one caller that did not inline it.
// That caller is not known. The function below stands in for it so that the
// compiler emits the copy; inline expansion is off for its body only, and
// the constructor's own body, defined in the header, still has the base
// constructor and the registry insert inline.
inline void *__cdecl operator new(unsigned int, void *storage) { return storage; }
#pragma inline_depth(0)
// ?emitAptFloatConstructor@@YAXPAXM@Z absent-from-retail
void emitAptFloatConstructor(void *storage, float value)
{
	::new (storage) AptFloat(value);
}
#pragma inline_depth()
