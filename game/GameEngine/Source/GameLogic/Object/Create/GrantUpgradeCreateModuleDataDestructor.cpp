// cl: /DNDEBUG /MD /EHsc
// Retail 0x0024FB30 (67 bytes): the complete destructor of GrantUpgradeCreateModuleData. The pinned
// ILT 0x0003DEF1, which the scalar deleting destructor 0x0024FB00 calls, routes here. It destroys the
// upgrade name at +0x08; of the vftable stores only Snapshot's (0x01073744) survives.

#include "../../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Snapshot.h
class Snapshot
{
public:
	virtual ~Snapshot() {}
};

class CreateModuleData : public Snapshot
{
public:
	virtual void moduleDataAnchor() = 0;

private:
	int m_moduleDataBase_04;							// +0x04
};

// Retail's destructor does not store the class's own vftable, as a compiler-generated one does not;
// novtable gives the written-out definition the same shape.
class __declspec(novtable) GrantUpgradeCreateModuleData : public CreateModuleData
{
public:
	virtual ~GrantUpgradeCreateModuleData();

private:
	AsciiString m_upgradeName;							// +0x08
	unsigned int m_exemptStatus[3];						// +0x0C
};

GrantUpgradeCreateModuleData::~GrantUpgradeCreateModuleData()
{
}
