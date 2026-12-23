// ?rva001CBDC0@Object@@QAEX_N@Z
// cl: /DNDEBUG /MD /EHsc
//
// Retail 0x001CBDC0 (924 bytes, ret 4), an Object member that picks a melee target and engages
// it. HordeContain::attackTargetNow (0x00241F10) calls it for members that are not melee
// attacking. No string or vtable slot names it, so it keeps its address.
//
// The two Pathfinder::bfmeCheckAttackView queries fill a list of object IDs around this object.
// The first list gives a fallback enemy; the second prefers the horde's current victim, then a
// member of the horde this object already fights. A forced call also asks the chosen enemies to
// pick a target. Status bit 28 is IS_MELEE_ATTACKING and bit 37 is HORDE_MEMBER in the name
// table 0x012A6670; kinds 109, 118 and 129 are COMBO_HORDE, MELEE_HORDE and NOT_AUTOACQUIRABLE
// in the table 0x012AA068. The goal object read from an ally's state machine is never used.
#define BFME_HAVE_COORD3D 1
#include "../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../Include/Common/Enums/KindOfType.h"
#include "../../../Include/Common/Enums/Relationship.h"

#define THING_TU_MEMBERS \
	bool isKindOf( KindOfType kind ) const;
#define OBJECT_TU_MEMBERS \
	Relationship getRelationship( const Object *that ) const; \
	void rva001CBDC0( bool force ); \
	bool isHordeMember() const { return ( m_status[ 1 ] & 0x20 ) != 0; } \
	__forceinline bool isDead() const { return ( m_privateStatus & 1 ) != 0; } \
	__forceinline bool isHeld() const { return m_physics && *( (const bool *)m_physics + 0x5C ); } \
	class Rva001CBDC0Template *objectTemplate() const;

const KindOfType KINDOF_COMBO_HORDE = (KindOfType)109;
const KindOfType KINDOF_MELEE_HORDE = (KindOfType)118;
const KindOfType KINDOF_NOT_AUTOACQUIRABLE = (KindOfType)129;

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
	void *m_vtable;
	const Overridable *m_override;
};

class Rva001CBDC0Template : public Overridable
{
public:
	unsigned char m_unmodelled_08[ 0xD4 - 0x08 ];
	unsigned int m_kindOfD4;
};
#include "../Object/object.h"

__forceinline Rva001CBDC0Template *Object::objectTemplate() const
{
	Rva001CBDC0Template *t = (Rva001CBDC0Template *)m_template;
	if( t && t->m_override )
		return (Rva001CBDC0Template *)t->m_override->getFinalOverride();
	return t;
}

template <int N> class SlotRun : public SlotRun<N - 1>
{
public:
	virtual void unused( char (*)[ N ] ) = 0;
};
template <> class SlotRun<0>
{
};

// Object vtable slots 25 (+0x64, bfmeGetCurrentVictimIfAttacking) and 26 (+0x68, 0x001CFF30).
class ObjectTargetView : public SlotRun<25>
{
public:
	virtual Object *getVictim() = 0;
	virtual void engage( Object *target ) = 0;
};

class StateMachine
{
public:
	Object *getGoalObject();
};

extern void j_0004a057();		// ILT to 0x0026FD20; its caller here tests only AL
class Gen_0026FD20
{
};
static __forceinline bool isReady( void *ai )
{
	union { void (*raw)(); bool (Gen_0026FD20::*member)(); } call;
	call.raw = j_0004a057;
	return (((Gen_0026FD20 *)ai)->*call.member)();
}

class AIUpdateInterface : public SlotRun<99>
{
public:
	virtual bool blocksRetarget() = 0;
	unsigned char m_unmodelled_04[ 0x30 - 0x04 ];
	StateMachine *m_stateMachine;
};

class BFMEActionObject
{
public:
	bool testStatus( int status ) const;
};

class Pathfinder
{
public:
	int bfmeCheckAttackViewAlt( Object *object, void *ids );
	int bfmeCheckAttackView( Object *object, void *ids );
	bool rva003E5E40( Object *object );
	bool isAttackViewBlockedByObstacle( const Object *source, const Coord3D &position, const Object *target );
};

