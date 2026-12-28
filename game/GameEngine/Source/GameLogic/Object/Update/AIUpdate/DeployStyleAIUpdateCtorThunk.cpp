// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: DeployStyleAIUpdate module ctor.
//
// AnimalAIUpdate's base (ILT 0x000292A3) and five novtable interface bases. The
// object at +0x340 is a member rather than a base: retail loads its address
// before the vtbl writes but calls its constructor after them, which is where
// member initialisation runs.
//
// The thirteen zero stores that follow are in retail's order, which is neither
// declaration nor address order. They sit behind a call, so they do not float
// above the vtbl group.

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();

	unsigned int m_04;
	Object *m_object;							///< retail this+0x08
};

class __declspec(novtable) DeployStyleAIUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef DeployStyleAIUpdateIface1 BehaviorModuleInterface;

class __declspec(novtable) DeployStyleAIUpdateIface2
{
public:
	virtual void deployStyleIface2Anchor();

	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
};

class __declspec(novtable) DeployStyleAIUpdateIface3
{
public:
	virtual void deployStyleIface3Anchor();
};

class __declspec(novtable) DeployStyleAIUpdateIface4
{
public:
	virtual void deployStyleIface4Anchor();

	unsigned char m_unreconstructed_28[0x318];	///< retail this+0x28 .. +0x340
};

class DeployStyleAIUpdateMember
{
public:
	DeployStyleAIUpdateMember();				///< ILT 0x0001A9B0

	unsigned char m_unreconstructed_00[0xA0];	///< retail this+0x340 .. +0x3E0
};

class DeployStyleAIUpdateBase : public BehaviorModule
{
public:
	DeployStyleAIUpdateBase(Thing *thing, const ModuleData *moduleData);
};

class DeployStyleAIUpdate : public DeployStyleAIUpdateBase,
	public DeployStyleAIUpdateIface1,
	public DeployStyleAIUpdateIface2,
	public DeployStyleAIUpdateIface3,
	public DeployStyleAIUpdateIface4
{
public:
	DeployStyleAIUpdate(Thing *thing, const ModuleData *moduleData);

protected:
	DeployStyleAIUpdateMember m_340;			///< retail this+0x340

	bool m_hasOutsideCommand;
	unsigned int m_state;
	unsigned int m_frameToWakeForDeploy;
	unsigned int m_designatedTargetID;
	unsigned int m_attackObjectID;
	unsigned int m_3f4;
	unsigned int m_3f8;
	unsigned int m_3fc;
	bool m_isAttackMultiple;
	bool m_isAttackObject;
	bool m_isAttackPosition;
	bool m_isGuardingPosition;
	bool m_overriddenAttack;
public:
	BFME_BEHAVIOR_MODULE_SLOTS_10_17
	BFME_BEHAVIOR_MODULE_SLOTS_19_23
	BFME_BEHAVIOR_MODULE_SLOTS_25_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?Rva00119EC0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_0027f1f0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot02, BehaviorModuleInterface, "?m@Gen_00119ed0@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot03, BehaviorModuleInterface, "?Rva00119EE0@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?Rva00119EF0ReturnZero@@YAHXZ" )
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?m@Gen_00119f00@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00119f10@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot07, BehaviorModuleInterface, "?m@Gen_00119f20@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?m@Gen_00119f30@@QAEHXZ" )
	BFME_TABLE_SLOT( behaviorSlot18, BehaviorModuleInterface, "?get@Rva0027F1E0Owner@@QAEPAXXZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?Rva0011A020ReturnZero@@YAHXZ" )
};

// ??0DeployStyleAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
DeployStyleAIUpdate::DeployStyleAIUpdate(Thing *thing, const ModuleData *moduleData)
	: DeployStyleAIUpdateBase(thing, moduleData)
{
	m_hasOutsideCommand = false;
	m_state = 0;
	m_frameToWakeForDeploy = 0;
	m_designatedTargetID = 0;
	m_isAttackMultiple = false;
	m_overriddenAttack = false;
	m_isGuardingPosition = false;
	m_isAttackObject = false;
	m_attackObjectID = 0;
	m_isAttackPosition = false;
	m_3f4 = 0;
	m_3f8 = 0;
	m_3fc = 0;
}
