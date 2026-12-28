// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// The complete destructor 0x001F36A0 also emits scalar wrapper 0x001F3EE0.
// Constructor 0x001F3390 installs vtable 0x010A2764, whose slot zero
// identifies this same wrapper and complete-destructor pair.
//
// BFME's BridgeBehavior destructor uses the hash-map object lookup and the
// 0x70-byte AudioEventRTS layout. The reference headers use the later vector
// lookup and a 0x64-byte audio event, so this file keeps the retail ABI slices
// local to the destructor reconstruction.

#define _STLP_USE_NEWALLOC 1
#include <hash_map>
#include <list>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@BridgeBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?bfmeClear@Gen_001F2AA0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?getClassMemoryPool@BridgeBehavior@@CAPAVMemoryPool@@XZ")() throw(...);
extern "C" void __identifier("?xfer@BridgeBehavior@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001F3570Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?m@Gen_001f35e0@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?field@Rva001F35C0Part@@QAEPAVRva001F35C0Field@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);

#pragma comment(linker, "/alternatename:??1BfmeAudioEventRTS@@QAE@XZ=?j_00026f35@@YAXXZ")

typedef int ObjectID;
class Object;

typedef _STL::hash_map<ObjectID, Object *, _STL::hash<ObjectID>, _STL::equal_to<ObjectID> > ObjectPtrHash;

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

class BehaviorModule : public ObjectModule, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
	BFME_BEHAVIOR_MODULE_PRIMARY_SLOTS( ObjectModule )
};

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

class BridgeBehaviorInterface
{
public:
	virtual void setTower(int towerType, Object *tower) = 0;
	virtual ObjectID getTowerID(int towerType) = 0;
	virtual void createScaffolding() = 0;
	virtual void removeScaffolding() = 0;
	virtual bool isScaffoldInMotion() = 0;
	virtual bool isScaffoldPresent() = 0;
};

class DamageModuleInterface
{
public:
	virtual void onDamage(void *damageInfo) = 0;
	virtual void onHealing(void *damageInfo) = 0;
	virtual void onBodyDamageStateChange(const void *damageInfo, int oldState, int newState) = 0;
};

class DieModuleInterface
{
public:
	virtual void onDie(const void *damageInfo) = 0;
};

class BfmeAudioEventRTS
{
public:
	~BfmeAudioEventRTS();

	unsigned char m_unreconstructed_00[0x70];
};

template <class T>
class BridgeScaffoldAllocator : public _STL::allocator<T>
{
public:
	template <class U> struct rebind { typedef BridgeScaffoldAllocator<U> other; };

	BridgeScaffoldAllocator() {}
	template <class U> BridgeScaffoldAllocator(const BridgeScaffoldAllocator<U> &) {}

	T *allocate(unsigned int count, const void * = 0) const
	{
		return (T *)_STL::nodeAllocate(count * sizeof(T));
	}

	void deallocate(T *node, unsigned int count) const
	{
		if (node)
			_STL::__node_alloc<true, 0>::deallocate(node, count * sizeof(T));
	}
};

template <class T, class U>
BridgeScaffoldAllocator<U> &__stl_alloc_rebind(
	BridgeScaffoldAllocator<T> &allocator, const U *)
{
	return (BridgeScaffoldAllocator<U> &)allocator;
}

typedef _STL::list<ObjectID, BridgeScaffoldAllocator<ObjectID> > BridgeScaffoldList;

class GameLogic
{
public:
	Object *findObjectByID(ObjectID id)
	{
		if (id == 0)
			return 0;

		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;

		return (*it).second;
	}

	void destroyObject(Object *object);

private:
	char m_slice_pad[0xB0];
	ObjectPtrHash m_objHash;
};

extern GameLogic *TheGameLogic;

class BridgeBehavior
	: public UpdateModule,
	  public BridgeBehaviorInterface,
	  public DamageModuleInterface,
	  public DieModuleInterface
{
public:
	BFME_TABLE_SLOT( behaviorSlot04, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot06, BehaviorModuleInterface, "?field@Rva001F35C0Part@@QAEPAVRva001F35C0Field@@XZ" )
	BFME_TABLE_SLOT( behaviorSlot08, BehaviorModuleInterface, "?m@Gen_001f35e0@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot11, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
	virtual ~BridgeBehavior();
	virtual ObjectID getTowerID(int towerType)
	{
		if (towerType < 0 || towerType >= 4)
			return 0;
		return m_towerID[towerType];
	}

private:
	ObjectID m_towerID[4];
	const void *m_damageToOCL[4][3];
	const void *m_damageToFX[4][3];
	BfmeAudioEventRTS m_damageToSound[4];
	const void *m_repairToOCL[4][3];
	const void *m_repairToFX[4][3];
	BfmeAudioEventRTS m_repairToSound[4];
	bool m_fxResolved;
	bool m_scaffoldPresent;
	BridgeScaffoldList m_scaffoldObjectIDList;
	unsigned int m_deathFrame;
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva001F3570Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@BridgeBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getClassMemoryPool@BridgeBehavior@@CAPAVMemoryPool@@XZ" )
	BFME_TABLE_SLOT( moduleSlot08, ObjectModule, "?bfmeClear@Gen_001F2AA0@@QAEXXZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@BridgeBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

BridgeBehavior::~BridgeBehavior()
{
	for (int i = 0; i < 4; ++i)
	{
		Object *tower = TheGameLogic->findObjectByID(getTowerID(i));
		if (tower)
			TheGameLogic->destroyObject(tower);
	}
}
