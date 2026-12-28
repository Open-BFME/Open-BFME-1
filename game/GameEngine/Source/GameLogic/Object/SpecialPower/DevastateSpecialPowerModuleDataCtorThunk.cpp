// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DevastateSpecialPowerModuleData ctor.
// Base size 0x210; four zero dwords at +0x210..+0x21c.


// ??0DevastateSpecialPowerModuleDataBase@@QAE@XZ is pinned at ILT 0x00015C44, the 5-byte row ?j_00015c44@@YAXXZ whose target is an
// already-matched body; nothing defines the name, so bind it to the stub row
// the retail call uses rather than adding a second voice of that body.
#pragma comment(linker, "/alternatename:??0DevastateSpecialPowerModuleDataBase@@QAE@XZ=?j_00015c44@@YAXXZ")
#include "../../../../Include/Common/bfme_module_data_slots.h"

class DevastateSpecialPowerModuleDataBase
{
public:
	DevastateSpecialPowerModuleDataBase();
	virtual ~DevastateSpecialPowerModuleDataBase();

private:
	unsigned char m_pad[0x20c];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DevastateSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( DevastateSpecialPowerModuleDataBase )
};

class DevastateSpecialPowerModuleData : public DevastateSpecialPowerModuleDataBase
{
public:
	DevastateSpecialPowerModuleData();
	virtual ~DevastateSpecialPowerModuleData();

private:
	unsigned int m_210;
	unsigned int m_214;
	unsigned int m_218;
	unsigned int m_21c;
};

// ??0DevastateSpecialPowerModuleData@@QAE@XZ
DevastateSpecialPowerModuleData::DevastateSpecialPowerModuleData()
{
	m_210 = 0;
	m_214 = 0;
	m_218 = 0;
	m_21c = 0;
}