class BfmeObjAS
{
public:
	void bfmeClearAS(int what);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00031f7a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeClearAS@BfmeObjAS@@QAEXH@Z=?j_00031f7a@@YAXXZ")
	BfmeObjAS *bfmeParentAS(int which);
};

// TU-local view of the retail GameLogic; the global itself is the canonical
// ?TheGameLogic@@3PAVGameLogic@@A from GameLogic/System/GameLogic.cpp.
class GameLogic;

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
struct Rva00367E30Logic
{
	__forceinline BfmeObjAS *bfmeFindAS(int id)
	{
		union { void (*symbol)(); BfmeObjAS * (Rva00367E30Logic::*member)(int); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(id);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f253@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

extern GameLogic *TheGameLogic;

static inline Rva00367E30Logic *bfmeTheLogic()
{
	return (Rva00367E30Logic *)TheGameLogic;
}

class BfmeHostAS
{
public:
	void bfmeResetAS(void *a, void *b);
	void bfmeFinishAS(void *a, void *b);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000f975@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeFinishAS@BfmeHostAS@@QAEXPAX0@Z=?j_0000f975@@YAXXZ")

	unsigned char m_bfmeHeadAS[0xac];
	int m_bfmeIdAS;
};

void BfmeHostAS::bfmeResetAS(void *a, void *b)
{
	int id = m_bfmeIdAS;

	if (id != 0)
	{
		BfmeObjAS *o = bfmeTheLogic()->bfmeFindAS(id);

		if (o != 0)
		{
			o->bfmeClearAS(0x41);

			BfmeObjAS *p = o->bfmeParentAS(0);

			if (p != 0)
				p->bfmeClearAS(0x41);
		}

		m_bfmeIdAS = 0;
	}

	bfmeFinishAS(a, b);
}
