// cl: /DNDEBUG /MD /EHsc

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../../Include/Common/bfme_module_data_slots.h"
extern "C" void __identifier( "?m@Gen_00115f10@@QAE_NXZ" )() throw( ... );

class HordeSiegeEngineContainModuleDataBase
{
public:
    virtual ~HordeSiegeEngineContainModuleDataBase();

private:
    unsigned char m_pad[0x220];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( HordeSiegeEngineContainModuleDataBase )
	BFME_TABLE_SLOT( moduleDataSlot04, HordeSiegeEngineContainModuleDataBase, "?Rva001139F0@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot05, HordeSiegeEngineContainModuleDataBase, "?Rva00113A00@@YA_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot07, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00113a20@@QAE_NXZ" )
	BFME_TABLE_SLOT( moduleDataSlot08, HordeSiegeEngineContainModuleDataBase, "?bfmeGoDNC@BfmeThingDNC@@QAEPAVBfmeOtherDNC@@PAV2@PAX@Z" )
	BFME_TABLE_SLOT( moduleDataSlot09, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00113a30@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot10, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00113a40@@QAEHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot11, HordeSiegeEngineContainModuleDataBase, "?Rva00113A50@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot12, HordeSiegeEngineContainModuleDataBase, "?Rva00113A60@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot13, HordeSiegeEngineContainModuleDataBase, "?Rva00113A70@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot14, HordeSiegeEngineContainModuleDataBase, "?Rva00113A80@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot15, HordeSiegeEngineContainModuleDataBase, "?Rva00113A90@@YAHXZ" )
	BFME_TABLE_SLOT( moduleDataSlot16, HordeSiegeEngineContainModuleDataBase, "?Rva00113AA0@@YA_NXZ" )
};

// Its retail complete destructor is a five-byte tail thunk, so folding the empty
// body here must reach the independently pinned HordeSiegeEngine base directly.
class __declspec(novtable) HordeGarrisonContainModuleData
    : public HordeSiegeEngineContainModuleDataBase
{
public:
    HordeGarrisonContainModuleData();
    virtual ~HordeGarrisonContainModuleData() {}

public:
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
};

class AttributeHandleStandIn
{
public:
    AttributeHandleStandIn();
    ~AttributeHandleStandIn();

public:
    unsigned int m_dummy;
    unsigned int m_second;
};

class TC_Triple
{
public:
    float m_x;
    float m_y;
    float m_z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/TunnelContain.h
class TunnelContainModuleData : public HordeGarrisonContainModuleData
{
public:
    TunnelContainModuleData();
    virtual ~TunnelContainModuleData();

private:
    AttributeHandleStandIn m_attributeHandle;
    AsciiString m_name;
    unsigned int m_c;
    float m_framesForFullHeal;
    unsigned char m_d;
    unsigned char m_e;
    unsigned char m_padding[2];
    TC_Triple m_values;

public:
	BFME_TABLE_SLOT( moduleDataSlot06, HordeSiegeEngineContainModuleDataBase, "?m@Gen_00115f10@@QAE_NXZ" )
};

// ??0TunnelContainModuleData@@QAE@XZ
TunnelContainModuleData::TunnelContainModuleData()
    : m_c(0), m_values()
{
    m_attributeHandle.m_second = 0;
    m_d = 0;
    m_e = 0;
    m_framesForFullHeal = 1.0f;
}

// Suppress the derived-vftable store only in the destructor. The constructor
// above must retain it; retail teardown begins directly with member cleanup.
class __declspec(novtable) TunnelContainModuleData;

// ??1TunnelContainModuleData@@UAE@XZ
TunnelContainModuleData::~TunnelContainModuleData()
{
}
