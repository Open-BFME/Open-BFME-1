// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
// readable body of ??0BridgeBehavior@@QAE@PAVThing@@PBVModuleData@@@Z: game/GameEngine/Source/GameLogic/Object/Behavior/BridgeBehavior.cpp
// BridgeBehavior::BridgeBehavior at 0x001F3390 (379 B): the Zero Hour body
// verbatim, on BFME's layout. The ZH-header TU above cannot hold it: there
// UpdateModule's constructor is out of line and AudioEventRTS is 0x64 bytes,
// while retail inlines UpdateModule (0 / -1 / -1 at +0x14..+0x1C) and builds
// both sound arrays from 0x70-byte elements.
//
// Layout evidence: the six final vtable stores are the recorded
// ??_7BridgeBehavior@@6B{ObjectModule,BehaviorModuleInterface,UpdateModule,
// BridgeBehaviorInterface,DamageModuleInterface,DieModuleInterface}@@@ at
// +0x00/+0x0C/+0x10/+0x20/+0x24/+0x28. The sound arrays use the recorded
// AudioEventRTS ctor/dtor ILTs (0x0002F153/0x00026F35). The field offsets
// match the matched xfer/onDamage/removeScaffolding bodies
// (m_scaffoldPresent +0x47D, m_scaffoldObjectIDList +0x480).

#include <list>

#include "../../../../Include/Common/ScalarTypes.h"



class Thing;
class ModuleData;
class Object;
class ObjectCreationList;
class FXList;

#include "../../../../Include/Common/ObjectID.h"
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeClear@Gen_001F2AA0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@BridgeBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@BridgeBehavior@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001F3570Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001f35e0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?field@Rva001F35C0Part@@QAEPAVRva001F35C0Field@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
typedef std::list<ObjectID> ObjectIDList;

enum { BRIDGE_MAX_TOWERS = 4 };
enum { BODY_PRISTINE = 0, BODYDAMAGETYPE_COUNT = 4 };
enum { MAX_BRIDGE_BODY_FX = 3 };

#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?onDamage@BridgeBehavior@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?onHealing@BridgeBehavior@@UAEXPAVDamageInfo@@@Z" )() throw( ... );
extern "C" void __identifier( "?onBodyDamageStateChange@BridgeBehavior@@UAEXPBVDamageInfo@@W4BodyDamageType@@1@Z" )() throw( ... );
extern "C" void __identifier( "?setTower@BridgeBehavior@@UAEXW4BridgeTowerType@@PAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?getTowerID@BridgeBehavior@@UAE?AW4ObjectID@@W4BridgeTowerType@@@Z" )() throw( ... );
extern "C" void __identifier( "?createScaffolding@BridgeBehavior@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?removeScaffolding@BridgeBehavior@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?isScaffoldInMotion@BridgeBehavior@@UAE_NXZ" )() throw( ... );
extern "C" void __identifier( "?get@Rva001F3600ByteField@@QBEEXZ" )() throw( ... );

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameAudio.h
class AudioEventRTS
{
public:
	AudioEventRTS();
	~AudioEventRTS();
private:
	unsigned char m_bfmeData[0x70];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();
private:
	const ModuleData *m_moduleData;
	Object *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData) {}
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModuleInterface
{
public:
	virtual void update();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0), m_indexInLogic(-1), m_updateState(-1) {}
	virtual ~UpdateModule() {}
private:
	UnsignedInt m_nextCallFrameAndPhase;
	Int m_indexInLogic;
	Int m_updateState;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

