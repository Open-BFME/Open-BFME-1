// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// readable body of ??0SpawnBehavior@@: game/GameEngine/Source/GameLogic/Object/Behavior/SpawnBehavior.cpp
#include <list>

#include "../../../../Include/Common/ScalarTypes.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@SpawnBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?onDelete@SpawnBehavior@@UAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SpawnBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@Serialize0020C190@@QAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?m@Gen_0020b010@@QAEIXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Gen_0020a7e0@@MAEXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0020B0A0@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?field@Rva0020B060Part@@QAEPAVRva0020B060Field@@XZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);
class Thing;
class ModuleData;
class ThingTemplate;
class AsciiString;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingFactory.h
class ThingFactory
{
public:
	ThingTemplate *findTemplate(const AsciiString &name);
};
// Retail defines the factory lookup as BfmeThingFactory::findTemplate
// (0x00137E80); TheThingFactory keeps its EA-spelled global type here, so the
// call goes through this TU-local ABI view of the defining class.
class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate(const AsciiString &name);
};
extern ThingFactory *TheThingFactory;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();
protected:
	const ModuleData *m_moduleData;
	Thing *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData)
	{
	}
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1)
	{
	}
	virtual ~UpdateModule() {}
protected:
	UnsignedInt m_nextCallFrameAndPhase;
	int m_indexInLogic;
	UnsignedInt m_updateState;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

template <int Number>
class SpawnBehaviorSecondaryBase
{
public:
	virtual void slot();
};

class SpawnBehaviorFourthBase
{
public:
	SpawnBehaviorFourthBase();
	virtual void slot();
};

struct SpawnBehaviorModuleDataView
{
	unsigned char pad00[8];
	UnsignedInt m_spawnNumberData;
	unsigned char pad0c[4];
	UnsignedInt m_initialBurst;
	unsigned char m_isOneShotData;
	unsigned char pad15;
	unsigned char m_aggregateHealth;
	unsigned char pad17[9];
	AsciiString *m_spawnTemplateBegin;
};

class SpawnBehavior
	: public UpdateModule,
	  public SpawnBehaviorSecondaryBase<1>,
	  public SpawnBehaviorSecondaryBase<2>,
	  public SpawnBehaviorSecondaryBase<3>,
	  public SpawnBehaviorFourthBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?field@Rva0020B060Part@@QAEPAVRva0020B060Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?get@Rva0020B0A0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot29, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	SpawnBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~SpawnBehavior() {}
private:
	void *m_unknown30;
	// Retail's factory lookup returns const ThingTemplate *.
	const ThingTemplate *m_spawnTemplate;
	int m_oneShotCountdown;
	UnsignedInt m_framesToWait;
	UnsignedInt m_firstBatchCount;
	_STL::list<int> m_replacementTimes;
	_STL::list<int> m_otherList;
	bool m_active;
	unsigned char m_aggregateHealth;
	bool m_initialBurstTimesInited;
	unsigned char m_pad4f;
	UnsignedInt m_spawnCount;
	UnsignedInt m_selfTaskingSpawnCount;
	UnsignedInt m_initialBurstCountdown;
	AsciiString *m_templateNameIterator;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?loadPostProcess@Gen_0020a7e0@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_0020b010@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@Serialize0020C190@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@SpawnBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?onDelete@SpawnBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@SpawnBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

SpawnBehavior::SpawnBehavior(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	const SpawnBehaviorModuleDataView *md =
		reinterpret_cast<const SpawnBehaviorModuleDataView *>(m_moduleData);
	m_templateNameIterator = md->m_spawnTemplateBegin;
	m_spawnTemplate = ((BfmeThingFactory *)TheThingFactory)->findTemplate(*m_templateNameIterator);
	m_framesToWait = 0;
	m_firstBatchCount = 0;
	if (md->m_isOneShotData)
		m_oneShotCountdown = md->m_spawnNumberData;
	else
		m_oneShotCountdown = -1;
	m_active = true;
	m_replacementTimes.clear();
	m_initialBurstCountdown = md->m_initialBurst;
	m_initialBurstTimesInited = false;
	m_aggregateHealth = md->m_aggregateHealth;
	m_spawnCount = 0xffffffff;
	m_active = true;
	m_selfTaskingSpawnCount = 0;
}
