// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// Open-BFME: Object selection predicate at retail RVA 0x001C9980.

class BfmeThingZK;

extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
class BfmeInnerZK
{
public:
	__forceinline BfmeThingZK *bfmeResolveZK()
	{
		union { void (*symbol)(); BfmeThingZK * (BfmeInnerZK::*member)(); } call;
		call.symbol = &__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_000022bb@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class BfmeThingZK
{
public:
	int m_bfmeSpareZK;
	BfmeInnerZK *m_bfmeInnerZK;
	unsigned char m_bfmeGapZK[0xc0];
	char m_bfmeStateZK;
};

extern "C" void __identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z")() throw(...);
class BfmeActorZK
{
public:
	__forceinline bool bfmeCanZK(int what)
	{
		union { void (*symbol)(); bool (BfmeActorZK::*member)(int); } call;
		call.symbol = &__identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z");
		return (this->*call.member)(what);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003251f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.

	unsigned char m_bfmeHeadZK[0x90];
	unsigned char m_bfmeFlagsZK;
};

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
struct Rva00367E30Logic
{
	__forceinline BfmeActorZK *bfmeFindZK(void *key)
	{
		union { void (*symbol)(); BfmeActorZK * (Rva00367E30Logic::*member)(void *); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(key);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f253@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// Retail 0x012F0898 is ?TheGameLogic@@3PAVGameLogic@@A (data_rows.csv,
// GameLogic.cpp); TheBfmeGameLogic was only a pin nothing defines.
class GameLogic;
extern GameLogic *TheGameLogic;
#define TheBfmeGameLogic ( reinterpret_cast<Rva00367E30Logic *>( TheGameLogic ) )

extern "C" void __identifier("?isMassSelectable@Object@@QBE_NXZ")() throw(...);
class BfmeOwnerZK
{
public:
	__forceinline char bfmeCheckZK()
	{
		union { void (*symbol)(); char (BfmeOwnerZK::*member)(); } call;
		call.symbol = &__identifier("?isMassSelectable@Object@@QBE_NXZ");
		return (this->*call.member)();
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00001c03@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class Object
{
public:
	bool queryRva001C9980(void);

private:
	__forceinline int queryRva001C9980Tail(void)
	{
		if (((BfmeOwnerZK *)this)->bfmeCheckZK())
		{
			BfmeThingZK *thing = m_bfmeThingZK;

			if (thing && thing->m_bfmeInnerZK)
				thing = thing->m_bfmeInnerZK->bfmeResolveZK();

			if (!(thing->m_bfmeStateZK & 0x80))
				return 1;
		}

		return 0;
	}

	int m_bfmeSpareZK;
	BfmeThingZK *m_bfmeThingZK;
	unsigned char m_bfmeGapZK[0x70];
	void *m_producerID;
};

// ?queryRva001C9980@Object@@QAE_NXZ
bool Object::queryRva001C9980(void)
{
	void *key = m_producerID;

	if (key)
	{
		BfmeActorZK *actor = TheBfmeGameLogic->bfmeFindZK(key);

		if (actor && actor->bfmeCanZK(0x6c) && (actor->m_bfmeFlagsZK & 8))
			return false;
	}

	// The inlined helper has an integer result, while this public query is a
	// byte-returning predicate. Keeping both views preserves the retail ABI's
	// wide success/failure tail without changing the logical boolean value.
	union QueryResult
	{
		int wide;
		bool narrow;
	};
	QueryResult result;
	result.wide = queryRva001C9980Tail();
	return result.narrow;
}
