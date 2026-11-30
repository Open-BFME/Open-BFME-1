// cl: /O2 /Ob0 /DNDEBUG /DWIN32 /D_WINDOWS /MD

// The surrounding 23-byte wrappers establish this as the shared two-argument
// byte predicate.  The retail body forwards only the first argument to its
// one-argument worker and normalises the returned byte to zero or one.
class Rva002DF100
{
public:
	unsigned char test(void *first, void *second);
	unsigned char testOne(void *value);
// Nothing defines this name; its pin is the five-byte ILT ?j_0000baeb@@YAXXZ
// (game/gen_small/thunks_005.cpp, matched gen-thunk, target 0x006defe0), so bind it there.
#pragma comment(linker, "/alternatename:?testOne@Rva002DF100@@QAEEPAX@Z=?j_0000baeb@@YAXXZ")

};

unsigned char Rva002DF100::test(void *first, void *)
{
	return testOne(first) != 0;
}
