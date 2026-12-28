// cl: /DNDEBUG /MD /EHsc

// Retail vtable stores and the module registry identify this body as
// AttributeModifierPoolUpdate, not W3DProjectileStreamDraw.

// stlport
#include <vector>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@AttributeModifierPoolUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00369d90@@QAEIXZ")() throw(...);
extern "C" void __identifier("?update@AttributeModifierPoolUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?xfer@AttributeModifierPoolUpdate@@MAEXPAVXfer@@@Z")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
	PB_DeepBase(Thing *, const ModuleData *);
	__forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
	void *m_f04;
	Object *m_object;
public:
	BFME_MODULE_SLOTS
};

class PB_BehaviorModuleInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef PB_BehaviorModuleInterface BehaviorModuleInterface;

typedef class PB_UpdateModuleInterface UpdateModuleInterface;
class PB_UpdateModuleInterface
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class UpdateModule : public PB_DeepBase,
	public PB_BehaviorModuleInterface,
	public PB_UpdateModuleInterface
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: PB_DeepBase(thing, moduleData),
		  m_f14(0),
		  m_f18(-1),
		  m_f1c(-1)
	{
	}

protected:
	void setWakeFrame(Object *, UpdateSleepTime);

	Object *getObject() const
	{
		return m_object;
	}

	unsigned int m_f14;
	int m_f18;
	int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

extern "C" void __identifier("?invoke@Rva001C4230@@QAEXXZ")() throw(...);

struct Gen_t_001d2940_p16cd
{
	int a[4];
	Gen_t_001d2940_p16cd();
	Gen_t_001d2940_p16cd(const Gen_t_001d2940_p16cd &);
	__forceinline ~Gen_t_001d2940_p16cd()
	{
		union { void (*symbol)(); void (Gen_t_001d2940_p16cd::*member)(); } call;
		call.symbol = &__identifier("?invoke@Rva001C4230@@QAEXXZ");
		(this->*call.member)();
	}
	Gen_t_001d2940_p16cd &operator=(const Gen_t_001d2940_p16cd &);
};

class ZeroArray
{
public:
	void initialize()
	{
		volatile unsigned int *p = m_values;
		*p++ = 0;
		*p++ = 0;
		*p++ = 0;
		*p++ = 0;
		*p++ = 0;
		*p++ = 0;
		*p = 0;
	}

	volatile unsigned int m_values[7];
};

class AttributeModifierPoolUpdate : public UpdateModule
{
public:
	AttributeModifierPoolUpdate(Thing *, const ModuleData *);

private:
	_STL::vector<Gen_t_001d2940_p16cd> m_modifiers;
	volatile unsigned int m_maxFrame;
	ZeroArray m_initial;
	volatile unsigned int m_tail[7];
public:
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?m@Gen_00369d90@@QAEIXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?xfer@AttributeModifierPoolUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@AttributeModifierPoolUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@AttributeModifierPoolUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0AttributeModifierPoolUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
AttributeModifierPoolUpdate::AttributeModifierPoolUpdate(
	Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	m_initial.initialize();
	_STL::vector<Gen_t_001d2940_p16cd> *modifiers = &m_modifiers;
	modifiers->erase(modifiers->begin(), modifiers->end());
	m_maxFrame = UPDATE_SLEEP_FOREVER;
	m_initial.m_values[0] = 0;
	m_tail[0] = 0;
	m_initial.m_values[1] = 0;
	m_tail[1] = 0;
	m_initial.m_values[2] = 0;
	m_tail[2] = 0;
	m_initial.m_values[3] = 0;
	m_tail[3] = 0;
	m_initial.m_values[4] = 0;
	m_tail[4] = 0;
	m_initial.m_values[5] = 0;
	m_tail[5] = 0;
	m_initial.m_values[6] = 0;
	m_tail[6] = 0;
	setWakeFrame(*(Object * volatile *)((char *)this + 8),
		UPDATE_SLEEP_FOREVER);
}
