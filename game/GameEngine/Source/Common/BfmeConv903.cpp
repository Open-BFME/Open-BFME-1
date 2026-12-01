// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeFourLF@@YAXXZ=?j_00039900@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeOneLF@@YAXXZ=?j_0000a416@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeThreeLF@@YAXXZ=?j_0002795d@@YAXXZ")
#pragma comment(linker, "/alternatename:?bfmeTwoLF@BfmeGlobLF@@QAE_NXZ=?j_0003a5b7@@YAXXZ")
// Open-BFME5 conversions.

struct BfmeThingLB
{
	char m_bfmePad[0x18];
	char m_bfmeFlag;
};

class BfmeOwnerLB
{
public:
	bool bfmeTestLB(BfmeThingLB *b);
};

// Retail spelling of the kind-of test called below (body at 0x00132AE0 via
// the ILT at 0x0004250A, ledgered as
// ?isAnyKindOf@Thing@@QBE_NABV?$BitFlags@$0HE@@@@Z). BfmeOwnerLB/BfmeThingLB
// above stay spelled as they are: the ledger pins
// ?bfmeGoLB@@YAHPAVBfmeOwnerLB@@PAUBfmeThingLB@@@Z on them, so renaming
// either class would rename a defined function. The call passes the same
// single pointer; only the callee name changes. No body is declared here.
template <int N>
class BitFlags;

#define THING_TU_MEMBERS \
public: bool isAnyKindOf(const BitFlags<116> &mask) const;
#include "Thing/thing.h"
#undef THING_TU_MEMBERS

int bfmeGoLB(BfmeOwnerLB *a, BfmeThingLB *b)
{
	if (reinterpret_cast<const Thing *>(a)->isAnyKindOf(
		reinterpret_cast<const BitFlags<116> &>(*b))) {
		b->m_bfmeFlag = 1;
		return 0;
	}
	return 1;
}

struct BfmeNodeLC;

struct BfmeNodeLC
{
	char m_bfmePad[0xc];
	unsigned int m_bfmeBits;
	char m_bfmePad2[4];
	BfmeNodeLC *m_bfmeLink;
};

class BfmeKeyLC
{
public:
	BfmeNodeLC *bfmeFindLC();
};

void bfmeGoLC(BfmeKeyLC *k, unsigned int mask)
{
	if (k) {
		BfmeNodeLC *o = k->bfmeFindLC();
		if (o) {
			unsigned int m = mask;
			o->m_bfmeBits = o->m_bfmeBits | m;
			BfmeNodeLC *p = o->m_bfmeLink;
			if (p)
				p->m_bfmeBits = o->m_bfmeBits;
		}
	}
}

void bfmeGoLD(BfmeKeyLC *k, unsigned int mask)
{
	if (k) {
		BfmeNodeLC *o = k->bfmeFindLC();
		if (o) {
			unsigned int m = ~mask;
			o->m_bfmeBits = o->m_bfmeBits & m;
			BfmeNodeLC *p = o->m_bfmeLink;
			if (p)
				p->m_bfmeBits = o->m_bfmeBits;
		}
	}
}

class BfmeGlobLE
{
public:
	virtual void bfmeSlotLE00();
	virtual void bfmeSlotLE01();
	virtual void bfmeSlotLE02();
	virtual void bfmeSlotLE03();
	virtual void bfmeSlotLE04();
	virtual void bfmeSlotLE05();
	virtual void bfmeSlotLE06();
	virtual void bfmeSlotLE07();
	virtual void bfmeSlotLE08();
	virtual void bfmeSlotLE09();
	virtual void bfmeSlotLE10();
	virtual void bfmeSlotLE11();
	virtual void bfmeSlotLE12();
	virtual void bfmeSlotLE13();
	virtual void bfmeSlotLE14();
	virtual void bfmeSlotLE15();
	virtual void bfmeSlotLE16();
	virtual void bfmeActLE(int f);
	virtual void bfmeSlotLE18();
	virtual void bfmeSlotLE19();
	virtual void bfmeSlotLE20();
	virtual void bfmeSlotLE21();
	virtual void bfmeSlotLE22();
	virtual void bfmeSlotLE23();
	virtual void bfmeSlotLE24();
	virtual void bfmeSlotLE25();
	virtual void bfmeSlotLE26();
	virtual void bfmeSlotLE27();
	virtual void bfmeSlotLE28();
	virtual void bfmeSlotLE29();
	virtual void bfmeSlotLE30();
	virtual void bfmeSlotLE31();
	virtual void bfmeSlotLE32();
	virtual void bfmeSlotLE33();
	virtual void bfmeSlotLE34();
	virtual void bfmeSlotLE35();
	virtual void bfmeSlotLE36();
	virtual void bfmeSlotLE37();
	virtual void bfmeSlotLE38();
	virtual void bfmeSlotLE39();
	virtual void bfmeSlotLE40();
	virtual void bfmeSlotLE41();
	virtual void bfmeSlotLE42();
	virtual void bfmeSlotLE43();
	virtual void bfmeSlotLE44();
	virtual void bfmeSlotLE45();
	virtual bool bfmeCheckLE();
};

class LANAPI;
extern LANAPI *TheLAN;

void bfmeGoLE(void)
{
	if (TheLAN && reinterpret_cast<BfmeGlobLE *>(TheLAN)->bfmeCheckLE())
		reinterpret_cast<BfmeGlobLE *>(TheLAN)->bfmeActLE(1);
}

class BfmeGlobLF
{
public:
	bool bfmeTwoLF();
};

extern BfmeGlobLF *g_bfmeGlobLF;

void bfmeOneLF(void);
void bfmeThreeLF(void);
void bfmeFourLF(void);

void bfmeGoLF(void)
{
	bfmeOneLF();
	if (g_bfmeGlobLF && !g_bfmeGlobLF->bfmeTwoLF())
		bfmeThreeLF();
	else
		bfmeFourLF();
}
