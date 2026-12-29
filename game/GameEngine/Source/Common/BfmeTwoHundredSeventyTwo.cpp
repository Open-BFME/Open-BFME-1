// cl: /Od
// A run named by its start passed on as a pair of ends, the length coming from
// the worker below, built without optimisation. Both callees are pinned by
// address; nothing here names them.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")
// ?bfmeAssignPL@BfmeThingPL@@QAEXPAD0@Z is pinned at 0x0002B297 (symbols.csv), the 5-byte ILT that game/gen_small/thunks_020.cpp already defines as ?j_0002b297@@YAXXZ (matched gen-thunk, route 0x000A5810 = 152 B ?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z); nothing defines the name. Bind the call there.
#pragma comment(linker, "/alternatename:?bfmeAssignPL@BfmeThingPL@@QAEXPAD0@Z=?assign@?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@QAEAAV12@PBD0@Z")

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
