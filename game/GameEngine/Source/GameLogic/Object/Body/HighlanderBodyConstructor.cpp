// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?m@Gen_0020e500@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor();

private:
	unsigned char m_data[8];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BodyModule.h
class BodyModuleInterface
{
public:
	virtual void bodyModuleInterfaceAnchor();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ActiveBody.h
class ActiveBody : public BehaviorModule,
	public BehaviorModuleInterface,
	public BodyModuleInterface
{
public:
	ActiveBody( Thing *thing, const ModuleData *moduleData );
	virtual ~ActiveBody();
	BFME_BEHAVIOR_MODULE_SLOTS_01_07_09_40
	BFME_TABLE_SLOT( behaviorSlot00, BehaviorModuleInterface, "?m@Gen_0020e500@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001b2ad0@@QAEHXZ" )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/HighlanderBody.h
class HighlanderBody : public ActiveBody
{
public:
	HighlanderBody( Thing *thing, const ModuleData *moduleData );
protected:
	virtual ~HighlanderBody();
};

HighlanderBody::HighlanderBody( Thing *thing, const ModuleData *moduleData )
	: ActiveBody( thing, moduleData )
{
}

HighlanderBody::~HighlanderBody()
{
}
