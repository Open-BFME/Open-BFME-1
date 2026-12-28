// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// Complete destructor 0x00257940 and emitted scalar wrapper 0x00257C70.
// Constructor 0x002576E0, factories, module name, and vtable 0x00CB37C0
// establish the identity; wrapper ILT 0x0003E879 reaches this teardown.

#include <list>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ")() throw(...);

class ArrowStormUpdateRootBase
{
public:
    virtual ~ArrowStormUpdateRootBase();

private:
    unsigned char m_pad[8];
};

class ArrowStormUpdateBaseInterface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef ArrowStormUpdateBaseInterface1 BehaviorModuleInterface;
typedef class ArrowStormUpdateBaseInterface2 UpdateModuleInterface;
class ArrowStormUpdateBaseInterface2 { public: virtual void updateSlot00() = 0; private: unsigned char m_pad[0xC];
public:
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};
class ArrowStormUpdateBaseInterface3 { public: virtual void slot(); };

class ArrowStormUpdateObjectModule : public ArrowStormUpdateRootBase
{
};

class ArrowStormUpdateBehaviorModule : public ArrowStormUpdateObjectModule,
    public ArrowStormUpdateBaseInterface1
{
public:
    virtual ~ArrowStormUpdateBehaviorModule() {}
	BFME_BEHAVIOR_MODULE_SLOTS
};

class ArrowStormUpdateUpdateModule : public ArrowStormUpdateBehaviorModule,
    public ArrowStormUpdateBaseInterface2,
    public ArrowStormUpdateBaseInterface3
{
public:
    virtual ~ArrowStormUpdateUpdateModule() {}
	BFME_UPDATE_MODULE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialAbilityUpdate.h
class SpecialAbilityUpdate : public ArrowStormUpdateUpdateModule
{
public:
    virtual ~SpecialAbilityUpdate();

private:
    unsigned char m_pad[0xC4];
public:
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot24, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@SpecialAbilityUpdateUpdateInterface002AA9D0@@QAEHXZ" )
};

class ArrowStormUpdate : public SpecialAbilityUpdate
{
protected:
    virtual ~ArrowStormUpdate();

private:
    _STL::list<int> m_specialObjectIDList;
};

// ??1ArrowStormUpdate@@MAE@XZ
ArrowStormUpdate::~ArrowStormUpdate()
{
}
