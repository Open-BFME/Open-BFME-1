// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// Complete destructor 0x0028FCC0 and emitted scalar wrapper 0x00290190.
// Constructor 0x00290740, typed factories, and module-name getter establish
// the class; wrapper ILT 0x0000922D reaches the complete teardown.
// This destructor uses the BFME-era UpdateModule and emotion-container layout.
// Keep the recovered view in the proper source family instead of changing the
// shared reference headers.

#include <set>
#include <vector>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@EmotionTrackerUpdate@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?get@Rva0028FDC0@@QBEHXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@EmotionTrackerUpdate@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?xfer@EmotionTrackerUpdate@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0028FDB0Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?pick@Rva0028F4D0@@QAEXXZ")() throw(...);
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

struct Gen_t_000ef440_k4
{
	int value;
};

bool operator==(const Gen_t_000ef440_k4&, const Gen_t_000ef440_k4&);
bool operator<(const Gen_t_000ef440_k4&, const Gen_t_000ef440_k4&);

class EmotionTrackerUpdateSecondaryBase
{
public:
	virtual void slot() = 0;
};

class EmotionTrackerUpdate
	: public UpdateModule,
	  public EmotionTrackerUpdateSecondaryBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	virtual ~EmotionTrackerUpdate();

private:
	unsigned char m_unreconstructed_24[0x5c];
	_STL::vector<int> m_vector;
	unsigned char m_unreconstructed_8c[8];
	_STL::set<Gen_t_000ef440_k4> m_set;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?pick@Rva0028F4D0@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0028FDB0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@EmotionTrackerUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@EmotionTrackerUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot10, ObjectModule, "?get@Rva0028FDC0@@QBEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@EmotionTrackerUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1EmotionTrackerUpdate@@UAE@XZ
EmotionTrackerUpdate::~EmotionTrackerUpdate()
{
}
