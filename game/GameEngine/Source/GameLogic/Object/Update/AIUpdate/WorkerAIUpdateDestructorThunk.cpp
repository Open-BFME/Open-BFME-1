// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: convert WorkerAIUpdate::~WorkerAIUpdate to clean C++.
//
// The retail BFME object has the module's eight polymorphic subobjects at
// 0x00, 0x0c, 0x10, 0x20, 0x24, 0x340, 0x344 and 0x348.  These small local
// base views preserve those boundaries while leaving the ZH header untouched.
// The first base is the out-of-line BFME destructor at 0x0001c774; the other
// interface tails are empty in this destructor and only contribute their
// vptr stores. They carry the constructor's names for the same subobjects,
// which install the same tables.

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Rva0001C774FlatBase
{
public:
	virtual ~Rva0001C774FlatBase();

private:
	unsigned char m_pad[0x08];
};

class AIUpdateTail0
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef AIUpdateTail0 BehaviorModuleInterface;

class AIUpdateTail1
{
public:
	virtual void marker();

private:
	unsigned char m_pad[0x0c];
};

class AIUpdateTail2
{
public:
	virtual void marker();
};

class AIUpdateTail3
{
public:
	virtual void marker();

private:
	unsigned char m_pad[0x318];
};

class BfmeWorkerInterfaceTail0
{
public:
	virtual void marker();
};

class BfmeWorkerInterfaceTail1
{
public:
	virtual void marker();
};

class BfmeWorkerInterfaceTail2
{
public:
	virtual void marker();
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/WorkerAIUpdate.h
class WorkerStateMachine
{
public:
	virtual ~WorkerStateMachine();
	void deleteInstance() { delete this; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/DozerAIUpdate.h
class DozerPrimaryStateMachine
{
public:
	virtual ~DozerPrimaryStateMachine();
	void deleteInstance() { delete this; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SupplyTruckAIUpdate.h
class SupplyTruckStateMachine
{
public:
	virtual ~SupplyTruckStateMachine();
	void deleteInstance() { delete this; }
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AudioEventRTS.h
class AudioEventRTS
{
public:
	// Non-virtual local view: retail encodes the ILT at 0x00026F35,
	// which the ledger names ??1AudioEventRTS@@QAE@XZ for the body at
	// 0x000B31F0. The vptr the virtual spelling added is folded back
	// into the padding so the layout is unchanged.
	~AudioEventRTS();

private:
	unsigned char m_data[0x70];
};

class BfmeWorkerDockPoint
{
public:
	__declspec(noinline) ~BfmeWorkerDockPoint();

private:
	unsigned char m_data[0x10];
};

// FuncInfo E03774 state 1 selects the real nine-element array cleanup at
// C14058. Its callback FD6C -> 2C7A70 is one RET followed by INT3 padding.
// Keep the existing local layout spelling; its ledger identity stays opaque.
BfmeWorkerDockPoint::~BfmeWorkerDockPoint()
{
}

class WorkerAIUpdate
	: public Rva0001C774FlatBase,
	  public AIUpdateTail0,
	  public AIUpdateTail1,
	  public AIUpdateTail2,
	  public AIUpdateTail3,
	  public BfmeWorkerInterfaceTail0,
	  public BfmeWorkerInterfaceTail1,
	  public BfmeWorkerInterfaceTail2
{
protected:
	virtual ~WorkerAIUpdate();

private:
	unsigned char m_beforeDockPoints[0x1c];
	BfmeWorkerDockPoint m_dockPoint[9];
	unsigned char m_betweenDockPointsAndMachines[0x24];
	WorkerStateMachine *m_workerMachine;
	DozerPrimaryStateMachine *m_dozerMachine;
	SupplyTruckStateMachine *m_supplyTruckStateMachine;
	AudioEventRTS m_buildingSound;
	AudioEventRTS m_suppliesDepletedVoice;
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

// ??1WorkerAIUpdate@@MAE@XZ
WorkerAIUpdate::~WorkerAIUpdate()
{
	if (m_dozerMachine)
		m_dozerMachine->deleteInstance();
	m_dozerMachine = 0;

	if (m_supplyTruckStateMachine)
		m_supplyTruckStateMachine->deleteInstance();
	m_supplyTruckStateMachine = 0;

	if (m_workerMachine)
		m_workerMachine->deleteInstance();
	m_workerMachine = 0;
}
