// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// Retail 0x006D51B0. The owner stores a ref-counted 0x3c-byte texture, whose
// shared base constructor is retail 0x0090CF90 (250B). That base is the same
// GenBase009EB7D0-derived shape game/GameEngine/Source/Common/
// BfmeThreeHundredThirtyEight.cpp already carries for BfmeThingSJ (m_bfme14,
// StringClass m_bfmeName, Gen_00920A20 m_bfmeData, m_bfme30/34/38): here the
// four trailing fields are default (0, StringClass(""), Gen_00920A20(0), 0,
// mip, 0) and the body additionally heap-allocates a Rva0090C2F0Inner (the
// 0x48-byte object game/GameEngine/Source/Common/Rva0090C2F0Go.cpp's go()
// method already operates on) and calls go(width,height,mip,pool,
// renderTarget,reducible,0) on it before returning. m_refBits is
// GenBase009EB7D0's own m_flags dword (offset+4) reused as a [refcount:16]
// field by every caller in this family.

#include "wwstring.h"
#include "../../../Include/Common/bfme_table_slot.h"

extern "C" void __identifier("?bfmeGo1035G@BfmeG1035@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?bfmeMakeGR@BfmeHostGR@@QAEXXZ")() throw(...);
extern "C" void __identifier("?rva0090c570@Rva0090C570Outer@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo937B@BfmeThing937B@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva0044F360Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?Rva0090C5F0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva0090C600Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo911E@BfmeThing911E@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ")() throw(...);
extern "C" void __identifier("?ready@Rva009EB940Receiver@@QAE_NXZ")() throw(...);
extern "C" void __identifier("?method@Rva009EB8A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeGo1024E@BfmeE1024@@QAEXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0044f300@@QAEIXZ")() throw(...);
extern "C" void __identifier("?bytes@Rva0090C5C0TextureBytes@@QBEIXZ")() throw(...);
extern "C" void __identifier("?invoke@Rva0090C610@@QAEXI@Z")() throw(...);
extern "C" void __identifier("?value@Rva0044F310False@@QAE_NXZ")() throw(...);

extern "C" void __identifier("?Apply@Rva0090C280@@UAEXI@Z")() throw(...);
extern "C" void __identifier("?bfmeGo927E@BfmeThing927E@@QAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Rva0090C3A0Noop@@YAXXZ")() throw(...);

class GenBase009EB7D0
{
public:
	BFME_TABLE_BASE
	virtual void render0() = 0;
	virtual void render1() = 0;
	virtual void render2() = 0;
	virtual void render3() = 0;
	virtual void render4() = 0;
	virtual void render5() = 0;
	virtual void render6() = 0;
	virtual void render7() = 0;
	virtual void render8() = 0;
	virtual ~GenBase009EB7D0();
	virtual void render10() = 0;
	virtual void render11() = 0;
	virtual void render12() = 0;
	virtual void render13() = 0;
	virtual void render14() = 0;
	virtual void render15() = 0;
	virtual void render16() = 0;
	GenBase009EB7D0();

	unsigned int m_refBits;
	unsigned int m_zero08;
	unsigned int m_zero0c;
	unsigned int m_zero10;
};

class Gen_00920A20
{
public:
	Gen_00920A20(int mode);

	int m_bfmeA;
	int m_bfmeB;
	int m_bfmeC;
	int m_bfmeD;
	int m_bfmeE;
};

// The heap-allocated inner object retail's texture-base ctor constructs
// in-place (operator new(0x48) + raw field stores, inlined here rather than
// called out of line): same layout as Rva0090C2F0Go.cpp's Rva0090C2F0Inner,
// with a constructor added for this TU's own inline use.
class Rva0090C2F0Inner
{
public:
	Rva0090C2F0Inner()
	{
		m_04 = 0;
		m_08 = 0;
		m_0C = 0;
		m_10 = 0;
		m_14 = 0;
		m_18 = 0;
		m_1C = 0;
		m_20 = 0;
		m_24 = 1;
		m_28 = 1;
		m_2C = 1;
		m_30 = 1;
		m_34 = 0;
		m_38 = 0;
		m_3C = 0;
		m_40 = 2;
		m_44 = 0;
	}

	BFME_TABLE_BASE
	BFME_TABLE_SLOT( filter0, Rva0090C2F0Inner, "?Apply@Rva0090C280@@UAEXI@Z" )
	BFME_TABLE_SLOT( filter1, Rva0090C2F0Inner, "?bfmeGo927E@BfmeThing927E@@QAEPAXI@Z" )
	BFME_TABLE_SLOT( filter2, Rva0090C2F0Inner, "?Rva0090C3A0Noop@@YAXXZ" )
	void go(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7);

private:
	char m_04;
	void *m_08;
	int m_0C;
	int m_10;
	int m_14;
	int m_18;
	int m_1C;
	int m_20;
	int m_24;
	int m_28;
	int m_2C;
	int m_30;
	int m_34;
	int m_38;
	int m_3C;
	int m_40;
	int m_44;
};

