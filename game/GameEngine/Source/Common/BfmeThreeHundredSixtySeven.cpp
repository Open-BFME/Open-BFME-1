struct BfmeItemWB
{
	unsigned char m_bfmeHead[0x90];
};

class BfmeSubWB
{
public:
	void bfmeInitWB(BfmeItemWB *what);
};

class BfmeThingWB
{
public:
	void bfmeStepWB(void *what);
	void bfmeGoWB(void *what);
	unsigned char m_bfmeHead[8];
	BfmeItemWB m_bfmeItem;
	int m_bfmeFlags;
	BfmeSubWB m_bfmeSub;
};

void BfmeThingWB::bfmeGoWB(void *what)
{
	if ((m_bfmeFlags & 1) == 0)
	{
		m_bfmeSub.bfmeInitWB(&m_bfmeItem);
		m_bfmeFlags |= 1;
	}
	bfmeStepWB(what);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeStepWB@BfmeThingWB@@QAEXPAX@Z=?invoke@Rva000AFC70@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeInitWB@BfmeSubWB@@QAEXPAUBfmeItemWB@@@Z=?set@?$StringBase@D@@QAEXABV1@@Z")
