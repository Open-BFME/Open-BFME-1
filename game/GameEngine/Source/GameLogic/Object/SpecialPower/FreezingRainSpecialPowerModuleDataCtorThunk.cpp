// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: FreezingRainSpecialPowerModuleData ctor (same base as Darkness).

#include "../../../../Include/Common/bfme_module_data_slots.h"

class FreezingRainSpecialPowerModuleDataBase
{
public:
	FreezingRainSpecialPowerModuleDataBase();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00015c44@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??0FreezingRainSpecialPowerModuleDataBase@@QAE@XZ=?j_00015c44@@YAXXZ")
	virtual ~FreezingRainSpecialPowerModuleDataBase();

private:
	unsigned char m_pad[0x20c];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( FreezingRainSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( FreezingRainSpecialPowerModuleDataBase )
};

class FreezingRainSpecialPowerModuleData : public FreezingRainSpecialPowerModuleDataBase
{
public:
	FreezingRainSpecialPowerModuleData();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004770d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1FreezingRainSpecialPowerModuleData@@UAE@XZ=?j_0004770d@@YAXXZ")
	virtual ~FreezingRainSpecialPowerModuleData();

private:
	float m_210;
	unsigned int m_214;
};

// ??0FreezingRainSpecialPowerModuleData@@QAE@XZ
FreezingRainSpecialPowerModuleData::FreezingRainSpecialPowerModuleData()
{
	m_210 = 10.0f;
	m_214 = 0;
}
