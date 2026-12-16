struct BfmePartBSB
{
	unsigned char m_bfmeHead[4];
};

class BfmeThingBSB
{
public:
	void bfmeOneBSB(BfmePartBSB *one, BfmePartBSB *two);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d0d4@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeOneBSB@BfmeThingBSB@@QAEXPAUBfmePartBSB@@0@Z=?j_0001d0d4@@YAXXZ")
	void bfmeTwoBSB();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000293e3@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTwoBSB@BfmeThingBSB@@QAEXXZ=?j_000293e3@@YAXXZ")
	void bfmeGoBSB();
	unsigned char m_bfmeHead[0xe4];
	BfmePartBSB m_bfmeA;
	unsigned char m_bfmeGap[8];
	BfmePartBSB m_bfmeB;
};

void BfmeThingBSB::bfmeGoBSB()
{
	bfmeOneBSB(&m_bfmeA, &m_bfmeB);
	bfmeTwoBSB();
}
