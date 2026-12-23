// cl: /DNDEBUG /MD /EHsc
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Nothing defines ??1WeaponModeSpecialPowerUpdateModuleDataBase@@UAE@XZ; its pin 0x0001BBE4 is the matched five-byte ILT
// ?j_0001bbe4@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1WeaponModeSpecialPowerUpdateModuleDataBase@@UAE@XZ=?j_0001bbe4@@YAXXZ")
// Open-BFME5: WeaponModeSpecialPowerUpdateModuleData dtor.
// SEH: BFMERetailAsciiString @+0x1d0 then base dtor pin 0x1bbe4.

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

class WeaponModeSpecialPowerUpdateModuleDataBase
{
public:
	virtual ~WeaponModeSpecialPowerUpdateModuleDataBase();
private:
	unsigned char m_pad[0x1cc];
};

class __declspec(novtable) WeaponModeSpecialPowerUpdateModuleData
	: public WeaponModeSpecialPowerUpdateModuleDataBase
{
public:
	virtual ~WeaponModeSpecialPowerUpdateModuleData();
private:
	BfmeRetString m_buffer;
};

// ??1WeaponModeSpecialPowerUpdateModuleData@@UAE@XZ
WeaponModeSpecialPowerUpdateModuleData::~WeaponModeSpecialPowerUpdateModuleData()
{
}


// Nothing defines ??1WeaponModeSpecialPowerUpdateModuleDataBase@@UAE@XZ; its pin 0x0001BBE4 is the matched five-byte ILT
// ?j_0001bbe4@@YAXXZ, so bind the declaration there instead of giving it a body
// retail keeps elsewhere.
#pragma comment(linker, "/alternatename:??1WeaponModeSpecialPowerUpdateModuleDataBase@@UAE@XZ=?j_0001bbe4@@YAXXZ")