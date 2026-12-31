// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: FreezingRainSpecialPowerModuleData scalar deleting destructor.
// The constructor installs vtable 0x010B5128; slot zero reaches this wrapper
// through ILT 0x0000B1D6.  The wrapped destructor is the empty derived
// destructor over SpecialPowerModuleData.

#include "../../../../Include/Common/bfme_module_data_slots.h"

// Selects the constructors that only make this unit emit the vftable. A copy
// constructor would emit a non-retail body under a name other units share.
struct SpecialPowerViewTag {};

// Match FreezingRainSpecialPowerModuleDataCtorThunk.cpp's base spelling and
// retail 0x010B5128 (17 slots).
class __declspec(novtable) FreezingRainSpecialPowerModuleDataBase
{
public:
	virtual ~FreezingRainSpecialPowerModuleDataBase();
	__forceinline FreezingRainSpecialPowerModuleDataBase(SpecialPowerViewTag) {}
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004770d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was matched against,
	// so bind it there.
	#pragma comment(linker, "/alternatename:??1FreezingRainSpecialPowerModuleData@@UAE@XZ=?j_0004770d@@YAXXZ")

private:
	unsigned char m_data[ 0x20c ];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FreezingRainSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( FreezingRainSpecialPowerModuleDataBase )
};

class FreezingRainSpecialPowerModuleData : public FreezingRainSpecialPowerModuleDataBase
{
public:
	__forceinline FreezingRainSpecialPowerModuleData(SpecialPowerViewTag tag) : FreezingRainSpecialPowerModuleDataBase(tag) {}
	friend void forceFreezingRainSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag);
public:
	__declspec(noinline) virtual ~FreezingRainSpecialPowerModuleData();

private:
	float m_duration;
	unsigned int m_weatherType;
};

// ~FreezingRainSpecialPowerModuleData is matched out of line (SpecialPowerModuleDataDestructorThunk.cpp). The tag constructor emits the vftable and with it ??_G without a second destructor body.
void forceFreezingRainSpecialPowerModuleDataDeletingDestructorCopy(SpecialPowerViewTag tag)
{
	FreezingRainSpecialPowerModuleData value(tag);
}
