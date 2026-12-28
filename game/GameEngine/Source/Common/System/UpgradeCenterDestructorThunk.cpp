// cl: /DNDEBUG /MD /EHsc

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@UpgradeCenter@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@UpgradeCenter@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?validate@AsciiString@@ABEXXZ")() throw(...);

// Walk the list, delete each node, then the base destructor.
//
// The next pointer at +0x108 is read before the delete rather than after, which
// is the only order that works and is what the hoisted load shows. Two null
// tests appear per iteration and both belong: the outer one is the while
// condition, the inner one is the delete expression's own.
//
// The base destructor is called rather than inlined, so it is declared without a
// body here, and this class's own vptr is stored at entry as every destructor
// does.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Upgrade.h
class UpgradeTemplate
{
public:
	virtual ~UpgradeTemplate();

	UpgradeTemplate *friend_getNext(void) const { return m_next; }

private:
	unsigned char m_head[0x104];
	UpgradeTemplate *m_next;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Upgrade.h
class UpgradeCenter : public SubsystemInterface
{
public:
	virtual ~UpgradeCenter();

private:
	int m_04;
	UpgradeTemplate *m_upgradeList;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@UpgradeCenter@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@UpgradeCenter@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?validate@AsciiString@@ABEXXZ" )
};

// ??1UpgradeCenter@@UAE@XZ
UpgradeCenter::~UpgradeCenter()
{
	while (m_upgradeList != 0) {
		UpgradeTemplate *next = m_upgradeList->friend_getNext();
		delete m_upgradeList;
		m_upgradeList = next;
	}
}
