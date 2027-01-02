// Open-BFME5 conversions.

void __cdecl operator delete(void *p);

class BfmeThingUC;

class BfmeSubUC
{
public:
	void bfmeDropUC(BfmeThingUC *who);
};

extern "C" int __identifier( "?g_bfmeVtableCZ@@3PAHA" )[];
#define g_bfmeVftVIH __identifier( "?g_bfmeVtableCZ@@3PAHA" )

class BfmeThingVIH
{
public:
	void *bfmeDelVIH(unsigned flags);
	void *m_bfmeVfptr;
	char m_bfmePad[8];
	BfmeSubUC *m_bfme0c;
};

void *BfmeThingVIH::bfmeDelVIH(unsigned flags)
{
	m_bfmeVfptr = g_bfmeVftVIH;
	if (m_bfme0c)
		m_bfme0c->bfmeDropUC(reinterpret_cast<BfmeThingUC *>(this));
	if (flags & 1)
		operator delete(this);
	return this;
}
