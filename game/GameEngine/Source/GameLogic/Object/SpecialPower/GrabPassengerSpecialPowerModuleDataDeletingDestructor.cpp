// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: GrabPassengerSpecialPowerModuleData scalar deleting destructor.
// Its matched constructor installs vtable 0x010B5848, whose slot zero reaches
// this wrapper through ILT 0x0000FC09.  The empty derived destructor is folded
// with SpecialPowerModuleData::~SpecialPowerModuleData in the retail image.

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113AD0@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?Rva001139F0@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A00@@YA_NXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113A10@@YA_NXZ" )() throw( ... );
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

// Selects the constructors that only make this unit emit the vftable. A copy
// constructor would emit a non-retail body under a name other units share.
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
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot01, GrabPassengerSpecialPowerModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot02, GrabPassengerSpecialPowerModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot03, GrabPassengerSpecialPowerModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot04, GrabPassengerSpecialPowerModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot05, GrabPassengerSpecialPowerModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot06, GrabPassengerSpecialPowerModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot07, GrabPassengerSpecialPowerModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot08, GrabPassengerSpecialPowerModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot09, GrabPassengerSpecialPowerModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot10, GrabPassengerSpecialPowerModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot11, GrabPassengerSpecialPowerModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot12, GrabPassengerSpecialPowerModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot13, GrabPassengerSpecialPowerModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot14, GrabPassengerSpecialPowerModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot15, GrabPassengerSpecialPowerModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( grabPassengerSpecialPowerModuleDataSlot16, GrabPassengerSpecialPowerModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// ~GrabPassengerSpecialPowerModuleData is matched out of line (SpecialPowerModuleDataDestructorThunk.cpp). The tag constructor emits the vftable and with it ??_G without a second destructor body.
void forceGrabPassengerSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag)
{
	GrabPassengerSpecialPowerModuleData value(tag);
}
