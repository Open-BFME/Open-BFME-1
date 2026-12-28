// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// A module destructor landed as a relocation-blind twin of
// game/GameEngine/Source/Common/AutoAbilityBehaviorDestructorThunk.cpp
// (0x001ED6E0).  Every differing slot is a per-class symbol -- its own EH
// table and its own three vtables -- so giving the class a distinct name is
// the whole conversion.  The class is named after its address: nothing in
// these bytes says which module it is.

#include "../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?rva0028b540Update@PB_Iface2@@QAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?Rva0028AAB0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@CommandButtonHuntUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?onObjectCreated@CommandButtonHuntUpdate@@UAEXPAVObject@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0028ABF0Named@@QBEPBDXZ")() throw(...);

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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "ascii_string.h"


class Open2Module28AC90 : public UpdateModule
{
public:
	virtual ~Open2Module28AC90();

private:
	AsciiString m_20;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0028ABF0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?onObjectCreated@CommandButtonHuntUpdate@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@CommandButtonHuntUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?Rva0028AAB0Noop@@YAXXZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceAnchor, UpdateModuleInterface, "?rva0028b540Update@PB_Iface2@@QAE?AW4UpdateSleepTime@@XZ" )
};

// @??1Open2Module28AC90@@UAE@XZ 0x0028AC90
Open2Module28AC90::~Open2Module28AC90()
{
}
