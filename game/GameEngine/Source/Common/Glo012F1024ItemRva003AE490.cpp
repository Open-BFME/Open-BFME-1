// Glo012F1024Item, retail 0x003AE490, 288 bytes.
// Hands every 32-byte entry of the vector at +0x2C to the object behind the
// global at 0x012F1028: three strings, a position, a flag and a float.
// None of the names is known, so all of them are derived from addresses.
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#include <vector>
#include "ascii_string.h"
#include "../../../Libraries/Include/Lib/ICoord2D.h"

typedef int Int;
typedef float Real;
typedef bool Bool;

struct Glo012F1024Item32
{
	AsciiString rva003AD3B0() const;
	AsciiString rva003AD3E0() const;
	AsciiString rva003AD410() const;
	Bool getFlag10() const { return m_flag10; }
	Real getValue1C() const { return m_value1C; }

private:
	char m_pad00[0x10];
	Bool m_flag10;
	char m_pad14[8];
	Real m_value1C;
};

extern "C" void __identifier( "?getStartPos@AnimateWindow@@QAE?AUICoord2D@@XZ" )() throw( ... );
// The matched body behind this call, still filed under another name.
typedef ICoord2D ( Glo012F1024Item32::*rva003ACA10BodyFn )() const;
static __forceinline rva003ACA10BodyFn rva003ACA10Body()
{
	union { void ( *symbol )(); rva003ACA10BodyFn member; } call;
	call.symbol = &__identifier( "?getStartPos@AnimateWindow@@QAE?AUICoord2D@@XZ" );
	return call.member;
}

class Glo012F1028Type
{
public:
	Bool rva003C0250(const AsciiString &third, const ICoord2D &position, Bool flag,
		const AsciiString &second, const AsciiString &first, Real value);
};
extern "C" Glo012F1028Type *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define Glo012F1028 __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")

class Glo012F1024Item
{
public:
	void j_0000df76(void);

private:
	static __forceinline void show(const Glo012F1024Item32 &entry, const AsciiString &third,
		const AsciiString &second, const AsciiString &first)
	{
		Glo012F1028->rva003C0250(third, (entry.*rva003ACA10Body())(), entry.getFlag10(), second, first,
			entry.getValue1C());
	}

	char m_pad00[0x2C];
	_STL::vector<Glo012F1024Item32> m_entries;
};

// ?j_0000df76@Glo012F1024Item@@QAEXXZ
void Glo012F1024Item::j_0000df76(void)
{
	for (unsigned int i = 0; i < m_entries.size(); ++i)
	{
		const Glo012F1024Item32 &entry = m_entries[i];
		show(entry, entry.rva003AD3B0(), entry.rva003AD3E0(), entry.rva003AD410());
	}
}
