class BfmeSubDGI
{
public:
	void bfmeRunDGI(void *b);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000223c2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeRunDGI@BfmeSubDGI@@QAEXPAX@Z=?j_000223c2@@YAXXZ")
};

void j_00032786(); // ILT to 0x615cb0
typedef BfmeSubDGI *(__stdcall *Call)(void *);

void __stdcall bfmeGoDGI(void *a, void *b)
{
	BfmeSubDGI *s = reinterpret_cast<Call>(&j_00032786)(a);
	if (s != 0)
		s->bfmeRunDGI(b);
}
