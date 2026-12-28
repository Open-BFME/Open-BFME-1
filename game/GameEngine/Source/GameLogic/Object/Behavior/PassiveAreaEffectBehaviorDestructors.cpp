// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// PassiveAreaEffectBehavior complete destructor 0x002022B0 and naturally
// emitted scalar wrapper 0x00202390. Constructor 0x00202100 installs
// vtable 0x010A5304; wrapper ILT 0x000116E4 reaches this complete body.
//
// The smallest instance of the module-destructor shape
// OpenContainDestructors.cpp works out in full: three vptr writes at 0x00,
// 0x0C and 0x10, one container member, then the inlined ~UpdateModule and
// ~BehaviorModule vptr restores (0x109CBAC at 0x10, 0x109CB5C at 0x00,
// 0x109CA98 at 0x0C) and the out-of-line base destructor at 0x00113D40.
//
// UpdateModule ends at 0x20 and the member sits at 0x24, so this class adds one
// word of its own ahead of it. The member is an _STL::list<int> reached through
// the 0x000E5E70 copy of _List_base<int>::~_List_base.

#include <list>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@PassiveAreaEffectBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@PassiveAreaEffectBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00202740@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00202210Named@@QBEPBDXZ")() throw(...);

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
	unsigned int m_updateState;					///< out to sizeof() == 0x20
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class PassiveAreaEffectBehavior : public UpdateModule
{
protected:
	virtual ~PassiveAreaEffectBehavior();

private:
	unsigned char m_unreconstructed_20[4];		///< retail this+0x20
	_STL::list<int> m_list;						///< retail this+0x24
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva00202210Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00202740@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@PassiveAreaEffectBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@PassiveAreaEffectBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1PassiveAreaEffectBehavior@@MAE@XZ
PassiveAreaEffectBehavior::~PassiveAreaEffectBehavior()
{
}
