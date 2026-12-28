// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
//
// The owner keeps an STLport map at +0x08.  Its values are owned objects: the
// destructor first visits the tree in key order and invokes each value's
// deleting destructor, then lets the map and SubsystemInterface subobjects
// unwind.  The +0x04 subsystem name field is what places the map at +0x08.
#include <map>

#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva001B7030Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?postProcessLoad@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@LocomotorStore@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001B4240Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00067940@SubsystemInterface@@UAE_NH@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );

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

class Rva001B6F20Elem
{
public:
	virtual ~Rva001B6F20Elem();
};

typedef _STL::map<int, Rva001B6F20Elem *> Rva001B6F20Map;

class Rva001B6F20 : public SubsystemInterface
{
public:
	virtual ~Rva001B6F20();

private:
	Rva001B6F20Map m_values;
public:
	BFME_TABLE_SLOT( subsystemInterfaceSlot01, SubsystemInterface, "?Rva001B7030Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot04, SubsystemInterface, "?reset@LocomotorStore@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot05, SubsystemInterface, "?Rva001B4240Noop@@YAXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( subsystemInterfaceSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

// ??1Rva001B6F20@@UAE@XZ
Rva001B6F20::~Rva001B6F20()
{
	for ( Rva001B6F20Map::iterator i = m_values.begin(); i != m_values.end(); ++i )
	{
		if ( i->second )
			delete i->second;
	}
	m_values.clear();
}
