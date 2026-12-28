// cl: /DNDEBUG /MD /EHsc
// Open-BFME5 conversions.
// ghidra: FUN_00b23f30 retail @ 0x00723F30 size 96 (BfmeA1137's own destructor;
// releases the m_bfme6c texture-like reference, then delegates to the base
// class subobject destructor -- see BfmeConv1137.cpp for the sibling ctor).

// matched gen-thunk row (game/gen_small/thunks_035.cpp) tail-jumping to
// ?d_00723ac0@@YAXXZ / BfmeA1137Term's own sibling destructor at 0x00723AC0
void __cdecl j_000491c5();

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?invoke@Rva00725600TailPairForwarder@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoTBA@BfmeThingTBA@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?update@W3DSnowManager@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?updateIniSettings@W3DSnowManager@@QAEXXZ" )() throw( ... );

class TextureBaseClass
{
public:
	void Release_Ref();
};

class BfmeTexRefTerm1137
{
public:
	~BfmeTexRefTerm1137()
	{
		if (p)
			p->Release_Ref();
	}
	TextureBaseClass *p;
};

class BfmeHostZB
{
public:
	virtual ~BfmeHostZB();
	int m_base04;
public:
	BFME_TABLE_BASE
	virtual void bfmeHostZBSlot01() = 0;
	virtual void bfmeHostZBSlot02() = 0;
	virtual void bfmeHostZBSlot03() = 0;
	virtual void bfmeHostZBSlot04() = 0;
	virtual void bfmeHostZBSlot05() = 0;
	virtual void bfmeHostZBSlot06() = 0;
	virtual void bfmeHostZBSlot07() = 0;
	virtual void bfmeHostZBSlot08() = 0;
	virtual void bfmeHostZBSlot09() = 0;
};

class BfmeA1137Term : public BfmeHostZB
{
public:
	virtual ~BfmeA1137Term();
	char m_bfmePad[0x64];
	BfmeTexRefTerm1137 m_bfme6c;
public:
	BFME_TABLE_SLOT( bfmeHostZBSlot01, BfmeHostZB, "?invoke@Rva00725600TailPairForwarder@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeHostZBSlot02, BfmeHostZB, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeHostZBSlot03, BfmeHostZB, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeHostZBSlot04, BfmeHostZB, "?bfmeGoTBA@BfmeThingTBA@@QAEXXZ" )
	BFME_TABLE_SLOT( bfmeHostZBSlot05, BfmeHostZB, "?update@W3DSnowManager@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeHostZBSlot06, BfmeHostZB, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( bfmeHostZBSlot07, BfmeHostZB, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( bfmeHostZBSlot08, BfmeHostZB, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( bfmeHostZBSlot09, BfmeHostZB, "?updateIniSettings@W3DSnowManager@@QAEXXZ" )
};

BfmeA1137Term::~BfmeA1137Term()
{
	j_000491c5();
}
