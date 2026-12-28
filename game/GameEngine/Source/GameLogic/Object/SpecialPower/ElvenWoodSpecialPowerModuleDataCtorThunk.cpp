// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: ElvenWoodSpecialPowerModuleData ctor
// Base call, vtbl, zeros at +0x210..+0x220/+0x228/+0x22c, float +0x224=10.0f.

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ElvenWoodSpecialPowerModuleDataBase
{
public:
	ElvenWoodSpecialPowerModuleDataBase();
	virtual ~ElvenWoodSpecialPowerModuleDataBase();

private:
	unsigned char m_pad[0x20C];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ElvenWoodSpecialPowerModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ElvenWoodSpecialPowerModuleDataBase )
};

// The two members the destructor 0x0025CC80 destroys: a vector and a string.
struct ElvenWoodVectorStorage
{
	ElvenWoodVectorStorage() : m_start(0), m_finish(0), m_endOfStorage(0) {}
	void *m_start;
	void *m_finish;
	void *m_endOfStorage;
};

struct ElvenWoodStringStorage
{
	ElvenWoodStringStorage() : m_data(0) {}
	void *m_data;
};

class ElvenWoodSpecialPowerModuleData
	: public ElvenWoodSpecialPowerModuleDataBase
{
public:
	ElvenWoodSpecialPowerModuleData();
	virtual ~ElvenWoodSpecialPowerModuleData(); // retail 0x0025CC80

private:
	ElvenWoodVectorStorage m_210;
	ElvenWoodStringStorage m_21c;
	unsigned int m_220;
	float m_224;
	unsigned int m_228;
	unsigned int m_22c;
};

// ??0ElvenWoodSpecialPowerModuleData@@QAE@XZ
ElvenWoodSpecialPowerModuleData::ElvenWoodSpecialPowerModuleData()
{
	m_220 = 0;
	m_228 = 0;
	m_22c = 0;
	m_224 = 10.0f;
}
