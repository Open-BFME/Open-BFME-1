// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME5: near-twin of ??1CashHackSpecialPowerModuleData (0x00258E20,
// CashHackSpecialPower.cpp); same std::vector<8-byte
// element> teardown (implicit dtor emits the sar 3 / shl 3 rounding and the
// operator-delete-vs-node_alloc split automatically), but our vector sits at
// +0xc behind a SubsystemInterface base (vtable + one int) instead of a large
// novtable head, and our class re-stores its own vtable then chains to the
// base destructor explicitly instead of leaving it out-of-line.

#include <vector>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?reset@Rva005A3160@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva005A3180Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?advance@Rva005A41F0@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?createStreamMessages@Keyboard@@UAEXXZ" )() throw( ... );

struct Rva005A3B20Entry
{
	int m_a;
	int m_b;
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
	int m_name;
public:
	BFME_TABLE_BASE
	virtual void subsystemInterfaceSlot01() = 0;
	virtual void subsystemInterfaceSlot02() = 0;
	virtual void subsystemInterfaceSlot03() = 0;
	virtual void subsystemInterfaceSlot04() = 0;
	virtual void subsystemInterfaceSlot05() = 0;
	virtual void subsystemInterfaceSlot06() = 0;
	virtual void subsystemInterfaceSlot07() = 0;
	virtual void subsystemInterfaceSlot08() = 0;
	virtual void subsystemInterfaceSlot09() = 0;
	virtual void subsystemInterfaceSlot10() = 0;
	virtual void subsystemInterfaceSlot11() = 0;
};

class Rva005A3B20 : public SubsystemInterface
{
public:
	virtual ~Rva005A3B20();

private:
	unsigned char m_pad[0xc - 8];
	std::vector<Rva005A3B20Entry> m_entries;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?reset@Rva005A3160@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?Rva005A3180Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?advance@Rva005A41F0@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot10, SubsystemInterface, "?createStreamMessages@Keyboard@@UAEXXZ" )
};

// ??1Rva005A3B20@@UAE@XZ
Rva005A3B20::~Rva005A3B20()
{
}
