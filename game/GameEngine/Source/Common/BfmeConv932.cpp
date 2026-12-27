// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCount932D@BfmeGlob932D@@QAEHPAXH@Z=?bfmeExperienceForNextLevel@ExperienceLevelSystem@@QAEHPAVObject@@PAH@Z")
#pragma comment(linker, "/alternatename:?bfmeQuery932C@BfmeSub932C@@QAEEXZ=?j_00048928@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTail932E@BfmeThing932E@@QAEXXZ=?update@AIInternalMoveToState@@UAE?AW4StateReturnType@@XZ")
#pragma comment(linker, "/alternatename:?bfmeTest932E@BfmeThing932E@@QAEHXZ=?j_00037e34@@YAXXZ")
// Open-BFME5 conversions.

struct BfmeSlotJA;

extern "C" void __identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ")() throw(...);
class BfmeHookJA
{
public:
	__forceinline BfmeSlotJA *bfmeCallJA()
	{
		union { void (*symbol)(); BfmeSlotJA * (BfmeHookJA::*member)(); } call;
		call.symbol = &__identifier("?getFinalOverride@Overridable@@QBEPBV1@XZ");
		return (this->*call.member)();
	}
};

struct BfmeSlotJA
{
	char m_bfmePad[4];
	BfmeHookJA *m_bfmeHook;
};

class BfmeThing932A
{
public:
	BfmeSlotJA *bfmeGo932A();
	char m_bfmePad[0x18];
	BfmeSlotJA *m_bfmeSlot;
};

BfmeSlotJA *BfmeThing932A::bfmeGo932A()
{
	BfmeSlotJA *s = m_bfmeSlot;
	if (s) {
		BfmeHookJA *h = s->m_bfmeHook;
		if (h)
			return h->bfmeCallJA();
		return s;
	}
	return 0;
}

class BfmeSub932C
{
public:
	unsigned char bfmeQuery932C();
};

class BfmeThing932C
{
public:
	int bfmeGo932C();
	char m_bfmePad[0x24];
	BfmeSub932C *m_bfmeSub;
};

int BfmeThing932C::bfmeGo932C()
{
	BfmeSub932C *s = m_bfmeSub;
	if (s)
		return s->bfmeQuery932C();
	return 0;
}

class BfmeGlob932D
{
public:
	int bfmeCount932D(void *a, int f);
};

// Retail 0x012F0888: use the existing data owner; retain the local pointee view.
extern class ExperienceLevelSystem *TheExperienceLevelSystem;

class BfmeThing932D
{
public:
	char bfmeGo932D();
	int m_bfmePad;
	void *m_bfmeP;
};

char BfmeThing932D::bfmeGo932D()
{
	int r = reinterpret_cast<BfmeGlob932D *>(TheExperienceLevelSystem)->bfmeCount932D(m_bfmeP, 0);
	return (char)(r > 0);
}

class BfmeThing932E
{
public:
	void bfmeGo932E();
	int bfmeTest932E();
	void bfmeTail932E();
};

void BfmeThing932E::bfmeGo932E()
{
	if (!bfmeTest932E())
		bfmeTail932E();
}

