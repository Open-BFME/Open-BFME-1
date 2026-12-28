// cl: /DNDEBUG /MD /EHsc
#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeGo1016T@@YAXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@HouseColorSystem@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@HouseColorSystem@@UAEXXZ")() throw(...);

#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
// Dtor of the subsystem registered as TheHouseColorSystem, slot 0 of vtable
// 0x01075D24. Filed as HijackerUpdate module data before, hence the file name.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md
// Derived vtbl, BFMERetailAsciiString @+0xc then @+0x8, call base dtor.

// Retail destroys this member with a direct call to
// StringBase<char>::releaseBuffer (0x00887940) -- the member is a retail
// AsciiString, not the WWLib Buffer whose own destructor is the 40-byte
// body at 0x009E1E30.
class BFMERetailAsciiString
{
public:
	~BFMERetailAsciiString() { releaseBuffer(); }

private:
	void releaseBuffer();
	unsigned char m_pad[4];
};

class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
private:
	unsigned char m_pad[4];
public:
	BFME_TABLE_BASE
	virtual void tableSlot01() = 0;
	BFME_TABLE_SLOT( tableSlot02, SubsystemInterface, "?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ" )
	BFME_TABLE_SLOT( tableSlot03, SubsystemInterface, "?postProcessLoad@SubsystemInterface@@UAEXXZ" )
	virtual void tableSlot04() = 0;
	virtual void tableSlot05() = 0;
	BFME_TABLE_SLOT( tableSlot06, SubsystemInterface, "?rva00067940@SubsystemInterface@@UAE_NH@Z" )
	BFME_TABLE_SLOT( tableSlot07, SubsystemInterface, "?unidentifiedSlot07@SubsystemInterface@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot08, SubsystemInterface, "?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z" )
};

class HouseColorSystem : public SubsystemInterface
{
public:
	virtual ~HouseColorSystem();
private:
	BFMERetailAsciiString m_firstString;
	BFMERetailAsciiString m_secondString;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?bfmeGo1016T@@YAXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@HouseColorSystem@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@HouseColorSystem@@UAEXXZ" )
};

// ??1HouseColorSystem@@UAE@XZ
HouseColorSystem::~HouseColorSystem()
{
}