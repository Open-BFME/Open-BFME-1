// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

#include <map>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?bfmeResetGrid@BfmeTaintManager@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?method@Rva00880DF0@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva00880E00@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?forward@Rva008F7340Forward@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@FunctionLexicon@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?invoke@Rva008F7360@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva009A2540Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva009A2550Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?update@CollisionManager@@UAEXXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	void *m_name;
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
};

// Retail cleanup calls PE-exported virtual Snapshot::~Snapshot.
#include "../Common/System/snapshot.h"

#include "../../Include/Common/NameKeyType.h"




class Open2Held880FC0;

typedef std::map<NameKeyType, Open2Held880FC0 *, std::less<NameKeyType> > Open2Map880FC0;

class Open2Store880FC0 : public SubsystemInterface, public Snapshot
{
public:
	virtual ~Open2Store880FC0();

private:
	Open2Map880FC0 *m_map;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?bfmeResetGrid@BfmeTaintManager@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?method@Rva00880DF0@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?invoke@Rva00880E00@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// @??1Open2Store880FC0@@UAE@XZ 0x00880FC0
Open2Store880FC0::~Open2Store880FC0()
{
	delete m_map;
}

// The retail 30-byte wrapper at 0x00881180 is this abstract store's
// scalar-deleting destructor.  A delete expression on the pointer emits the
// compiler-owned ??_G wrapper without requiring an abstract local object.
void Force_Open2Store880FC0_DeletingDestructor(Open2Store880FC0 *value)
{
	delete value;
}

class Open2Held8F75D0;

typedef std::map<NameKeyType, Open2Held8F75D0 *, std::less<NameKeyType> > Open2Map8F75D0;

class Open2Store8F75D0 : public SubsystemInterface, public Snapshot
{
public:
	virtual ~Open2Store8F75D0();

private:
	Open2Map8F75D0 *m_map;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?forward@Rva008F7340Forward@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?reset@FunctionLexicon@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?invoke@Rva008F7360@@QAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// @??1Open2Store8F75D0@@UAE@XZ 0x008F75D0
Open2Store8F75D0::~Open2Store8F75D0()
{
	delete m_map;
}

// The retail 30-byte wrapper at 0x008F7890 is this abstract store's
// scalar-deleting destructor.  A delete expression on the pointer emits the
// compiler-owned ??_G wrapper without requiring an abstract local object.
void Force_Open2Store8F75D0_DeletingDestructor(Open2Store8F75D0 *value)
{
	delete value;
}

class Open2Held9A2680;

typedef std::map<NameKeyType, Open2Held9A2680 *, std::less<NameKeyType> > Open2Map9A2680;

class Open2Store9A2680 : public SubsystemInterface, public Snapshot
{
public:
	virtual ~Open2Store9A2680();

private:
	Open2Map9A2680 *m_map;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?Rva009A2540Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?Rva009A2550Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?update@CollisionManager@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// @??1Open2Store9A2680@@UAE@XZ 0x009A2680
Open2Store9A2680::~Open2Store9A2680()
{
	delete m_map;
}

void Force_Open2Store9A2680_DeletingDestructor(Open2Store9A2680 *value)
{
	delete value;
}
