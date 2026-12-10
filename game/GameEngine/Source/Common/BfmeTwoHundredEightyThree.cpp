// cl: /Od
// This record's own run and a text of the caller's passed on as four ends, the
// text measured by the worker below. Built without optimisation; both callees
// are pinned by address.

int bfmeMakeOX(void *one);
// Nothing defines this name; its pin is the five-byte ILT ?j_00006b9a@@YAXXZ
// (game/gen_small/thunks_002.cpp, matched gen-thunk, target 0x004a30d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeMakeOX@@YAHPAX@Z=?j_00006b9a@@YAXXZ")

// Retail calls the range helper through the ILT row ?j_00005934@@YAXXZ (0x00005934).
extern "C" void __cdecl __identifier("?j_00005934@@YAXXZ")(char *first, char *last, char *otherFirst, char *otherLast);

struct BfmeThingPW
{
	void bfmeGoPW(char *at);

	char *m_bfmeAt;				// 0x0
	char *m_bfmeEnd;			// 0x4
};

void BfmeThingPW::bfmeGoPW(char *at)
{
	unsigned char spare[0x10];

	__identifier("?j_00005934@@YAXXZ")(m_bfmeAt, m_bfmeEnd, at, at + bfmeMakeOX(at));
}
