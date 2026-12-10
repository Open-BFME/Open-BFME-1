// cl: /Od
// Two values passed on along with what the worker below makes of the first,
// built without optimisation. Both callees are pinned by address; nothing here
// names them.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")
// ?bfmeDoPC@BfmeThingPC@@QAEXPAX0H@Z is pinned at 0x0082EC00 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1480.cpp already defines as the matched 206-byte body ?bfmeFindV39@@YGHPADII@Z (retail 0x0082EC00, 206 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeDoPC@BfmeThingPC@@QAEXPAX0H@Z=?bfmeFindV39@@YGHPADII@Z")

class BfmeThingPC
{
public:
	void bfmeGoPC(void *one, void *two);

	void bfmeDoPC(void *one, void *two, int three);
};

void BfmeThingPC::bfmeGoPC(void *one, void *two)
{
	bfmeDoPC(one, two, bfmeMakeOX(one));
}
