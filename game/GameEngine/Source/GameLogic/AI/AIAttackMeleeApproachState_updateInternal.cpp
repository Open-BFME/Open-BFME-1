// ?updateInternal@AIAttackMeleeApproachState@@AAE?AW4StateReturnType@@XZ
// cl: /O2 /Ob1 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWMath
// stlport
// AIAttackMeleeApproachState::updateInternal, retail RVA 0x00177320 (486 bytes).
//
// Identity: vtable 0x0109A6C0 slot 6 (update) routes through ILT 0x0000209A to
// the 5-byte body 0x00177580, which only jumps to ILT 0x00042794 and so to this
// body; tools/ilt_oracle.py CONFIRMS the private name there. The method is the
// melee sibling of AIAttackApproachTargetState::updateInternal, and Open BFME 2
// has the same statement order in
// Code/GameEngine/Source/GameLogic/AI/AIAttackMeleeApproachStateUpdateInternal.cpp.
//
// As in this class's matched onEnter, the distance check copies the source
// position to a 2D local (y first) before it loads TheAI's data. `source` is
// then dead at that load and the data pointer reuses ESI, as in retail.
#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#include "../../../../Libraries/Source/math/MathCoord3D.h"
#include "../../../Include/Common/ScalarTypes.h"
#include "../../../Include/Common/Enums/StateReturnType.h"
#include "../../../Include/Common/Enums/CrushSquishTestType.h"
inline Coord3D::Coord3D() {}
inline Coord3D::~Coord3D() {}
__forceinline Coord3DBase &Coord3DBase::operator=(const Coord3DBase &p) {
	struct Raw { unsigned x, y, z; }; *(Raw *)this = *(const Raw *)&p; return *this;
}
__forceinline Coord3D &Coord3D::operator=(const Coord3D &p) { Coord3DBase *base = this; *base = p; return *this; }

enum WeaponSlotType;
enum ObjectStatusTypes { OBJECT_STATUS_28 = 28 };

template <int N> struct Slots : Slots<N - 1> { virtual void unused(char (*)[N]) = 0; };
template <> struct Slots<0> {};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType { kInit };
	BitFlags(BogusInitType, int index) { m_bits.set(index); }

private:
	_STL::bitset<NUMBITS> m_bits;
};

class Object;
class Player;

class Weapon
{
public:
	Bool isWithinAttackRange(const Object *source, const Object *victim, int unused) const;
};

class AIUpdateInterface : public Slots<129>
{
public:
	virtual void notifyVictimIsDead() = 0;		// vtable +0x204
	void setCurrentVictim(const Object *victim);
	void *getPath() const { return m_path; }

private:
	unsigned char m_unmodelled004[0x140 - 0x04];
	void *m_path;								// +0x140
};

class BFMEObjectStealthQuery
{
public:
	Bool isStealthedAndUndetected(const Object *viewer) const;
};

class Object
{
public:
	Player *getControllingPlayer() const;
	Bool crushPolicy(Object *victim, CrushSquishTestType test) const;
	Bool rva001c7530();
	Weapon *getCurrentWeapon(WeaponSlotType *slot);
	void setStatus(const BitFlags<86> &mask, Bool set);
	const Coord3D *getPosition() const { return &m_position; }
	AIUpdateInterface *getAI() const { return m_ai; }
	unsigned getStatusWord94() const { return m_status94; }

private:
	unsigned char m_unmodelled000[0x38];
	Coord3D m_position;							// +0x38
	unsigned char m_unmodelled044[0x94 - 0x44];
	unsigned m_status94;						// +0x94
	unsigned char m_unmodelled098[0x204 - 0x98];
	AIUpdateInterface *m_ai;					// +0x204
};

class StateMachine : public Slots<8>
{
public:
	virtual StateReturnType setState(unsigned id) = 0;	// vtable +0x20
	Bool isGoalObjectDestroyed() const;
	Object *getGoalObject();
	Object *getOwner() const { return m_owner; }

private:
	unsigned char m_unmodelled04[0x10 - 0x04];
	Object *m_owner;							// +0x10
};

