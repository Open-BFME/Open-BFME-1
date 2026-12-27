// cl: /DNDEBUG /MD /EHsc
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:??0BfmeSubA@@QAE@ABV0@@Z=?set@?$StringBase@D@@QAEXABV1@@Z")
#pragma comment(linker, "/alternatename:??1BfmeSubA@@QAE@XZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")

// Open-BFME5: Glo012F1024Entry::bfmeStep, retail 0x003A7320, 62 bytes. The body
// carried only a machine byte-dump row; the pin naming it went in with
// Glo012F1024Type::step at 0x003B3900, which tail-jumps into it on the entry
// its index selects.
//
// The counter at +0x08 moves on by one and is written back before anything
// else looks at it. Past the limit at +0x18 it is pulled back to the limit and
// that is all; otherwise the item the new counter names is entered -- items of
// 0xDC bytes from the array at +0x0C.
//
// Both arms then notify the sub-object at +0x28 of the global at 0x012F1028,
// and the notification is written out twice rather than shared: it is a tail
// jump in each arm, so there is no frame here at all.

#include "../../Include/Common/ScalarTypes.h"

class User;

class BfmeIntVector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	int *m_bfmeBegin;
	int *m_bfmeEnd;
};

class BfmeElem4Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }
	User **bfmeAt(unsigned int index) const { return m_bfmeBegin + index; }
	User **bfmeBegin(void) const { return m_bfmeBegin; }

	User **m_bfmeBegin;
	User **m_bfmeEnd;
};

class BfmeElem16
{
public:
	char m_bfmeBody[0x10];
};

class BfmeElem16Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeElem16 *m_bfmeBegin;
	BfmeElem16 *m_bfmeEnd;
};

class BfmeElem20
{
public:
	char m_bfmeHead[0x10];
	unsigned char m_bfmeByte;
	char m_bfmeTail[0x03];
};

class BfmeElem20Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeElem20 *m_bfmeBegin;
	BfmeElem20 *m_bfmeEnd;
};

class BfmeFlag16
{
public:
	char m_bfmeHead[0x0C];
	unsigned char m_bfmeFlag;
	char m_bfmeTail[0x03];
};

class BfmeFlag16Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeFlag16 *m_bfmeBegin;
	BfmeFlag16 *m_bfmeEnd;
};

class BfmeFlag24
{
public:
	char m_bfmeHead[0x08];
	unsigned char m_bfmeFlag;
	char m_bfmeTail[0x0F];
};

class BfmeFlag24Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeFlag24 *m_bfmeBegin;
	BfmeFlag24 *m_bfmeEnd;
};

class BfmeFlag32
{
public:
	char m_bfmeHead[0x1C];
	unsigned char m_bfmeFlag;
	char m_bfmeTail[0x03];
};

class BfmeFlag32Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeFlag32 *m_bfmeBegin;
	BfmeFlag32 *m_bfmeEnd;
};

class BfmeElem8
{
public:
	char m_bfmeBody[0x08];
};

class BfmeElem8Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeElem8 *m_bfmeBegin;
	BfmeElem8 *m_bfmeEnd;
};

class BfmeElem12Rec
{
public:
	char m_bfmeBody[0x0C];
};

class BfmeElem12RecVector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeElem12Rec *m_bfmeBegin;
	BfmeElem12Rec *m_bfmeEnd;
};

class BfmeElem12
{
public:
	BfmeElem8Vector m_bfmeInner;
	char m_bfmeTail[0x04];
};

class BfmeElem12Vector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeElem12 *m_bfmeBegin;
	BfmeElem12 *m_bfmeEnd;
};

class BfmeSubA
{
public:
	BfmeSubA() : m_item(0) {}
	BfmeSubA(const BfmeSubA &other);
	~BfmeSubA();

private:
	void *m_item;
};

struct BfmeElem8Str
{
	int m_first;
	BfmeSubA m_name;
};

class BfmeElem8StrVector
{
public:
	unsigned int bfmeSize(void) const { return m_bfmeEnd - m_bfmeBegin; }

	BfmeElem8Str *m_bfmeBegin;
	BfmeElem8Str *m_bfmeEnd;
};

class Glo012F1024Item
{
public:
	void bfmeEnter(void);					// ILT 0x0000BC5D

