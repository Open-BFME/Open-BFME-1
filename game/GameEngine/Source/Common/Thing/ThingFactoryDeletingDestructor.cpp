// cl: /DNDEBUG /MD /EHsc
// Retail RVA 0x001384D0: scalar-deleting destructor. The wrapper calls the class
// destructor via ILT, routing to the matched ThingFactory destructor at 0x00137C90.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva001330C0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?rva001354D0@Rva001354D0Owner@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?reset@ThingFactory@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva001330D0Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGoENI@@YG_NPAX@Z" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )() throw( ... );

class ThingFactory
{
	friend void forceThingFactoryDeletingDestructorCopy(const ThingFactory &that);
public:
	virtual ~ThingFactory();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( thingFactorySlot01, ThingFactory, "?Rva001330C0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( thingFactorySlot02, ThingFactory, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( thingFactorySlot03, ThingFactory, "?rva001354D0@Rva001354D0Owner@@QAEXXZ" )
	BFME_TABLE_SLOT( thingFactorySlot04, ThingFactory, "?reset@ThingFactory@@UAEXXZ" )
	BFME_TABLE_SLOT( thingFactorySlot05, ThingFactory, "?Rva001330D0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( thingFactorySlot06, ThingFactory, "?bfmeGoENI@@YG_NPAX@Z" )
	BFME_TABLE_SLOT( thingFactorySlot07, ThingFactory, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( thingFactorySlot08, ThingFactory, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};


void Force_ThingFactory_Deleting_Destructor(ThingFactory *p)
{
	delete p;
}

// ~ThingFactory is matched out of line (ThingFactoryDestructorThunk.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceThingFactoryDeletingDestructorCopy(const ThingFactory &that)
{
	ThingFactory value(that);
}
