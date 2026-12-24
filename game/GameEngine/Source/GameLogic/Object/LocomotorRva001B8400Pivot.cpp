// cl: /DNDEBUG /MD /Igame/GameEngine/Source/GameLogic/Object /Igame/Libraries/Source/WWVegas/WWMath /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
// stlport
//
// 0x001B8400, 1,878 bytes, thiscall, ret 0x10: turns a unit around its turn
// pivot towards a goal (Locomotor::rotateObjAroundLocoPivot in Zero Hour). It
// limits the angle to the turn rate, rotates the locomotor's matrix, stores the
// turn direction at +0xA4 and sets the left/right turn model conditions.
// Called from 0x001B9C50 through the ILT entry at 0x00033861.
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <bitset>
#include <math.h>
#define _OPERATOR_NEW_DEFINED_
#include "matrix3d.h"

typedef bool Bool;
typedef int Int;

#include "../../../../Libraries/Include/Lib/Coord3D.h"

enum BogusInitType { kInit = 0 };

template <int NUMBITS>
class BitFlags
{
public:
	// The masked word, not a bool: retail keeps each mask in a register for
	// the test and the update that follows.
	unsigned int test(Int i) const { return m_bits[i >> 5] & (1u << (i & 31)); }
	void set(Int i) { m_bits[i >> 5] |= (1u << (i & 31)); }
	void reset(Int i) { m_bits[i >> 5] &= ~(1u << (i & 31)); }

private:
	unsigned int m_bits[(NUMBITS + 31) / 32];
};

typedef BitFlags<320> ModelConditionFlags;

#define BFME_HAVE_COORD3D
#define BFME_HAVE_MODELCONDITIONFLAGS
#define THING_TU_MEMBERS \
	const Coord3D *getUnitDirectionVector2D() const; \
	const Coord3D *getPosition() const { return &m_cachedPos; } \
	Real getOrientation() const { return m_cachedAngle; }
#define OBJECT_TU_MEMBERS \
	void notifyModelConditionChanged(); \
	void bfmeClearYG(const BitFlags<320> &set);
#include "object.h"

class AIUpdateInterface
{
public:
	virtual void slot000() = 0; virtual void slot001() = 0; virtual void slot002() = 0; virtual void slot003() = 0;
	virtual void slot004() = 0; virtual void slot005() = 0; virtual void slot006() = 0; virtual void slot007() = 0;
	virtual void slot008() = 0; virtual void slot009() = 0; virtual void slot010() = 0; virtual void slot011() = 0;
	virtual void slot012() = 0; virtual void slot013() = 0; virtual void slot014() = 0; virtual void slot015() = 0;
	virtual void slot016() = 0; virtual void slot017() = 0; virtual void slot018() = 0; virtual void slot019() = 0;
	virtual void slot020() = 0; virtual void slot021() = 0; virtual void slot022() = 0; virtual void slot023() = 0;
	virtual void slot024() = 0; virtual void slot025() = 0; virtual void slot026() = 0; virtual void slot027() = 0;
	virtual void slot028() = 0; virtual void slot029() = 0; virtual void slot030() = 0; virtual void slot031() = 0;
	virtual void slot032() = 0; virtual void slot033() = 0; virtual void slot034() = 0; virtual void slot035() = 0;
	virtual void slot036() = 0; virtual void slot037() = 0; virtual void slot038() = 0; virtual void slot039() = 0;
	virtual void slot040() = 0; virtual void slot041() = 0; virtual void slot042() = 0; virtual void slot043() = 0;
	virtual void slot044() = 0; virtual void slot045() = 0; virtual void slot046() = 0; virtual void slot047() = 0;
	virtual void slot048() = 0; virtual void slot049() = 0; virtual void slot050() = 0; virtual void slot051() = 0;
	virtual void slot052() = 0; virtual void slot053() = 0; virtual void slot054() = 0; virtual void slot055() = 0;
	virtual void slot056() = 0; virtual void slot057() = 0; virtual void slot058() = 0; virtual void slot059() = 0;
	virtual void slot060() = 0; virtual void slot061() = 0; virtual void slot062() = 0; virtual void slot063() = 0;
	virtual void slot064() = 0; virtual void slot065() = 0; virtual void slot066() = 0; virtual void slot067() = 0;
	virtual void slot068() = 0; virtual void slot069() = 0; virtual void slot070() = 0; virtual void slot071() = 0;
	virtual void slot072() = 0; virtual void slot073() = 0; virtual void slot074() = 0; virtual void slot075() = 0;
	virtual void slot076() = 0; virtual void slot077() = 0; virtual void slot078() = 0; virtual void slot079() = 0;
	virtual void slot080() = 0; virtual void slot081() = 0; virtual void slot082() = 0; virtual void slot083() = 0;
	virtual void slot084() = 0; virtual void slot085() = 0; virtual void slot086() = 0; virtual void slot087() = 0;
	virtual void slot088() = 0; virtual void slot089() = 0; virtual void slot090() = 0; virtual void slot091() = 0;
	virtual void slot092() = 0; virtual void slot093() = 0; virtual void slot094() = 0; virtual void slot095() = 0;
	virtual void slot096() = 0; virtual void slot097() = 0; virtual void slot098() = 0; virtual void slot099() = 0;
	virtual void slot100() = 0; virtual void slot101() = 0; virtual void slot102() = 0; virtual void slot103() = 0;
	virtual void slot104() = 0; virtual void slot105() = 0; virtual void slot106() = 0; virtual void slot107() = 0;
	virtual void slot108() = 0; virtual void slot109() = 0; virtual void slot110() = 0; virtual void slot111() = 0;
	virtual void slot112() = 0; virtual void slot113() = 0; virtual void slot114() = 0; virtual void slot115() = 0;
	virtual void slot116() = 0; virtual void slot117() = 0; virtual void slot118() = 0; virtual void slot119() = 0;
	virtual void slot120() = 0; virtual void slot121() = 0; virtual void slot122() = 0; virtual void slot123() = 0;
	virtual Bool slot124_1F0() const = 0;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	unsigned char m_unmodelled000[4];
	const Overridable *m_nextOverride;
};

