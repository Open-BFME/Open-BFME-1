// cl: /DNDEBUG /MD /EHsc

#include "BfmeTracker4310.h"

void *Rva008939C0(BfmeElemCU *source, int oldCount, int newCount);

BfmeDropObjectAVector::~BfmeDropObjectAVector()
{
	if (m_data != (BfmeDropObjectA **)m_inline)
		Rva008939C0((BfmeElemCU *)m_data, 0, 0);
}
