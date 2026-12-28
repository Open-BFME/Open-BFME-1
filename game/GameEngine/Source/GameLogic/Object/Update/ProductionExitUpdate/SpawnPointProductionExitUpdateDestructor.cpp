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

#include "../../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?getValue@Rva002D16C0@@QBE_NXZ" )() throw( ... );
extern "C" void __identifier( "?reserveDoorForExit@SpawnPointProductionExitUpdate@@UAE?AW4ExitDoorType@@PBVThingTemplate@@PAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?exitObjectViaDoor@SpawnPointProductionExitUpdate@@UAEXPAVObject@@W4ExitDoorType@@@Z" )() throw( ... );
extern "C" void __identifier( "?slot@Rva002D16F0@@QAEXPAX0@Z" )() throw( ... );
extern "C" void __identifier( "?slot@Rva002D1450@@QAEXPAX@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00220650Value@@YGXH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00220660@@QAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?discard@Rva002D16D0@@QAEXH@Z" )() throw( ... );
extern "C" void __identifier( "?getValue@Rva002D16E0@@QBEHXZ" )() throw( ... );
extern "C" void __identifier( "?getNaturalRallyPoint@ExitInterface@@UBE_NAAUCoord3D@@_N@Z" )() throw( ... );
extern "C" void __identifier( "?Rva002192F0ZeroRecords@@YG_NPAH0@Z" )() throw( ... );
extern "C" void __identifier( "?Rva00219310Noop@@YAXXZ" )() throw( ... );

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
public:
	BFME_TABLE_BASE
	virtual void foundationAIUpdateIface3Slot01() = 0;
	virtual void foundationAIUpdateIface3Slot02() = 0;
	virtual void foundationAIUpdateIface3Slot03() = 0;
	virtual void foundationAIUpdateIface3Slot04() = 0;
	virtual void foundationAIUpdateIface3Slot05() = 0;
	virtual void foundationAIUpdateIface3Slot06() = 0;
	virtual void foundationAIUpdateIface3Slot07() = 0;
	virtual void foundationAIUpdateIface3Slot08() = 0;
	virtual void foundationAIUpdateIface3Slot09() = 0;
	virtual void foundationAIUpdateIface3Slot10() = 0;
	virtual void foundationAIUpdateIface3Slot11() = 0;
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
public:
	BFME_TABLE_SLOT( interface3Anchor, FoundationAIUpdateIface3, "?getValue@Rva002D16C0@@QBE_NXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot01, FoundationAIUpdateIface3, "?reserveDoorForExit@SpawnPointProductionExitUpdate@@UAE?AW4ExitDoorType@@PBVThingTemplate@@PAVObject@@@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot02, FoundationAIUpdateIface3, "?exitObjectViaDoor@SpawnPointProductionExitUpdate@@UAEXPAVObject@@W4ExitDoorType@@@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot03, FoundationAIUpdateIface3, "?slot@Rva002D16F0@@QAEXPAX0@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot04, FoundationAIUpdateIface3, "?slot@Rva002D1450@@QAEXPAX@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot05, FoundationAIUpdateIface3, "?Rva00220650Value@@YGXH@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot06, FoundationAIUpdateIface3, "?m@Gen_00220660@@QAE_NXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot07, FoundationAIUpdateIface3, "?discard@Rva002D16D0@@QAEXH@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot08, FoundationAIUpdateIface3, "?getValue@Rva002D16E0@@QBEHXZ" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot09, FoundationAIUpdateIface3, "?getNaturalRallyPoint@ExitInterface@@UBE_NAAUCoord3D@@_N@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot10, FoundationAIUpdateIface3, "?Rva002192F0ZeroRecords@@YG_NPAH0@Z" )
	BFME_TABLE_SLOT( foundationAIUpdateIface3Slot11, FoundationAIUpdateIface3, "?Rva00219310Noop@@YAXXZ" )
};

// ??1SpawnPointProductionExitUpdate@@UAE@XZ
SpawnPointProductionExitUpdate::~SpawnPointProductionExitUpdate()
{
}