class LocomotorTemplate : public Overridable
{
public:
	unsigned char m_unmodelled008[0x30];
	Real m_turnThreshold038;
	unsigned char m_unmodelled03C[0x34];
	Int m_appearance;
	unsigned char m_unmodelled074[0x44];
	Real m_turnPivotOffset;
	unsigned char m_unmodelled0BC[0x41];
	Bool m_flag0FD;
};

class BfmeBlockQB;
class Gen_001B51C0
{
public:
	void bfmeSetBlock(const BfmeBlockQB *block);
};

extern Real normalizeAngle(Real angle);

struct Mat12;

enum
{
	MODELCONDITION_TURN_LEFT = 125,
	MODELCONDITION_TURN_RIGHT = 126,
	MODELCONDITION_TURN_LEFT_HIGH_SPEED = 129,
	MODELCONDITION_TURN_RIGHT_HIGH_SPEED = 130
};

static __forceinline void clearModelCondition(Object *object, Int bit)
{
	if (object->m_modelConditionFlags.test(bit))
	{
		object->m_modelConditionFlags.reset(bit);
		object->notifyModelConditionChanged();
	}
}

static __forceinline void setModelCondition(Object *object, Int bit)
{
	if (!object->m_modelConditionFlags.test(bit))
	{
		object->m_modelConditionFlags.set(bit);
		object->notifyModelConditionChanged();
	}
}

class BfmeSub1CC_EC3
{
public:
	Real effectiveMaxSpeed(void *object);

	const LocomotorTemplate *getTemplate() const
	{
		const LocomotorTemplate *p = m_template;
		if (!p)
			return p;
		if (p->m_nextOverride)
			return (const LocomotorTemplate *)p->m_nextOverride->getFinalOverride();
		return p;
	}

	unsigned char m_unmodelled000[4];
	const LocomotorTemplate *m_template;
	unsigned char m_unmodelled008[0x34];
	Real m_preferredHeight;
	unsigned char m_unmodelled040[0x24];
	Matrix3D m_transform064;
	unsigned char m_flag094;
	unsigned char m_flag095;
	unsigned char m_unmodelled096[0xE];
	Int m_turn0A4;
};

class Rva001B8400Locomotor : public BfmeSub1CC_EC3
{
public:
	void rva001B8400(Object *obj, const Coord3D *goal, Real maxTurnRate, Real *relAngle);
};

