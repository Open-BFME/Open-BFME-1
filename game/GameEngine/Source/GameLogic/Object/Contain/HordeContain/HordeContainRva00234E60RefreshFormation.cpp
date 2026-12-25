// cl: /DNDEBUG /MD /EHs-c-
// ?rva00234E60@HordeContain@@QAEXXZ
// Refreshes the horde's formation once it has stood still for 15 frames: snaps
// its object to a free position nearby and reports the goal of every member to
// the pathfinder. Reached through ILT 0x00025F77 from FormationRefresh0023FA80.
// The two updateGoal003E9720 calls pass the HordeContain.cpp path with lines 2249 and
// 2257; the method name is not known, so it keeps the address.
#include <math.h>
#pragma intrinsic( sqrt )
extern "C" void _ReadWriteBarrier( void );
#pragma intrinsic( _ReadWriteBarrier )

typedef float Real;
typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

// class-gate: allow Coord3D inline sub and length decide the x87 order of the distance test
struct Coord3D
{
	Real x, y, z;
	Real length( void ) const { return (Real)sqrt( x*x + y*y + z*z ); }
	void sub( const Coord3D *a ) { x -= a->x; y -= a->y; z -= a->z; }
};

class LocomotorSet;

#define SLOT( n ) virtual void slot##n();
#define SLOTS( n ) SLOT( n##0 ) SLOT( n##1 ) SLOT( n##2 ) SLOT( n##3 ) SLOT( n##4 ) SLOT( n##5 ) SLOT( n##6 ) SLOT( n##7 ) SLOT( n##8 ) SLOT( n##9 )

class AIUpdateInterface
{
public:
	SLOTS( 0 ) SLOTS( 1 ) SLOTS( 2 ) SLOTS( 3 ) SLOTS( 4 ) SLOTS( 5 ) SLOTS( 6 ) SLOTS( 7 ) SLOTS( 8 )
	SLOT( 90 ) SLOT( 91 ) SLOT( 92 ) SLOT( 93 ) SLOT( 94 ) SLOT( 95 ) SLOT( 96 )
	virtual Bool slot97();
	Bool isMoving() const;
	const LocomotorSet &getLocomotorSet() const { return *(const LocomotorSet *)( (const char *)this + 0x1A8 ); }
};

class Object
{
public:
	const Coord3D *getPosition() const { return &m_position; }
	void setPosition( const Coord3D *position );
	Int getLayer() const;

	char m_head[ 0x38 ];
	Coord3D m_position;
	char m_tail[ 0x204 - 0x44 ];
	AIUpdateInterface *m_ai;
};

class Pathfinder
{
public:
	void removeGoal( Object *obj );
	Bool adjustDestination( Object *obj, const LocomotorSet &locomotorSet, Coord3D *dest, const Coord3D *groupDest );
	void updateGoal003E9720( Object *obj, const Coord3D *goal, Int layer, const char *file, Int line );
};

class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }

	char m_head[ 0xC ];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class GameLogic
{
public:
	UnsignedInt getFrame() { return m_frame; }

	char m_head[ 0x3C ];
	UnsignedInt m_frame;
};
extern GameLogic *TheGameLogic;

// Node and head of the member list (_STL::list<Object *>).
struct Rva00234E60Node
{
	Rva00234E60Node *next, *prev;
	Object *object;
};
struct Rva00234E60List
{
	Rva00234E60Node *begin() const { return head->next; }
	Rva00234E60Node *end() const { return head; }
	Rva00234E60Node *head;
};

class Rva00234E60ModuleBase
{
public:
	virtual void b0();

	char m_unmodelled_04[ 4 ];
	Object *m_object;
	char m_unmodelled_0C[ 0x38 - 0xC ];
	Rva00234E60List m_members;
	char m_unmodelled_3C[ 0xE4 - 0x3C ];
};

class Rva00234E60HordeInterface
{
public:
	virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3();
	virtual void i4(); virtual void i5(); virtual void i6();
	virtual Coord3D getMemberPosition( Object *member, Real *angle ) = 0;
};

class HordeContain : public Rva00234E60ModuleBase, public Rva00234E60HordeInterface
{
public:
	void rva00234E60();

	Bool m_byteE8, m_byteE9;
	char m_unmodelled_0EA[ 0x1EC - 0xEA ];
	UnsignedInt m_lastMoveFrame1EC;
	Bool m_byte1F0;
};

#define HORDE_CONTAIN_FILE "F:\\bfme\\Code\\gameengine\\Source\\GameLogic\\Object\\Contain\\HordeContain\\HordeContain.cpp"

void HordeContain::rva00234E60()
{
	Object *owner = m_object;
	AIUpdateInterface *ai = owner->m_ai;
	if( ai->slot97() )
	{
		m_lastMoveFrame1EC = TheGameLogic->getFrame();
		return;
	}
	if( !m_byte1F0 )
		return;
	if( m_lastMoveFrame1EC + 15 >= TheGameLogic->getFrame() )
		return;
	m_byte1F0 = false;
	m_byteE9 = true;
	if( ai->isMoving() )
		return;
	m_byteE8 = true;

	const Coord3D *pos = owner->getPosition();
	Coord3D dest;
	{
		// dest = *pos; the qualifiers and the barrier keep retail's order of the loads and stores.
		Int y = *(const volatile Int *)&owner->m_position.y;
		Int z = *(const Int *)&owner->m_position.z;
		Int x = *(const volatile Int *)&owner->m_position.x;
		_ReadWriteBarrier();
		*(volatile Int *)&dest.y = y;
		*(volatile Int *)&dest.x = x;
		*(volatile Int *)&dest.z = z;
	}

	for( Rva00234E60Node *it = m_members.begin(); it != m_members.end(); it = it->next )
		TheAI->pathfinder()->removeGoal( it->object );
	TheAI->pathfinder()->adjustDestination( owner, ai->getLocomotorSet(), &dest, 0 );
	{
		Coord3D delta;
		delta.x = pos->x;
		delta.y = pos->y;
		delta.z = pos->z;
		delta.sub( &dest );
		if( delta.length() > 10.0f && delta.length() < 150.0f )
			owner->setPosition( &dest );
	}
	TheAI->pathfinder()->updateGoal003E9720( owner, pos, owner->getLayer(), HORDE_CONTAIN_FILE, 2249 );
	for( Rva00234E60Node *it2 = m_members.begin(); it2 != m_members.end(); it2 = it2->next )
	{
		Object *member = it2->object;
		Real angle = 0.0f;
		Coord3D position = getMemberPosition( member, &angle );
		TheAI->pathfinder()->updateGoal003E9720( member, &position, owner->getLayer(), HORDE_CONTAIN_FILE, 2257 );
	}
}

// Retail calls this body through its incremental-link thunk.
#pragma comment(linker, "/alternatename:?updateGoal003E9720@Pathfinder@@QAEXPAVObject@@PBUCoord3D@@HPBDH@Z=?j_000294e2@@YAXXZ")
