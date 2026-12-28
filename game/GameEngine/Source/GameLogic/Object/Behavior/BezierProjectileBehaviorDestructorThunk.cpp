// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport

// BezierProjectileBehavior's destructor, lifted from its MASM dump to C++.
//
// The module-destructor shape from OpenContain: the UpdateModule base's vptrs
// at 0x00, 0x0C and 0x10, the inlined ~UpdateModule and ~BehaviorModule vptr
// restores, and the out-of-line base destructor at 0x00113D40. Two interface
// bases follow at 0x20 and 0x24.
//
// Two members, unwind states 0 and 1:
//
//   0x44  _STL::vector<12-byte pod>   inlined (imul 0x2AAAAAAB then *12)
//   0x7C  _STL::list<int>             thunk 0x00013449 -> 0x000E5E70
//
// The vector's elements are trivially destructible, so retail frees it inline
// and the 12-byte stride is the only thing the bytes pin.

#include <list>
#include <vector>
#include "../../../../Include/Common/bfme_behavior_module_slots.h"
extern "C" void __identifier("?update@BezierProjectileBehavior@@UAE?AW4UpdateSleepTime@@XZ")() throw(...);
extern "C" void __identifier("?getModuleNameKey@BezierProjectileBehavior@@UBE?AW4NameKeyType@@XZ")() throw(...);
extern "C" void __identifier("?xfer@BezierProjectileBehavior@@MAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva001F0340Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ")() throw(...);
extern "C" void __identifier("?m@Gen_00219340@@QAEPADXZ")() throw(...);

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
	unsigned int m_updateState;					///< out to sizeof() == 0x20
public:
	BFME_UPDATE_MODULE_PRIMARY_SLOTS( ObjectModule )
	BFME_UPDATE_MODULE_SLOT_01
};

// vector elements: trivially destructible, so only their size reaches the bytes
struct Gen_p12pod { int a[3]; };

// Plain virtuals rather than virtual destructors: retail gives these subobjects
// a vptr write and no unwind state.
template <int Number>
class BezierProjectileBehaviorSecondaryBase
{
public:
	virtual void slot();
};

class BezierProjectileBehavior
	: public UpdateModule,
	  public BezierProjectileBehaviorSecondaryBase<1>,		///< vptr at 0x20
	  public BezierProjectileBehaviorSecondaryBase<2>		///< vptr at 0x24
{
public:
	BFME_TABLE_SLOT( behaviorSlot01, BehaviorModuleInterface, "?m@Gen_00219340@@QAEPADXZ" )
	BFME_TABLE_SLOT( behaviorSlot17, BehaviorModuleInterface, "?getDie@StructureToppleUpdate@@UAEPAVDieModuleInterface@@XZ" )
protected:
	virtual ~BezierProjectileBehavior();

private:
	unsigned char m_unreconstructed_28[0x1c];
	_STL::vector<Gen_p12pod> m_vector;						///< retail this+0x44
	unsigned char m_unreconstructed_50[0x2c];
	_STL::list<int> m_list;									///< retail this+0x7C
public:
	BFME_TABLE_SLOT( moduleSlot02, ObjectModule, "?name@Rva001F0340Named@@QBEPBDXZ" )
	BFME_TABLE_SLOT( moduleSlot03, ObjectModule, "?xfer@BezierProjectileBehavior@@MAEXPAVXfer@@@Z" )
	BFME_TABLE_SLOT( moduleSlot04, ObjectModule, "?getModuleNameKey@BezierProjectileBehavior@@UBE?AW4NameKeyType@@XZ" )
	BFME_TABLE_SLOT( updateModuleInterface, UpdateModuleInterface, "?update@BezierProjectileBehavior@@UAE?AW4UpdateSleepTime@@XZ" )
};

// ??1BezierProjectileBehavior@@MAE@XZ
BezierProjectileBehavior::~BezierProjectileBehavior()
{
}
