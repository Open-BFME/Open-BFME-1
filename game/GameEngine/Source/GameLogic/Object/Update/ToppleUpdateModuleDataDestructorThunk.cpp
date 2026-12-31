// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: ToppleUpdateModuleData dtor. SEH AsciiString member pin body 0x887940.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../../Include/Common/bfme_module_data_slots.h"

class ToppleUpdateModuleDataBase
{
public:
	virtual ~ToppleUpdateModuleDataBase() {}
private:
	unsigned char m_pad[0xc];

public:
	BFME_TABLE_BASE
	BFME_MODULE_DATA_SNAPSHOT_SLOTS( ToppleUpdateModuleDataBase )
	BFME_MODULE_DATA_OWN_SLOTS( ToppleUpdateModuleDataBase )
};

class __declspec(novtable) ToppleUpdateModuleData : public ToppleUpdateModuleDataBase
{
public:
	virtual ~ToppleUpdateModuleData();
private:
	AsciiString m_buffer;
};

// ??1ToppleUpdateModuleData@@UAE@XZ
ToppleUpdateModuleData::~ToppleUpdateModuleData()
{
}
