// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringinline
// stlport
// Open-BFME: S4ModuleData0012A070::S4ModuleData0012A070, retail 0x00129F80,
// 189 bytes.
//
// Same OpenContain + interned filter-handle shape as
// TransportContainModuleData at 0x0021FC80. After the base constructor this
// class stores 1.0f at +0x168 and sets the +0x114 handle from KINDOF_INFANTRY
// (bit 8) against KINDOFMASK_NONE. The factory
// s4newModuleData0012A070 (0x0012A070) is the named caller; the vftable at
// 0x0108F020 is installed only here.
#include <bitset>
#include "StringInline.h"

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AD0@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva001139F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A00@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a20@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a30@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113a40@@QAEHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A50@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A60@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A70@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A80@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A90@@YAHXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AA0@@YA_NXZ" )() throw( ... );

struct Rva0021FC80Mask
{
	std::bitset<192> bits;
	Rva0021FC80Mask() {}
	explicit Rva0021FC80Mask(unsigned int bit) { bits.set(bit); }
};

// The one linked KINDOFMASK_NONE is game/GameEngine/Source/Common/System/KindOf.cpp's
// `const BitFlags<192>`, so this reference must carry that exact spelling or it
// names a symbol nothing defines.  Rva0021FC80Mask is this TU's view of the same
// 24-byte mask (std::bitset<192>), so the use reinterprets the address; both
// layouts are six dwords, hence the same 24-byte by-value copy.
template <int NUMBITS>
class BitFlags
{
public:
	unsigned int m_bits[(NUMBITS + 31) / 32];
};
extern const BitFlags<192> KINDOFMASK_NONE;

static inline Rva0021FC80Mask noneMask()
{
	return Rva0021FC80Mask(*reinterpret_cast<const Rva0021FC80Mask *>(&KINDOFMASK_NONE));
}

struct Rva0039FF30Filter
{
	void setMasks(Rva0021FC80Mask, Rva0021FC80Mask);
	unsigned int handle;
};

class OpenContainModuleData
{
public:
	OpenContainModuleData();
	virtual ~OpenContainModuleData();
protected:
	unsigned char m_beforeFilter[0x110];
	Rva0039FF30Filter m_filter;
	unsigned char m_beforeFlag168[0x50];
public:
	BFME_TABLE_BASE
	virtual void openContainModuleDataSlot01() = 0;
	virtual void openContainModuleDataSlot02() = 0;
	virtual void openContainModuleDataSlot03() = 0;
	virtual void openContainModuleDataSlot04() = 0;
	virtual void openContainModuleDataSlot05() = 0;
	virtual void openContainModuleDataSlot06() = 0;
	virtual void openContainModuleDataSlot07() = 0;
	virtual void openContainModuleDataSlot08() = 0;
	virtual void openContainModuleDataSlot09() = 0;
	virtual void openContainModuleDataSlot10() = 0;
	virtual void openContainModuleDataSlot11() = 0;
	virtual void openContainModuleDataSlot12() = 0;
	virtual void openContainModuleDataSlot13() = 0;
	virtual void openContainModuleDataSlot14() = 0;
	virtual void openContainModuleDataSlot15() = 0;
	virtual void openContainModuleDataSlot16() = 0;
};

class S4ModuleData0012A070 : public OpenContainModuleData
{
public:
	S4ModuleData0012A070();
	virtual ~S4ModuleData0012A070();

	float m_fraction;
public:
	BFME_TABLE_SLOT( openContainModuleDataSlot01, OpenContainModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot02, OpenContainModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot03, OpenContainModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( openContainModuleDataSlot04, OpenContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot05, OpenContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot06, OpenContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot07, OpenContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot08, OpenContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( openContainModuleDataSlot09, OpenContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot10, OpenContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot11, OpenContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot12, OpenContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot13, OpenContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot14, OpenContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot15, OpenContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( openContainModuleDataSlot16, OpenContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// ??0S4ModuleData0012A070@@QAE@XZ
S4ModuleData0012A070::S4ModuleData0012A070()
{
	m_fraction = 1.0f;
	m_filter.setMasks(Rva0021FC80Mask(8), noneMask());
}

typedef char VerifyMaskSize[sizeof(Rva0021FC80Mask) == 24 ? 1 : -1];
typedef char VerifyBaseSize[sizeof(OpenContainModuleData) == 0x168 ? 1 : -1];
typedef char VerifyObjectSize[sizeof(S4ModuleData0012A070) == 0x16c ? 1 : -1];
