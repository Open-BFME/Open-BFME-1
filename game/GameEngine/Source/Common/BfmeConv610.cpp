struct BfmePartCKA
{
	void bfmeCopyOneCKA(BfmePartCKA *other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00018a70@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCopyOneCKA@BfmePartCKA@@QAEXPAU1@@Z=?j_00018a70@@YAXXZ")
	void bfmeCopyTwoCKA(BfmePartCKA *other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000434dc@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCopyTwoCKA@BfmePartCKA@@QAEXPAU1@@Z=?j_000434dc@@YAXXZ")
	unsigned char m_bfmeHead[0xc];
};

struct BfmeThingCKA
{
	void bfmeBaseCKA(BfmeThingCKA *other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001071c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeBaseCKA@BfmeThingCKA@@QAEXPAU1@@Z=?j_0001071c@@YAXXZ")
	BfmeThingCKA *bfmeGoCKA(BfmeThingCKA *other);
	unsigned char m_bfmeHead[0xc];
	BfmePartCKA m_bfmeA;
	BfmePartCKA m_bfmeB;
};

BfmeThingCKA *BfmeThingCKA::bfmeGoCKA(BfmeThingCKA *other)
{
	bfmeBaseCKA(other);
	m_bfmeA.bfmeCopyOneCKA(&other->m_bfmeA);
	m_bfmeB.bfmeCopyTwoCKA(&other->m_bfmeB);
	return this;
}
