class BfmeGlobalDFD
{
public:
	void bfmeRunDFD(int what, int flag);
// Nothing defines this name; its pin is the ILT ?j_0003921b@@YAXXZ
// (gen-thunk thunks_027.cpp; target 0x007c29d0), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeRunDFD@BfmeGlobalDFD@@QAEXHH@Z=?j_0003921b@@YAXXZ")

};

// Retail's load at 0x002F1215 is 0x012F1028: the global BfmeConv2113.cpp defines.
class Glo012F1028Type;
// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

void __stdcall bfmeGoDFD(int what)
{
	if (Glo012F1028 != 0)
		reinterpret_cast<BfmeGlobalDFD *>(Glo012F1028)->bfmeRunDFD(what - 1, 1);
}
