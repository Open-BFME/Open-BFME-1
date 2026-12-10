// cl: /Od
// Two values passed on along with what the worker below makes of the first,
// built without optimisation. Both callees are pinned by address; nothing here
// names them.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")
// ?bfmeDoPB@BfmeThingPB@@QAEXPAX0H@Z is pinned at 0x0082E1F0 (symbols.csv), which game/GameEngine/Source/Common/BfmeConv1483.cpp already defines as the matched 240-byte body ?bfmeRFindV41@@YGHPADII@Z (retail 0x0082E1F0, 240 B); nothing defines this spelling of the name. Bind the call to the body the pin names.
#pragma comment(linker, "/alternatename:?bfmeDoPB@BfmeThingPB@@QAEXPAX0H@Z=?bfmeRFindV41@@YGHPADII@Z")

class BfmeThingPB
{
public:
	void bfmeGoPB(void *one, void *two);

	void bfmeDoPB(void *one, void *two, int three);
};

void BfmeThingPB::bfmeGoPB(void *one, void *two)
{
	bfmeDoPB(one, two, bfmeMakeOX(one));
}
