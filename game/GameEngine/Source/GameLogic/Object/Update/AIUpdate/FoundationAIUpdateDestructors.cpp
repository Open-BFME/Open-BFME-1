// cl: /DNDEBUG /MD /EHsc
// Complete destructor 0x002B9D60 and emitted scalar wrapper 0x002BA130.
// Constructor 0x002BA040, module factories/name, and vtable 0x00CC734C
// identify the class; wrapper ILT 0x0000E791 reaches this complete teardown.

#include "../../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@FoundationAIUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@FoundationAIUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002B9EC0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002B9E00Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?noop@Rva002B9F50@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?m@Gen_002b9e10@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?bfmeGoFEG@BfmeThingFEG@@QAEXPAX@Z")() throw(...);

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
	// name_oracle: UpdateModule+0x14, layout_witness confidence 1.00.
	unsigned int m_nextCallFrameAndPhase;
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

class Gen_dtor_000b33c0
{
public:
	virtual ~Gen_dtor_000b33c0();

private:
	unsigned char m_data[0x6c];
};

class FoundationAIUpdate : public UpdateModule,
	public FoundationAIUpdateIface3
{
public:
	BFME_TABLE_SLOT( behaviorSlot37, BehaviorModuleInterface, "?m@Gen_002b9e10@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?noop@Rva002B9F50@@QAEXH@Z" )
	BFME_TABLE_SLOT( behaviorSlot40, BehaviorModuleInterface, "?bfmeGoFEG@BfmeThingFEG@@QAEXPAX@Z" )
protected:
	virtual ~FoundationAIUpdate();

private:
	Gen_dtor_000b33c0 m_member;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002B9E00Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002B9EC0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@FoundationAIUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterfaceAnchor, UpdateModuleInterface, "?update@FoundationAIUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1FoundationAIUpdate@@MAE@XZ
FoundationAIUpdate::~FoundationAIUpdate()
{
}
