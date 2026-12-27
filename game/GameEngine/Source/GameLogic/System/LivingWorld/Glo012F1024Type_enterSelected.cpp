// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
//
// Open-BFME5: Glo012F1024Type::enterSelected, retail 0x003B3A00, 157 bytes.
// Same campaign-manager layout as step at 0x003B3900 (index +0xC, 32-byte
// entry vector +0x10). Address-derived method name: no caller recovered a
// source identifier.

#include "StringInline.h"

#include "../../../../Include/Common/ScalarTypes.h"

class Glo012F1024Item
{
public:
 void bfmeEnter(void);
 AsciiString name003A72F0(void);
 // Nothing defines this name; its pin is the five-byte ILT ?j_0000ca95@@YAXXZ, a matched
 // gen-thunk that pin_consistency routes to the body the call was byte-matched
 // against, so bind it there.
 #pragma comment(linker, "/alternatename:?name003A72F0@Glo012F1024Item@@QAE?AVAsciiString@@XZ=?j_0000ca95@@YAXXZ")
};

class Glo012F1024Entry
{
public:
	Glo012F1024Item *select(AsciiString *key);

	char m_bfmeBody[0x20];
};

class BfmeEntryVector
{
public:
	Int bfmeSize(void) const { return m_bfmeFinish - m_bfmeStart; }

	Glo012F1024Entry *m_bfmeStart;
	Glo012F1024Entry *m_bfmeFinish;
};

class Glo012F1028Sub
{
public:
	void bfmeNotify(void);
};

extern "C" void __identifier("?m@Gen_003bcb40@@QAEXH@Z")() throw(...);
class Glo012F1028Type
{
public:
	__forceinline void m(const AsciiString &name)
	{
		union { void (*symbol)(); void (Glo012F1028Type::*member)(const AsciiString &); } call;
		call.symbol = &__identifier("?m@Gen_003bcb40@@QAEXH@Z");
		(this->*call.member)(name);
	}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00030b3e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	char m_bfmeHead[0x28];
	Glo012F1028Sub *m_bfmeSub;
};

// Retail 0x012F1028 is EA's TheLivingWorldLogic (data_rows.csv owns
// ?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A, LivingWorldLogic.cpp); the
// Glo012F1028 spelling is only a pin nothing defines.
class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;
#define Glo012F1028 ( reinterpret_cast<Glo012F1028Type *>( TheLivingWorldLogic ) )

class Glo012F1024Type
{
public:
	void enterSelected(AsciiString *key);

private:
	char m_pad00[0x0C];
	Int m_bfmeIndex;
	BfmeEntryVector m_bfmeEntries;
};

// ?enterSelected@Glo012F1024Type@@QAEXPAVAsciiString@@@Z
void Glo012F1024Type::enterSelected(AsciiString *key)
{
	if (m_bfmeIndex < 0)
		return;

	if ((unsigned int)m_bfmeIndex >= (unsigned int)m_bfmeEntries.bfmeSize())
		return;

	Glo012F1024Entry *start = m_bfmeEntries.m_bfmeStart;
	Glo012F1024Item *item = start[m_bfmeIndex].select(key);
	if (item != 0)
	{
		Glo012F1028->m(item->name003A72F0());
		item->bfmeEnter();
		Glo012F1028->m_bfmeSub->bfmeNotify();
	}
}