	void j_0003152a(void);
	void j_000250d6(void);
	void j_0001eb9b(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001eb9b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?j_0001eb9b@Glo012F1024Item@@QAEXXZ=?j_0001eb9b@@YAXXZ")
	void j_0000df76(void);
	void j_00008053(void);
	void j_0000d1d4(void);
	void j_00010712(void);
	void j_0002d3e4(void);
	bool j_0000ca59(void);
	void j_0002a969(void);
	void j_00021f26(void);
	void j_0002eeec(void);
	void j_00015e42(void);
	void j_00019eca(void);
	void j_00040c32(void);
	void j_00036124(void);
	void j_00010bcc(void);

	char m_bfmeHead[0x08];
	BfmeElem8StrVector m_bfmeEarly;				// +0x08
	char m_bfmeHeadRest[0x38 - 0x10];
	BfmeIntVector m_bfmeItems;
	char m_bfmeMiddleA[0x44 - 0x40];
	BfmeElem4Vector m_bfmeNames;
	char m_bfmeMiddle[0x6C - 0x4C];
	BfmeElem20Vector m_bfmeTable;
	char m_bfmePad74[0x04];
	BfmeFlag32Vector m_bfmeFlag32;				// +0x78
	char m_bfmePad80[0x04];
	BfmeFlag24Vector m_bfmeFlag24;				// +0x84
	char m_bfmePad8C[0x04];
	BfmeElem20Vector m_bfmeFlag20;				// +0x90
	char m_bfmePad98[0x04];
	BfmeFlag16Vector m_bfmeFlag16;				// +0x9C
	char m_bfmePadA4[0x04];
	BfmeElem16Vector m_bfmeSpecs;				// +0xA8
	char m_bfmeMiddleB[0xB4 - 0xB0];
	BfmeElem16Vector m_bfmeQueue;
	char m_bfmeMiddleC[0xC0 - 0xBC];
	BfmeElem12Vector m_bfmeOuter;
	char m_bfmePadC8[0x04];
	BfmeElem12RecVector m_bfmeLate;				// +0xCC
	char m_bfmeTail[0xDC - 0xD4];
};

class Gen_003C02B0
{
public:
	void bfmeRemove(int value);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h

// Retail inlines this wrapper into StringBase<char> directly; declare just the
// StringBase<char> members it reaches (see build/whatif/wrapfix.py).
template <class T> class StringBase
{
	friend class AsciiString;
	friend class UnicodeString;
public:
	void set(const StringBase<T> &other);
private:
	void releaseBuffer();
};
class AsciiString
{
public:
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }
	operator int(void) const { return (int)this; }

