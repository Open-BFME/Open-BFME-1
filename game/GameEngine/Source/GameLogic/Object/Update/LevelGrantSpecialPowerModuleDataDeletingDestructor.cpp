// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/GameLogic/Rva0039D550.h"

// Open-BFME5: LevelGrantSpecialPowerModuleData scalar deleting destructor.
// The matched constructor at 0x0025FEF0 installs vtable 0x010B5CD8;
// slot zero reaches this wrapper through ILT 0x00048E14.

// The AcceptanceFilter parse-table entry is at owner +0x260. Its constructor
// calls ILT 0x0003747A -> 0x003A0410 and stores a four-byte pool index;
// iniParseObjectFilter 0x0039F470 updates that same index via the same interner.
// Retail destruction at 0x0026001B passes owner+0x260 to ILT 0x0001A401
// -> 0x0039D550, which releases the indexed pool entry. The original C++
// type is unknown; this address-qualified view makes no Buffer identity claim.

// Declared only: the constructor source defines these slots.

// Emission surrogate: this 0x260-byte prefix includes the actual 0x254-byte
// base plus three derived scalar fields. It is not the base class layout.
class __declspec(novtable) SpecialAbilityUpdateModuleData
{
public:
	virtual ~SpecialAbilityUpdateModuleData();

private:
	unsigned char m_pad[ 0x25c ];

public:
	virtual void moduleDataSlot01();
	virtual void moduleDataSlot02();
	virtual void moduleDataSlot03();
	virtual void moduleDataSlot04();
	virtual void moduleDataSlot05();
	virtual void moduleDataSlot06();
	virtual void moduleDataSlot07();
	virtual void moduleDataSlot08();
	virtual void moduleDataSlot09();
	virtual void moduleDataSlot10();
	virtual void moduleDataSlot11();
	virtual void moduleDataSlot12();
	virtual void moduleDataSlot13();
	virtual void moduleDataSlot14();
	virtual void moduleDataSlot15();
	virtual void moduleDataSlot16();
};

class LevelGrantSpecialPowerModuleData : public SpecialAbilityUpdateModuleData
{
	friend void forceLevelGrantSpecialPowerModuleDataDeletingDestructorCopy(const LevelGrantSpecialPowerModuleData &that);
public:
	__declspec(noinline) virtual ~LevelGrantSpecialPowerModuleData();

private:
	Rva0039D550 m_acceptanceFilter;
};

// ~LevelGrantSpecialPowerModuleData is matched out of line (LevelGrantSpecialPowerModuleDataConstructor.cpp). The implicit copy constructor (no
// retail twin) emits the vftable and with it ??_G without a second destructor body.
void forceLevelGrantSpecialPowerModuleDataDeletingDestructorCopy(const LevelGrantSpecialPowerModuleData &that)
{
	LevelGrantSpecialPowerModuleData value(that);
}
