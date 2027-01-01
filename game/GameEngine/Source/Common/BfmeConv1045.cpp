// Open-BFME5 conversions.

struct BfmeRc1045
{
	unsigned short m_bfmeCount;
};

struct BfmeAlloc1045
{
	void *m_bfmePad;
	void (__cdecl *m_bfmeFree)(BfmeRc1045 *r);
};

// The pointer at VA 0x01337A30 has one canonical global; this TU keeps its own
// view type of the {void *unused; void (*free)(Rf *);} table and casts at the use.
struct BfmeStringPool3AF0;

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

static __forceinline BfmeAlloc1045 *localPool()
{
	return (BfmeAlloc1045 *)g_rva01337A30AllocPair;
}

class BfmeG1045
{
public:
	BfmeG1045 *bfmeGo1045G(BfmeG1045 *o);

	BfmeRc1045 *m_bfmeRc;
	int m_bfmeVal;
};

BfmeG1045 *BfmeG1045::bfmeGo1045G(BfmeG1045 *o)
{
	o->m_bfmeRc->m_bfmeCount++;

	BfmeRc1045 *r = m_bfmeRc;

	r->m_bfmeCount--;

	if (r->m_bfmeCount == 0)
		localPool()->m_bfmeFree(r);

	m_bfmeRc = o->m_bfmeRc;
	m_bfmeVal = o->m_bfmeVal;
	return this;
}
