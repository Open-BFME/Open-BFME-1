class BfmeGlobalDFF
{
public:
	void bfmeRunDFF(int what, int flag);
// Nothing defines this name; its pin is the ILT ?j_0002054f@@YAXXZ
// (gen-thunk thunks_015.cpp; target 0x007c2bd0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeRunDFF@BfmeGlobalDFF@@QAEXHH@Z=?j_0002054f@@YAXXZ")

};

// Retail's load at 0x002F1275 is 0x012F1028: the global BfmeConv2113.cpp defines.
class Glo012F1028Type;
// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

void __stdcall bfmeGoDFF(int what)
{
	if (Glo012F1028 != 0)
		reinterpret_cast<BfmeGlobalDFF *>(Glo012F1028)->bfmeRunDFF(what - 1, 0);
}
