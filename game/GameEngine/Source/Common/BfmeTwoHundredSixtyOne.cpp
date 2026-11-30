// cl: /Od
// Two values passed on along with what the worker below makes of the first,
// built without optimisation. Both callees are pinned by address; nothing here
// names them.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")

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
