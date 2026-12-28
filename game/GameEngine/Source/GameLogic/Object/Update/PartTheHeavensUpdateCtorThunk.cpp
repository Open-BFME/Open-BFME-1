// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: PartTheHeavensUpdate constructor.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_00299B60@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getModuleNameKey@PartTheHeavensUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?invoke@Rva00299D80TailPairForwarder@@QAEXXZ")() throw(...);
extern "C" void __identifier("?name@Rva002998C0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@PartTheHeavensUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/GameLogic.h
class GameLogic
{
public:
	unsigned char m_pad[0x3c];
	unsigned int m_frame;
};

extern GameLogic *TheGameLogic;

class ObjectModule
{
public:
	ObjectModule(Thing *, const ModuleData *);
protected:
	virtual ~ObjectModule();
public:

protected:
	Object *m_object;
	const ModuleData *m_moduleData;
public:
	BFME_MODULE_SLOTS
};

class PartTheHeavensUpdateIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef PartTheHeavensUpdateIface1 BehaviorModuleInterface;

typedef class PartTheHeavensUpdateIface2 UpdateModuleInterface;
class PartTheHeavensUpdateIface2
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public ObjectModule,
	public PartTheHeavensUpdateIface1,
	public PartTheHeavensUpdateIface2
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

protected:
	Object *getObject() const { return m_object; }

private:
	unsigned int m_f14;
	int m_f18;
	int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class PartTheHeavensUpdate : public UpdateModule
{
public:
	PartTheHeavensUpdate(Thing *, const ModuleData *);
protected:
	virtual ~PartTheHeavensUpdate();

private:
	unsigned int m_nextUpdateFrame;
	void *m_pointee;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?invoke@Rva00299D80TailPairForwarder@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002998C0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_00299B60@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@PartTheHeavensUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@PartTheHeavensUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0PartTheHeavensUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
PartTheHeavensUpdate::PartTheHeavensUpdate(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData), m_nextUpdateFrame(0x3fffffff), m_pointee(0)
{
	if (getObject())
		m_nextUpdateFrame = TheGameLogic->m_frame;
}
