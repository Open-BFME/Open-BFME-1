// cl: /DNDEBUG /MD /O2 /EHsc /Iinputs/reference/shims/stringinline
// Open-BFME5: VNE-family ctor with AsciiString at +0xC. Retail 0x003BC090, 133B.
// Base unsigned*0.03f clamp inlines; derived vftable then StringBase copy at +0xC.

#include "StringInline.h"

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva003BBB50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoFGF@BfmeThingFGF@@QAEXPAUBfmeSinkFGF@@@Z" )() throw( ... );
extern "C" void __identifier( "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?dup_003bc150@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva003BC160Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?xfer@Rva003BB930@@QAEXPAVGenXferInterface@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva_114780_constant_two@@YAIXZ" )() throw( ... );

class BfmeBaseVNH
{
public:
	BfmeBaseVNH(unsigned w, char f);
	virtual ~BfmeBaseVNH();

	// No second virtual: retail's vftable for this shape (??_7BfmeRectVNH@@6B@
	// at 0x010ED9C0) holds one slot, the deleting destructor at 0x00407F36, and
	// the word after it is 0x0042601C -- int3 padding.  The `handle()` this TU
	// used to declare only to fill a second slot was invented, and its
	// ?handle@BfmeBaseVNH@@UAEXXZ reference was this file's link blocker.

	unsigned m_bfme04;
	char m_bfme08;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( bfmeBaseVNHSlot01, BfmeBaseVNH, "?Rva003BBB50Noop@@YAXXZ" )
	virtual void bfmeBaseVNHSlot02() = 0;
	BFME_TABLE_SLOT( bfmeBaseVNHSlot03, BfmeBaseVNH, "?bfmeGoFGF@BfmeThingFGF@@QAEXPAUBfmeSinkFGF@@@Z" )
	virtual void bfmeBaseVNHSlot04() = 0;
	BFME_TABLE_SLOT( bfmeBaseVNHSlot05, BfmeBaseVNH, "?reject@Rva11A2A0FalseWithArgumentThunk@@QAE_NH@Z" )
	virtual void bfmeBaseVNHSlot06() = 0;
};

// ??1BfmeBaseVNH@@UAE@XZ present-unmatched — helper emitted by the matched derived constructor; no standalone retail row is pinned yet.
BfmeBaseVNH::~BfmeBaseVNH()
{
}

// ??0BfmeBaseVNH@@QAE@ID@Z present-unmatched — helper emitted by the matched derived constructor; no standalone retail row is pinned yet.
BfmeBaseVNH::BfmeBaseVNH(unsigned w, char f)
{
	m_bfme08 = f;
	m_bfme04 = (int)((float)w * 0.03f);
	if (m_bfme04 < 1)
		m_bfme04 = 1;
}

class BfmeRectVNH : public BfmeBaseVNH
{
public:
	BfmeRectVNH(unsigned w, const AsciiString &s, char f);

	AsciiString m_name;
public:
	BFME_TABLE_SLOT( bfmeBaseVNHSlot01, BfmeBaseVNH, "?dup_003bc150@@YAXXZ" )
	BFME_TABLE_SLOT( bfmeBaseVNHSlot02, BfmeBaseVNH, "?name@Rva003BC160Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( bfmeBaseVNHSlot03, BfmeBaseVNH, "?xfer@Rva003BB930@@QAEXPAVGenXferInterface@@@Z" )
	BFME_TABLE_SLOT( bfmeBaseVNHSlot04, BfmeBaseVNH, "?rva003BC1E0@DelayedWorldTextEventModule@@UAE_NXZ" )
	BFME_TABLE_SLOT( bfmeBaseVNHSlot06, BfmeBaseVNH, "?rva_114780_constant_two@@YAIXZ" )
};

// ??0BfmeRectVNH@@QAE@IABVAsciiString@@D@Z
BfmeRectVNH::BfmeRectVNH(unsigned w, const AsciiString &name, char f)
	: BfmeBaseVNH(w, f)
	, m_name(name)
{
}
