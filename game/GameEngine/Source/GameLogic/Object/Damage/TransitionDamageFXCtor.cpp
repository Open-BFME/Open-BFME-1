// cl: /DNDEBUG /MD /EHsc

// Open-BFME5: TransitionDamageFX constructor.

#include <string.h>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"

class Thing;
class ModuleData;
class Object;

extern "C" char TransitionDamageFX_vtbl0;
extern "C" char TransitionDamageFX_vtblC;
extern "C" char TransitionDamageFX_vtbl10;

#include "../../../../Include/Common/bfme_table_slot.h"

class ObjectModule
{
public:
	ObjectModule(Thing *, const ModuleData *);
protected:
	virtual ~ObjectModule();
public:

protected:
	void *m_f04;
	Object *m_object;
};

class TransitionDamageFXIface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef TransitionDamageFXIface1 BehaviorModuleInterface;

class TransitionDamageFXIface2
{
public:
	virtual void slot() = 0;
public:
	BFME_TABLE_BASE
	virtual void transitionDamageFXIface2Slot01() = 0;
	virtual void transitionDamageFXIface2Slot02() = 0;
};

class __declspec(novtable) TransitionDamageFX : public ObjectModule,
	public TransitionDamageFXIface1,
	public TransitionDamageFXIface2
{
public:
	TransitionDamageFX(Thing *, const ModuleData *);
	virtual ~TransitionDamageFX();

private:
	unsigned int m_formationData[0x30];
	volatile unsigned int m_fD4;
	volatile unsigned int m_fD8;
	volatile unsigned int m_fDC;
public:
	BFME_BEHAVIOR_MODULE_SLOTS
};

// ??0TransitionDamageFX@@QAE@PAVThing@@PBVModuleData@@@Z
TransitionDamageFX::TransitionDamageFX(Thing *thing, const ModuleData *moduleData)
	: ObjectModule(thing, moduleData)
{
	*(void *volatile *)this = &TransitionDamageFX_vtbl0;
	*(void *volatile *)((char *)this + 0x0c) = &TransitionDamageFX_vtblC;
	*(void *volatile *)((char *)this + 0x10) = &TransitionDamageFX_vtbl10;
	m_fD4 = 0;
	m_fD8 = 0;
	m_fDC = 0;
	memset(m_formationData, 0, sizeof(m_formationData));
}
