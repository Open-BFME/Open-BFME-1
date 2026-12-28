// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
// readable body of ??0HijackerUpdate@@: game/GameEngine/Source/GameLogic/Object/Update/HijackerUpdate.cpp

// Retail's incremental-link thunk at 0x0003A382 forwards to this 95-byte
// constructor body at 0x00295B20.  The focused hierarchy follows the
// authoritative HijackerUpdate header: UpdateModule's three subobjects and
// fields at +0x14/+0x18/+0x1c, then the target ID, Coord3D, and three flags.
// Keeping the base constructor external preserves its proven retail pin;
// Coord3D is a real member so zero() remains the compiler's construction
// barrier between the flag stores and the final vtable stores.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeGo987B@BfmeA987@@QAEXXZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_00295C70@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@HijackerUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva00295BA0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@HijackerUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
class Coord3D
{
public:
	Coord3D() {}
	void zero() { m_x = 0.0f; m_y = 0.0f; m_z = 0.0f; }
private:
	float m_x;
	float m_y;
	float m_z;
};

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
	PB_DeepBase(Thing *, const ModuleData *);
	__forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }
protected:
	void *m_f04;
	void *m_f08;
public:
	BFME_MODULE_SLOTS
};

class PB_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef PB_Iface1 BehaviorModuleInterface;
typedef class PB_Iface2 UpdateModuleInterface;
class PB_Iface2 { public: virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public PB_DeepBase, public PB_Iface1, public PB_Iface2
{
public:
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: PB_DeepBase(thing, moduleData), m_f14(0), m_f18(-1), m_f1c(-1) {}

private:
	unsigned int m_f14;
	int m_f18;
	int m_f1c;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_BEHAVIOR_AND_UPDATE_MODULE_PRIMARY_SLOTS( PB_DeepBase )
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/HijackerUpdate.h
class HijackerUpdate : public UpdateModule
{
public:
	HijackerUpdate(Thing *, const ModuleData *);

private:
	unsigned int m_targetID;
	Coord3D m_ejectPos;
	unsigned char m_update;
	unsigned char m_isInVehicle;
	unsigned char m_wasTargetAirborne;
public:
	BFME_TABLE_SLOT( moduleSlot01, PB_DeepBase, "?bfmeGo987B@BfmeA987@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00295BA0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00295C70@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getClassMemoryPool@HijackerUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@HijackerUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0HijackerUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
HijackerUpdate::HijackerUpdate(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData)
{
	m_targetID = 0;
	m_update = 0;
	m_isInVehicle = 0;
	m_wasTargetAirborne = 0;
	m_ejectPos.zero();
}
