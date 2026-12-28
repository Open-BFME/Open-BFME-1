// cl: /DNDEBUG /MD /EHsc
//
// DestroyEnvironmentUpdate destructor, retail 0x0028CFB0 (171 bytes).
// The constructor at 0x0028CD70 establishes the three UpdateModule vtables
// and the object ID at +0x24.  The destructor resolves that ID, deletes the
// attached helper when present, destroys the object, clears the ID, and then
// runs the shared UpdateModule base teardown at 0x00047C53.

#include "../../../../Include/Common/bfme_behavior_module_slots.h"

class ModuleData;
class Object;

class GameLogic
{
public:
	Object *findObjectByID(int id);
	void destroyObject(Object *object);
};

// The retail global TheBfmeGameLogic is a Rva00367E30Logic *, so the
// declaration must spell that pointee type to mangle to the same name.
struct Rva00367E30Logic : GameLogic
{
};

// Retail 0x012F0898 is ?TheGameLogic@@3PAVGameLogic@@A (data_rows.csv,
// GameLogic.cpp); TheBfmeGameLogic was only a pin nothing defines.

extern GameLogic *TheGameLogic;
#define TheBfmeGameLogic ( reinterpret_cast<Rva00367E30Logic *>( TheGameLogic ) )

// destroyObject is reached through the retail ILT thunk 0x0001D0DE.
extern void j_0001d0de();

class BfmeDestroyable
{
public:
	virtual void deleteInstance(int flags);
};

class BfmeModuleInterface
{
public:
#define BFME_MODULE_SLOT(n) virtual void slot##n();
	BFME_MODULE_SLOT(00) BFME_MODULE_SLOT(01) BFME_MODULE_SLOT(02) BFME_MODULE_SLOT(03)
	BFME_MODULE_SLOT(04) BFME_MODULE_SLOT(05) BFME_MODULE_SLOT(06) BFME_MODULE_SLOT(07)
	BFME_MODULE_SLOT(08) BFME_MODULE_SLOT(09) BFME_MODULE_SLOT(10) BFME_MODULE_SLOT(11)
	BFME_MODULE_SLOT(12) BFME_MODULE_SLOT(13) BFME_MODULE_SLOT(14) BFME_MODULE_SLOT(15)
	BFME_MODULE_SLOT(16) BFME_MODULE_SLOT(17) BFME_MODULE_SLOT(18) BFME_MODULE_SLOT(19)
	BFME_MODULE_SLOT(20) BFME_MODULE_SLOT(21) BFME_MODULE_SLOT(22) BFME_MODULE_SLOT(23)
	BFME_MODULE_SLOT(24) BFME_MODULE_SLOT(25) BFME_MODULE_SLOT(26) BFME_MODULE_SLOT(27)
	BFME_MODULE_SLOT(28) BFME_MODULE_SLOT(29)
#undef BFME_MODULE_SLOT
	virtual BfmeDestroyable *bfmeFind();
};

// TU-local copy of retail 0x0028CCD0 (matched in Bfme5OwnedObjectRelease.cpp): compiled
// with its caller so the private EAX convention is reproduced instead of a cross-TU call.
// absent-from-retail copy.
// @ai-edited
static __declspec(noinline) BfmeDestroyable *bfmeFindModule(Object *obj)
{
	for (char **u = *reinterpret_cast<char ***>(reinterpret_cast<char *>(obj) + 0x1F0); *u; ++u) {
		BfmeDestroyable *found = reinterpret_cast<BfmeModuleInterface *>(*u + 0xC)->bfmeFind();
		if (found)
			return found;
	}
	return 0;
}

class BFU_DeepBase
{
public:
	virtual ~BFU_DeepBase();

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};

class BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_INTERFACE_SLOTS
};

class UpdateModuleInterface
{
public:
	virtual void updateModuleInterfaceAnchor() = 0;
};

class BehaviorModule : public BFU_DeepBase, public BehaviorModuleInterface
{
public:
	BFME_BEHAVIOR_MODULE_SLOTS
	virtual ~BehaviorModule() {}
};

class UpdateModule : public BehaviorModule, public UpdateModuleInterface
{
public:
	BFME_UPDATE_MODULE_SLOTS
	virtual ~UpdateModule() {}

private:
	unsigned int m_f14;
	int m_f18;
	int m_f1c;
};

class DestroyEnvironmentUpdate : public UpdateModule
{
protected:
	virtual ~DestroyEnvironmentUpdate();

private:
	unsigned int m_nextCallFrame;
	unsigned int m_objectID;
};

// ??1DestroyEnvironmentUpdate@@MAE@XZ
DestroyEnvironmentUpdate::~DestroyEnvironmentUpdate()
{
	if (m_objectID)
	{
		Object *object = TheBfmeGameLogic->findObjectByID((int)m_objectID);
		if (object)
		{
			BfmeDestroyable *module = bfmeFindModule(object);
			if (module)
			{
				typedef void (GameLogic::*DestroyFn)(Object *);
				union { void (*fn)(); DestroyFn call; } destroy = { j_0001d0de };
				module->deleteInstance(0);
				(TheBfmeGameLogic->*destroy.call)(object);
			}
		}
		m_objectID = 0;
	}
}
