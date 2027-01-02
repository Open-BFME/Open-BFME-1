// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: GrabPassengerSpecialPowerModuleData scalar deleting destructor.
// Its matched constructor installs vtable 0x010B5848, whose slot zero reaches
// this wrapper through ILT 0x0000FC09.  The empty derived destructor is folded
// with SpecialPowerModuleData::~SpecialPowerModuleData in the retail image.

#include "../../../../Include/Common/bfme_module_data_slots.h"

struct SpecialPowerViewTag {};

class __declspec(novtable) SpecialPowerModuleData
{
public:
	virtual ~SpecialPowerModuleData();
	__forceinline SpecialPowerModuleData(SpecialPowerViewTag) {}
	// Nothing defines this name; its pin is the five-byte ILT ?j_00033c12@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1GrabPassengerSpecialPowerModuleData@@UAE@XZ=?j_00033c12@@YAXXZ")
};

class GrabPassengerSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	__forceinline GrabPassengerSpecialPowerModuleData(SpecialPowerViewTag tag) : SpecialPowerModuleData(tag) {}
	friend void forceGrabPassengerSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag);
public:
	__declspec(noinline) virtual ~GrabPassengerSpecialPowerModuleData();
public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( GrabPassengerSpecialPowerModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( GrabPassengerSpecialPowerModuleData )
};

// ~GrabPassengerSpecialPowerModuleData is matched out of line (SpecialPowerModuleDataDestructorThunk.cpp). The tag constructor emits the vftable and with it ??_G without a second destructor body.
void forceGrabPassengerSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag)
{
	GrabPassengerSpecialPowerModuleData value(tag);
}
