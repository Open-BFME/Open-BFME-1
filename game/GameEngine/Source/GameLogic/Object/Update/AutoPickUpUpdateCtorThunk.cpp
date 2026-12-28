// cl: /DNDEBUG /MD /EHsc
// AutoPickUpUpdate constructor, retail RVA 0x00281AB0 (175 bytes).
//
// The retail body calls the shared ObjectModule constructor through ILT
// 0x000170E4, inlines UpdateModule's three scalar initialisers, installs the
// AutoPickUpUpdate interface, and then installs the four most-derived vtables.
// The sole named caller is friend_newModuleInstance at 0x00119AB0.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?bfmeSeed@Gen_00281CD0@@QAEXPAVBfmeSeedTarget@@@Z")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@AutoPickUpUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?name@Rva00281B90Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?update@AutoPickUpUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class ModuleData;

class Thing;

// The retail AutoPickUp module-data field table at 0x00CBB9D0 names the
// scalar at +0x08 "ScanDelayTime".  The module-data constructor independently
// writes its first post-base scalar at that offset; retain the table RVA and
// offset in the local name until the complete class header is recovered.
struct AutoPickUpUpdateModuleData
{
	unsigned char m_moduleDataBase00[8];
	unsigned int m_scanDelayTimeField_00CBB9D0_08;
};

extern int GetGameLogicRandomValue(int, int, const char *, int);

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
	PB_DeepBase(Thing *, const ModuleData *);
	__forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
	const ModuleData *m_moduleData;
	Thing *m_object;
public:
	BFME_MODULE_SLOTS
};

class PB_Iface1
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef PB_Iface1 BehaviorModuleInterface;

typedef class PB_Iface2 UpdateModuleInterface;
class PB_Iface2
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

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

class AutoPickUpUpdateIface
{
public:
	virtual void slot();
};

class AutoPickUpUpdate : public UpdateModule, public AutoPickUpUpdateIface
{
public:
	AutoPickUpUpdate(Thing *, const ModuleData *);

private:
	int m_updateDelay;
	bool m_alwaysHeal;
	bool m_neverHeal;
public:
	BFME_TABLE_SLOT( behaviorSlot26, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	BFME_TABLE_SLOT( moduleSlot02, PB_DeepBase, "?name@Rva00281B90Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, PB_DeepBase, "?bfmeSeed@Gen_00281CD0@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, PB_DeepBase, "?getModuleNameKey@AutoPickUpUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@AutoPickUpUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??0AutoPickUpUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
AutoPickUpUpdate::AutoPickUpUpdate(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData),
	  m_updateDelay(0),
	  m_alwaysHeal(false),
	  m_neverHeal(false)
{
	const AutoPickUpUpdateModuleData *data =
		reinterpret_cast<const AutoPickUpUpdateModuleData *>(m_moduleData);
	m_updateDelay += GetGameLogicRandomValue(
		0, data->m_scanDelayTimeField_00CBB9D0_08,
		"F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Update\\AutoPickUpUpdate.cpp",
		0x86);
}

typedef char AutoPickUpObjectSizeCheck[sizeof(AutoPickUpUpdate) == 0x2c ? 1 : -1];
typedef char AutoPickUpModuleBaseSizeCheck[sizeof(PB_DeepBase) == 0x0c ? 1 : -1];