class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }
	unsigned char m_unmodelled_00[ 0x0C ];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class GameLogic
{
public:
	Object *findObjectByID( int id );
};
extern GameLogic *TheGameLogic;

extern void j_0000faa6();		// ILT to 0x001CB020, the object's horde
static __forceinline Object *hordeOf( Object *object, bool flag )
{
	union { void (*raw)(); Object *(Object::*member)( bool ); } call;
	call.raw = j_0000faa6;
	return (object->*call.member)( flag );
}

static __forceinline Object *findHorde( Object *object )
{
	if( object->objectTemplate()->m_kindOfD4 & 0x1000 )
		return object;
	Object *container = object->m_containedBy;
	if( container && container->isKindOf( KINDOF_HORDE ) )
		return container;
	return 0;
}

void Object::rva001CBDC0( bool force )
{
	AIUpdateInterface *ai = m_ai;
	if( ai && ai->blocksRetarget() )
		return;
	if( isDead() )
		return;
	if( ( m_status[ 0 ] & 0x10000000 ) && !force )
		return;
	if( isHeld() )
		return;

	Object *horde = findHorde( this );
	if( horde && horde->m_ai && isReady( horde->m_ai ) )
		return;

	Object *target = ((ObjectTargetView *)this)->getVictim();
	Object *hordeTarget = 0;
	if( m_status[ 1 ] & 0x20 )
	{
		Object *container = m_containedBy;
		if( container )
			hordeTarget = ((ObjectTargetView *)container)->getVictim();
	}
	Object *targetHorde = 0;
	if( target && ( target->m_status[ 1 ] & 0x20 ) )
		targetHorde = target->m_containedBy;

	int ids[ 16 ];
	int count = TheAI->pathfinder()->bfmeCheckAttackViewAlt( this, ids );
	if( !TheAI->pathfinder()->rva003E5E40( this ) )
	{
		if( !horde || !horde->isKindOf( KINDOF_COMBO_HORDE ) || horde->isKindOf( KINDOF_MELEE_HORDE ) )
			return;
	}

	Object *best = 0;
	Object *goal = 0;
	if( count )
	{
		for( int i = 0; i < count; ++i )
		{
			Object *other = TheGameLogic->findObjectByID( ids[ i ] );
			if( !other || other->isDead() || other->isHeld() )
				continue;
			Relationship relationship = getRelationship( other );
			if( relationship == ALLIES )
				continue;
			if( relationship != ENEMIES )
				continue;
			if( ( other->isKindOf( KINDOF_STRUCTURE ) || other->isKindOf( KINDOF_NOT_AUTOACQUIRABLE ) ) && other != target && other != hordeTarget )
				continue;
			if( !best || best != target )
				best = other;
		}
	}

	int count2 = TheAI->pathfinder()->bfmeCheckAttackView( this, ids );
	if( count2 )
	{
		for( int i = 0; i < count2; ++i )
		{
			Object *other = TheGameLogic->findObjectByID( ids[ i ] );
			if( !other )
				continue;
			if( other == hordeTarget || ( hordeTarget && hordeOf( other, false ) == hordeTarget ) )
			{
				best = other;
				break;
			}
			if( targetHorde && other->m_containedBy == targetHorde )
				best = other;
			if( other->isDead() || other->isHeld() )
				continue;
			Relationship relationship = getRelationship( other );
			if( relationship == ALLIES )
			{
				if( ((BFMEActionObject *)other)->testStatus( 28 ) && !goal && other->m_ai )
					goal = other->m_ai->m_stateMachine->getGoalObject();
				continue;
			}
			if( relationship != ENEMIES )
				continue;
			if( !TheAI->pathfinder()->isAttackViewBlockedByObstacle( this, m_cachedPos, other ) )
				continue;
			if( best && best == target )
				continue;
			if( ( other->isKindOf( KINDOF_STRUCTURE ) || other->isKindOf( KINDOF_NOT_AUTOACQUIRABLE ) ) && other != target )
				continue;
			best = other;
			if( force )
				other->rva001CBDC0( false );
		}
	}

	if( best && TheAI->pathfinder()->isAttackViewBlockedByObstacle( this, m_cachedPos, best ) )
		((ObjectTargetView *)this)->engage( best );
}
