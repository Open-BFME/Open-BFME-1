// cl: /DNDEBUG /MD /EHsc
//
// FlightDeckBehaviorModuleData scalar-deleting destructor, retail 0x002131F0
// (30 bytes).  Its dedicated vtable at 0x010A8268 is installed by the exact
// named constructor at 0x002131B0; slot zero routes through ILT 0x00029609.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// The destructor (0x00213220) is implicit: it stores no table of its own,
// destroys the one member that needs it, then the base.
class ActiveBodyModuleData
{
public:
	virtual ~ActiveBodyModuleData();

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ActiveBodyModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ActiveBodyModuleData )
};

class AttributeModifierAuraUpdateModuleDataMemberD
{
public:
	~AttributeModifierAuraUpdateModuleDataMemberD();

private:
	void *m_data;
};

class FlightDeckBehaviorModuleData : public ActiveBodyModuleData
{
	char m_pad[0x5C - 4];
	AttributeModifierAuraUpdateModuleDataMemberD m_member;
};

// The implicit copy constructor (no retail twin) emits the vftable and with
// it ??_G without a second, non-retail copy of the default constructor.
void forceFlightDeckBehaviorModuleDataDeletingDestructor(const FlightDeckBehaviorModuleData &that)
{
	FlightDeckBehaviorModuleData value(that);
}
