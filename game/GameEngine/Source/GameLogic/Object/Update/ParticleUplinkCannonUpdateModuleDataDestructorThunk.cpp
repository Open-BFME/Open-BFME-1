// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: ParticleUplinkCannonUpdateModuleData dtor.
// Members @+0x08/+0xa0/+0xac/+0xb0.

class ParticleUplinkCannonUpdateModuleDataMemberA
{
public:
	~ParticleUplinkCannonUpdateModuleDataMemberA();
private:
	unsigned char m_pad[4];
};

class ParticleUplinkCannonUpdateModuleDataMemberB
{
public:
	~ParticleUplinkCannonUpdateModuleDataMemberB();
private:
	unsigned char m_pad[4];
};

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	unsigned char m_pad[4];
};

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ParticleUplinkCannonUpdateModuleDataBase
{
public:
	virtual ~ParticleUplinkCannonUpdateModuleDataBase() {}
private:
	unsigned char m_pad[4];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ParticleUplinkCannonUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ParticleUplinkCannonUpdateModuleDataBase )
};

class __declspec(novtable) ParticleUplinkCannonUpdateModuleData
	: public ParticleUplinkCannonUpdateModuleDataBase
{
public:
	virtual ~ParticleUplinkCannonUpdateModuleData();
private:
	ParticleUplinkCannonUpdateModuleDataMemberA m_a;
	unsigned char m_gap1[0x94];
	ParticleUplinkCannonUpdateModuleDataMemberB m_b;
	unsigned char m_gap2[0x8];
	BFMERetailAsciiString m_c;
	BFMERetailAsciiString m_d;
};

// ??1ParticleUplinkCannonUpdateModuleData@@UAE@XZ
ParticleUplinkCannonUpdateModuleData::~ParticleUplinkCannonUpdateModuleData()
{
}

// Nothing defines ??1ParticleUplinkCannonUpdateModuleDataMemberA@@QAE@XZ; its pin 0x0001A401 is thunks_007.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1ParticleUplinkCannonUpdateModuleDataMemberA@@QAE@XZ=?j_0001a401@@YAXXZ")
// Nothing defines ??1ParticleUplinkCannonUpdateModuleDataMemberB@@QAE@XZ; its pin 0x0001FD43 is thunks_012.cpp,
// so bind the declaration there instead of giving it a second body.
#pragma comment(linker, "/alternatename:??1ParticleUplinkCannonUpdateModuleDataMemberB@@QAE@XZ=?j_0001fd43@@YAXXZ")
