class BfmeThingBPC
{
public:
	void bfmeSetBPC(int what);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001e402@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeSetBPC@BfmeThingBPC@@QAEXH@Z=?j_0001e402@@YAXXZ")
};

void __stdcall bfmeDoBPC(BfmeThingBPC *one, void *two);

void __stdcall bfmeGoBPC(BfmeThingBPC *one, void *two)
{
	bfmeDoBPC(one, two);
	one->bfmeSetBPC(3);
}