	char *m_bfmeData;
};

class User : public Glo012F1024Item
{
public:
	AsciiString GetName(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0000ca95@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?GetName@User@@QAE?AVAsciiString@@XZ=?j_0000ca95@@YAXXZ")
};

extern "C" void __identifier("?bfmeGoDGE@@YGXPAX0@Z")() throw(...);
class BfmeGlobal_012f706c
{
public:
	__forceinline void bfmeGoDGE(void *a, void *b)
	{
		union { void (*symbol)(); void (BfmeGlobal_012f706c::*member)(void *, void *); } call;
		call.symbol = &__identifier("?bfmeGoDGE@@YGXPAX0@Z");
		(this->*call.member)(a, b);
	}
};

// Retail 0x012F706C: use the existing data owner; retain the local pointee view.
extern class LivingWorldManager *TheLivingWorldManager;

extern "C" void __identifier("?bfmeGoFGE@@YGXPAX00@Z")() throw(...);
extern "C" void __identifier("?bfmeReplenishPair@BfmeLivingWorldCampaignManager@@QAEXPAX00E@Z")() throw(...);
extern "C" void __identifier("?selectEntry@Glo012F1024Type@@QAEPAVGlo012F1024Item@@PAVAsciiString@@@Z")() throw(...);
class BfmeGlobal_012f1024
{
public:
	__forceinline void bfmeCall40F39(void *a, void *b, void *c, unsigned char d)
	{
		union { void (*symbol)(); void (BfmeGlobal_012f1024::*member)(void *, void *, void *, unsigned char); } call;
		call.symbol = &__identifier("?bfmeReplenishPair@BfmeLivingWorldCampaignManager@@QAEXPAX00E@Z");
		(this->*call.member)(a, b, c, d);
	}
	__forceinline void bfmeCall3426b(void *a, void *b, void *c)
	{
		union { void (*symbol)(); void (BfmeGlobal_012f1024::*member)(void *, void *, void *); } call;
		call.symbol = &__identifier("?bfmeGoFGE@@YGXPAX00@Z");
		(this->*call.member)(a, b, c);
	}
	__forceinline User *getUser(void *key)
	{
		union { void (*symbol)(); User * (BfmeGlobal_012f1024::*member)(void *); } call;
		call.symbol = &__identifier("?selectEntry@Glo012F1024Type@@QAEPAVGlo012F1024Item@@PAVAsciiString@@@Z");
		return (this->*call.member)(key);
	}
};

// Retail 0x012F1024: use the existing data owner; retain the local pointee view.
extern class LivingWorldCampaignManager *TheLivingWorldCampaignManager;

class Gen_003bcb40
{
public:
	void m(int value);
};

// Retail 0x012F1028 is EA's LivingWorldLogic *TheLivingWorldLogic (defined in
// GameLogic/LivingWorld/LivingWorldLogic.cpp); the Gen_* views below keep the
// methods this TU calls, so every use casts.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

class Rva0060D5E0
{
public:
	void go(void);
};

class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
#define g_Rva0060D5E0 ((Rva0060D5E0 *)TheLivingWorldManager)

class Gen_0060D600
{
public:
	void bfmeForward(void *value);
};

#define g_Gen0060D600 ((Gen_0060D600 *)TheLivingWorldManager)

class Rva0060D620
{
public:
	void go(void);
};

#define g_Rva0060D620 ((Rva0060D620 *)TheLivingWorldManager)

extern "C" void __identifier("?bfmeGo923G@@YGDPAX0@Z")() throw(...);
class Glo012F1028Sub
{
public:
	void bfmeNotify(void);					// ILT 0x0002DE89
	__forceinline void j_00019c36(BfmeSubA &name, int flag)
	{
		union { void (*symbol)(); void (Glo012F1028Sub::*member)(BfmeSubA &, int); } call;
		call.symbol = &__identifier("?bfmeGo923G@@YGDPAX0@Z");
		(this->*call.member)(name, flag);
	}
};

extern "C" void __identifier("?bfmeClear@Gen_003C1230@@QAEXXZ")() throw(...);
class Glo012F1028Type
{
public:
	char m_bfmeHead[0x28];
	Glo012F1028Sub *m_bfmeSub;				// +0x28
	__forceinline void j_00008c0b()
	{
		union { void (*symbol)(); void (Glo012F1028Type::*member)(); } call;
		call.symbol = &__identifier("?bfmeClear@Gen_003C1230@@QAEXXZ");
		(this->*call.member)();
	}
};

// The address-derived Glo012F1028 spelling is only a pin; read the defined name above.
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )


// ?j_0003152a@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_0003152a(void)
{
	BfmeSubA tmp;
	Glo012F1028Type *global = Glo012F1028;
	if (global->m_bfmeSub != 0)
	{
		for (unsigned int index = 0; index < m_bfmeEarly.bfmeSize(); ++index)
		{
			BfmeElem8Str *begin = m_bfmeEarly.m_bfmeBegin;
			tmp.BfmeSubA::BfmeSubA(*(BfmeSubA *)((char *)begin + index * 8 + 4));
			Glo012F1028Type *again = Glo012F1028;
			Glo012F1028Sub *sub = again->m_bfmeSub;
			sub->j_00019c36(tmp, 1);
		}
	}
}

// ?j_00008053@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00008053(void)
{
	for (unsigned int index = 0; index < m_bfmeItems.bfmeSize(); ++index)
		((Gen_003C02B0 *)TheLivingWorldLogic)->bfmeRemove((int)(m_bfmeItems.m_bfmeBegin + index));
}

// ?j_00040c32@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00040c32(void)
{
	for (unsigned int index = 0; index < m_bfmeQueue.bfmeSize(); ++index)
	{
		BfmeElem16 *position = m_bfmeQueue.m_bfmeBegin + index;
		reinterpret_cast<BfmeGlobal_012f706c *>(TheLivingWorldManager)->bfmeGoDGE(position, (char *)position + 4);
	}
}

// The three spec lists below each rebuild one kind of record and hand it to
// the global at 0x012F1028 (Rva003C2280Owner::append at 0x003C2280). Every
// field of a spec is read through an inline accessor: retail loads all three
// constructor arguments before the first push and copies the flag byte through
// a frame temporary, which is what an inline call returning `char` gives
// (plain field reads push the flag first and swap the scratch registers).
class Rva003C2280Item;
class Rva003C2280Owner
{
public:
	void append(const Rva003C2280Item *item);
};

struct BfmeRefVNG
{
	void *m_referent;
};

class BfmeRectVNE
{
public:
	BfmeRectVNE(unsigned w, unsigned h, char f);	// 0x003BBF70
	char m_bfmeBody[0x10];
};

class BfmeRectVNG
{
public:
	BfmeRectVNG(unsigned w, const BfmeRefVNG &ref, char f);	// 0x003BBB70
	char m_bfmeBody[0x10];
};

class BfmeRectVNH
{
public:
	BfmeRectVNH(unsigned w, const AsciiString &s, char f);	// 0x003BC090
	char m_bfmeBody[0x10];
};

// 16-byte records of the +0xA8 list.
struct BfmeSpecVNE
{
	int m_bfmeHead;
	unsigned int m_bfmeWidth;					// +0x04
	char m_bfmeFlag;						// +0x08
	char m_bfmePad09[3];
	unsigned int m_bfmeHeight;					// +0x0C

