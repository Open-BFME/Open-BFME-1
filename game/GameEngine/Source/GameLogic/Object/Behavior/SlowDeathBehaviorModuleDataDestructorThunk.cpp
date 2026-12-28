// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: clean C++ reconstruction of the retail ModuleData destructor.

class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	char *m_data;
};

class RadiusDecalTemplate
{
public:
	~RadiusDecalTemplate() {}

private:
	BFMERetailAsciiString m_name;
	BFMERetailAsciiString m_shadowName;
	unsigned char m_pad[0x28];
};

class Gen_uwm_00017477
{
public:
	~Gen_uwm_00017477();
private:
	unsigned char m_body[0xc];
};

class Gen_uwm_00022d3b
{
public:
	~Gen_uwm_00022d3b();
private:
	unsigned char m_body[0xc];
};

class Gen_uwm_0000513c
{
public:
	~Gen_uwm_0000513c();
private:
	unsigned char m_body[0xc];
};

class Gen_uw_00026ab2
{
public:
	~Gen_uw_00026ab2();
private:
	unsigned char m_body[0xc];
};

class InstantDeathBehaviorModuleDataAllocator
{
public:
	~InstantDeathBehaviorModuleDataAllocator();
private:
	unsigned char m_body[0xc];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ModuleData
{
public:
	virtual ~ModuleData() {}

private:
	unsigned int m_moduleTagNameKey;

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ModuleData )
	BFME_MODULE_DATA_OWN_SLOTS( ModuleData )
};

class InstantDeathDieMuxData
{
private:
	unsigned char m_body[0x2c];
};

class SlowDeathBehaviorModuleData : public ModuleData
{
public:
	virtual ~SlowDeathBehaviorModuleData();

private:
	InstantDeathDieMuxData m_dieMuxData;
	unsigned char m_scalarFields[0x24];
	Gen_uwm_00017477 m_fx[4];
	Gen_uwm_00022d3b m_ocls[4];
	Gen_uwm_0000513c m_weapons[4];
	InstantDeathBehaviorModuleDataAllocator m_extraVectors[4];
	unsigned char m_unownedFields[0x48];
	Gen_uw_00026ab2 m_tail;
	RadiusDecalTemplate m_radius;
	unsigned char m_finalFields[0x0c];
};

// ??1SlowDeathBehaviorModuleData@@UAE@XZ
SlowDeathBehaviorModuleData::~SlowDeathBehaviorModuleData()
{
}

// Nothing defines ??1Gen_uw_00026ab2@@QAE@XZ; its pin 0x00026AB2 is thunks_018.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1Gen_uw_00026ab2@@QAE@XZ=??1?$vector@VAsciiString@@V?$allocator@VAsciiString@@@_STL@@@_STL@@QAE@XZ")
// Nothing defines ??1Gen_uwm_0000513c@@QAE@XZ; its pin 0x0000513C is thunks_001.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1Gen_uwm_0000513c@@QAE@XZ=?j_0000513c@@YAXXZ")
// Nothing defines ??1Gen_uwm_00017477@@QAE@XZ; its pin 0x00017477 is thunks_010.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1Gen_uwm_00017477@@QAE@XZ=?j_00017477@@YAXXZ")
// Nothing defines ??1Gen_uwm_00022d3b@@QAE@XZ; its pin 0x00022D3B is thunks_016.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1Gen_uwm_00022d3b@@QAE@XZ=?j_00022d3b@@YAXXZ")
// Nothing defines ??1InstantDeathBehaviorModuleDataAllocator@@QAE@XZ; its pin 0x00017391 is thunks_010.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1InstantDeathBehaviorModuleDataAllocator@@QAE@XZ=?j_00017391@@YAXXZ")
