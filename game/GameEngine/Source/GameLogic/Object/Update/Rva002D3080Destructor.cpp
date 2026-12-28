// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: near-twin of ??1FlammableUpdate (0x00293440,
// FlammableUpdateDestructor.cpp); same UpdateModule chain, but this class adds
// one more interface base (extra vtable at +0x28) and guards its cleanup call
// on the audio manager singleton TheAudio (0x012ED668), passing a field at
// +0x2c rather than clearing a handle at +0x34 afterward.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?Rva002D3630Seed@@YGPAHPAH@Z")() throw(...);
extern "C" void __identifier("?bfmeGo1022F@BfmeF1022@@QAEHXZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@AudioLoopUpgrade@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSeed@Gen_002D35A0@@QAEXPAVBfmeSeedTarget_NT@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva002D3130Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@Gen_002d31b0@@MAEXXZ")() throw(...);
extern "C" void __identifier("?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?field@Rva002D3170Part@@QAEPAVRva002D3170Field@@XZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);

class Gen_dtor_00113f20
{
public:
	virtual ~Gen_dtor_00113f20();

private:
	const void *m_moduleData;
};

class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterface() = 0;
	BFME_UPDATE_MODULE_INTERFACE_SLOT_01
};

class ObjectModule : public Gen_dtor_00113f20
{
private:
	void *m_object;
public:
	BFME_OBJECT_MODULE_SLOTS
};

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
private:
	unsigned int m_nextCallFrameAndPhase;
	int m_indexInLogic;
	int m_indexInUpdate;

public:
	virtual ~UpdateModule() {}
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

class DamageModuleInterface
{
public:
	virtual void onDamage() = 0;
};

class Rva002D3080ExtraInterface
{
public:
	virtual void extraInterface() = 0;
};

class AudioClientUpdateSub
{
public:
	virtual void unused00(); virtual void unused01(); virtual void unused02(); virtual void unused03();
	virtual void unused04(); virtual void unused05(); virtual void unused06(); virtual void unused07();
	virtual void unused08(); virtual void unused09(); virtual void unused10(); virtual void unused11();
	virtual void unused12(); virtual void unused13(); virtual void unused14(); virtual void unused15();
	virtual void unused16(); virtual void unused17(); virtual void unused18();
	virtual void removeAudioEvent(unsigned int audioEvent);
};

// retail reads the audio manager singleton (0x012ED668) here; defined in
// game/GameEngine/Source/Common/Audio/GameAudio.cpp.
class AudioManager;
extern AudioManager *TheAudio;

class Rva002D3080WithField : public UpdateModule, public DamageModuleInterface
{
protected:
	int m_field24;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/FlammableUpdate.h (near-twin)
class Rva002D3080
	: public Rva002D3080WithField, public Rva002D3080ExtraInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?field@Rva002D3170Part@@QAEPAVRva002D3170Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?getUpdate@UpdateModule@@UAEPAVUpdateModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot09, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	virtual ~Rva002D3080();

private:
	unsigned int m_audioHandle;
public:
	BFME_TABLE_SLOT( moduleSlot01, ObjectModule, "?loadPostProcess@Gen_002d31b0@@MAEXXZ" )
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva002D3130Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSeed@Gen_002D35A0@@QAEXPAVBfmeSeedTarget_NT@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@AudioLoopUpgrade@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?bfmeGo1022F@BfmeF1022@@QAEHXZ" )
	BFME_TABLE_SLOT( updateSlot01, UpdateModuleInterface, "?Rva002D3630Seed@@YGPAHPAH@Z" )
};

// ??1Rva002D3080@@UAE@XZ
Rva002D3080::~Rva002D3080()
{
	if (TheAudio)
		((AudioClientUpdateSub *)TheAudio)->removeAudioEvent(m_audioHandle);
}
