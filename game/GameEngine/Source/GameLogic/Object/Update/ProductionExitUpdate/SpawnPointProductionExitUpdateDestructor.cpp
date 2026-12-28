// cl: /DNDEBUG /MD /EHsc
// Open-BFME: ~SpawnPointProductionExitUpdate, retail 0x002D17A0, 133 bytes.
//
// >=93% difflib twin of FoundationAIUpdate::~FoundationAIUpdate
// (game/GameEngine/Source/Common/FoundationAIUpdateDestructorThunk.cpp,
// retail 0x002B9D60, 123 bytes): same base hierarchy shape copied verbatim
// (that shape is what drives the three vtable-repair stores in the shared
// base-teardown tail -- 0x109CBAC/0x109CB5C/0x109CA98, call to the pinned
// SPEU_DeepBase/BFU_DeepBase dtor). The vtable-install constants for the
// derived class itself (0x010CB8AC, 0x010CB7E8, 0x010CB7DC, 0x010CB7A0)
// match ??0SpawnPointProductionExitUpdate
// (SpawnPointProductionExitUpdateCtorModuleFactoryBody.cpp). The one
// semantic difference from the twin: the twin tears down a single embedded
// object with a plain call, this one tears down an array member
// (m_worldCoordSpawnPoints[10], Coord3D, size 0xC each) via the compiler's
// array-delete-iterator helper -- count 0xA (== MAX_SPAWN_POINTS == 10),
// element size 0xC, array base at this+0x2C, matching the ctor's layout.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@SpawnPointProductionExitUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@SpawnPointProductionExitUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?bfmeDoAC@BfmeOwnerAC@@QAEXPAVBfmeItemAC@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002D1690Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

private:
	const void *m_moduleData;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule : public Gen_dtor_00113f20
{
private:
	void *m_object;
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
	virtual void updateModuleInterfaceAnchor() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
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
	unsigned int m_14;
	int m_18;
	int m_1c;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class FoundationAIUpdateIface3
{
public:
	virtual void interface3Anchor() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
class Coord3D
{
public:
	Coord3D();
	~Coord3D();

private:
	float x, y, z;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpawnPointProductionExitUpdate.h
class SpawnPointProductionExitUpdate : public UpdateModule,
	public FoundationAIUpdateIface3
{
public:
	BFME_TABLE_SLOT( behaviorSlot19, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	virtual ~SpawnPointProductionExitUpdate();

private:
	enum { MAX_SPAWN_POINTS = 10 };

	bool m_bonesInitialized;
	int m_spawnPointCount;
	Coord3D m_worldCoordSpawnPoints[MAX_SPAWN_POINTS];
	float m_worldAngleSpawnPoints[MAX_SPAWN_POINTS];
	unsigned int m_spawnPointOccupier[MAX_SPAWN_POINTS];
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002D1690Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeDoAC@BfmeOwnerAC@@QAEXPAVBfmeItemAC@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@SpawnPointProductionExitUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceAnchor, UpdateModuleInterface, "?update@SpawnPointProductionExitUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1SpawnPointProductionExitUpdate@@UAE@XZ
SpawnPointProductionExitUpdate::~SpawnPointProductionExitUpdate()
{
}
