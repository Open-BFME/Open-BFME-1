// ??1DeployStyleAIUpdate@@MAE@XZ
#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

// This unit used to carry an address-derived private view, whose base table
// it emitted as ??_7DeployStyleAIUpdateRva002B53E0@@6BAIUpdateInterface@@@ at
// retail 0x010C64B0. That spelling is retired below with the class name;
// the address is the recorded DeployStyleAIUpdate table.
// Open-BFME5: clean C++ recovery of the 113-byte destructor at 0x002B53E0.
// cl: /DNDEBUG /MD /EHsc
//
// Retail's dtor stores five vftable addresses into `this` at +0x00, +0x0C,
// +0x10, +0x20 and +0x24 and makes two direct calls:
//   0x00008B61  a scalar member destructor (the 0x340 subobject)
//   0x0001C774  the base-class destructor, whose ILT routes to
//               ??1AIUpdateInterface@@UAE@XZ (0x0027EF60, the ledger row in
//               game/GameEngine/Source/GameLogic/Object/Update/
//               AIUpdateInterfaceDestructors.cpp).
//
// The class is DeployStyleAIUpdate, not the address-derived placeholder this
// unit used to carry: the five tables the dtor installs are the ones
// dir32_addresses.csv records for that class (0x010C64B0 primary,
// 0x010C63E8/0x010C63DC/0x010C63D8/0x010C63BC for Iface1..4), and the rest of
// the class is already matched (??0DeployStyleAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
// at 0x002B5510, ?update, ?aiDoCommand, ?setMyState).
//
// The empty DeployStyleAIUpdateBase level reproduces retail's primary-table
// name: `??_7X@@6B<Y>@@@` names the base subobject that owns the vptr, and
// retail spells it with the intermediate level, so DeployStyleAIUpdate must
// reach AIUpdateInterface through it. The level adds no member and no virtual,
// so every offset below is unchanged, and its implicit destructor forwards to
// AIUpdateInterface's, which is the call retail makes.
//
// The four interface bases carry a single pure virtual each. They exist only
// to give the derived class one vtable slot per base, so the derived class
// emits one secondary vftable per base, exactly as retail does. Pure virtual
// slots fill with the CRT's _purecall entry instead, so no symbol is
// referenced.
//
// The destructor is protected: ilt_oracle confirms
// ??1DeployStyleAIUpdate@@MAE@XZ and contradicts the public QAE/UAE and the
// scalar-deleting spellings.
class Object;

// Retail's 0x0027EF60 body; declared, never defined here, so the link picks
// up AIUpdateInterfaceDestructors.cpp's matched row.
class AIUpdateInterface
{
public:
	virtual ~AIUpdateInterface();
	unsigned int m_04;
	Object *m_object;
};

class DeployStyleAIUpdateBase : public AIUpdateInterface
{
};

class __declspec(novtable) DeployStyleAIUpdateIface1
{
public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef DeployStyleAIUpdateIface1 BehaviorModuleInterface;

class __declspec(novtable) DeployStyleAIUpdateIface2
{
public: virtual void anchor2() = 0;
	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
};

class __declspec(novtable) DeployStyleAIUpdateIface3
{
public: virtual void anchor3() = 0;
};

class __declspec(novtable) DeployStyleAIUpdateIface4
{
public: virtual void anchor4() = 0;
	unsigned char m_body[0x318];
};

class GiantBirdMemberA
{
public:
	~GiantBirdMemberA();
	unsigned char m_body[0xa0];
};

class DeployStyleAIUpdate : public DeployStyleAIUpdateBase,
	public DeployStyleAIUpdateIface1,
	public DeployStyleAIUpdateIface2,
	public DeployStyleAIUpdateIface3,
	public DeployStyleAIUpdateIface4
{
protected:
	virtual ~DeployStyleAIUpdate();

private:
	GiantBirdMemberA m_member;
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

// @??1DeployStyleAIUpdate@@MAE@XZ 0x002B53E0
DeployStyleAIUpdate::~DeployStyleAIUpdate()
{
}
