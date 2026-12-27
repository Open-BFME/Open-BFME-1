// ?method@Rva00188E80@@YG_NPAVObject@@0@Z
//
// Retail 0x00188E80 (757 bytes, ret 8): given an uncontained object and its target, looks for
// something standing between the two. It walks the objects near the target, nearest first, within
// the smaller of the 2D distance and the current weapon's range, and keeps the one closest to
// the source whose edge distances to both ends fit inside the direct distance. When there is
// one, the source's AI takes the target as its current victim and gets command 0x3C on the
// object in between.
//
// The body sits between the AI state update methods in retail; nothing proves the owner or a
// name, so both keep the address. The filter's vtable is 0x01097154, whose constructor at
// 0x0016AA20 has an address-derived name too.
//
// `best` has to be declared before the partition query and `bestDistance` after it. Declared
// after the query, the null shares EBP with the query's last argument (push ebp, not push 0).
// stlport
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
#define BFME_STLP_NODE_ALLOC 1
#include <vector>
#include <math.h>
#include "../../../../Libraries/Include/Lib/Coord3D.h"

enum WeaponSlotType { PRIMARY_WEAPON = 0 };
enum CommandSourceType { CMD_FROM_PLAYER = 0, CMD_FROM_AI = 2 };
enum IterOrderType { ITER_FASTEST = 0, ITER_SORTED_NEAR_TO_FAR = 1 };

class Weapon;

#define BFME_HAVE_COORD3D 1
#define OBJECT_TU_MEMBERS \
	const Coord3D *position() const { return &m_cachedPos; } \
	Real boundingCircleRadius() const { return *(const Real *)&m_geometryInfo[ 4 ]; } \
	Weapon *getCurrentWeapon( WeaponSlotType *slot = 0 );
#include "../Object/object.h"

class AICommandInterface
{
public:
	void bfmeCommand3C( Object *victim, CommandSourceType source );
};

class AIUpdateInterface
{
public:
	void setCurrentVictim( const Object *victim );
	AICommandInterface *commandInterface() { return (AICommandInterface *)( (char *)this + 0x20 ); }
};

class Weapon
{
public:
	Real bfmeEstimate( const Object *source, const Object *victim ) const;
};

class Object;
class PartitionFilter
{
public:
	PartitionFilter() : m_next( 0 ) {}
	virtual ~PartitionFilter() {}
	virtual bool Allow(const Object &object) const = 0;
	virtual unsigned int AllowPlayer() const;

	PartitionFilter *m_next;
};

class Rva0016AA20VptrZeroObject : public PartitionFilter
{
public:
	Rva0016AA20VptrZeroObject( Object *source, bool flag ) : m_source( source ), m_flag( flag ) {}
	virtual bool Allow(const Object &) const;

	Object *m_source;
	bool m_flag;
};

// The partition iterator: a vector of object and raw distance with a cursor and a reference
// count (BfmeWideResultForward.cpp).
struct Rva00188E80Entry
{
	Object *m_object;
	UnsignedInt m_distanceBits;
};

struct Rva00188E80Payload
{
	_STL::vector<Rva00188E80Entry> m_entries;
	Rva00188E80Entry *m_cursor;
	Int m_refCount;
};

struct BfmeWideResult
{
	~BfmeWideResult()
	{
		Rva00188E80Payload *&payload = m_value;
		--payload->m_refCount;
		if( payload->m_refCount == 0 )
			delete payload;
	}
	Object *next()
	{
		if( m_value->m_cursor == m_value->m_entries.end() )
			return 0;
		return ( m_value->m_cursor++ )->m_object;
	}

	Rva00188E80Payload *m_value;
};

class PartitionManager
{
public:
	BfmeWideResult iterate( const Coord3D *pos, Real range, IterOrderType order, PartitionFilter *filter, bool flag );
};

extern PartitionManager *ThePartitionManager;
extern "C" float __identifier("?g_rva01075350@@3MB");	// 0.0f
#define g_bfmeDefaultBR __identifier("?g_rva01075350@@3MB")

// Squared 2D gap between the two bounding circles, 0 when they overlap.
static inline Real boundingDistanceSquared( const Object *a, const Object *b )
{
	const Coord3D *posA = a->position();
	const Coord3D *posB = b->position();
	Real dx = posA->x - posB->x;
	Real dy = posA->y - posB->y;
	Real dist = (Real)sqrt( dx * dx + dy * dy );
	dist -= a->boundingCircleRadius();
	dist -= b->boundingCircleRadius();
	if( dist < g_bfmeDefaultBR )
		return g_bfmeDefaultBR;
	return dist * dist;
}

namespace Rva00188E80
{
bool __stdcall method( Object *source, Object *target )
{
	if( source->m_containedBy != 0 )
		return false;

	const Coord3D *targetPos = target->position();
	Real dx = source->position()->x - targetPos->x;
	Real dy = source->position()->y - targetPos->y;
	Real distance = (Real)sqrt( dx * dx + dy * dy );
	Real range = distance;

	Weapon *weapon = source->getCurrentWeapon();
	if( weapon == 0 )
		return false;

	Real weaponRange = weapon->bfmeEstimate( source, target );
	if( distance > weaponRange )
		range = weaponRange;

	Rva0016AA20VptrZeroObject filter( source, false );
	Object *best = 0;
	BfmeWideResult iter = ThePartitionManager->iterate( targetPos, range, ITER_SORTED_NEAR_TO_FAR, &filter, false );

	Real bestDistance = 0.0f;
	Object *other;
	while( ( other = iter.next() ) != 0 )
	{
		Real selfDistance = (Real)sqrt( boundingDistanceSquared( source, other ) );
		Real targetDistance = (Real)sqrt( boundingDistanceSquared( target, other ) );
		if( selfDistance + other->boundingCircleRadius() * 1.5f > distance )
			continue;
		if( targetDistance + selfDistance > distance )
			continue;
		if( best == 0 || bestDistance > selfDistance )
		{
			best = other;
			bestDistance = selfDistance;
		}
	}

	if( best != 0 )
	{
		AIUpdateInterface *ai = source->m_ai;
		ai->setCurrentVictim( target );
		ai->commandInterface()->bfmeCommand3C( best, CMD_FROM_AI );
		return true;
	}
	return false;
}
}