// Address 0x010A2580 is one table with one recorded identity:
// ??_7Rva001F1F20@@6B@ (TinyVfptrCtors.cpp rows that class's constructor at
// 0x001F1F20). This view's private table spelled it
// ??_7BridgeBehaviorInterface@@6B@, so the base subobject's vptr store names the
// record instead.
extern "C" void *__identifier("??_7Rva001F1F20@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BridgeBehavior.h
class __declspec(novtable) BridgeBehaviorInterface
{
public:
	BridgeBehaviorInterface(void)
	{
		*(volatile void **)this = (void *)__identifier("??_7Rva001F1F20@@6B@");
	}

	virtual void setTower() = 0;
public:
	BFME_TABLE_BASE
	virtual void bridgeBehaviorInterfaceSlot01() = 0;
	virtual void bridgeBehaviorInterfaceSlot02() = 0;
	virtual void bridgeBehaviorInterfaceSlot03() = 0;
	virtual void bridgeBehaviorInterfaceSlot04() = 0;
	virtual void bridgeBehaviorInterfaceSlot05() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DamageModule.h
class DamageModuleInterface
{
public:
	virtual void onDamage() = 0;
public:
	BFME_TABLE_BASE
	virtual void damageModuleInterfaceSlot01() = 0;
	virtual void damageModuleInterfaceSlot02() = 0;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DieModule.h
class DieModuleInterface
{
public:
	virtual void onDie();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BridgeBehavior.h
class BridgeBehavior : public UpdateModule,
					   public BridgeBehaviorInterface,
					   public DamageModuleInterface,
					   public DieModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?field@Rva001F35C0Part@@QAEPAVRva001F35C0Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001f35e0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot11, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BridgeBehavior(Thing *thing, const ModuleData *moduleData);
	virtual ~BridgeBehavior();

private:
	ObjectID m_towerID[BRIDGE_MAX_TOWERS];
	const ObjectCreationList *m_damageToOCL[BODYDAMAGETYPE_COUNT][MAX_BRIDGE_BODY_FX];
	const FXList *m_damageToFX[BODYDAMAGETYPE_COUNT][MAX_BRIDGE_BODY_FX];
	AudioEventRTS m_damageToSound[BODYDAMAGETYPE_COUNT];
	const ObjectCreationList *m_repairToOCL[BODYDAMAGETYPE_COUNT][MAX_BRIDGE_BODY_FX];
	const FXList *m_repairToFX[BODYDAMAGETYPE_COUNT][MAX_BRIDGE_BODY_FX];
	AudioEventRTS m_repairToSound[BODYDAMAGETYPE_COUNT];
	Bool m_fxResolved;
	Bool m_scaffoldPresent;
	ObjectIDList m_scaffoldObjectIDList;
	UnsignedInt m_deathFrame;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva001F3570Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@BridgeBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@BridgeBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?bfmeClear@Gen_001F2AA0@@QAEXXZ" )
public:
	BFME_TABLE_SLOT( setTower, BridgeBehaviorInterface, "?setTower@BridgeBehavior@@UAEXW4BridgeTowerType@@PAVObject@@@Z" )
	BFME_TABLE_SLOT( bridgeBehaviorInterfaceSlot01, BridgeBehaviorInterface, "?getTowerID@BridgeBehavior@@UAE?AW4ObjectID@@W4BridgeTowerType@@@Z" )
	BFME_TABLE_SLOT( bridgeBehaviorInterfaceSlot02, BridgeBehaviorInterface, "?createScaffolding@BridgeBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( bridgeBehaviorInterfaceSlot03, BridgeBehaviorInterface, "?removeScaffolding@BridgeBehavior@@UAEXXZ" )
	BFME_TABLE_SLOT( bridgeBehaviorInterfaceSlot04, BridgeBehaviorInterface, "?isScaffoldInMotion@BridgeBehavior@@UAE_NXZ" )
	BFME_TABLE_SLOT( bridgeBehaviorInterfaceSlot05, BridgeBehaviorInterface, "?get@Rva001F3600ByteField@@QBEEXZ" )
public:
	BFME_TABLE_SLOT( onDamage, DamageModuleInterface, "?onDamage@BridgeBehavior@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( damageModuleInterfaceSlot01, DamageModuleInterface, "?onHealing@BridgeBehavior@@UAEXPAVDamageInfo@@@Z" )
	BFME_TABLE_SLOT( damageModuleInterfaceSlot02, DamageModuleInterface, "?onBodyDamageStateChange@BridgeBehavior@@UAEXPBVDamageInfo@@W4BodyDamageType@@1@Z" )
};

// ??0BridgeBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
BridgeBehavior::BridgeBehavior( Thing *thing, const ModuleData *moduleData )
							: UpdateModule( thing, moduleData )
{
	Int i;
	m_scaffoldObjectIDList.clear();
	m_scaffoldPresent = false;

	for( i = 0; i < BRIDGE_MAX_TOWERS; ++i )
		m_towerID[ i ] = INVALID_ID;

	m_fxResolved = false;
	for( Int bodyState = BODY_PRISTINE; bodyState < BODYDAMAGETYPE_COUNT; ++bodyState )
	{
		// initialize the fx and ocl lists
		for( i = 0; i < MAX_BRIDGE_BODY_FX; ++i )
		{
			m_damageToOCL[ bodyState ][ i ] = 0;
			m_damageToFX[ bodyState ][ i ] = 0;
			m_repairToOCL[ bodyState ][ i ] = 0;
			m_repairToFX[ bodyState ][ i ] = 0;
		}
	}

	m_deathFrame = 0;
}
