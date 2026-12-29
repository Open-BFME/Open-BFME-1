// Open-BFME5 conversions.

extern "C" void __identifier("?bfmeWalkGE@@YAXXZ")() throw(...);
static __forceinline void bfmeStepA991(void)
{
	typedef void (__cdecl *Function)();
	reinterpret_cast<Function>(&__identifier("?bfmeWalkGE@@YAXXZ"))();
}
extern "C" void __identifier("?bfmeGo1038F@@YAXXZ")() throw(...);
static __forceinline void bfmeStepB991(void)
{
	typedef void (__cdecl *Function)();
	reinterpret_cast<Function>(&__identifier("?bfmeGo1038F@@YAXXZ"))();
}
void bfmeFinish991(void);

class BfmeA991
{
public:
	virtual void bfmeVA0991();
	virtual void bfmeVA1991();
	virtual void bfmeVA2991();
	virtual void bfmeVA3991();
	virtual void bfmeVA4991();
	virtual void bfmeStop991A();

	void bfmeGo991A();

	char m_bfmePad[0x1c0];
	char m_bfmeOn;
};

void BfmeA991::bfmeGo991A()
{
	if (m_bfmeOn) {
		bfmeStop991A();
		m_bfmeOn = 0;
	}

	bfmeStepA991();
	bfmeStepB991();
	bfmeFinish991();
}

class BfmeB991
{
public:
	virtual void bfmeVB0991();
	virtual void bfmeVB1991();
	virtual void bfmeTick991();

	char m_bfmePad[0x1c];
	int m_bfmeSlot;
};

class RenderInfoClass;
class W3DSmudgeManager
{
public:
	void render(RenderInfoClass &rinfo);
};

// Retail 0x012F9D88: use the existing data owner; retain the local pointee view.
extern class SmudgeManager *TheSmudgeManager;
extern int g_bfmeVal991;

void bfmeGo991B(int a)
{
	if (!reinterpret_cast<BfmeB991 *>(TheSmudgeManager))
		return;

	reinterpret_cast<W3DSmudgeManager *>(TheSmudgeManager)->render(*(RenderInfoClass *)a);
	reinterpret_cast<BfmeB991 *>(TheSmudgeManager)->bfmeTick991();
	reinterpret_cast<BfmeB991 *>(TheSmudgeManager)->m_bfmeSlot = g_bfmeVal991;
}

class BfmeDev991
{
public:
	virtual void bfmeVD0991();
	virtual void bfmeVD1991();
	virtual void bfmeVD2991();
	virtual void bfmeVD3991();
	virtual void bfmeVD4991();
	virtual void bfmeReset991(int a, int b);
};

extern "C" void __identifier("?readUntil@Rva007E32A0State@@QAE_NHH@Z")() throw(...);
class BfmeC991
{
public:
	char bfmeGo991C(int a, int b);
	__forceinline char bfmeSend991(int a, int b)
	{
		union { void (*symbol)(); char (BfmeC991::*member)(int a, int b); } call;
		call.symbol = &__identifier("?readUntil@Rva007E32A0State@@QAE_NHH@Z");
		return (this->*call.member)(a, b);
	}

	char m_bfmePad[4];
	BfmeDev991 *m_bfmeDev;
	int m_bfmeKind;
};

char BfmeC991::bfmeGo991C(int a, int b)
{
	if (m_bfmeKind == 6) {
		m_bfmeDev->bfmeReset991(0, 0);
		return bfmeSend991(a, b);
	}

	return 0;
}
