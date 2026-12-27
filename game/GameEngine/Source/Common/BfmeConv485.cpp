class BfmeSinkBLD
{
public:
	void bfmeDoBLD(void *what, int flag);
// Nothing defines this name; its pin is the ILT ?j_00043e4b@@YAXXZ
// (gen-thunk thunks_032.cpp; target 0x00992d60), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeDoBLD@BfmeSinkBLD@@QAEXPAXH@Z=?update@Rva00592D60Owner@@QAEXHH@Z")

};

// Retail 0x012F4B98: use the existing data owner; retain the local pointee view.
extern class AptPalantir *TheAptPalantir;

void __stdcall bfmeGoBLD(void *what)
{
	BfmeSinkBLD *sink = reinterpret_cast<BfmeSinkBLD *>(TheAptPalantir);
	if (sink != 0)
		sink->bfmeDoBLD(what, 0);
}
