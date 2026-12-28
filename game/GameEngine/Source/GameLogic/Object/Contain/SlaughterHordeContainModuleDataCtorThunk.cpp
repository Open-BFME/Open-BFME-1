// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

// A base constructed out of line, this class's vptr, an array, then three fields.
//
// ??_L spells the array out completely from its five arguments: base at +0x24C,
// eight elements, twenty-four bytes each, and the element's constructor and
// destructor. Eight times twenty-four lands exactly on +0x30C, where the three
// remaining fields begin.
//
// The base constructor takes no arguments and is called rather than inlined, so
// it is declared without a body. The derived class must not be novtable because
// its constructor stores the derived vptr; its inherited virtual destructor is
// intentionally implicit, which emits the matching member-array and base cleanup.
class HordeSiegeEngineContainModuleData
{
public:
	HordeSiegeEngineContainModuleData();

	virtual ~HordeSiegeEngineContainModuleData();

private:
	unsigned char m_head[0x248];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeSiegeEngineContainModuleData )
	BFME_TABLE_SLOT( moduleDataSlot04, HordeSiegeEngineContainModuleData, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, HordeSiegeEngineContainModuleData, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, HordeSiegeEngineContainModuleData, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, HordeSiegeEngineContainModuleData, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, HordeSiegeEngineContainModuleData, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, HordeSiegeEngineContainModuleData, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, HordeSiegeEngineContainModuleData, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, HordeSiegeEngineContainModuleData, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, HordeSiegeEngineContainModuleData, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, HordeSiegeEngineContainModuleData, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, HordeSiegeEngineContainModuleData, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, HordeSiegeEngineContainModuleData, "?Rva00113AA0@@YA_NXZ" )
};

class SlaughterEntry
{
public:
	SlaughterEntry();
	~SlaughterEntry();

private:
	unsigned char m_body[0x18];
};

class SlaughterHordeContainModuleData : public HordeSiegeEngineContainModuleData
{
public:
	SlaughterHordeContainModuleData();

private:
	SlaughterEntry m_entries[8];
	int m_30c;
	int m_310;
	bool m_314;

public:
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleData, "?m@Gen_00115f10@@QAE_NXZ" )
};

// ??0SlaughterHordeContainModuleData@@QAE@XZ
SlaughterHordeContainModuleData::SlaughterHordeContainModuleData()
{
	m_30c = 0;
	m_310 = 0;
	m_314 = false;
}
