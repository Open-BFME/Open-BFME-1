// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: FreezingRainSpecialPowerModuleData scalar deleting destructor.
// The constructor installs vtable 0x010B5128; slot zero reaches this wrapper
// through ILT 0x0000B1D6.  The wrapped destructor is the empty derived
// destructor over SpecialPowerModuleData.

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
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004770d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1FreezingRainSpecialPowerModuleData@@UAE@XZ=?j_0004770d@@YAXXZ")

private:
	unsigned char m_data[ 0x20c ];
};

class FreezingRainSpecialPowerModuleData : public SpecialPowerModuleData
{
public:
	__forceinline FreezingRainSpecialPowerModuleData(SpecialPowerViewTag tag) : SpecialPowerModuleData(tag) {}
	friend void forceFreezingRainSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag);
public:
	__declspec(noinline) virtual ~FreezingRainSpecialPowerModuleData();

private:
	float m_duration;
	unsigned int m_weatherType;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot01, FreezingRainSpecialPowerModuleData, "?Rva00113AB0Noop@ModuleData@@UAEXXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot02, FreezingRainSpecialPowerModuleData, "?Rva00113AC0Name@ModuleData@@UBEPBDXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot03, FreezingRainSpecialPowerModuleData, "?Rva00113AD0@@YGXH@Z" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot04, FreezingRainSpecialPowerModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot05, FreezingRainSpecialPowerModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot06, FreezingRainSpecialPowerModuleData, "?Rva00113A10@@YA_NXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot07, FreezingRainSpecialPowerModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot08, FreezingRainSpecialPowerModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot09, FreezingRainSpecialPowerModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot10, FreezingRainSpecialPowerModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot11, FreezingRainSpecialPowerModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot12, FreezingRainSpecialPowerModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot13, FreezingRainSpecialPowerModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot14, FreezingRainSpecialPowerModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot15, FreezingRainSpecialPowerModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( freezingRainSpecialPowerModuleDataSlot16, FreezingRainSpecialPowerModuleData, "?Rva00113AA0@@YA_NXZ" )
};

// ~FreezingRainSpecialPowerModuleData is matched out of line (SpecialPowerModuleDataDestructorThunk.cpp). The tag constructor emits the vftable and with it ??_G without a second destructor body.
void forceFreezingRainSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag)
{
	FreezingRainSpecialPowerModuleData value(tag);
}
