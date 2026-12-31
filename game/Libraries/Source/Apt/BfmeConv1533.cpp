// Open-BFME5 conversions.

// Retail calls 0x00893990 directly: the matched S3ChildTeardown.cpp cleanup.
class Gen_00893990
{
public:
	void bfmeCleanup();
};

#include "BfmeTracker4310.h"

class Gen_00895650;
struct Rva00896710Node
{
	Gen_00895650 *m_value;
	Rva00896710Node *m_next;
};

extern void(__cdecl *g_bfmeFreeDWF)(void *p);

void BfmeListVOH::bfmeClearVOH()
{
	while (m_chain != 0)
	{
		Rva00896710Node *p = m_chain;

		if (p != 0)
		{
			Rva00896710Node *nx = p->m_next;

			((Gen_00893990 *)p)->bfmeCleanup();
			g_bfmeFreeDWF(p);
			m_chain = nx;
		}
	}
}
