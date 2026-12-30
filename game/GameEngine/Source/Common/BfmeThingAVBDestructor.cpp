// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Open-BFME5: BfmeThingAVB destructor at retail 0x003B5170 (111B).
// Sibling of blocked ctor 0x003B5100. Dual inheritance: SubsystemInterface-sized
// primary base (dtor 0x009A1A40) plus Snapshot-like secondary at +0x08 (inline
// empty dtor restoring 0x01073744), then vector members at +0x10 (0x003B47F0 via
// ILT 0x00046939) and +0x20 (0x00363750 via ILT 0x00035D8C).

#include <vector>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?d_003b2da0@@YAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_003b5150@@QAEIXZ")() throw(...);
extern "C" void __identifier("?method@Rva003B46A0@@QAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoCAC@BfmeThingCAC@@QAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?d_003b2d40@@YAXXZ")() throw(...);
extern "C" void __identifier("?d_003b2d50@@YAXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);

// The ILTs name the vector destructor instantiations already defined in
// Q4VectorDtorPolymorphic.cpp and R5VectorDtorEHFramedPolymorphic.cpp.
struct Gen003B47F0;
struct Gen00363750;

namespace _STL
{
	template <> vector<Gen003B47F0>::~vector();
	template <> vector<Gen00363750>::~vector();
}

// The primary base is the real SubsystemInterface, not a TU-local stand-in:
// retail's 0x009A1A40 body is its destructor, and the header's `AsciiString
// m_name` at +0x04 is the same four bytes the old `int m_name04` stood for.
// Local declaration matching retail SubsystemInterface (dtor 0x009A1A40, 8 bytes)
// and retail ??_7BfmeThingAVB@@6BS4Base009A1A40@@@ (VA 0x010ECB78, 9 slots).
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	BFME_TABLE_BASE
	virtual void subSlot01() = 0;
	BFME_TABLE_SLOT( subSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void subSlot04() = 0;
	virtual void subSlot05() = 0;
	BFME_TABLE_SLOT( subSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )

private:
	void *m_name;
};

struct BfmeThingAVBSecondary
{
	virtual ~BfmeThingAVBSecondary() {}

private:
	int m_field04;
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	virtual void tableSlot02() = 0;
	virtual void tableSlot03() = 0;
};

// dir32_addresses.csv records this base's subobject table at 0x010ECB78 as
// ??_7BfmeThingAVB@@6BS4Base009A1A40@@@, so retail's primary-base vptr sits in an
// intermediate level named S4Base009A1A40 (the retired spelling this unit used to
// emit is ??_7BfmeThingAVB@@6BSubsystemInterface@@@). The level adds no member and
// no virtual, so every offset below is unchanged.
class S4Base009A1A40 : public SubsystemInterface
{
};

class BfmeThingAVB : public S4Base009A1A40, public BfmeThingAVBSecondary
{
public:
	virtual ~BfmeThingAVB();

private:
	_STL::vector<Gen003B47F0> m_vec10;
	char m_flag1C;
	char m_flag1D;
	char m_pad1E;
	char m_pad1F;
	_STL::vector<Gen00363750> m_vec20;
public:
	BFME_TABLE_SLOT( subSlot01, SubsystemInterface, "?bfmeGoCAC@BfmeThingCAC@@QAEXXZ" )
	BFME_TABLE_SLOT( subSlot04, SubsystemInterface, "?d_003b2d40@@YAXXZ" )
	BFME_TABLE_SLOT( subSlot05, SubsystemInterface, "?d_003b2d50@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot01, BfmeThingAVBSecondary, "?d_003b2da0@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, BfmeThingAVBSecondary, "?m@Gen_003b5150@@QAEIXZ" )
	BFME_TABLE_SLOT( tableSlot03, BfmeThingAVBSecondary, "?method@Rva003B46A0@@QAEXPAVXfer@@@Z" )
};

// ??1BfmeThingAVB@@UAE@XZ
BfmeThingAVB::~BfmeThingAVB()
{
}
