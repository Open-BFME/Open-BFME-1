// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DarknessSpecialPowerModuleData ctor.
// Base size 0x210; float 10.0f at +0x210; zero at +0x214.


// ??0DarknessSpecialPowerModuleDataBase@@QAE@XZ is pinned at ILT 0x00015C44, the 5-byte row ?j_00015c44@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??0DarknessSpecialPowerModuleDataBase@@QAE@XZ=?j_00015c44@@YAXXZ")
#include "../../../../Include/Common/bfme_module_data_slots.h"

class DarknessSpecialPowerModuleDataBase
{
public:
	DarknessSpecialPowerModuleDataBase();
	virtual ~DarknessSpecialPowerModuleDataBase();

private:
	unsigned char m_pad[0x20c];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DarknessSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( DarknessSpecialPowerModuleDataBase )
};

class DarknessSpecialPowerModuleData : public DarknessSpecialPowerModuleDataBase
{
public:
	DarknessSpecialPowerModuleData();
	virtual ~DarknessSpecialPowerModuleData();

private:
	float m_210;
	unsigned int m_214;
};

// Slot 0 of the retail vtable 0x010B40F0 is the deleting destructor 0x00259EE0,
// which calls the complete destructor 0x00259F10 through the thunk 0x0002C78C.
#pragma comment(linker, "/alternatename:??1DarknessSpecialPowerModuleData@@UAE@XZ=?j_0002c78c@@YAXXZ")

// ??0DarknessSpecialPowerModuleData@@QAE@XZ
DarknessSpecialPowerModuleData::DarknessSpecialPowerModuleData()
{
	m_210 = 10.0f;
	m_214 = 0;
}
