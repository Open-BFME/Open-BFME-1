// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: CivilianSpawnUpdateModuleData dtor. dual members @+0xc/+0x14.

class CivilianSpawnUpdateModuleDataMemberA
{
public:
	~CivilianSpawnUpdateModuleDataMemberA();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001a401@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1CivilianSpawnUpdateModuleDataMemberA@@QAE@XZ=?j_0001a401@@YAXXZ")
private:
	unsigned char m_pad[0x8];
};

class CivilianSpawnUpdateModuleDataMemberB
{
public:
	~CivilianSpawnUpdateModuleDataMemberB();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00026ab2@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:??1CivilianSpawnUpdateModuleDataMemberB@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
private:
	unsigned char m_pad[0x4];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class CivilianSpawnUpdateModuleDataBase
{
public:
	virtual ~CivilianSpawnUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0x8];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( CivilianSpawnUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( CivilianSpawnUpdateModuleDataBase )
};

class __declspec(novtable) CivilianSpawnUpdateModuleData : public CivilianSpawnUpdateModuleDataBase
{
public:
	virtual ~CivilianSpawnUpdateModuleData();
private:
	CivilianSpawnUpdateModuleDataMemberA m_a;
	CivilianSpawnUpdateModuleDataMemberB m_b;
};

// ??1CivilianSpawnUpdateModuleData@@UAE@XZ
CivilianSpawnUpdateModuleData::~CivilianSpawnUpdateModuleData()
{
}
