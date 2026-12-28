// cl: /O2 /DNDEBUG /MD /EHsc
// Retail RVA 0x001B3EF0: scalar-deleting destructor. The wrapper calls the class
// destructor via ILT, routing to the matched GhostObject destructor at 0x001B3E60.

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?loadPostProcess@GhostObject@@MAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva001B3DE0Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?DoXfer@GhostObject@@MAEXAAVXfer@@@Z" )() throw( ... );

class GhostObject
{
public:
	virtual ~GhostObject();

private:
	// Forcer-only constructor: the default constructor is retail's strong
	// body in GhostObjectCtorDtor.cpp, so this TU must not emit its own.
	explicit GhostObject(int) {}
	friend void Force_GhostObject_Deleting_Destructor();
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( ghostObjectSlot01, GhostObject, "?loadPostProcess@GhostObject@@MAEXXZ" )
	BFME_TABLE_SLOT( ghostObjectSlot02, GhostObject, "?name@Rva001B3DE0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( ghostObjectSlot03, GhostObject, "?DoXfer@GhostObject@@MAEXAAVXfer@@@Z" )
};

// The destructor itself is matched in GhostObjectCtorDtor.cpp.
void Force_GhostObject_Deleting_Destructor()
{
	GhostObject value(0);
}
