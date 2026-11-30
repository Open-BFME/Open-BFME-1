// cl: /Od
// A run named by its start passed on as a pair of ends, the length coming from
// the worker below, built without optimisation. Both callees are pinned by
// address; nothing here names them.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")

class BfmeThingPL
{
public:
	void bfmeGoPL(char *at);

	void bfmeAssignPL(char *first, char *last);
};

void BfmeThingPL::bfmeGoPL(char *at)
{
	unsigned char spare[0x68];

	bfmeAssignPL(at, at + bfmeMakeOX(at));
}
