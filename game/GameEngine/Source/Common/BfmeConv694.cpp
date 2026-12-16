class BfmeSubDGH
{
public:
	void bfmeRunDGH(void *b);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00036f7a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunDGH@BfmeSubDGH@@QAEXPAX@Z=?j_00036f7a@@YAXXZ")
};

BfmeSubDGH *__stdcall bfmeFindDGH(void *a);

void __stdcall bfmeGoDGH(void *a, void *b)
{
	BfmeSubDGH *s = bfmeFindDGH(a);
	if (s != 0)
		s->bfmeRunDGH(b);
}
