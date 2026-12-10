// cl: /Od
// Two values passed on along with what the worker below makes of the first,
// built without optimisation.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")
// ?bfmeDoOX@BfmeThingOX@@QAEXPAX0H@Z is pinned at 0x0082E160 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1460.cpp already defines as the matched 136-byte body ?bfmeFindV20@@YGHPBDII@Z (retail 0x0082E160, 136 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeDoOX@BfmeThingOX@@QAEXPAX0H@Z=?bfmeFindV20@@YGHPBDII@Z")

class BfmeThingOX
{
public:
	void bfmeGoOX(void *one, void *two);

	void bfmeDoOX(void *one, void *two, int three);
};

void BfmeThingOX::bfmeGoOX(void *one, void *two)
{
	bfmeDoOX(one, two, bfmeMakeOX(one));
}