	unsigned int getWidth(void) const { return m_bfmeWidth; }
	unsigned int getHeight(void) const { return m_bfmeHeight; }
	char getFlag(void) const { return m_bfmeFlag; }
};

// 16-byte records of the +0x9C list (the flag byte j_0000ca59 tests).
struct BfmeSpecVNG
{
	int m_bfmeHead;
	unsigned int m_bfmeWidth;					// +0x04
	BfmeRefVNG m_bfmeRef;						// +0x08
	char m_bfmeFlag;						// +0x0C
	char m_bfmePad0D[3];

	unsigned int getWidth(void) const { return m_bfmeWidth; }
	const BfmeRefVNG &getRef(void) const { return m_bfmeRef; }
	char getFlag(void) const { return m_bfmeFlag; }
};

// 20-byte records of the +0x90 list.
struct BfmeSpecVNH
{
	int m_bfmeHead;
	unsigned int m_bfmeWidth;					// +0x04
	char m_bfmePad08[4];
	AsciiString m_bfmeName;						// +0x0C
	char m_bfmeFlag;						// +0x10
	char m_bfmePad11[3];

	unsigned int getWidth(void) const { return m_bfmeWidth; }
	const AsciiString &getName(void) const { return m_bfmeName; }
	char getFlag(void) const { return m_bfmeFlag; }
};

// ?j_00021f26@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00021f26(void)
{
	for (unsigned int index = 0; index < m_bfmeFlag16.bfmeSize(); ++index)
	{
		BfmeSpecVNG *begin = (BfmeSpecVNG *)m_bfmeFlag16.m_bfmeBegin;
		((Rva003C2280Owner *)Glo012F1028)->append((Rva003C2280Item *)new BfmeRectVNG(
			begin[index].getWidth(), begin[index].getRef(), begin[index].getFlag()));
	}
}

// ?j_0002eeec@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_0002eeec(void)
{
	for (unsigned int index = 0; index < m_bfmeFlag20.bfmeSize(); ++index)
	{
		BfmeSpecVNH *begin = (BfmeSpecVNH *)m_bfmeFlag20.m_bfmeBegin;
		((Rva003C2280Owner *)Glo012F1028)->append((Rva003C2280Item *)new BfmeRectVNH(
			begin[index].getWidth(), begin[index].getName(), begin[index].getFlag()));
	}
}

// ?j_00015e42@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00015e42(void)
{
	for (unsigned int index = 0; index < m_bfmeSpecs.bfmeSize(); ++index)
	{
		BfmeSpecVNE *begin = (BfmeSpecVNE *)m_bfmeSpecs.m_bfmeBegin;
		((Rva003C2280Owner *)Glo012F1028)->append((Rva003C2280Item *)new BfmeRectVNE(
			begin[index].getWidth(), begin[index].getHeight(), begin[index].getFlag()));
	}
}

struct BfmeVecVNF
{
	int m_bfme00;
	int m_bfme04;
	int m_bfme08;
};

class BfmeBoxVNF
{
public:
	BfmeBoxVNF(unsigned w, const BfmeVecVNF *v, float n, unsigned h, char f);	// 0x003BBD70
	char m_bfmeBody[0x20];
};

class Rva00064E90Tree
{
public:
	Rva00064E90Tree &operator=(const Rva00064E90Tree &other);
	char m_bfmeBody[0x08];
};

void j_00013abb(void);	// ILT 0x00013ABB -> 0x000650B0 -> tree operator= 0x00064E90

class Gen_00064110
{
public:
	void *m(void);
};

class BfmeRectVNI
{
public:
	BfmeRectVNI(unsigned w, char f);	// 0x003BC360
	char m_bfmeHead[0x0C];
	Rva00064E90Tree m_bfmeMap;				// +0x0C
	char m_bfmeTail[0x1C - 0x14];
};

// 32-byte records of the +0x78 list.
struct BfmeSpecVNF
{
	int m_bfmeHead;
	unsigned int m_bfmeWidth;					// +0x04
	BfmeVecVNF m_bfmeVec;						// +0x08
	float m_bfmeN;							// +0x14
	unsigned int m_bfmeHeight;					// +0x18
	char m_bfmeFlag;						// +0x1C
	char m_bfmePad1D[3];

