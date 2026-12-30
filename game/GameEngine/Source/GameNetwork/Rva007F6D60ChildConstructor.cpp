// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// Rva007F6D60Child constructor, retail 0x007F6D60, 130 bytes.
//
// IDENTITY. BfmeThingDGDConstructor.cpp (0x007F7FA0) constructs four of these
// 0x94-byte records at this+0x58, and the destructor at 0x007F6DF0 (slot 0 of
// vtable 0x0112B5C4) tears down the same +0x1c buffer and the +0x2c/+0x3c
// records before restoring the base vtable 0x0112B598, whose own deleting
// destructor at 0x007F6E40 touches nothing but the vptr. Nothing in the image
// names the class, so the name keeps the address.
//
// LAYOUT. +0x1c is the jabba util.cpp buffer (Y2FeslBufferAndChain.cpp): its
// constructor at 0x00800280 zeroes the pointer and the count that reset() at
// 0x00800290 releases. +0x3c is Rva007F4DA0 (Rva007F4DA0Ctor.cpp): the same
// 0x01129358 base constructor at 0x007E86B0, then vtable 0x0112B4B4 with +4 = 1,
// byte +8 = 0 and +0x24 = 0. +0x2c is a 16-byte record on the same base that
// installs vtable 0x011296B0 and clears its three words.
//
// SHAPE. The words at +0x18 and +0x24 are one-word members that zero
// themselves. As plain scalars in the initializer list MSVC hoists each
// following receiver load above the vptr store and above the +0x24 store,
// which retail does not; as members with their own inline constructors the
// schedule is retail's.

extern const char g_Rva0107301CEmptyString[];

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "??_GRva00808CB0LanGameEntry@@UAEPAXI@Z" )() throw(...);
extern "C" void __identifier( "?writeValue@Rva007F5630PointerOutput@@QBEPAPAXPAPAX@Z" )() throw( ... );
extern "C" void __identifier( "?Peek_Shader@MaterialPassClass@@QBE?AVShaderClass@@XZ" )() throw( ... );
extern "C" void __identifier( "?rva007F5620@Rva007F6D60Child@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva007F5650DwordField@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva007F5660DwordField@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?writeValue@Rva007F5670PointerOutput@@QBEPAPAXPAPAX@Z" )() throw( ... );
extern "C" void __identifier( "?body@Rva007F5680@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva007F5690@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva007F56B0@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?body@Rva007F56A0@@QAEPAXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva007F6E60@@QAEPAXI@Z" )() throw( ... );

class Gen_00800280
{
public:
	void *m();
};

class Rva00800290Buffer
{
public:
	Rva00800290Buffer()
	{
		((Gen_00800280 *)this)->m();
	}
	void append( const char *text );

	char *m_ptr;
	int m_size;
};

class Rva007F6D60ZeroWord
{
public:
	Rva007F6D60ZeroWord() : m_value( 0 ) {}

	unsigned m_value;
};

class SnapshotDupReplica
{
public:
	SnapshotDupReplica();
	virtual void handle();
};

class Rva007F6D60Member2C : public SnapshotDupReplica
{
public:
	Rva007F6D60Member2C()
	{
		m_08 = 0;
		m_0c = 0;
		m_04 = 0;
	}
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( handle, Rva007F6D60Member2C, "??_GRva00808CB0LanGameEntry@@UAEPAXI@Z" )

	int m_04;
	int m_08;
	int m_0c;
};

class Rva007F4DA0 : public SnapshotDupReplica
{
public:
	Rva007F4DA0()
	{
		m_04 = 1;
		m_08 = 0;
		m_24 = 0;
	}
	virtual void handle();

	int m_04;
	char m_08;
	char m_gap[0x1B];
	int m_24;
};

