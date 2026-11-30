class BfmeSinkBQE
{
public:
	void bfmeDoBQE(void *what);
// Nothing defines this name; its pin is the ILT ?j_0003f7f1@@YAXXZ
// (gen-thunk thunks_030.cpp; target 0x007bd880), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeDoBQE@BfmeSinkBQE@@QAEXPAX@Z=?j_0003f7f1@@YAXXZ")

};

// 0x012F1028 is the one Glo012F1028 global.  BfmeSinkBQE above is this TU's
// view of that object (its member is the pinned bfmeDoBQE callee), so the use
// casts rather than declaring a second name for the address.
class Glo012F1028Type;
// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

void __stdcall bfmeGoBQE(void *what)
{
	if (what == 0)
		((BfmeSinkBQE *)Glo012F1028)->bfmeDoBQE(0);
}
