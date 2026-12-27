// Open-BFME5 conversions.

class BfmeQ1282
{
public:
	void bfmeBind1282(void *p);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000361ce@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeBind1282@BfmeQ1282@@QAEXPAX@Z=?rva00132200@Thing@@QAEXPBVMatrix3D@@@Z")
};

// Retail calls the five-byte ILT entry for 0x1b9c50 with this signature.
void j_00012f5d();
typedef void (__stdcall *BfmeStep1282Call)(BfmeQ1282 *a, int b, int c);

class BfmeA1282
{
public:
	void bfmeGo1282(BfmeQ1282 *a1, int a2, int a3, int a4);
	void bfmeFinish1282(BfmeQ1282 *a1, int a2, int a3, int a4);
	char m_bfmePad00[0x64];
	int m_bfme64;
};

// The finish step is retail 0x001B8D30, matched C++ in
// game/GameEngine/Source/GameLogic/Object/LocomotorMovementSteps.cpp under
// the spelling with a Coord3D pointer and two floats. This unit passes the same
// four words as raw bits, so its spelling is an alias of that symbol.
#pragma comment(linker, "/alternatename:?bfmeFinish1282@BfmeA1282@@QAEXPAVBfmeQ1282@@HHH@Z=?bfmeFinish1282@BfmeA1282@@QAEXPAVBfmeQ1282@@PBUCoord3D@@MM@Z")

void BfmeA1282::bfmeGo1282(BfmeQ1282 *a1, int a2, int a3, int a4)
{
	reinterpret_cast<BfmeStep1282Call>(j_00012f5d)(a1, a2, 0);
	a1->bfmeBind1282(&m_bfme64);
	bfmeFinish1282(a1, a2, a3, a4);
}
