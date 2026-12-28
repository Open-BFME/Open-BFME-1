// cl: /DNDEBUG /MD /EHsc
// Complete destructor 0x0036BBA0 also emits scalar wrapper 0x0036CF10.
// Constructor 0x0036CEA0 and the wrapper's ILT 0x0003FB89 establish
// this shared class identity. The inherited retail ABI slice is unchanged.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/GameAudio.h
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?getModuleNameKey@CastleMemberBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?bfmeSaveBE@BfmeHostBE@@QAEXPAVBfmeAgentBE@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva0036BC40Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?onLevelStart@CastleMemberBehavior@@UAEXPAVDict@@@Z")() throw(...);
extern "C" void __identifier("?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ")() throw(...);

class AudioManager
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual void slot18();
	virtual void slot1c();
	virtual void slot20();
	virtual void slot24();
	virtual void slot28();
	virtual void slot2c();
	virtual void slot30();
	virtual void slot34();
	virtual void slot38();
	virtual void slot3c();
	virtual void slot40();
	virtual void slot44();
	virtual void slot48();
	virtual void removeAudioEvent( unsigned int handle );
};

extern AudioManager *TheAudio;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Module.h
class ObjectModule
{
public:
	virtual ~ObjectModule();

private:
	unsigned char m_data[ 8 ];
public:
	BFME_OBJECT_MODULE_SLOTS
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

struct ModuleInterfaceDispatch { };

extern const ModuleInterfaceDispatch
	g_castleMemberBehaviorModuleInterfaceDispatch;

// The tables restored before ~ObjectModule are BehaviorModule's (0x0109CB5C,
// 0x0109CA98), the pair ~UpdateModule (0x001B2B10) also ends with.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public ObjectModule,
	public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() { }

protected:
	const ModuleInterfaceDispatch *m_moduleInterface;
	unsigned int m_14;
	unsigned int m_18;
	unsigned int m_1c;
	unsigned int m_audioHandle;
	bool m_24;
	bool m_25;
public:
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

class CastleMemberBehavior : public BehaviorModule
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?getCollide@CollideModule@@UAEPAVCollideModuleInterface@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot39, BehaviorModuleInterface, "?onLevelStart@CastleMemberBehavior@@UAEXPAVDict@@@Z" )
protected:
	virtual ~CastleMemberBehavior();
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva0036BC40Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?bfmeSaveBE@BfmeHostBE@@QAEXPAVBfmeAgentBE@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@CastleMemberBehavior@@UBE?AW4NameKeyType@@XZ" )
};

CastleMemberBehavior::~CastleMemberBehavior()
{
	m_moduleInterface = &g_castleMemberBehaviorModuleInterfaceDispatch;

	if( TheAudio )
	{
		TheAudio->removeAudioEvent( m_audioHandle );
		m_audioHandle = 1;
	}
}
