// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeBase988D@BfmeD988@@QAEXH@Z=?onExit@AIInternalMoveToState@@UAEXW4StateExitType@@@Z")
#pragma comment(linker, "/alternatename:?bfmeDrop988@BfmeReg988@@QAEXPAVBfmeE988@@@Z=?j_00010f46@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeReset988D@BfmeUnit988@@QAEXXZ=?j_000065e1@@YAXXZ")
// Open-BFME5 conversions.

class BfmeE988;

class BfmeReg988
{
public:
	void bfmeDrop988(BfmeE988 *e);
};

// Retail 0x012F1044: use the existing data owner; retain the local pointee view.
extern class LargeGroupAudio *TheLargeGroupAudio;

extern "C" void __identifier("?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z")() throw(...);
class BfmeE988
{
public:
	void bfmeGo988A();
	void bfmeGo988B();
	__forceinline void bfmeSet988(int a, int b)
	{
		union { void (*symbol)(); void (BfmeE988::*member)(int, int); } call;
		call.symbol = &__identifier("?setWakeFrame@UpdateModule@@IAEXPAVObject@@W4UpdateSleepTime@@@Z");
		(this->*call.member)(a, b);
	}

	char m_bfmePad[8];
	int m_bfmeVal;
	char m_bfmePad2[0x59];
	char m_bfmeOn;
};

void BfmeE988::bfmeGo988A()
{
	if (m_bfmeOn) {
		reinterpret_cast<BfmeReg988 *>(TheLargeGroupAudio)->bfmeDrop988(this);
		bfmeSet988(m_bfmeVal, 0x3fffffff);
		m_bfmeOn = 0;
	}
}

void BfmeE988::bfmeGo988B()
{
	if (m_bfmeOn) {
		reinterpret_cast<BfmeReg988 *>(TheLargeGroupAudio)->bfmeDrop988(this);
		bfmeSet988(m_bfmeVal, 0x3fffffff);
		m_bfmeOn = 0;
	}
}

class BfmeUnit988
{
public:
	void bfmeReset988D();

	char m_bfmePad[0x198];
	int m_bfmeA;
	int m_bfmeB;
	char m_bfmePad2[0x188];
	char m_bfmeFlag;
};

struct BfmeHold988
{
	char m_bfmePad[0x204];
	BfmeUnit988 *m_bfmeUnit;
};

struct BfmeOwner988
{
	char m_bfmePad[0x10];
	BfmeHold988 *m_bfmeHold;
};

class BfmeD988
{
public:
	void bfmeGo988D(int a);
	void bfmeBase988D(int a);

	char m_bfmePad[0x1c];
	BfmeOwner988 *m_bfmeOwner;
};

void BfmeD988::bfmeGo988D(int a)
{
	bfmeBase988D(a);

	BfmeUnit988 *u = m_bfmeOwner->m_bfmeHold->m_bfmeUnit;

	if (u) {
		u->bfmeReset988D();
		u->m_bfmeFlag = 0;
		u->m_bfmeA = 0;
		u->m_bfmeB = 0;
	}
}
