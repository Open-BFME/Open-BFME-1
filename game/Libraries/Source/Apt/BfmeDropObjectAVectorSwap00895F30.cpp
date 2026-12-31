// cl: /O2 /EHsc /DNDEBUG /DWIN32 /D_WINDOWS /MD
// The two inline handles rotate through an owning scratch array.

#include "BfmeTracker4310.h"

BfmeDropObjectA **__cdecl Rva008953C0Copy(
	BfmeDropObjectA **first, BfmeDropObjectA **last, BfmeDropObjectA **result);

// ?swap@BfmeDropObjectAVector@@QAEXAAV1@@Z
void BfmeDropObjectAVector::swap(BfmeDropObjectAVector &other)
{
	int t;

	t = other.m_count;
	other.m_count = m_count;
	m_count = t;

	t = other.m_capacity;
	other.m_capacity = m_capacity;
	m_capacity = t;

	BfmeDropObjectA **thisInlineAddr = (BfmeDropObjectA **)m_inline;

	BfmeDropObjectA **thisCap = m_data;
	bool thisWasInline = (thisCap == thisInlineAddr);

	BfmeDropObjectA **otherCap = other.m_data;
	BfmeDropObjectA **otherInlineAddr = (BfmeDropObjectA **)other.m_inline;
	bool otherWasInline = (otherCap == otherInlineAddr);

	if (otherWasInline)
		m_data = thisInlineAddr;
	else
		m_data = otherCap;

	if (thisWasInline)
		other.m_data = otherInlineAddr;
	else
		other.m_data = thisCap;

	if (otherWasInline || thisWasInline)
	{
		BfmeElemCU::ArrayElement scratch[2];
		scratch[1] = BfmeElemCU(0);

		Rva008953C0Copy(thisInlineAddr, (BfmeDropObjectA **)(m_inline + 2), (BfmeDropObjectA **)scratch);
		Rva008953C0Copy(otherInlineAddr, (BfmeDropObjectA **)(other.m_inline + 2), thisInlineAddr);
		Rva008953C0Copy((BfmeDropObjectA **)scratch, (BfmeDropObjectA **)scratch + 2, otherInlineAddr);
	}
}
