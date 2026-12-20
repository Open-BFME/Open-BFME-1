class BfmeThingBPC
{
public:
	void bfmeSetBPC(int what);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001e402@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeSetBPC@BfmeThingBPC@@QAEXH@Z=?j_0001e402@@YAXXZ")
};

void j_000476f9(); // ILT to 0x221720
typedef void (__stdcall *Call)(BfmeThingBPC *, void *);

void __stdcall bfmeGoBPC(BfmeThingBPC *one, void *two)
{
	reinterpret_cast<Call>(&j_000476f9)(one, two);
	one->bfmeSetBPC(3);
}