// The 320-bit flag set with two bits on, built by the matched 0x001B7700.
class BfmeI1166
{
public:
	BfmeI1166(int tag, unsigned int first, unsigned int second);
	unsigned int m_bits[10];
};

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// Pick-any like the copy that LocomotorMovementSteps.cpp compiles for its own use.
inline __declspec(noinline) void Rva001B8400Locomotor::rva001B8400( Object *obj, const Coord3D *goal, Real maxTurnRate, Real *relAngle )
{
	Real angle = obj->getOrientation();
	Real offset = getTemplate()->m_turnPivotOffset;
	Real turnRate = getTemplate()->m_turnThreshold038;
	if( m_flag095 )
		turnRate *= 0.0625f;
	AIUpdateInterface *ai = obj->m_ai;
	Bool slow = ai && ai->slot124_1F0();
	// No code: comparing the flag with an int 1 makes the compiler keep the
	// constant 1 in ebp for the whole function, as retail does.
	{
		Int one = 1;
		if( slow == one )
			_ReadWriteBarrier();
		else
			_ReadWriteBarrier();
	}
	m_turn0A4 = 0;
	// No code either: this keeps the store above ahead of the template test.
	if( slow )
		_ReadWriteBarrier();
	else
		_ReadWriteBarrier();
	if( getTemplate()->m_appearance == 5 )
	{
		Real turnPointOffset = offset * *(const Real *)&obj->m_geometryInfo[4];
		Coord3D turnPos;
		turnPos.x = obj->getPosition()->x;
		turnPos.y = obj->getPosition()->y;
		const Coord3D *dir = obj->getUnitDirectionVector2D();
		turnPos.x += dir->x * turnPointOffset;
		turnPos.y += dir->y * turnPointOffset;
		Real dx = goal->x - turnPos.x;
		Real dy = goal->y - turnPos.y;
		if( fabs( dx ) < 0.1f && fabs( dy ) < 0.1f )
			return;
		Real amount = normalizeAngle( (Real)atan2( dy, dx ) - angle );
		if( relAngle )
			*relAngle = amount;
		if( amount > 0.0f )
		{
			if( amount > getTemplate()->m_turnThreshold038 )
				m_turn0A4 = 1;
			if( amount > maxTurnRate )
				amount = maxTurnRate;
		}
		else
		{
			if( amount < -getTemplate()->m_turnThreshold038 )
				m_turn0A4 = -1;
			if( amount < -maxTurnRate )
				amount = -maxTurnRate;
		}
		Matrix3D mtx;
		Matrix3D tmp( true );
		tmp.Translate( turnPos.x, turnPos.y, 0.0f );
		tmp.In_Place_Pre_Rotate_Z( amount );
		tmp.Translate( -turnPos.x, -turnPos.y, 0.0f );
		mtx.mul( tmp, obj->m_transform );
		( (Gen_001B51C0 *)this )->bfmeSetBlock( (const BfmeBlockQB *)&mtx );
	}
	else
	{
		Real turnPointOffset = offset * *(const Real *)&obj->m_geometryInfo[4];
		Coord3D turnPos;
		turnPos.x = obj->getPosition()->x;
		turnPos.y = obj->getPosition()->y;
		const Coord3D *dir = obj->getUnitDirectionVector2D();
		turnPos.x += dir->x * turnPointOffset;
		turnPos.y += dir->y * turnPointOffset;
		Real dx = goal->x - turnPos.x;
		Real dy = goal->y - turnPos.y;
		if( fabs( dx ) < 0.1f && fabs( dy ) < 0.1f )
			return;
		Real amount = normalizeAngle( (Real)atan2( dy, dx ) - angle );
		if( relAngle )
			*relAngle = amount;
		if( amount > 0.0f )
		{
			if( amount > turnRate )
				m_turn0A4 = 1;
			if( amount > maxTurnRate )
				amount = maxTurnRate;
		}
		else
		{
			if( amount < -turnRate )
				m_turn0A4 = -1;
			if( amount < -maxTurnRate )
				amount = -maxTurnRate;
		}
		if( slow )
			amount *= 0.5f;
		Real c = (Real)cos( amount );
		Real s = (Real)sin( amount );
		{
			Matrix3D &m = m_transform064;
			float t1, t2;
			t1 = m[0][0];
			t2 = m[1][0];
			m[0][0] = (float)( c * t1 - s * t2 );
			m[1][0] = (float)( s * t1 + (c * t2) );
			t1 = m[0][1];
			t2 = m[1][1];
			m[0][1] = (float)( c * t1 - s * t2 );
			m[1][1] = (float)( s * t1 + (c * t2) );
			t1 = m[0][2];
			t2 = m[1][2];
			m[0][2] = (float)( c * t1 - s * t2 );
			m[1][2] = (float)( s * t1 + (c * t2) );
		}
	}
	Real speed = m_preferredHeight;
	Real half = effectiveMaxSpeed( obj ) * 0.5f;
	Bool animate = true;
	if( speed > half && !getTemplate()->m_flag0FD )
		animate = false;
	if( slow )
		animate = false;
	if( !m_flag095 )
	{
		clearModelCondition( obj, MODELCONDITION_TURN_LEFT );
		clearModelCondition( obj, MODELCONDITION_TURN_RIGHT );
		clearModelCondition( obj, MODELCONDITION_TURN_LEFT_HIGH_SPEED );
		clearModelCondition( obj, MODELCONDITION_TURN_RIGHT_HIGH_SPEED );
	}
	if( animate )
	{
		Int turn = m_turn0A4;
		if( turn == -1 )
		{
			if( speed > half )
				obj->bfmeClearYG( (const BitFlags<320> &)BfmeI1166( 0, MODELCONDITION_TURN_RIGHT_HIGH_SPEED, MODELCONDITION_TURN_RIGHT ) );
			else
				setModelCondition( obj, MODELCONDITION_TURN_RIGHT );
		}
		else if( turn == 1 )
		{
			if( speed > half )
				obj->bfmeClearYG( (const BitFlags<320> &)BfmeI1166( 0, MODELCONDITION_TURN_LEFT_HIGH_SPEED, MODELCONDITION_TURN_LEFT ) );
			else
				setModelCondition( obj, MODELCONDITION_TURN_LEFT );
		}
	}
}

// ?forceLocomotorPivot001B8400@@YAPAXXZ absent-from-retail
// Emits the pick-any body above for the link.
void *forceLocomotorPivot001B8400() { void (Rva001B8400Locomotor::*f)(Object *, const Coord3D *, Real, Real *) = &Rva001B8400Locomotor::rva001B8400; return *(void **)&f; }
