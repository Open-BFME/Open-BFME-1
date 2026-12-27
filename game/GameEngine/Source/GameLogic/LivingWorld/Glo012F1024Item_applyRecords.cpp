// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// stlport
//
// Retail 0x003AD560 (548 bytes, thiscall). Walks the 0x28-byte records at +0x14
// and hands each one to the living world object at 0x012F1028: by its first name
// when it has one, otherwise by its second name, otherwise by its position.
// Reached through ILT 0x000250D6, whose pin gives this body its name.

#include <vector>
#include "StringInline.h"

typedef unsigned int UnsignedInt;

// The empty destructor emits nothing. It makes the compiler push the arguments
// in front of a by-value pair one at a time, as retail does.
// class-gate: allow ICoord2D BFME's user copy constructor and empty destructor, absent from the canonical header, decide the argument push order here
struct ICoord2D
{
	ICoord2D() {}
	ICoord2D(const ICoord2D &that) : x(that.x), y(that.y) {}
	~ICoord2D() {}
	int x;
	int y;
};

struct Rva003BDA10Pair
{
	int first;
	int second;
};

// Retail tests the 16-bit length in the string header through a zero-extended read.
struct AsciiStringHeader
{
	int m_references;
	unsigned short m_length;
};

static inline int textLength(const AsciiString &text)
{
	const AsciiStringHeader *header = *(const AsciiStringHeader *const *)&text;
	return header ? header->m_length : 0;
}

static inline bool hasText(const AsciiString &text) { return textLength(text) != 0; }
static inline bool hasNoText(const AsciiString &text) { return textLength(text) == 0; }


// The body at 0x003AC9D0 is shared with this accessor.
class AnimateWindow
{
public:
	ICoord2D getEndPos();
};

class Rec003AD560
{
public:
	AsciiString getAt18();				// 0x003AD230
	AsciiString getAt08();			// 0x003AD1D0
	AsciiString getAt04();			// 0x003AD1A0
	AsciiString getAt0C();			// 0x003AD200
	AnimateWindow &getCoord() { return *(AnimateWindow *)this; }
	bool isDirect() const { return m_flag1D; }

	char m_pad00[0x1C];
	bool m_flag1C;							// +0x1C
	bool m_flag1D;							// +0x1D
	Rva003BDA10Pair m_pair;					// +0x20
};

class Rec003AD560Vector : public _STL::vector<Rec003AD560>
{
};

extern "C" void __identifier("?rva003BD9C0@Glo012F1028Type@@QAEXPAXPAURva003BDA10String@@0@Z")() throw(...);
extern "C" void __identifier("?run@Rva003C0E40@@QAEXH@Z")() throw(...);
class Glo012F1028Type
{
public:
	void *getSub() const { return m_sub; }
	__forceinline void runInt(const AsciiString &target)
	{
		union { void (*symbol)(); void (Glo012F1028Type::*member)(const AsciiString &); } call;
		call.symbol = &__identifier("?run@Rva003C0E40@@QAEXH@Z");
		(this->*call.member)(target);
	} // 0x003C0E40
	void addPair(ICoord2D pair, const AsciiString &first, bool flag,
		const AsciiString &second);			// 0x003C1DD0
	__forceinline void call36264(const AsciiString &first, const AsciiString &second, const Rva003BDA10Pair &pair)
	{
		union { void (*symbol)(); void (Glo012F1028Type::*member)(const AsciiString &, const AsciiString &, const Rva003BDA10Pair &); } call;
		call.symbol = &__identifier("?rva003BD9C0@Glo012F1028Type@@QAEXPAXPAURva003BDA10String@@0@Z");
		(this->*call.member)(first, second, pair);
	} // 0x003BD9C0
	void call1713E(const ICoord2D &position, const AsciiString &name,
		const Rva003BDA10Pair &pair);		// 0x003BDA10

	char m_head[0x28];
	void *m_sub;						// +0x28
};

class LivingWorldLogic;
extern LivingWorldLogic *TheLivingWorldLogic;

class Glo012F1024Item
{
public:
	void j_000250d6(void);

private:
	char m_head[0x14];
	Rec003AD560Vector m_recs;	// +0x14
};

void Glo012F1024Item::j_000250d6(void)
{
	Glo012F1028Type *&global = *(Glo012F1028Type **)&TheLivingWorldLogic;
	if (global->getSub())
		for (UnsignedInt index = 0; index < m_recs.size(); ++index) {
			Rec003AD560 &record = m_recs[index];
			if (hasText(record.getAt18())) {
				if (record.isDirect())
					global->runInt(record.getAt08());
				else {
					bool flag;
					global->addPair(record.getCoord().getEndPos(), record.getAt18(),
						(flag = record.m_flag1C), record.getAt08());
				}
			} else if (!hasNoText(record.getAt04()))
				global->call36264(record.getAt04(), record.getAt0C(),
					record.m_pair);
			else
				global->call1713E(record.getCoord().getEndPos(), record.getAt0C(),
					record.m_pair);
		}
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?addPair@Glo012F1028Type@@QAEXUICoord2D@@ABVAsciiString@@_N1@Z=?add@Gen_003BEBA0@@QAEXUBfmePairWI@@ABVAsciiStringWI@@_N1@Z")
#pragma comment(linker, "/alternatename:?call1713E@Glo012F1028Type@@QAEXABUICoord2D@@ABVAsciiString@@ABURva003BDA10Pair@@@Z=?rva003BDA10@Glo012F1028Type@@QAEXPAURva003BDA10Pair@@PAURva003BDA10String@@PAX@Z")
#pragma comment(linker, "/alternatename:?getAt04@Rec003AD560@@QAE?AVAsciiString@@XZ=?j_000279b7@@YAXXZ")
#pragma comment(linker, "/alternatename:?getAt08@Rec003AD560@@QAE?AVAsciiString@@XZ=?j_0002b3e6@@YAXXZ")
#pragma comment(linker, "/alternatename:?getAt0C@Rec003AD560@@QAE?AVAsciiString@@XZ=?j_0004959e@@YAXXZ")
#pragma comment(linker, "/alternatename:?getAt18@Rec003AD560@@QAE?AVAsciiString@@XZ=?j_0001c792@@YAXXZ")
