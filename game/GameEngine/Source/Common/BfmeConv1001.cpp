// Open-BFME5 conversions.

class BfmeX1001
{
public:
	void *bfmeOwner1001();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00020824@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeOwner1001@BfmeX1001@@QAEPAXXZ=?j_00020824@@YAXXZ")
};

struct BfmeY1001
{
	char m_bfmePad[0x344];
	char m_bfmeFlags;
};

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
class BfmeLook1001
{
public:
	__forceinline BfmeX1001 *bfmeFindA1001(int id)
	{
		union { void (*symbol)(); BfmeX1001 * (BfmeLook1001::*member)(int); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(id);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001f253@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	BfmeY1001 *bfmeFindB1001(int id);
};

// Retail's global at 0x012F0898 is GameLogic.cpp's `GameLogic *TheGameLogic`;
// the TU keeps its own offset view and casts at each use.
class GameLogic;
extern GameLogic *TheGameLogic;

class BfmeA1001
{
public:
	void bfmeGo1001A(void *a);

	char m_bfmePad[8];
	int m_bfmeId;
};

void BfmeA1001::bfmeGo1001A(void *a)
{
	int id = m_bfmeId;

	if (!id)
		return;

	BfmeX1001 *x = ((BfmeLook1001 *)TheGameLogic)->bfmeFindA1001(id);

	if (x && x->bfmeOwner1001() == a)
		return;

	m_bfmeId = 0;
}

extern "C" void __identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z")() throw(...);
class BfmeUnit1001
{
public:
	char bfmeReady1001();
	// Nothing defines this name; its pin is the five-byte ILT ?j_000331c7@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeReady1001@BfmeUnit1001@@QAEDXZ=?j_000331c7@@YAXXZ")
	__forceinline char bfmeKind1001(int k)
	{
		union { void (*symbol)(); char (BfmeUnit1001::*member)(int); } call;
		call.symbol = &__identifier("?isKindOf@Thing@@QBE_NW4KindOfType@@@Z");
		return (this->*call.member)(k);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003251f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

struct BfmeHold1001
{
	char m_bfmePad[0x10];
	BfmeUnit1001 *m_bfmeUnit;
	char m_bfmePad2[0x2c];
	char m_bfmeBusy;
};

class BfmeSink1001
{
public:
	virtual void bfmeVS01001();
	virtual void bfmeVS11001();
	virtual void bfmeVS21001();
	virtual void bfmeVS31001();
	virtual int bfmeRun1001();
};

class BfmeC1001
{
public:
	int bfmeGo1001C();
	int bfmeGo1001D();

	char m_bfmePad[0x1c];
	BfmeHold1001 *m_bfmeHold;
	char m_bfmePad2[4];
	BfmeSink1001 *m_bfmeSink;
};

int BfmeC1001::bfmeGo1001C()
{
	if (!m_bfmeSink)
		return -2;

	BfmeUnit1001 *u = m_bfmeHold->m_bfmeUnit;

	if (u->bfmeReady1001() && !u->bfmeKind1001(0x19))
		return -2;

	m_bfmeHold->m_bfmeBusy = 1;

	int r = m_bfmeSink->bfmeRun1001();

	m_bfmeHold->m_bfmeBusy = 0;
	return r;
}
int BfmeC1001::bfmeGo1001D()
{
	if (!m_bfmeSink)
		return -2;

	BfmeUnit1001 *u = m_bfmeHold->m_bfmeUnit;

	if (u->bfmeReady1001() && !u->bfmeKind1001(0x19))
		return -2;

	m_bfmeHold->m_bfmeBusy = 1;

	int r = m_bfmeSink->bfmeRun1001();

	m_bfmeHold->m_bfmeBusy = 0;
	return r;
}
