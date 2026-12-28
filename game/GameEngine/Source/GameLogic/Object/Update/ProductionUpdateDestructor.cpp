// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// The retail ProductionUpdate destructor uses the BFME-era multiple-inheritance
// layout.  Keep that recovered layout in the proper source area rather than
// changing the shared reference headers or retaining a generic destructor TU.

#include <list>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getDisabledTypesToProcess@ProductionUpdate@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?update@ProductionUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@ProductionUpdate@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@ProductionUpdate@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0029CBD0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);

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
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
protected:
	virtual ~ObjectModule();

private:
	const void *m_moduleData;
private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	unsigned int m_updateState;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

template <int Number>
class ProductionUpdateSecondaryBase
{
public:
	virtual void slot();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ProductionUpdate.h
class ProductionEntry
{
public:
	virtual void *scalarDeletingDestructor(unsigned int flags);
};

class ProductionUpdateOwner
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0c(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual void slot24(); virtual void slot28(); virtual void slot2c();
	virtual void slot30(); virtual void slot34(); virtual void slot38();
	virtual void slot3c(); virtual void slot40(); virtual void slot44();
	virtual void slot48();
	virtual void slot4c(void *arg);
};

// The retail global at 0x012ED668 is EA's AudioManager *TheAudio, defined once
// in game/GameEngine/Source/Common/Audio/GameAudio.cpp.  This TU keeps its own
// address-derived view of that object and casts at the use, so the reference
// names the one linked global.
class AudioManager;
extern AudioManager *TheAudio;
static inline ProductionUpdateOwner *localAudio() { return (ProductionUpdateOwner *)TheAudio; }

class ProductionUpdate
	: public UpdateModule,
	  public ProductionUpdateSecondaryBase<1>,
	  public ProductionUpdateSecondaryBase<2>
{
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot27, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	virtual ~ProductionUpdate();

private:
	void removeEntry(ProductionEntry *entry);

	ProductionEntry *m_productionQueue;
	unsigned char m_unreconstructed_2c[0xb0];
	_STL::list<int> m_list;
	unsigned char m_unreconstructed_e0[4];
	void *m_unreconstructed_e4;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0029CBD0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@ProductionUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@ProductionUpdate@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@ProductionUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@ProductionUpdate@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

// ??1ProductionUpdate@@UAE@XZ
ProductionUpdate::~ProductionUpdate()
{
	while (m_productionQueue)
	{
		ProductionEntry *entry = m_productionQueue;
		removeEntry(entry);
		if (entry)
		{
			entry->scalarDeletingDestructor(1);
		}
	}

	if (localAudio())
	{
		localAudio()->slot4c(m_unreconstructed_e4);
	}
}
