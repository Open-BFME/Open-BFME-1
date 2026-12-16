class BfmeThingCED
{
public:
	bool bfmeOneCED();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00046e3e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeOneCED@BfmeThingCED@@QAE_NXZ=?j_00046e3e@@YAXXZ")
	bool bfmeTwoCED();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001b31a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTwoCED@BfmeThingCED@@QAE_NXZ=?j_0001b31a@@YAXXZ")
	bool bfmeThreeCED();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004a9d0@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeThreeCED@BfmeThingCED@@QAE_NXZ=?j_0004a9d0@@YAXXZ")
	void bfmeGoCED();
	unsigned char m_bfmeHead[0x54];
	bool m_bfmeFlag;
};

void BfmeThingCED::bfmeGoCED()
{
	if (bfmeOneCED() && bfmeTwoCED() && bfmeThreeCED())
		m_bfmeFlag = true;
}