class Rva007F6D60ChildBase
{
public:
	virtual ~Rva007F6D60ChildBase();
public:
	BFME_TABLE_BASE
	virtual void rva007F6D60ChildBaseSlot01() = 0;
	virtual void rva007F6D60ChildBaseSlot02() = 0;
	virtual void rva007F6D60ChildBaseSlot03() = 0;
	virtual void rva007F6D60ChildBaseSlot04() = 0;
	virtual void rva007F6D60ChildBaseSlot05() = 0;
	virtual void rva007F6D60ChildBaseSlot06() = 0;
	virtual void rva007F6D60ChildBaseSlot07() = 0;
	virtual void rva007F6D60ChildBaseSlot08() = 0;
	virtual void rva007F6D60ChildBaseSlot09() = 0;
	virtual void rva007F6D60ChildBaseSlot10() = 0;
	virtual void rva007F6D60ChildBaseSlot11() = 0;
	virtual void rva007F6D60ChildBaseSlot12() = 0;
	virtual void rva007F6D60ChildBaseSlot13() = 0;
	virtual void rva007F6D60ChildBaseSlot14() = 0;
	virtual void rva007F6D60ChildBaseSlot15() = 0;
	virtual void rva007F6D60ChildBaseSlot16() = 0;
	virtual void rva007F6D60ChildBaseSlot17() = 0;
	virtual void rva007F6D60ChildBaseSlot18() = 0;
	virtual void rva007F6D60ChildBaseSlot19() = 0;
	virtual void rva007F6D60ChildBaseSlot20() = 0;
	virtual void rva007F6D60ChildBaseSlot21() = 0;
	virtual void rva007F6D60ChildBaseSlot22() = 0;
	virtual void rva007F6D60ChildBaseSlot23() = 0;
	virtual void rva007F6D60ChildBaseSlot24() = 0;
	virtual void rva007F6D60ChildBaseSlot25() = 0;
	virtual void rva007F6D60ChildBaseSlot26() = 0;
	virtual void rva007F6D60ChildBaseSlot27() = 0;
	virtual void rva007F6D60ChildBaseSlot28() = 0;
	virtual void rva007F6D60ChildBaseSlot29() = 0;
	virtual void rva007F6D60ChildBaseSlot30() = 0;
	virtual void rva007F6D60ChildBaseSlot31() = 0;
	virtual void rva007F6D60ChildBaseSlot32() = 0;
	virtual void rva007F6D60ChildBaseSlot33() = 0;
	virtual void rva007F6D60ChildBaseSlot34() = 0;
	virtual void rva007F6D60ChildBaseSlot35() = 0;
	virtual void rva007F6D60ChildBaseSlot36() = 0;
	virtual void rva007F6D60ChildBaseSlot37() = 0;
	virtual void rva007F6D60ChildBaseSlot38() = 0;
	virtual void rva007F6D60ChildBaseSlot39() = 0;
	virtual void rva007F6D60ChildBaseSlot40() = 0;
	virtual void rva007F6D60ChildBaseSlot41() = 0;
	virtual void rva007F6D60ChildBaseSlot42() = 0;
	virtual void rva007F6D60ChildBaseSlot43() = 0;
	virtual void rva007F6D60ChildBaseSlot44() = 0;
	virtual void rva007F6D60ChildBaseSlot45() = 0;
	virtual void rva007F6D60ChildBaseSlot46() = 0;
	virtual void rva007F6D60ChildBaseSlot47() = 0;
	virtual void rva007F6D60ChildBaseSlot48() = 0;
};

class Rva007F6D60Child : public Rva007F6D60ChildBase
{
public:
	Rva007F6D60Child();
	virtual ~Rva007F6D60Child();

	unsigned m_04;
	unsigned m_08;
	unsigned m_0c;
	unsigned m_10;
	unsigned char m_14;
	Rva007F6D60ZeroWord m_18;
	Rva00800290Buffer m_buffer1C;
	Rva007F6D60ZeroWord m_24;
	unsigned m_28;
	Rva007F6D60Member2C m_chain2C;
	Rva007F4DA0 m_chain3C;
	unsigned char m_pad64[0x08];
	unsigned char m_6c;
	unsigned char m_pad6D[0x27];
public:
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot01, Rva007F6D60ChildBase, "?writeValue@Rva007F5630PointerOutput@@QBEPAPAXPAPAX@Z" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot02, Rva007F6D60ChildBase, "?Peek_Shader@MaterialPassClass@@QBE?AVShaderClass@@XZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot03, Rva007F6D60ChildBase, "?rva007F5620@Rva007F6D60Child@@QAEIXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot04, Rva007F6D60ChildBase, "?get@Rva007F5650DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot05, Rva007F6D60ChildBase, "?get@Rva007F5660DwordField@@QBEHXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot06, Rva007F6D60ChildBase, "?writeValue@Rva007F5670PointerOutput@@QBEPAPAXPAPAX@Z" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot07, Rva007F6D60ChildBase, "?body@Rva007F5680@@QAEHXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot08, Rva007F6D60ChildBase, "?body@Rva007F5690@@QAEHXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot09, Rva007F6D60ChildBase, "?body@Rva007F56B0@@QAEHXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot10, Rva007F6D60ChildBase, "?body@Rva007F56A0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( rva007F6D60ChildBaseSlot11, Rva007F6D60ChildBase, "?method@Rva007F6E60@@QAEPAXI@Z" )
};

Rva007F6D60Child::Rva007F6D60Child()
	: m_28( 0 )
{
	m_08 = 0;
	m_0c = 0;
	m_10 = 0;
	m_14 = 0;
	m_18.m_value = 0;
	m_buffer1C.append( g_Rva0107301CEmptyString );
	m_24.m_value = 0;
	m_28 = 0;
	m_6c = 0;
}
