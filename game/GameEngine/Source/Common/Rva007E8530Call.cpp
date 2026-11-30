// cl: /O2 /Ob0

void __stdcall rva007e8530_bar(void *self, void *g);
// Nothing defines this name; its pin is the five-byte ILT ?j_000476e0@@YAXXZ
// (game/gen_small/thunks_006.cpp, matched gen-thunk, target 0x00be8600), so bind it there.
#pragma comment(linker, "/alternatename:?rva007e8530_bar@@YGXPAX0@Z=?j_000476e0@@YAXXZ")


void *g_rva007e8530;

class Rva007E8530
{
public:
	void run();
};

void Rva007E8530::run()
{
	rva007e8530_bar(this, g_rva007e8530);
}
