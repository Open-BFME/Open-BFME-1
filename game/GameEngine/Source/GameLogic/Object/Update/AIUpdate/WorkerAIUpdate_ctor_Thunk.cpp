// cl: /O2

#include "../../../../../Include/Common/bfme_behavior_module_ranges.h"
extern "C" void __identifier("?get@Rva0027F1E0Owner@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?m@Gen_0027f1f0@@QAEPADXZ")() throw(...);

class Thing;
class ModuleData;
class AsciiString;

#include "../../../../../Include/Common/ScalarTypes/Int.h"
#include "../../../../../Include/Common/ScalarTypes/UnsignedInt.h"
typedef int Bool;
typedef int ObjectID;


extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

#include "../../../../../../Libraries/Include/Lib/Coord3D.h"

static __forceinline void zeroCoord3D(Coord3D &p)
{
	p.x = 0.0f;
	p.y = 0.0f;
	p.z = 0.0f;
}

class __declspec(novtable) AIUpdateCore
{
public:
	virtual ~AIUpdateCore();

	const ModuleData *m_moduleData;
	unsigned char m_pad[4];
};

class __declspec(novtable) AIUpdateTail0
{
public:
	
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS

};
typedef AIUpdateTail0 BehaviorModuleInterface;

class __declspec(novtable) AIUpdateTail1
{
public:
	virtual void marker();

private:
	unsigned char m_pad[0x0c];
};

class __declspec(novtable) AIUpdateTail2
{
public:
	virtual void marker();
};

class __declspec(novtable) AIUpdateTail3
{
public:
	virtual void marker();

private:
	unsigned char m_pad[0x318];
};

class BfmeWorkerInterfaceTail0
{
public:
	virtual void marker() = 0;
};

class BfmeWorkerInterfaceTail1
{
public:
	virtual void marker() = 0;
};

class BfmeWorkerInterfaceTail2
{
public:
	virtual void marker() = 0;
};

class AIUpdateInterface
	: public AIUpdateCore,
	  public AIUpdateTail0,
	  public AIUpdateTail1,
	  public AIUpdateTail2,
	  public AIUpdateTail3
{
public:
	AIUpdateInterface(Thing *, const ModuleData *);
	virtual ~AIUpdateInterface();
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

class WorkerStateMachine;
class DozerPrimaryStateMachine;
class SupplyTruckStateMachine;

class BfmeWorkerDockPoint
{
public:
	BfmeWorkerDockPoint();
	~BfmeWorkerDockPoint();

	unsigned char valid;
	Coord3D location;
};

// The allocator every AudioEventRTS shares at retail VA 0x01336E50 is the
// empty AsciiString; dir32_addresses.csv records it as
// ?Rva01336E50EmptyString@@3VAsciiString@@A, the tree's existing name for it.
extern "C" const AsciiString __identifier("?TheEmptyString@AsciiString@@2V1@A");
#define Rva01336E50EmptyString __identifier("?TheEmptyString@AsciiString@@2V1@A")

class AudioEventRTS
{
public:
	AudioEventRTS(const AsciiString &eventName = Rva01336E50EmptyString, int timeOfDay = 0);
	virtual ~AudioEventRTS();
	AudioEventRTS &operator=(const AudioEventRTS &right);

private:
	unsigned char m_data[0x6c];
};

// The vector constructor iterator is passed the ILT stubs retail pushes:
// ctor 0x004211CA -> 0x002C7A60 (mov eax, ecx; ret), dtor 0x0040FD6C ->
// 0x002C7A70 (ret), as dir32_addresses.csv records them.
#pragma comment(linker, "/alternatename:??0BfmeWorkerDockPoint@@QAE@XZ=?j_000211ca@@YAXXZ")
#pragma comment(linker, "/alternatename:??1BfmeWorkerDockPoint@@QAE@XZ=?j_0000fd6c@@YAXXZ")

class WorkerAIUpdate
	: public AIUpdateInterface,
	  public BfmeWorkerInterfaceTail0,
	  public BfmeWorkerInterfaceTail1,
	  public BfmeWorkerInterfaceTail2
{
public:
	WorkerAIUpdate(Thing *thing, const ModuleData *moduleData);

protected:
	virtual ~WorkerAIUpdate();

private:
	void createMachines();

	struct DozerTaskInfo
	{
		ObjectID m_targetObjectID;
		UnsignedInt m_taskOrderFrame;
	} m_task[3];

	Int m_currentTask;
	BfmeWorkerDockPoint m_dockPoint[3][3];
	Int m_buildSubTask;
	Int m_numberBoxes;
	ObjectID m_preferredDock;
	Bool m_forcePending;
	Bool m_isRebuild;
	Bool m_forcedBusyPending;
	unsigned char m_bfme410;
	unsigned char m_bfme411_413[3];
	unsigned int m_bfme414;
	unsigned char m_bfme418;
	unsigned char m_bfme419;
	unsigned char m_bfme41a;
	unsigned char m_bfme41b;
	WorkerStateMachine *m_workerMachine;
	DozerPrimaryStateMachine *m_dozerMachine;
	SupplyTruckStateMachine *m_supplyTruckStateMachine;
	AudioEventRTS m_buildingSound;
	AudioEventRTS m_suppliesDepletedVoice;
};

// ??0WorkerAIUpdate@@QAE@PAVThing@@PBVModuleData@@@Z
WorkerAIUpdate::WorkerAIUpdate(Thing *thing, const ModuleData *moduleData)
	: AIUpdateInterface(thing, moduleData), m_bfme414(0)
{
	m_bfme419 = 0;
	m_dozerMachine = 0;
	for (Int i = 0; i < 3; i++)
	{
		m_task[i].m_targetObjectID = 0;
		m_task[i].m_taskOrderFrame = 0;
		for (Int j = 0; j < 3; j++)
		{
			m_dockPoint[i][j].valid = 0;
			zeroCoord3D(m_dockPoint[i][j].location);
		}
	}
	m_currentTask = -1;
	m_buildSubTask = 0;

	m_supplyTruckStateMachine = 0;
	m_preferredDock = 0;
	m_forcePending = 0;
	m_isRebuild = 0;
	m_forcedBusyPending = 0;
	_ReadWriteBarrier();
	const AudioEventRTS *suppliesDepletedVoice = reinterpret_cast<const AudioEventRTS *>(
		reinterpret_cast<const char *>(m_moduleData) + 0x90);
	m_bfme410 = 0;
	m_numberBoxes = 0;
	m_bfme418 = 0;
	m_bfme41a = 0;
	m_workerMachine = 0;
	m_suppliesDepletedVoice = *suppliesDepletedVoice;
	createMachines();
}
