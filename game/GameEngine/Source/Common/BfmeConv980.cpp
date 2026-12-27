// stlport
// Open-BFME5 conversions.

// The lookup below is GameLogic::findObjectByID; GameLogicObjectLookup.h holds
// the declaration (its body stays in Thing/GameLogicFindObjectByID.cpp).
#include "Thing/GameLogicObjectLookup.h"

struct BfmeRecA980
{
	char m_bfmePad[0x2c];
	int m_bfmeVal;
};

struct BfmeRecB980
{
	char m_bfmePad[0x34];
	int m_bfmeVal;
};

class BfmeUseA980
{
public:
	void *bfmeApply980A(int a, int b);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000da8a@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeApply980A@BfmeUseA980@@QAEPAXHH@Z=?calcCostToBuild@ThingTemplate@@QBEHPBVPlayer@@H@Z")
};

class BfmeUseB980
{
public:
	void *bfmeApply980B(int a, int b);
};

extern "C" void __identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")() throw(...);
class BfmeFindA980
{
public:
	__forceinline BfmeUseA980 *bfmeFind980A(BfmeRecA980 *r)
	{
		union { void (*symbol)(); BfmeUseA980 * (BfmeFindA980::*member)(BfmeRecA980 *); } call;
		call.symbol = &__identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z");
		return (this->*call.member)(r);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00028560@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

class BfmeFindB980
{
public:
	__forceinline BfmeUseB980 *bfmeFind980B(BfmeRecB980 *r)
	{
		union { void (*symbol)(); BfmeUseB980 * (BfmeFindB980::*member)(BfmeRecB980 *); } call;
		call.symbol = &__identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z");
		return (this->*call.member)(r);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00028560@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
};

// Retail 0x012ef1d8: use the existing data owner; retain the local pointee view.
extern class ThingFactory *TheThingFactory;

extern "C" void __identifier("?bfmeAtVLH@BfmeVecVLH@@QAEPAUBfmeElemVLH@@H@Z")() throw(...);
class BfmeA980
{
public:
	void *bfmeGo980A(int a);
	__forceinline BfmeRecA980 *bfmeMake980A(int a)
	{
		union { void (*symbol)(); BfmeRecA980 * (BfmeA980::*member)(int); } call;
		call.symbol = &__identifier("?bfmeAtVLH@BfmeVecVLH@@QAEPAUBfmeElemVLH@@H@Z");
		return (this->*call.member)(a);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00025347@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.

	char m_bfmePad[0x10];
	int m_bfmeSlot;
};

void *BfmeA980::bfmeGo980A(int a)
{
	BfmeRecA980 *r = bfmeMake980A(a);

	if (r) {
		int slot = m_bfmeSlot;
		BfmeUseA980 *u = reinterpret_cast<BfmeFindA980 *>(TheThingFactory)->bfmeFind980A(r);

		if (u)
			return u->bfmeApply980A(slot, r->m_bfmeVal);
	}

	return 0;
}

class BfmeB980
{
public:
	void *bfmeGo980B(int a);
	__forceinline BfmeRecB980 *bfmeMake980B(int a)
	{
		union { void (*symbol)(); BfmeRecB980 * (BfmeB980::*member)(int); } call;
		call.symbol = &__identifier("?bfmeAtVLH@BfmeVecVLH@@QAEPAUBfmeElemVLH@@H@Z");
		return (this->*call.member)(a);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00025347@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.

	char m_bfmePad[0x10];
	int m_bfmeSlot;
};

void *BfmeB980::bfmeGo980B(int a)
{
	BfmeRecB980 *r = bfmeMake980B(a);

	if (r) {
		int slot = m_bfmeSlot;
		BfmeUseB980 *u = reinterpret_cast<BfmeFindB980 *>(TheThingFactory)->bfmeFind980B(r);

		if (u)
			return u->bfmeApply980B(slot, r->m_bfmeVal);
	}

	return 0;
}

class BfmeYC980
{
public:
	virtual void bfmeRun980C(int b);
};

class BfmeMgrC980
{
public:
	virtual void bfmeVM0980();
	virtual void bfmeVM1980();
	virtual void bfmeVM2980();
	virtual void bfmeVM3980();
	virtual void bfmeVM4980();
	virtual void bfmeVM5980();
	virtual void bfmeVM6980();
	virtual void bfmeVM7980();
	virtual void bfmeVM8980();
	virtual void bfmeVM9980();
	virtual void bfmeVM10980();
	virtual void bfmeVM11980();
	virtual void bfmeVM12980();
	virtual void bfmeVM13980();
	virtual void bfmeVM14980();
	virtual void bfmeVM15980();
	virtual void bfmeVM16980();
	virtual void bfmeVM17980();
	virtual void bfmeVM18980();
	virtual void bfmeVM19980();
	virtual void bfmeVM20980();
	virtual void bfmeVM21980();
	virtual void bfmeVM22980();
	virtual void bfmeVM23980();
	virtual void bfmeVM24980();
	virtual void bfmeVM25980();
	virtual BfmeYC980 *bfmeMake980C();
};

struct BfmeXC980
{
	char m_bfmePad[0x1fc];
	BfmeMgrC980 *m_contain;
};

struct BfmeArgC980
{
	char m_bfmePad[8];
	int m_bfmeKey;
};

// Retail's GameLogic singleton; only GameLogic.cpp defines it.  GameLogic
// comes from the GameLogicObjectLookup.h view included above.
extern GameLogic *TheGameLogic;

void __stdcall bfmeGo980C(BfmeArgC980 *a, int b)
{
	BfmeXC980 *x = reinterpret_cast<BfmeXC980 *>(
		TheGameLogic->findObjectByID(a->m_bfmeKey));

	if (!x)
		return;

	BfmeMgrC980 *m = x->m_contain;

	if (!m)
		return;

	m->bfmeMake980C()->bfmeRun980C(b);
}
