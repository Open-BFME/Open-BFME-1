// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: ArrowStormUpdateModuleData dtor. SEH AsciiString @+0x254 then base.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class ArrowStormUpdateModuleDataBase
{
public:
	virtual ~ArrowStormUpdateModuleDataBase();
private:
	unsigned char m_pad[0x250];
};

class __declspec(novtable) ArrowStormUpdateModuleData : public ArrowStormUpdateModuleDataBase
{
public:
	virtual ~ArrowStormUpdateModuleData();
private:
	AsciiString m_buffer;
};

// ??1ArrowStormUpdateModuleData@@UAE@XZ
ArrowStormUpdateModuleData::~ArrowStormUpdateModuleData()
{
}

// Nothing defines ??1ArrowStormUpdateModuleDataBase@@UAE@XZ; its pin 0x0001980D is the matched five-byte ILT
// ?j_0001980d@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1ArrowStormUpdateModuleDataBase@@UAE@XZ=?j_0001980d@@YAXXZ")