class Rva006D51B0TextureBase : public GenBase009EB7D0
{
public:
	Rva006D51B0TextureBase(unsigned, unsigned, unsigned, unsigned, unsigned, unsigned);
	virtual ~Rva006D51B0TextureBase();
	BFME_TABLE_SLOT( render0, GenBase009EB7D0, "?bfmeGo1035G@BfmeG1035@@QAEPADXZ" )
	BFME_TABLE_SLOT( render1, GenBase009EB7D0, "?bfmeMakeGR@BfmeHostGR@@QAEXXZ" )
	BFME_TABLE_SLOT( render2, GenBase009EB7D0, "?rva0090c570@Rva0090C570Outer@@QAEXXZ" )
	BFME_TABLE_SLOT( render3, GenBase009EB7D0, "?bfmeGo937B@BfmeThing937B@@QAEXXZ" )
	BFME_TABLE_SLOT( render4, GenBase009EB7D0, "?body@Rva0044F360Body@@QAEXH@Z" )
	BFME_TABLE_SLOT( render5, GenBase009EB7D0, "?Rva0090C5F0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render6, GenBase009EB7D0, "?Rva0090C600Noop@@YAXXZ" )
	BFME_TABLE_SLOT( render7, GenBase009EB7D0, "?bfmeGo911E@BfmeThing911E@@QAEXXZ" )
	BFME_TABLE_SLOT( render8, GenBase009EB7D0, "?bfmeAdvanceStages@BfmeFlagStageSequence@@QAEIXZ" )
	BFME_TABLE_SLOT( render10, GenBase009EB7D0, "?ready@Rva009EB940Receiver@@QAE_NXZ" )
	BFME_TABLE_SLOT( render11, GenBase009EB7D0, "?method@Rva009EB8A0@@QAEXXZ" )
	BFME_TABLE_SLOT( render12, GenBase009EB7D0, "?bfmeGo1024E@BfmeE1024@@QAEXXZ" )
	BFME_TABLE_SLOT( render13, GenBase009EB7D0, "?m@Gen_0044f300@@QAEIXZ" )
	BFME_TABLE_SLOT( render14, GenBase009EB7D0, "?bytes@Rva0090C5C0TextureBytes@@QBEIXZ" )
	BFME_TABLE_SLOT( render15, GenBase009EB7D0, "?invoke@Rva0090C610@@QAEXI@Z" )
	BFME_TABLE_SLOT( render16, GenBase009EB7D0, "?value@Rva0044F310False@@QAE_NXZ" )
	void Release_Ref(void);

	Rva0090C2F0Inner *m_bfme14;
	StringClass m_name;
	Gen_00920A20 m_bfmeData;
	int m_bfme30;
	unsigned m_bfme34;
	int m_bfme38;
};

// ??0Rva006D51B0TextureBase@@QAE@IIIIII@Z
Rva006D51B0TextureBase::Rva006D51B0TextureBase(unsigned width, unsigned height,
	unsigned mip, unsigned pool, unsigned renderTarget, unsigned reducible)
	: GenBase009EB7D0(),
	  m_bfme14(0),
	  m_name(0, false),
	  m_bfmeData(0),
	  m_bfme30(0),
	  m_bfme34(mip),
	  m_bfme38(0)
{
	m_bfme14 = new Rva0090C2F0Inner();
	m_bfme14->go(width, height, mip, pool, renderTarget, reducible, 0);
}

extern "C" int __identifier("?g_BfmeVftZQ@@3PAPAXA")[];

class Rva006D51B0Texture : public Rva006D51B0TextureBase
{
public:
	Rva006D51B0Texture(unsigned width, unsigned height, unsigned mip,
		unsigned pool, unsigned renderTarget, unsigned reducible)
		: Rva006D51B0TextureBase(width, height, mip, pool, renderTarget, reducible)
	{
		*reinterpret_cast<unsigned *>(this) = reinterpret_cast<unsigned>(__identifier("?g_BfmeVftZQ@@3PAPAXA"));
	}
};

class Rva006D51B0TextureRef
{
public:
	Rva006D51B0TextureRef(void) : m_ptr(0) {}
	~Rva006D51B0TextureRef(void)
	{
		if (m_ptr)
			m_ptr->Release_Ref();
	}

	Rva006D51B0TextureBase *m_ptr;
};

class Rva006D51B0
{
public:
	Rva006D51B0(unsigned, unsigned);

private:
	Rva006D51B0TextureRef m_texture;
};

Rva006D51B0::Rva006D51B0(unsigned a, unsigned b)
{
	Rva006D51B0TextureBase *texture = new Rva006D51B0Texture(0x800, a, b, 3, 1, 0);
	if (texture) {
		++*reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(texture) + 4);
		if (m_texture.m_ptr)
			m_texture.m_ptr->Release_Ref();
		m_texture.m_ptr = texture;
		texture->m_refBits |= 0x01000000;
	}
}
