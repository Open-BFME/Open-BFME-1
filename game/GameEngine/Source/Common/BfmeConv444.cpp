class BfmeInnerBDC
{
public:
	void bfmeRunBDC();
// Nothing defines this name; its pin is the five-byte ILT ?j_0003436a@@YAXXZ
// (game/gen_small/thunks_025.cpp, matched gen-thunk, target 0x004d86c0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeRunBDC@BfmeInnerBDC@@QAEXXZ=?j_0003436a@@YAXXZ")

};

struct BfmeSubBDC
{
	unsigned char m_bfmeHead[0x20];
	BfmeInnerBDC m_bfmeInner;
};

struct BfmeOwnerBDC
{
	unsigned char m_bfmeHead[0x204];
	BfmeSubBDC *m_bfmeSub;
};

class BfmeThingBDC
{
public:
	void bfmeGoBDC();
	unsigned char m_bfmeHead[8];
	BfmeOwnerBDC *m_bfmeOwner;
};

void BfmeThingBDC::bfmeGoBDC()
{
	m_bfmeOwner->m_bfmeSub->m_bfmeInner.bfmeRunBDC();
}
