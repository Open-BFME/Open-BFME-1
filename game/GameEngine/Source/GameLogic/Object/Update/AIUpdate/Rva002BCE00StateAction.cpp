// cl: /DNDEBUG /MD
//
// Address-derived recovery for the BFME state-action body at 0x002BCE00.

#include "../../../../../Include/Common/ScalarTypes.h"


// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include/Lib/BaseType.h
#include "../../../../../../Libraries/Source/math/MathCoord3D.h"

class Object;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface
{
public:
};

class BfmeSubCSA
{
public:
};

class Rva002BC470StateAction
{
public:
	void finish(void *argument);
};

// 0x0003F42C is a 5-byte ILT thunk (?j_0003f42c@@YAXXZ); the helper pin
// ?finish@Rva002BC470StateAction@@QAEXPAX@Z is defined nowhere, so call
// through the thunk's own name.
extern void j_0003f42c();

typedef void (Rva002BC470StateAction::*Rva002BC470FinishCall)(void *);

union Rva002BC470FinishPointer
{
	void (*entry)();
	Rva002BC470FinishCall member;
};

class BfmeSub30_7F0
{
public:
	virtual void unused000() = 0;
	virtual void unused004() = 0;
	virtual void unused008() = 0;
	virtual void unused00c() = 0;
	virtual void unused010() = 0;
	virtual void beginAction() = 0;
	virtual void unused018() = 0;
	virtual void unused01c() = 0;
	virtual void signalAction(Int code) = 0;
};

class Rva002BCE00Path
{
public:
	Real *m_begin;
	Real *m_end;
};

class Rva002BCE00StateAction : public AIUpdateInterface
{
public:
	void run(Rva002BCE00Path *path, Object *obstacle, void *finishArgument,
		void *unused);

private:
	unsigned char m_unreconstructed000[8];
	BfmeSubCSA *m_object;
	unsigned char m_unreconstructed00c[0x24];
	BfmeSub30_7F0 *m_sink;
	unsigned char m_unreconstructed034[0x42c];
	Int m_actionStarted;
};

extern "C" void __cdecl __identifier("?j_00017607@@YAXXZ")();
extern "C" void __cdecl __identifier("?j_0000314d@@YAXXZ")();
extern "C" void __cdecl __identifier("?j_0000315c@@YAXXZ")();
extern "C" void __cdecl __identifier("?j_00016e55@@YAXXZ")();

void Rva002BCE00StateAction::run(Rva002BCE00Path *path, Object *obstacle,
	void *finishArgument, void *unused)
{
	union { void (*raw)(); bool (BfmeSubCSA::*member)() const; }
		mobile = { __identifier("?j_00017607@@YAXXZ") };
	union { void (*raw)(); void (BfmeSub30_7F0::*member)(const Coord3D *); }
		setGoal = { __identifier("?j_0000314d@@YAXXZ") };
	union { void (*raw)(); void (BfmeSub30_7F0::*member)(void *); }
		step = { __identifier("?j_00016e55@@YAXXZ") };
	union { void (*raw)(); void (AIUpdateInterface::*member)(const Object *); }
		ignore = { __identifier("?j_0000315c@@YAXXZ") };
	if ((m_object->*mobile.member)())
	{
		m_sink->beginAction();

		Real *begin = path->m_begin;
		Real *end = path->m_end;
		int count = ((char *)end - (char *)begin) / 12;
		if (count != 0)
		{
			Real *last = begin + count * 3 - 3;
			Coord3D goal;
			volatile Real *goalFields = (volatile Real *)&goal;
			volatile Real *source = (volatile Real *)last;
			goalFields[0] = source[0];
			goalFields[1] = source[1];
			goalFields[2] = source[2];
			(m_sink->*setGoal.member)((const Coord3D *)&goal);
		}

		(m_sink->*step.member)(path);
		Rva002BC470FinishPointer finishCall;
		finishCall.entry = j_0003f42c;
		(((Rva002BC470StateAction *)this)->*finishCall.member)(finishArgument);
		(this->*ignore.member)(obstacle);
		m_sink->signalAction(0x3f6);
		m_actionStarted = 1;
	}
}
