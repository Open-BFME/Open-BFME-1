// cl: /DNDEBUG /MD /EHsc
// readable body of ??1SupplyTruckAIUpdate@@: game/GameEngine/Source/GameLogic/Object/Update/AIUpdate/SupplyTruckAIUpdate.cpp
// Open-BFME5: lift SupplyTruckAIUpdate dtor __emit thunk to clean C++.
// Primary base (0x340 bytes) carries the four interface subobjects at
// +0x0C/+0x10/+0x20/+0x24; SupplyTruckAIInterface is the secondary direct
// base at +0x340. Body virtual-deletes the heap pointer at +0x344 and clears
// it; the member at +0x364 has an out-of-line dtor; the primary base dtor is
// out-of-line as well.

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class ST_RootBase
{
public:
    virtual ~ST_RootBase();

private:
    unsigned char m_pad[8];
};

class ST_Iface1 { public: 
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
 };
typedef ST_Iface1 BehaviorModuleInterface;
class ST_Iface2 { public: virtual void vslot(); private: unsigned char m_pad[0xC]; };
class ST_Iface3 { public: virtual void vslot(); };
class ST_Iface4 { public: virtual void vslot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface : public ST_RootBase, public ST_Iface1, public ST_Iface2, public ST_Iface3, public ST_Iface4
{
public:
    virtual ~AIUpdateInterface();

private:
    unsigned char m_pad[0x318];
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

class ST_SupplyTruckAIInterface { public: virtual void vslot(); };

class ST_HeapObj
{
public:
    virtual ~ST_HeapObj();
};

class ST_MemberObj
{
public:
    ~ST_MemberObj();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyTruckAIUpdate.h
class SupplyTruckAIUpdate : public AIUpdateInterface, public ST_SupplyTruckAIInterface
{
public:
    virtual ~SupplyTruckAIUpdate();

private:
    ST_HeapObj *m_member;
    unsigned char m_pad2[0x1C];
    ST_MemberObj m_obj;
};

// ??1SupplyTruckAIUpdate@@UAE@XZ
SupplyTruckAIUpdate::~SupplyTruckAIUpdate()
{
    delete m_member;
    m_member = 0;
}
