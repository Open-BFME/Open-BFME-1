// Open-BFME5 conversions.

class BfmeThingTED
{
public:
	void bfmeGoTED();
	void bfmeOneTED(int a);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003e045@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeOneTED@BfmeThingTED@@QAEXH@Z=?j_0003e045@@YAXXZ")
	void bfmeTwoTED();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002214c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeTwoTED@BfmeThingTED@@QAEXXZ=?j_0002214c@@YAXXZ")
	void bfmeThreeTED();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033d89@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeThreeTED@BfmeThingTED@@QAEXXZ=?j_00033d89@@YAXXZ")
	char m_bfmePad[0x618];
	int m_bfmeState;
};

void BfmeThingTED::bfmeGoTED()
{
	bfmeOneTED(7);
	bfmeTwoTED();
	bfmeThreeTED();
	m_bfmeState = 0;
}
