// cl: /DNDEBUG /MD /EHsc
// TBuff (EA's name: ea_evidence TBuff::TBuff at 0x006DB470, vtable
// ??_7TBuff@@6B@ and the matched TBuff::xfer slot).
// Retail 0x006DABB0 (92 bytes). Private virtual destructor (??1TBuff@@EAE@XZ): derived vtable 0x0111E134,
// unregister through global 0x012EF4F0, decrement instance count 0x012F801C,
// then base vtable 0x01073744. Scalar deleting dtor at 0x006DB540 calls this.
// Twin constructor is 0x006DB470 (same vtable and counter), 160 bytes: it
// takes a source object and an int, zeroes its state, and copies the source's
// flag (+0x3B1), scale and three-word position when a source is given.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?Rva006DAD20Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?name@Rva006DAC30Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?xfer@TBuff@@UAEXPAVXfer@@@Z")() throw(...);

extern int g_012F801C;


class TBuff;

void __stdcall bfmeGo921E(void *);

class Manager012EF4F0
{
};

extern Manager012EF4F0 *g_012EF4F0;

class Rva006DABB0Base
{
public:
	virtual ~Rva006DABB0Base() {}
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

#include "../../../../Libraries/Include/Lib/Coord3D.h"

// The source is a Drawable: its calls are Drawable::getScale (ILT 0x0003939C)
// and Drawable::getPosition (ILT 0x0004B12D).
class Drawable
{
public:
	float getScale() const;
	const Coord3D *getPosition() const;

	unsigned char m_unmodelled_000[0x3B1];
	unsigned char m_flag3B1;
};

// The copied position is one member object: retail zeroes it inside the
// constructor's initialisation, before its EH state store.
struct Rva006DABB0Position : public Coord3D
{
	Rva006DABB0Position() { *(int *)&x = 0; *(int *)&y = 0; *(int *)&z = 0; }
	Rva006DABB0Position &operator=(const Coord3D &that)
	{
		*(Coord3D *)this = that;
		return *this;
	}
};

class TBuff : public Rva006DABB0Base
{
public:
	TBuff(Drawable *src, int extra);

private:
	virtual ~TBuff();

public:

	int m_04;
	int m_08;
	int m_0C;
	unsigned char m_10;
	unsigned char m_unmodelled_011[0x44 - 0x11];
	unsigned char m_44;
	Rva006DABB0Position m_48;
	float m_54;
	BFME_TABLE_SLOT( tableSlot01, Rva006DABB0Base, "?Rva006DAD20Noop@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, Rva006DABB0Base, "?name@Rva006DAC30Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva006DABB0Base, "?xfer@TBuff@@UAEXPAVXfer@@@Z" )
};

TBuff::TBuff(Drawable *src, int extra)
	: m_04(extra), m_08(0), m_0C(0), m_10(0), m_44(0), m_54(1.0f)
{
	if (src)
	{
		m_44 = src->m_flag3B1;
		m_54 = src->getScale();
		m_48 = *src->getPosition();
	}
	++g_012F801C;
}

TBuff::~TBuff()
{
	if (g_012EF4F0)
	{
		union { void (__stdcall *fn)(void *); void (Manager012EF4F0::*mem)(TBuff *); } u;
		u.fn = &bfmeGo921E;
		(g_012EF4F0->*u.mem)(this);
	}
	--g_012F801C;
}

// Globals this unit owns, read from the retail image.
// retail 0x012F801C: reference counter in zero-initialised data
extern "C" unsigned int __identifier("?g_012F801C@@3HA") = 0;
