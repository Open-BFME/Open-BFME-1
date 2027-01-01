// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// EA Apt integer factory, retail 0x008A11E0. Its callers are the named
// integer-producing Apt handlers. A released integer comes back from the free
// list at VA 0x013387D0; otherwise the value is built in twelve new bytes.
#include "../AptValue.h"

// The same statements as createInline in the header; calling it from here
// changes the prologue.
AptInteger *AptInteger::Create(int value)
{
	AptInteger *object = (AptInteger *)Rva008D29C0Head;
	if (object != 0)
	{
		Rva008D29C0Head = (Rva008D29C0Node *)object->m_next;
		object->queueRelease();
		object->m_value = value;
		return object;
	}
	return new AptInteger(value);
}

// RVA 0x008D2A20, slot 2: back onto the free list.
void AptInteger::slotAt08()
{
	m_next = (AptInteger *)Rva008D29C0Head;
	Rva008D29C0Head = (Rva008D29C0Node *)this;
}

// RVA 0x008A1180, slot 3.
int AptInteger::slotAt0C()
{
	return 0;
}

// RVA 0x008A1190, slot 4.
AptValue *AptInteger::slotAt10(int)
{
	return 0;
}

// RVA 0x008D2A10, slot 12: back onto the free list.
void AptInteger::slotAt30()
{
	m_next = (AptInteger *)Rva008D29C0Head;
	Rva008D29C0Head = (Rva008D29C0Node *)this;
}

// RVA 0x008A1110 is an out-of-line copy of the constructor, which the header
// defines inline: retail had at least one caller that did not inline it.
// That caller is not known. The function below stands in for it so that the
// compiler emits the copy; inline expansion is off for its body only.
inline void *__cdecl operator new(unsigned int, void *storage) { return storage; }
#pragma inline_depth(0)
// ?emitAptIntegerConstructor@@YAXPAXH@Z absent-from-retail
void emitAptIntegerConstructor(void *storage, int value)
{
	::new (storage) AptInteger(value);
}
#pragma inline_depth()
