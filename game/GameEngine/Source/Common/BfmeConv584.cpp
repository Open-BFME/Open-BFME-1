struct BfmePartCDF
{
	void bfmeCopyOneCDF(BfmePartCDF *other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000d8a5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCopyOneCDF@BfmePartCDF@@QAEXPAU1@@Z=?j_0000d8a5@@YAXXZ")
	void bfmeCopyTwoCDF(BfmePartCDF *other);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003b5c5@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeCopyTwoCDF@BfmePartCDF@@QAEXPAU1@@Z=?j_0003b5c5@@YAXXZ")
	unsigned char m_bfmeHead[0xc];
};

struct BfmeThingCDF
{
	BfmeThingCDF *bfmeGoCDF(BfmeThingCDF *other);
	unsigned char m_bfmeHead[4];
	BfmePartCDF m_bfmeA;
	BfmePartCDF m_bfmeB;
};

BfmeThingCDF *BfmeThingCDF::bfmeGoCDF(BfmeThingCDF *other)
{
	m_bfmeA.bfmeCopyOneCDF(&other->m_bfmeA);
	m_bfmeB.bfmeCopyTwoCDF(&other->m_bfmeB);
	return this;
}
