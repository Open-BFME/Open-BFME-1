// Open-BFME5 conversions.

class BfmeQ1282
{
public:
	void bfmeBind1282(void *p);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000361ce@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeBind1282@BfmeQ1282@@QAEXPAX@Z=?j_000361ce@@YAXXZ")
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

// The finish step is retail 0x001B8D30, whose only definition is the carved body
// in game/gen_asm/d_001b5b40.asm under its address name, ?d_001b8d30@@YAXXZ
// (1676 B, matched, ghidra FUN_005b8d30). symbols.csv pins this spelling at the
// same address, so the two names are one body and the link only has to know
// that: without it the unit fails the census with `unresolved 3`.
// Same mechanism as BfmeNode1236Activate.cpp's bfmeEmit1281 -> ?d_008d22c0.
// The alias is ABI-forced rather than a respelling: the dump's symbol is a
// zero-argument __cdecl, but its bytes end `ret 0x10` and read ecx, so this
// call site is a thiscall whose callee cleans 16 bytes. Declaring ?d_001b8d30
// and calling it directly would make the caller pop the arguments and change
// the matched bytes of bfmeGo1282.
#pragma comment(linker, "/alternatename:?bfmeFinish1282@BfmeA1282@@QAEXPAVBfmeQ1282@@HHH@Z=?d_001b8d30@@YAXXZ")

void BfmeA1282::bfmeGo1282(BfmeQ1282 *a1, int a2, int a3, int a4)
{
	reinterpret_cast<BfmeStep1282Call>(j_00012f5d)(a1, a2, 0);
	a1->bfmeBind1282(&m_bfme64);
	bfmeFinish1282(a1, a2, a3, a4);
}
