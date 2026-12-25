// Open-BFME5 conversions.

// Node cleanup is the matched ?bfmeCleanup@Gen_00893990@@QAEXXZ (0x00893990,
// S3ChildTeardown.cpp), per callees.py on this body.
class Gen_00893990
{
public:
	void bfmeCleanup(void);
};

class BfmeNodeVMU
{
public:
	int m_bfme00;
	BfmeNodeVMU *m_next;
};

extern void(__cdecl *g_bfmeFreeDWF)(void *p);

class BfmeListVMU
{
public:
	void bfmeEraseVMU(BfmeNodeVMU **it);
	BfmeNodeVMU *m_bfme00;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in AptLinkerLoad00896AF0.cpp.
inline __declspec(noinline) void BfmeListVMU::bfmeEraseVMU(BfmeNodeVMU **it)
{
	BfmeNodeVMU *t = *it;
	BfmeNodeVMU *p = m_bfme00;
	BfmeNodeVMU *q;
	BfmeNodeVMU *n;

	if (t == p)
	{
		if (p != 0)
		{
			n = p->m_next;
			reinterpret_cast<Gen_00893990 *>(p)->bfmeCleanup();
			g_bfmeFreeDWF(p);
			m_bfme00 = n;
		}
		return;
	}
	q = m_bfme00;
	while (q != 0)
	{
		if (q->m_next == t)
			break;
		q = q->m_next;
	}
	n = q->m_next;
	if (n != 0)
	{
		q->m_next = n->m_next;
		reinterpret_cast<Gen_00893990 *>(n)->bfmeCleanup();
		g_bfmeFreeDWF(n);
	}
}

// ?forceBfmeListVMUBfmeEraseVMU@@YAPAXXZ absent-from-retail
void *forceBfmeListVMUBfmeEraseVMU()
{
	void (BfmeListVMU::*function)(BfmeNodeVMU **it) = &BfmeListVMU::bfmeEraseVMU;
	return *(void **)&function;
}
