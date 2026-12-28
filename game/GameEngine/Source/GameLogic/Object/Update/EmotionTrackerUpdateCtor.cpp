// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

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

class ModuleData;
class Object;
class Emotion;
class EmotionTrackerUpdateEntry;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Thing.h
class Thing
{
public:
	virtual void unused00();
	virtual void unused04();
	virtual Object *asObject();

	unsigned char m_unknown04[0x70];
	unsigned int m_id;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	ObjectModule(Thing *thing, const ModuleData *moduleData);
	virtual ~ObjectModule();

protected:
	const ModuleData *m_moduleData;
	Thing *m_object;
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
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	BehaviorModule(Thing *thing, const ModuleData *moduleData)
		: ObjectModule(thing, moduleData) {}
	virtual ~BehaviorModule();
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	UpdateModule(Thing *thing, const ModuleData *moduleData)
		: BehaviorModule(thing, moduleData),
		  m_nextCallFrameAndPhase(0),
		  m_indexInLogic(-1),
		  m_updateState(-1) {}
	virtual ~UpdateModule();

private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_updateState;
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class EmotionTrackerUpdateSecondaryBase
{
public:
	virtual void slot();
};

struct Gen_t_000ef440_k4
{
	int value;
	Gen_t_000ef440_k4();
	Gen_t_000ef440_k4(const Gen_t_000ef440_k4 &other);
	~Gen_t_000ef440_k4();
	Gen_t_000ef440_k4 &operator=(const Gen_t_000ef440_k4 &other);
};

bool operator==(const Gen_t_000ef440_k4 &left, const Gen_t_000ef440_k4 &right);
bool operator<(const Gen_t_000ef440_k4 &left, const Gen_t_000ef440_k4 &right);

class EmotionTrackerUpdateModuleData
{
public:
	unsigned char m_unknown00[0x0c];
	unsigned int m_distributionCount;
	unsigned char m_unknown10[0x20];
	std::vector<EmotionTrackerUpdateEntry *> m_entries;
};

class EmotionSystem
{
public:
	Emotion *createEmotion(EmotionTrackerUpdateEntry *entry, Object *object);
};

extern EmotionSystem *TheEmotionSystem;

struct EmotionTrackerStateTail
{
	EmotionTrackerStateTail()
		: m_currentEmotion(-1), m_unknownb4(-1) {}

	int m_currentEmotion;
	int m_unknowna4;
	int m_unknowna8;
	int m_unknownac;
	bool m_enabled;
	int m_unknownb4;
};

class EmotionTrackerUpdate
	: public UpdateModule,
	  public EmotionTrackerUpdateSecondaryBase
{
public:
	BFME_TABLE_SLOT( behaviorSlot05, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	EmotionTrackerUpdate(Thing *thing, const ModuleData *moduleData);
	virtual ~EmotionTrackerUpdate();

private:
	bool m_active[10];
	unsigned int m_startFrame[10];
	unsigned int m_endFrame[10];
	std::vector<Emotion *> m_emotions;
	int m_unknown8c;
	unsigned int m_distributionIndex;
	std::set<Gen_t_000ef440_k4> m_emotionTypes;
	EmotionTrackerStateTail m_state;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?pick@Rva0028F4D0@@QAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0028FDB0Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@EmotionTrackerUpdate@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@EmotionTrackerUpdate@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( moduleSlot10, ObjectModule, "?get@Rva0028FDC0@@QBEHXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@EmotionTrackerUpdate@@UAE?AW4UpdateSleepTime@@XZ" )
};

EmotionTrackerUpdate::EmotionTrackerUpdate(Thing *thing, const ModuleData *moduleData)
	: UpdateModule(thing, moduleData),
	  m_unknown8c(0)
{
	const EmotionTrackerUpdateModuleData *data =
		reinterpret_cast<const EmotionTrackerUpdateModuleData *>(m_moduleData);

	m_state.m_unknowna4 = 0;
	m_state.m_unknowna8 = 0;
	m_state.m_unknownac = 0;
	m_state.m_enabled = true;

	for (int i = 0; i < 10; ++i)
	{
		m_active[i] = false;
		m_startFrame[i] = 0;
		m_endFrame[i] = 0;
	}

	if (data->m_distributionCount > 0)
		m_distributionIndex = m_object->m_id % data->m_distributionCount + 1;
	else
		m_distributionIndex = 1;

	for (unsigned int i = 0; i < data->m_entries.size(); ++i)
	{
		Object *object = thing != 0 ? thing->asObject() : 0;
		Emotion *emotion = TheEmotionSystem->createEmotion(data->m_entries[i], object);
		if (emotion != 0)
			m_emotions.push_back(emotion);
	}
}
