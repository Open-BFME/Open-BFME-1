// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Iinputs/vendor/stlport
// stlport
// Complete destructor 0x0029AA30 also emits scalar wrapper 0x0029AC10.
// Constructor 0x0029A880, factories, module name, and vtable family establish
// identity; the wrapper reaches this complete teardown through ILT 0x000087D8.
//
// Sibling of PhysicsBehaviorConstructor.cpp: same UpdateModule chain
// (PB_DeepBase vptr at +0x00, PB_Iface1 at +0x0c, PB_Iface2 at +0x10) and the
// same 0x60-byte compact BFME layout. The only live member at teardown is the
// std::vector<Coord3D> m_overlapForces at +0x20 (start/finish/end_of_storage);
// its 12-byte element stride (imul 0x2AAAAAAB, *12) and the inline vs.
// operator-delete threshold at 0x80 bytes match retail exactly. Everything
// past the vector is scalar/POD and needs no destructor work, so the tail
// re-installs the UpdateModule vtable set and chains to the shared
// PB_DeepBase dtor (pinned ??1PB_DeepBase@@UAE@XZ @ 0x00047C53).

#include <vector>

class Thing;
class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../Libraries/Source/math/MathCoord3D.h"

class ModuleData;

extern "C" void __identifier("??1ObjectModule@@MAE@XZ")() throw(...);
class __declspec(novtable) PB_DeepBase
{
public:
	__forceinline virtual ~PB_DeepBase() { union { void (*raw)(); void (PB_DeepBase::*call)(); } u; u.raw = __identifier("??1ObjectModule@@MAE@XZ"); (this->*u.call)(); }

protected:
	const ModuleData *m_moduleData;
	Object *m_object;
};

class PB_Iface1 { public: virtual void slot(); };
class PB_Iface2 { public: virtual void slot(); };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/BehaviorModule.h
class BehaviorModule : public PB_DeepBase, public PB_Iface1
{
public:
	virtual ~BehaviorModule() {}
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/UpdateModule.h
class UpdateModule : public BehaviorModule, public PB_Iface2
{
public:
	virtual ~UpdateModule() {}

private:
	// name_oracle: UpdateModule+0x14, layout_witness confidence 1.00.
	unsigned int m_nextCallFrameAndPhase;
	int m_f18;
	int m_f1c;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/PhysicsUpdate.h
class PhysicsBehavior : public UpdateModule
{
public:
	virtual ~PhysicsBehavior();

private:
	std::vector<Coord3D> m_overlapForces;			///< retail this+0x20
	unsigned char m_unreconstructed_2c[0x34];
};

// ??1PhysicsBehavior@@UAE@XZ
PhysicsBehavior::~PhysicsBehavior()
{
}
