// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeCalcEBH@BfmeThingEBH@@QAEMM@Z=?j_0001feec@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallEBC@BfmeOwnerEBC@@QAEXXZ=?j_0003c740@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeCallEBD@BfmeSubEBD@@QAEXXZ=?clear@?$_Rb_tree@HU?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@U?$_Select1st@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVGameSpyGroupRoom@@@_STL@@@2@@_STL@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeOneEBF@BfmeThingEBF@@QAEXXZ=?bfmeReset@Gen_0045C1D0@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeOneEBG@BfmeThingEBG@@QAEXXZ=?j_00026684@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTwoEBF@@YAXXZ=?clearMarkers0045C8A0@View@@QAEXXZ")
class BfmeOwnerEBC
{
public:
	void bfmeCallEBC();
};

struct BfmeThingEBC
{
	void bfmeGoEBC(void *unused);
	unsigned char m_bfmeHead[0x21];
	char m_bfmeFlag;
};

void BfmeThingEBC::bfmeGoEBC(void *unused)
{
	((BfmeOwnerEBC *)((char *)this - 0x1c))->bfmeCallEBC();
	m_bfmeFlag = 1;
}

class BfmeSubEBD
{
public:
	void bfmeCallEBD();
};

struct BfmeThingEBD
{
	void bfmeGoEBD();
	unsigned char m_bfmeHead[0x18];
	BfmeSubEBD m_bfmeSub;
	unsigned char m_bfmePad[0x4f];
	char m_bfmeFlag;
};

void BfmeThingEBD::bfmeGoEBD()
{
	m_bfmeSub.bfmeCallEBD();
	m_bfmeFlag = 0;
}

extern "C" void __identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z")() throw(...);
class BfmeGlobEBE
{
public:
	__forceinline void *bfmeLookEBE(void *p)
	{
		union { void (*symbol)(); void * (BfmeGlobEBE::*member)(void *); } call;
		call.symbol = &__identifier("?findObjectByID@GameLogic@@QAEPAVObject@@H@Z");
		return (this->*call.member)(p);
	}
};

// retail global at 0x012F0898 is EA's `GameLogic *TheGameLogic`, defined once in
// game/GameEngine/Source/GameLogic/System/GameLogic.cpp.  Only the symbol name
// matters here; BfmeGlobEBE is this TU's view of the pointee.
class GameLogic;
extern GameLogic *TheGameLogic;

static inline BfmeGlobEBE *bfmeGlobEBE()
{
	return (BfmeGlobEBE *)TheGameLogic;
}

struct BfmeThingEBE
{
	void *bfmeGoEBEa();
	void *bfmeGoEBEb();
	unsigned char m_bfmeHead[0x20];
	void *m_bfmeP;
};

void *BfmeThingEBE::bfmeGoEBEa()
{
	void *p = m_bfmeP;
	if (p)
		return bfmeGlobEBE()->bfmeLookEBE(p);
	return 0;
}

void *BfmeThingEBE::bfmeGoEBEb()
{
	void *p = m_bfmeP;
	if (p)
		return bfmeGlobEBE()->bfmeLookEBE(p);
	return 0;
}

void bfmeTwoEBF();

struct BfmeThingEBF
{
	void bfmeGoEBF();
	void bfmeOneEBF();
	unsigned char m_bfmeHead[0x74];
	char m_bfmeFlag;
};

void BfmeThingEBF::bfmeGoEBF()
{
	bfmeOneEBF();
	bfmeTwoEBF();
	m_bfmeFlag = 0;
}

extern "C" void __identifier("?s4Second@@YAXXZ")() throw(...);
static __forceinline void bfmeTwoEBG()
{
    typedef void (__cdecl *Function)();
    reinterpret_cast<Function>(&__identifier("?s4Second@@YAXXZ"))();
}

struct BfmeThingEBG
{
	BfmeThingEBG *bfmeGoEBG();
	void bfmeOneEBG();
};

BfmeThingEBG *BfmeThingEBG::bfmeGoEBG()
{
	bfmeOneEBG();
	bfmeTwoEBG();
	return this;
}

struct BfmeHeldEBH
{
	unsigned char m_bfmeHead[0x28];
	float m_bfmeX;
};

struct BfmeThingEBH
{
	void bfmeGoEBH();
	float bfmeCalcEBH(float v);
	unsigned char m_bfmeHead[4];
	BfmeHeldEBH *m_bfmeP;
	float m_bfmeF;
};

void BfmeThingEBH::bfmeGoEBH()
{
	m_bfmeF = bfmeCalcEBH(m_bfmeP->m_bfmeX);
}
