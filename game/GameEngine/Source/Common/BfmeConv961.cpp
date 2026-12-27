// Open-BFME5 conversions.

extern "C" void __identifier("?run@Rva003BDC50@@QAEXXZ")() throw(...);
class BfmeResetA961
{
public:
	__forceinline void bfmeReset961()
	{
		union { void (*symbol)(); void (BfmeResetA961::*member)(); } call;
		call.symbol = &__identifier("?run@Rva003BDC50@@QAEXXZ");
		(this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001bc75@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

extern "C" void __identifier("?isCampaignVictorious@BfmeLivingWorldManager@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?rva00612160Post@@YAXXZ")() throw(...);
class BfmeGate961
{
public:
	__forceinline char bfmeCheck961()
	{
		union { void (*symbol)(); char (BfmeGate961::*member)(); } call;
		call.symbol = &__identifier("?isCampaignVictorious@BfmeLivingWorldManager@@QAE_NXZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00041ff1@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	__forceinline void bfmeFinish961()
	{
		union { void (*symbol)(); void (BfmeGate961::*member)(); } call;
		call.symbol = &__identifier("?rva00612160Post@@YAXXZ");
		(this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002d169@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

struct BfmeFlag961
{
	char m_bfmePad[8];
	char m_bfmeFlag;
};

// Retail 0x012F1028 is EA's `LivingWorldLogic *TheLivingWorldLogic`, defined
// once in game/GameEngine/Source/GameLogic/LivingWorld/LivingWorldLogic.cpp.
// BfmeResetA961 above is this TU's own view of that address, so the call casts.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
// Retail 0x012F706C: use the existing data owner; retain the local pointee view.
extern class LivingWorldManager *TheLivingWorldManager;
// Retail 0x012F7048: use the existing data owner; retain the local pointee view.
extern class Rva006092D0State *g_rva012F7048LivingWorld;

extern "C" void __identifier("?push@U4Sink0060D3B0@@QAEX_N0@Z")() throw(...);
class BfmeHost961
{
public:
	void bfmeGo961();
	__forceinline void bfmeFallback961(int a, int b)
	{
		union { void (*symbol)(); void (BfmeHost961::*member)(int, int); } call;
		call.symbol = &__identifier("?push@U4Sink0060D3B0@@QAEX_N0@Z");
		(this->*call.member)(a, b);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001c46d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

void BfmeHost961::bfmeGo961()
{
	((BfmeResetA961 *)TheLivingWorldLogic)->bfmeReset961();

	if (reinterpret_cast<BfmeGate961 *>(TheLivingWorldManager)->bfmeCheck961() && !reinterpret_cast<BfmeFlag961 *>(g_rva012F7048LivingWorld)->m_bfmeFlag) {
		reinterpret_cast<BfmeGate961 *>(TheLivingWorldManager)->bfmeFinish961();
		return;
	}

	bfmeFallback961(0, 0);
}