	unsigned int getWidth(void) const { return m_bfmeWidth; }
	const BfmeVecVNF *getVec(void) const { return &m_bfmeVec; }
	float getN(void) const { return m_bfmeN; }
	unsigned int getHeight(void) const { return m_bfmeHeight; }
	char getFlag(void) const { return m_bfmeFlag; }
};

// 24-byte records of the +0x84 list.
struct BfmeSpecVNI
{
	int m_bfmeHead;
	unsigned int m_bfmeWidth;					// +0x04
	char m_bfmeFlag;						// +0x08
	char m_bfmePad09[3];
	Rva00064E90Tree m_bfmeMap;				// +0x0C
	char m_bfmeTail[0x18 - 0x14];

	unsigned int getWidth(void) const { return m_bfmeWidth; }
	char getFlag(void) const { return m_bfmeFlag; }
};

// ?j_0002a969@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_0002a969(void)
{
	for (unsigned int index = 0; index < m_bfmeFlag32.bfmeSize(); ++index)
	{
		BfmeSpecVNF *begin = (BfmeSpecVNF *)m_bfmeFlag32.m_bfmeBegin;
		((Rva003C2280Owner *)Glo012F1028)->append((Rva003C2280Item *)new BfmeBoxVNF(
			begin[index].getWidth(), begin[index].getVec(), begin[index].getN(),
			begin[index].getHeight(), begin[index].getFlag()));
	}

	for (BfmeSpecVNI *it = (BfmeSpecVNI *)m_bfmeFlag24.m_bfmeBegin; it != (BfmeSpecVNI *)m_bfmeFlag24.m_bfmeEnd; ++it)
	{
		BfmeRectVNI *node = new BfmeRectVNI(it->getWidth(), it->getFlag());
		Rva00064E90Tree *map = (Rva00064E90Tree *)((Gen_00064110 *)&it->m_bfmeMap)->m();
		union { void (*raw)(void); Rva00064E90Tree &(Rva00064E90Tree::*member)(const Rva00064E90Tree &); } assign;
		assign.raw = j_00013abb;
		(node->m_bfmeMap.*assign.member)(*map);
		((Rva003C2280Owner *)Glo012F1028)->append((Rva003C2280Item *)node);
	}
}

// ?j_0000ca59@Glo012F1024Item@@QAE_NXZ
bool Glo012F1024Item::j_0000ca59(void)
{
	for (unsigned int index = 0; index < m_bfmeFlag16.bfmeSize(); ++index)
		if (m_bfmeFlag16.m_bfmeBegin[index].m_bfmeFlag != 0)
			return true;

	for (unsigned int index = 0; index < m_bfmeFlag20.bfmeSize(); ++index)
		if (m_bfmeFlag20.m_bfmeBegin[index].m_bfmeByte != 0)
			return true;

	for (unsigned int index = 0; index < m_bfmeFlag32.bfmeSize(); ++index)
		if (m_bfmeFlag32.m_bfmeBegin[index].m_bfmeFlag != 0)
			return true;

	for (unsigned int index = 0; index < m_bfmeFlag24.bfmeSize(); ++index)
		if (m_bfmeFlag24.m_bfmeBegin[index].m_bfmeFlag != 0)
			return true;

	return false;
}

// ?j_0002d3e4@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_0002d3e4(void)
{
	for (unsigned int index = 0; index < m_bfmeTable.bfmeSize(); ++index)
	{
		reinterpret_cast<BfmeGlobal_012f1024 *>(TheLivingWorldCampaignManager)->bfmeCall40F39(
			(char *)(m_bfmeTable.m_bfmeBegin + index) + 4,
			(char *)(m_bfmeTable.m_bfmeBegin + index) + 0x0C,
			(char *)(m_bfmeTable.m_bfmeBegin + index) + 8,
			(m_bfmeTable.m_bfmeBegin + index)->m_bfmeByte);
	}
}

// ?j_00019eca@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00019eca(void)
{
	for (unsigned int index = 0; index < m_bfmeNames.bfmeSize(); ++index)
	{
		User *user = reinterpret_cast<BfmeGlobal_012f1024 *>(TheLivingWorldCampaignManager)->getUser(m_bfmeNames.bfmeBegin() + index);
		if (user != 0)
		{
			((Gen_003bcb40 *)TheLivingWorldLogic)->m(user->GetName());
			user->bfmeEnter();
		}
	}
}

// ?j_00010bcc@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00010bcc(void)
{
	for (unsigned int index = 0; index < m_bfmeLate.bfmeSize(); ++index)
	{
		BfmeElem12Rec *position = m_bfmeLate.m_bfmeBegin + index;
		reinterpret_cast<BfmeGlobal_012f1024 *>(TheLivingWorldCampaignManager)->bfmeCall3426b(position, (char *)position + 4, (char *)position + 8);
	}
}

// ?j_00036124@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_00036124(void)
{
	if (m_bfmeOuter.bfmeSize() != 0)
	{
		g_Rva0060D5E0->go();

		for (unsigned int outer = 0; outer < m_bfmeOuter.bfmeSize(); ++outer)
		{
			BfmeElem12 *element = m_bfmeOuter.m_bfmeBegin + outer;
			for (unsigned int inner = 0; inner < element->m_bfmeInner.bfmeSize(); ++inner)
				g_Gen0060D600->bfmeForward(element->m_bfmeInner.m_bfmeBegin + inner);
		}

		g_Rva0060D620->go();
	}
}

class Glo012F1024Entry
{
public:
	void bfmeStep(void);

private:
	char m_bfmeHeadA[0x08];
	Int m_bfmeIndex;					// +0x08
	Glo012F1024Item *m_bfmeItems;				// +0x0C
	char m_bfmeHeadB[0x18 - 0x10];
	Int m_bfmeLimit;					// +0x18
};

// ?bfmeEnter@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::bfmeEnter(void)
{
	j_0003152a();
	j_000250d6();
	j_0001eb9b();
	j_0000df76();
	j_00008053();
	j_0000d1d4();
	j_00010712();
	j_0002d3e4();

	if (j_0000ca59())
		Glo012F1028->j_00008c0b();

	j_0002a969();
	j_00021f26();
	j_0002eeec();
	j_00019eca();
	j_00040c32();
	j_00036124();
	j_00010bcc();
}

// ?bfmeStep@Glo012F1024Entry@@QAEXXZ
void Glo012F1024Entry::bfmeStep(void)
{
	Int index = m_bfmeIndex + 1;
	Int limit = m_bfmeLimit;

	m_bfmeIndex = index;

	if (index > limit)
	{
		m_bfmeIndex = limit;
		Glo012F1028->m_bfmeSub->bfmeNotify();
	}
	else
	{
		m_bfmeItems[index].bfmeEnter();
		Glo012F1028->m_bfmeSub->bfmeNotify();
	}
}
