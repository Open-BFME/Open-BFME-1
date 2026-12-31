// cl: /Igame/Libraries/Source/WWVegas/WWLib
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeGet1052@BfmeE1052@@QAEHXZ=?j_00020824@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeHas1052@BfmeTab1052@@QAEDHH@Z=?j_0001da34@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeReg1052@BfmeN1052@@QAEXPAHP6AXXZ@Z=?update@Rva00592D60Owner@@QAEXHH@Z")
#pragma comment(linker, "/alternatename:?bfmeStep1052@BfmeSubF1052@@QAEXXZ=?j_000107c6@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTail1052@BfmeL1052@@QAEXPAUBfmeM1052@@@Z=?j_0004115a@@YAXXZ")
#pragma comment(linker, "/alternatename:_bfmeHook1052=?j_0003695d@@YAXXZ")
// Open-BFME5 conversions.

class BfmeTab1052
{
public:
	char bfmeHas1052(int a, int v);
};

struct BfmeD1052
{
	char m_bfmePad[0x118];
	BfmeTab1052 m_bfmeTab;
};

class BfmeE1052
{
public:
	int bfmeGet1052(void);
};

class BfmeC1052
{
public:
	char bfmeGo1052C(int a, int b);
};

char BfmeC1052::bfmeGo1052C(int a, int b)
{
	BfmeD1052 *d = *(BfmeD1052 **)((char *)this - 0x1c);
	int v = (*(BfmeE1052 **)((char *)this - 0x18))->bfmeGet1052();

	return (char)(d->m_bfmeTab.bfmeHas1052(a, v) != 0);
}

class BfmeSubF1052
{
public:
	virtual void bfmeVS01052();
	virtual void bfmeVS11052();
	virtual void bfmeVS21052();
	virtual void bfmeTick1052();
	void bfmeStep1052(void);
};

struct BfmeG1052
{
	char m_bfmePad[0x18];
	int m_bfme18;
};

#include "../../Include/Common/Enums/SlotState.h"









#include "../../../Libraries/Source/string/StringBase.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/UnicodeString.h
#include "../../../Libraries/Source/WWVegas/WWLib/unicode_string.h"
inline UnicodeString::UnicodeString(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short> *)&that); }
inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
struct GameSlotConnectInfo
{
	unsigned int m_ip;
	unsigned short m_port;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameNetwork/GameInfo.h
class GameSlot
{
public:
	void setState(SlotState state, UnicodeString name,
		const GameSlotConnectInfo *connectInfo);
};

class BfmeF1052
{
public:
	char bfmeGo1052F(BfmeG1052 *p, int v);
	char bfmeSetSlot1052(GameSlot *slot, int state, UnicodeString *name);

	char m_bfmePad[0x16c];
	BfmeSubF1052 m_bfmeSub;
};

char BfmeF1052::bfmeGo1052F(BfmeG1052 *p, int v)
{
	p->m_bfme18 = v;
	m_bfmeSub.bfmeStep1052();
	m_bfmeSub.bfmeTick1052();
	return 1;
}

char BfmeF1052::bfmeSetSlot1052(GameSlot *slot, int state,
	UnicodeString *name)
{
	GameSlotConnectInfo connectInfo = { 0, 0 };
	GameSlot *target = slot;
	target->setState((SlotState)state, *name, &connectInfo);
	m_bfmeSub.bfmeStep1052();
	m_bfmeSub.bfmeTick1052();
	return 1;
}

class BfmeI1052
{
};

// Retail body at 0x007E8900 is BfmeThingRF::bfmeGoRF; declared here (no real
// header owns it) so this call spells its defining mangled name.
class BfmeThingRF
{
public:
	void *bfmeGoRF(void *name, void *fallback);
};

extern const char g_feslTransactionIdKey[4];

class BfmeH1052
{
public:
	void bfmeGo1052H(BfmeI1052 *p);
	void bfmeDo1052(int a, BfmeI1052 *p, int r);
};

void BfmeH1052::bfmeGo1052H(BfmeI1052 *p)
{
	bfmeDo1052(0, p, (int)(long)reinterpret_cast<BfmeThingRF *>(p)->bfmeGoRF(const_cast<char *>(g_feslTransactionIdKey), 0));
}

extern "C" void bfmeHook1052(void);

struct BfmeM1052
{
	char m_bfmePad[0xc];
	int m_bfmeVal;
	char m_bfmePad2[4];
	char m_bfmeFlag;
};

class BfmeN1052
{
public:
	void bfmeReg1052(int *p, void (*fn)(void));
};

// Retail 0x012f4b98: use the existing data owner; retain the local pointee view.
extern class AptPalantir *TheAptPalantir;

class BfmeL1052
{
public:
	void bfmeGo1052L(BfmeM1052 *p);
	void bfmeTail1052(BfmeM1052 *p);

	char m_bfmePad[0x44];
	char m_bfmeFlag;
};

void BfmeL1052::bfmeGo1052L(BfmeM1052 *p)
{
	reinterpret_cast<BfmeN1052 *>(TheAptPalantir)->bfmeReg1052(&p->m_bfmeVal, bfmeHook1052);
	m_bfmeFlag = p->m_bfmeFlag;
	bfmeTail1052(p);
}
