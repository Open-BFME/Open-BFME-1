// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: FXListDieModuleData constructor lifted from retail.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Xfer;

#include "../../../../Include/Common/bfme_module_data_slots.h"

class Snapshot
{
public:
	Snapshot() {}
	virtual ~Snapshot() {}
	virtual void moduleDataSlot01() = 0;
	virtual void moduleDataSlot02() = 0;
	virtual void moduleDataSlot03() = 0;

private:
	unsigned char m_data[4];
};

class InstantDeathDieMuxData
{
public:
	InstantDeathDieMuxData();

private:
	unsigned char m_data[0x2c];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleData : public Snapshot
{
public:
	DieModuleData() {}
	virtual ~DieModuleData();

private:
	InstantDeathDieMuxData m_dieMuxData;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( DieModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( DieModuleData )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FXListDie.h
class FXListDieModuleData : public DieModuleData
{
public:
	FXListDieModuleData();
	virtual ~FXListDieModuleData();

private:
	unsigned int m_fxList;
	bool m_orientToObject;
};

// ??0FXListDieModuleData@@QAE@XZ
FXListDieModuleData::FXListDieModuleData()
	: DieModuleData()
{
	m_fxList = 0;
	m_orientToObject = true;
}
