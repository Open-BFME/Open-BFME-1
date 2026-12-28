// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// readable body of ??1ObjectCreationListStore@@UAE@XZ: game/GameEngine/Source/GameLogic/Object/ObjectCreationList.cpp
// Open-BFME5: clean C++ lift of the retail ObjectCreationListStore destructor.

#include <vector>

#include "../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?init@ObjectCreationListStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?loadIniFilesFromLegend@SubsystemInterface@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?postProcessLoad@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?reset@ObjectCreationListStore@@UAEXXZ")() throw(...);
extern "C" void __identifier("?rva00067940@SubsystemInterface@@UAE_NH@Z")() throw(...);
extern "C" void __identifier("?unidentifiedSlot07@SubsystemInterface@@UAEXXZ")() throw(...);
extern "C" void __identifier("?unidentifiedSlot08@SubsystemInterface@@UAEXH@Z")() throw(...);
extern "C" void __identifier("?update@ObjectCreationListStore@@UAEXXZ")() throw(...);

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	virtual ~SubsystemInterface();

private:
	int m_data;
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ObjectCreationList.h
class ObjectCreationNugget
{
public:
	virtual ~ObjectCreationNugget();
	void deleteInstance() { delete this; }
};

class ObjectCreationListMap
{
public:
	~ObjectCreationListMap();

private:
	void *m_data[3];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/ObjectCreationList.h
class ObjectCreationListStore : public SubsystemInterface
{
public:
	virtual ~ObjectCreationListStore();

private:
	ObjectCreationListMap m_ocls;
	std::vector<ObjectCreationNugget *> m_nuggets;
public:
	BFME_TABLE_SLOT( tableSlot01, SubsystemInterface, "?init@ObjectCreationListStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot04, SubsystemInterface, "?reset@ObjectCreationListStore@@UAEXXZ" )
	BFME_TABLE_SLOT( tableSlot05, SubsystemInterface, "?update@ObjectCreationListStore@@UAEXXZ" )
};

ObjectCreationListStore::~ObjectCreationListStore()
{
	for (std::vector<ObjectCreationNugget *>::iterator i = m_nuggets.begin(); i != m_nuggets.end(); ++i) {
		if (*i)
			(*i)->deleteInstance();
	}
	m_nuggets.clear();
}
