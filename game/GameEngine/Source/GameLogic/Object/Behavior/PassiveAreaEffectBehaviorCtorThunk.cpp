// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport

#include <list>

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@PassiveAreaEffectBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);

class Thing;
class ModuleData;
class Object;

#include "../../../../Include/GameLogic/Module/UpdateSleepTime.h"




#include "../../../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier( "?m@Gen_001ef410@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?name@Rva00202210Named@@QBEPBDXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeSeed@Gen_00202740@@QAEXPAVBfmeSeedTarget@@@Z" )() throw( ... );
extern "C" void __identifier( "?getModuleNameKey@PassiveAreaEffectBehavior@@UBE?AW4NameKeyType@@XZ" )() throw( ... );
extern "C" void __identifier( "?m@Gen_00113b40@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113B50Noop@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?rva00113B60@W3DLightDraw@@UAEXXZ" )() throw( ... );
extern "C" void __identifier( "?b_00113b70@@YAXXZ" )() throw( ... );
extern "C" void __identifier( "?Rva00113D10@@YGXHH@Z" )() throw( ... );
extern "C" void __identifier( "?m@Gen_0011a120@@QAEIXZ" )() throw( ... );
extern "C" void __identifier( "?collectTargets00202490@PassiveAreaEffectBehavior@@QAEXXZ" )() throw( ... );
extern "C" void __identifier( "?bfmeGo975A@BfmeA975@@QAEXPAUBfmeObj975A@@@Z" )() throw( ... );
extern "C" void __identifier( "?rva00201fd0@PassiveAreaEffectBehavior@@UAEXPAVObject@@@Z" )() throw( ... );
extern "C" void __identifier( "?bfmeFeedAY@BfmeOwnAY@@QAEXPAVBfmeSinkAY@@@Z" )() throw( ... );

class PassiveAreaEffectBehaviorRoot
{
public:
	PassiveAreaEffectBehaviorRoot(Thing *, const ModuleData *);
	virtual ~PassiveAreaEffectBehaviorRoot();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
public:
	BFME_TABLE_BASE
	virtual void passiveAreaEffectBehaviorRootSlot01() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot02() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot03() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot04() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot05() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot06() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot07() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot08() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot09() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot10() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot11() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot12() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot13() = 0;
	virtual void passiveAreaEffectBehaviorRootSlot14() = 0;
};

class PassiveAreaEffectBehaviorInterface
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef PassiveAreaEffectBehaviorInterface BehaviorModuleInterface;

typedef class PassiveAreaEffectUpdateInterface UpdateModuleInterface;
class PassiveAreaEffectUpdateInterface
{
public:
	virtual void updateSlot00() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class PassiveAreaEffectUpdateModule : public PassiveAreaEffectBehaviorRoot,
	public PassiveAreaEffectBehaviorInterface,
	public PassiveAreaEffectUpdateInterface
{
public:
	PassiveAreaEffectUpdateModule(Thing *thing, const ModuleData *moduleData)
		: PassiveAreaEffectBehaviorRoot(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1)
	{
	}

protected:
	void setWakeFrame(Object *, UpdateSleepTime);
	Object *getObject() const { return m_object; }

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;
public:
	BFME_BEHAVIOR_AND_UPDATE_MODULE_SLOTS
	BFME_UPDATE_MODULE_SLOT_01
};

class PassiveAreaEffectBehavior : public PassiveAreaEffectUpdateModule
{
public:
	PassiveAreaEffectBehavior(Thing *, const ModuleData *);

private:
	unsigned int m_unknown20;
	_STL::list<int> m_affectedObjects;
public:
	BFME_TABLE_SLOT( updateSlot00, UpdateModuleInterface, "?update@PassiveAreaEffectBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
public:
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot01, PassiveAreaEffectBehaviorRoot, "?m@Gen_001ef410@@QAEXXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot02, PassiveAreaEffectBehaviorRoot, "?name@Rva00202210Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot03, PassiveAreaEffectBehaviorRoot, "?bfmeSeed@Gen_00202740@@QAEXPAVBfmeSeedTarget@@@Z" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot04, PassiveAreaEffectBehaviorRoot, "?getModuleNameKey@PassiveAreaEffectBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot05, PassiveAreaEffectBehaviorRoot, "?m@Gen_00113b40@@QAEXXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot06, PassiveAreaEffectBehaviorRoot, "?Rva00113B50Noop@@YAXXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot07, PassiveAreaEffectBehaviorRoot, "?rva00113B60@W3DLightDraw@@UAEXXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot08, PassiveAreaEffectBehaviorRoot, "?b_00113b70@@YAXXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot09, PassiveAreaEffectBehaviorRoot, "?Rva00113D10@@YGXHH@Z" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot10, PassiveAreaEffectBehaviorRoot, "?m@Gen_0011a120@@QAEIXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot11, PassiveAreaEffectBehaviorRoot, "?collectTargets00202490@PassiveAreaEffectBehavior@@QAEXXZ" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot12, PassiveAreaEffectBehaviorRoot, "?bfmeGo975A@BfmeA975@@QAEXPAUBfmeObj975A@@@Z" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot13, PassiveAreaEffectBehaviorRoot, "?rva00201fd0@PassiveAreaEffectBehavior@@UAEXPAVObject@@@Z" )
	BFME_TABLE_SLOT( passiveAreaEffectBehaviorRootSlot14, PassiveAreaEffectBehaviorRoot, "?bfmeFeedAY@BfmeOwnAY@@QAEXPAVBfmeSinkAY@@@Z" )
};

// ??0PassiveAreaEffectBehavior@@QAE@PAVThing@@PBVModuleData@@@Z
PassiveAreaEffectBehavior::PassiveAreaEffectBehavior(Thing *thing,
	const ModuleData *moduleData)
	: PassiveAreaEffectUpdateModule(thing, moduleData)
{
	m_unknown20 = 0;
	m_affectedObjects.clear();
	setWakeFrame(getObject(), UPDATE_SLEEP_NONE);
}
