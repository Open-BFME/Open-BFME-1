// Open-BFME5 conversions.

extern "C" void __identifier("?bfmeFlagVM0@BfmeStrVM0@@QAEXE@Z")() throw(...);
class BfmeA1019
{
public:
	__forceinline void bfmeStop1019(int n)
	{
		union { void (*symbol)(); void (BfmeA1019::*member)(int); } call;
		call.symbol = &__identifier("?bfmeFlagVM0@BfmeStrVM0@@QAEXE@Z");
		(this->*call.member)(n);
	}
};

class BfmeB1019
{
public:
	virtual void bfmeVB01019();
	virtual void bfmeVB11019();
	virtual void bfmeVB21019();
	virtual void bfmeVB31019();
	virtual void bfmeVB41019();
	virtual void bfmeVB51019();
	virtual void bfmeVB61019();
	virtual void bfmeVB71019();
	virtual void bfmeVB81019();
	virtual void bfmeVB91019();
	virtual void bfmeVB101019();
	virtual void bfmeVB111019();
	virtual void bfmeVB121019();
	virtual void bfmeVB131019();
	virtual void bfmeVB141019();
	virtual void bfmeVB151019();
	virtual void bfmeVB161019();
	virtual void bfmeVB171019();
	virtual void bfmeVB181019();
	virtual void bfmeVB191019();
	virtual void bfmeVB201019();
	virtual void bfmeVB211019();
	virtual void bfmeVB221019();
	virtual void bfmeVB231019();
	virtual void bfmeVB241019();
	virtual void bfmeVB251019();
	virtual void bfmeVB261019();
	virtual void bfmeRun1019(int a, int b, int c);
};

class Display;
extern Display *TheDisplay;
class AudioManager;
extern AudioManager *TheAudio;

void bfmeGo1019A(void)
{
	((BfmeA1019 *)TheDisplay)->bfmeStop1019(0);
	reinterpret_cast<BfmeB1019 *>(TheAudio)->bfmeRun1019(2, 1, 0);
}

class BfmeS1019
{
public:
	virtual void bfmeVS01019();
	virtual void bfmeVS11019();
	virtual void *bfmeDoB1019(int a, int b);
	virtual void bfmeDoC1019(int a, int b);
};

struct Rva007F00B0Allocator;
extern Rva007F00B0Allocator *g_Rva0130A5B0;
extern "C" int __cdecl printf(const char *format, ...);

void bfmeGo1019C(int a)
{
	if (g_Rva0130A5B0 == 0)
		printf("no FESL allocator defined\n");

	((BfmeS1019 *)g_Rva0130A5B0)->bfmeDoC1019(a, 0);
}

struct BfmeT1019
{
	char m_bfmePad[0x1d];
	char m_bfmeFlag;
};

class BfmeU1019
{
public:
	virtual void bfmeVU01019();
	virtual void bfmeVU11019();
	virtual void bfmeVU21019();
	virtual void bfmeVU31019();
	virtual void bfmeVU41019();
	virtual void bfmeVU51019();
	virtual void bfmeVU61019();
	virtual void bfmeVU71019();
	virtual void bfmeVU81019();
	virtual void bfmeVU91019();
	virtual void bfmeVU101019();
	virtual void bfmeVU111019();
	virtual void bfmeTick1019();
};

// Retail's global at 0x012F1024 is EA's LivingWorldCampaignManager singleton,
// defined once in GameEngine/Source/GameLogic/LivingWorld/
// LivingWorldCampaignManager.cpp, so this reference carries that canonical type
// (class, not struct); the local view above is cast in at the one use.
class LivingWorldCampaignManager;

extern LivingWorldCampaignManager *TheLivingWorldCampaignManager;
extern "C" void __identifier("?doVictory@ScriptActions@@IAEXXZ")() throw(...);

// Retail's ScriptEngine global at 0x012F076C, spelled canonically so this TU
// links against game/GameEngine/Source/GameLogic/ScriptEngine/ScriptEngine.cpp's
// definition; the tick goes through this TU's own view of the object.
class ScriptEngine;
extern ScriptEngine *TheScriptEngine;

static inline BfmeU1019 *bfmeViewU1019(void)
{
	return (BfmeU1019 *)TheScriptEngine;
}

void bfmeGo1019F(void)
{
	// Retail leaves the caller's ecx in place, so this is a call on the same object.
	__identifier("?doVictory@ScriptActions@@IAEXXZ")();
	((BfmeT1019 *)TheLivingWorldCampaignManager)->m_bfmeFlag = 1;
	bfmeViewU1019()->bfmeTick1019();
}
