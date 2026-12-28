// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// Complete destructor 0x0020B180 also emits scalar wrapper 0x0020C020.
// Constructor 0x0020AE30 installs vtable 0x010A6CCC with the wrapper at
// slot zero, independently establishing this shared class identity.
//
// SpawnBehavior's retail destructor uses the BFME-era UpdateModule layout and
// two interface-base slots.  Keep this recovered layout in the proper source
// family instead of changing the shared reference headers.

#include <list>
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
protected:
	virtual ~ObjectModule();

private:
	const void *m_moduleData;
private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;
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

class SpawnBehavior
	: public UpdateModule,
	  public SpawnBehaviorSecondaryBase<1>,
	  public SpawnBehaviorSecondaryBase<2>,
	  public SpawnBehaviorSecondaryBase<3>,
	  public SpawnBehaviorSecondaryBase<4>
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?field@Rva0020B060Part@@QAEPAVRva0020B060Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?get@Rva0020B0A0@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot29, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	virtual ~SpawnBehavior();

private:
	unsigned char m_unreconstructed_30[0x14];
	_STL::list<int> m_spawnList;
	_STL::list<int> m_list48;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?loadPostProcess@Gen_0020a7e0@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?m@Gen_0020b010@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@Serialize0020C190@@QAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@SpawnBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?onDelete@SpawnBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@SpawnBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1SpawnBehavior@@UAE@XZ
SpawnBehavior::~SpawnBehavior()
{
	m_spawnList.clear();
}