class Pathfinder
{
public:
	Bool rva003E5E40(Object *obj);
};

class TAiData
{
public:
	unsigned char m_unmodelled00[0x90];
	Real m_meleeApproachTolerance;				// +0x90
	Real m_meleeApproachDist;					// +0x94
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }
	const TAiData *getAiData() const { return m_aiData; }

private:
	unsigned char m_unmodelled00[0x0C];
	Pathfinder *m_pathfinder;					// +0x0C
	unsigned char m_unmodelled10[0x14 - 0x10];
	TAiData *m_aiData;							// +0x14
};

extern AI *TheAI;
class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern bool Glo012F0239;
extern "C" void __cdecl bfmeRetailCritterDesyncLog(void *check, const char *format, ...);

class State : public Slots<17>
{
public:
	StateMachine *getMachine() const { return m_machine; }
	Object *getMachineOwner() const { return m_machine->getOwner(); }
	Object *getMachineGoalObject() const { return m_machine->getGoalObject(); }

private:
	unsigned char m_unmodelled04[0x1C - 0x04];
	StateMachine *m_machine;					// +0x1C
};

class AIInternalMoveToState : public State
{
public:
	virtual Bool computePath() = 0;				// vtable +0x44
	virtual StateReturnType update();

private:
	unsigned char m_unmodelled20[0x54 - 0x20];
};

class AIAttackMeleeApproachState : public AIInternalMoveToState
{
	StateReturnType updateInternal();

	Coord3D m_prevVictimPos;					// +0x54
};

// Planar copy of a position; retail reads y before x.
struct PlanarPosition
{
	PlanarPosition(const Coord3D &p) { y = p.y; x = p.x; }
	Real x, y;
};

StateReturnType AIAttackMeleeApproachState::updateInternal()
{
	Object *source = getMachineOwner();
	AIUpdateInterface *ai = source->getAI();
	if (getMachine()->isGoalObjectDestroyed())
	{
		ai->notifyVictimIsDead();
		ai->setCurrentVictim(0);
		return STATE_FAILURE;
	}
	source->setStatus(BitFlags<86>(BitFlags<86>::kInit, OBJECT_STATUS_28), false);

	StateReturnType code = STATE_FAILURE;
	Object *victim = getMachineGoalObject();
	if (victim)
	{
		if (victim->getStatusWord94() & 0x40000)
			return STATE_FAILURE;
		if (((BFMEObjectStealthQuery *)victim)->isStealthedAndUndetected((const Object *)source->getControllingPlayer()))
			return STATE_FAILURE;
		if (source->crushPolicy(victim, TEST_CRUSH_OR_SQUISH) && source->rva001c7530())
		{
			getMachine()->setState(233);
			return STATE_CONTINUE;
		}

		Weapon *weapon = source->getCurrentWeapon(0);
		if (weapon && weapon->isWithinAttackRange(source, victim, 0))
		{
			Bool inRange = TheAI->pathfinder()->rva003E5E40(source);
			if (!ai->getPath() || inRange)
				return STATE_SUCCESS;
		}

		ai->setCurrentVictim(victim);
		if (!ai->getPath())
		{
			Coord3D *goalPos = &m_prevVictimPos;
			*goalPos = *victim->getPosition();
			PlanarPosition pos(*source->getPosition());
			const TAiData *data = TheAI->getAiData();
			Coord3D delta;
			delta.x = pos.x - goalPos->x;
			delta.y = pos.y - goalPos->y;
			delta.z = 0.0f;
			if (delta.length() < data->m_meleeApproachDist + data->m_meleeApproachTolerance)
				return STATE_SUCCESS;
		}

		if (Glo012F0239 && TheCRCParameterCheck)
			bfmeRetailCritterDesyncLog(TheCRCParameterCheck, "CritterDesync: ComputePath20");

		if (!computePath())
			return STATE_FAILURE;
		code = AIInternalMoveToState::update();
		if (code != STATE_CONTINUE)
			return STATE_SUCCESS;
	}
	return code;
}
