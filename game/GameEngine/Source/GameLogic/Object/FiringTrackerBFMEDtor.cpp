// cl: /DNDEBUG /MD /EHsc
// readable body of ??1FiringTracker@@MAE@XZ: game/GameEngine/Source/GameLogic/Object/FiringTracker.cpp

#include "../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getDisabledTypesToProcess@PoisonedBehavior@@UBE?AV?$BitFlags@$0N@@@XZ")() throw(...);
extern "C" void __identifier("?update@FiringTracker@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?rva_115580_constant_three@@YAIXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@FiringTracker@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@FiringTracker@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001B2D40Named@@QBEPBDXZ")() throw(...);

typedef int AudioHandle;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameAudio.h
class AudioManager
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08();
	virtual void slot0c(); virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1c(); virtual void slot20();
	virtual void slot24(); virtual void slot28(); virtual void slot2c();
	virtual void slot30(); virtual void slot34(); virtual void slot38();
	virtual void slot3c(); virtual void slot40(); virtual void slot44();
	virtual void slot48();
	virtual void removeAudioEvent(AudioHandle handle);
};

extern AudioManager *TheAudio;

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
public:
	virtual ~ObjectModule();

private:
	const void *m_moduleData;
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

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/FiringTracker.h
class FiringTracker : public UpdateModule
{
protected:
	virtual ~FiringTracker();

private:
	unsigned char m_unreconstructed_20[0x38];
	AudioHandle m_audioHandle;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva001B2D40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@FiringTracker@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@FiringTracker@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot10, ObjectModule, "?rva_115580_constant_three@@YAIXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@FiringTracker@@UAE?AW4UpdateSleepTime@@XZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?getDisabledTypesToProcess@PoisonedBehavior@@UBE?AV?$BitFlags@$0N@@@XZ" )
};

FiringTracker::~FiringTracker()
{
	TheAudio->removeAudioEvent(m_audioHandle);
	m_audioHandle = 1;
}
