// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Open-BFME5: SpecialDisguiseUpdateModuleData dtor. 2x BFMERetailAsciiString then base.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30, so name it the way the other lifted ModuleData
// destructors already do.
class BFMERetailAsciiString
{
public:
	void releaseBuffer();

private:
	unsigned char m_pad[4];
};

// Destroys through a differently named helper so this TU emits no colliding
// ??1BFMERetailAsciiString@@QAE@XZ COMDAT (retail keeps the 0x0000D828 carve).
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() {}
	~BfmeRetString() { releaseBuffer(); }
};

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
	BfmeRetString m_0;
	BfmeRetString m_1;
};

// ??1SpecialDisguiseUpdateModuleData@@UAE@XZ
SpecialDisguiseUpdateModuleData::~SpecialDisguiseUpdateModuleData()
{
}


// Nothing defines ??1SpecialDisguiseUpdateModuleDataBase@@UAE@XZ; its pin 0x0001980D is the matched five-byte ILT
// ?j_0001980d@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1SpecialDisguiseUpdateModuleDataBase@@UAE@XZ=?j_0001980d@@YAXXZ")