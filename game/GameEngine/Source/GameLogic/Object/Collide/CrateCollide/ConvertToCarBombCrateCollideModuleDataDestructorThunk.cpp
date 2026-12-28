// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: ConvertToCarBombCrateCollideModuleData dtor. SEH BFMERetailAsciiString member pin body 0x887940.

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
};

#include "../../../../../Include/Common/bfme_module_data_slots.h"

class ConvertToCarBombCrateCollideModuleDataBase
{
public:
	virtual ~ConvertToCarBombCrateCollideModuleDataBase() {}
private:
	unsigned char m_pad[0x40];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ConvertToCarBombCrateCollideModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ConvertToCarBombCrateCollideModuleDataBase )
};

class __declspec(novtable) ConvertToCarBombCrateCollideModuleData : public ConvertToCarBombCrateCollideModuleDataBase
{
public:
	virtual ~ConvertToCarBombCrateCollideModuleData();
private:
	BFMERetailAsciiString m_buffer;
};

// ??1ConvertToCarBombCrateCollideModuleData@@UAE@XZ
ConvertToCarBombCrateCollideModuleData::~ConvertToCarBombCrateCollideModuleData()
{
}
