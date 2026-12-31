// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: SpecialDisguiseUpdateModuleData dtor. 2x AsciiString then base.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class SpecialDisguiseUpdateModuleDataBase
{
public:
	virtual ~SpecialDisguiseUpdateModuleDataBase();
private:
	unsigned char m_pad[0x258];
};

class __declspec(novtable) SpecialDisguiseUpdateModuleData : public SpecialDisguiseUpdateModuleDataBase
{
public:
	virtual ~SpecialDisguiseUpdateModuleData();
private:
	AsciiString m_0;
	AsciiString m_1;
};

// ??1SpecialDisguiseUpdateModuleData@@UAE@XZ
SpecialDisguiseUpdateModuleData::~SpecialDisguiseUpdateModuleData()
{
}

// Nothing defines ??1SpecialDisguiseUpdateModuleDataBase@@UAE@XZ; its pin 0x0001980D is the matched five-byte ILT
// ?j_0001980d@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1SpecialDisguiseUpdateModuleDataBase@@UAE@XZ=?j_0001980d@@YAXXZ")