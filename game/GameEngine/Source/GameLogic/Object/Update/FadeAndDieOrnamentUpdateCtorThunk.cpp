// cl: /DNDEBUG /MD /EHsc

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@FadeAndDieOrnamentUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002923B0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002922E0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?bfmeGo987A@BfmeA987@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);

class Thing;
class ModuleData;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual void objectModuleAnchor();
	ObjectModule(Thing *, const ModuleData *);

protected:
	const ModuleData *m_moduleData;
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
	virtual void updateModuleInterfaceAnchor();
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class FadeAndDieOrnamentData
{
public:
	FadeAndDieOrnamentData()
		: m_00(0x3f800000), m_04(0x3f800000), m_08(0x3f800000), m_0c(0),
		  m_10(1), m_14(1), m_18(1), m_1c(-1), m_20(-1), m_24(0)
	{
	}

	unsigned int m_00;
	unsigned int m_04;
	unsigned int m_08;
	unsigned int m_0c;
	unsigned int m_10;
	unsigned int m_14;
	unsigned int m_18;
	int m_1c;
	int m_20;
	int m_24;
};

class FadeAndDieOrnamentUpdate : public ObjectModule,
	public BehaviorModuleInterface,
	public UpdateModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_BEHAVIOR_MODULE_COMMON_SLOTS
	FadeAndDieOrnamentUpdate(Thing *, const ModuleData *);

private:
	unsigned int m_14;
	int m_18;
	int m_1c;
	unsigned int m_20;
	unsigned int m_24;
	FadeAndDieOrnamentData m_data;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?bfmeGo987A@BfmeA987@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002922E0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002923B0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@FadeAndDieOrnamentUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot05, ObjectModule, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot06, ObjectModule, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot07, ObjectModule, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( moduleSlot09, ObjectModule, "?Rva00113D10@@YGXHH@Z" )
	BFME_UPDATE_MODULE_SLOT_01
};

// ??0FadeAndDieOrnamentUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
FadeAndDieOrnamentUpdate::FadeAndDieOrnamentUpdate(
	Thing *thing, const ModuleData *moduleData)
	: ObjectModule(thing, moduleData),
	  m_14(0), m_18(-1), m_1c(-1)
{
	m_20 = 0;
	m_24 = 0;
	m_data = *(const FadeAndDieOrnamentData *)((const unsigned char *)m_moduleData + 0x0c);
}
