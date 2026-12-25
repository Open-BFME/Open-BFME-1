// ?rva001BB530@Rva001BB530Mover@@QAEXPAVObject@@PBUCoord3D@@MM@Z
// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Two steps of the locomotor, retail 0x001BB530 (1337 bytes, the horde's move
// toward a position) and 0x001B8D30 (1676 bytes, the speed and position step
// that every ground mover ends with). They follow Open BFME 2's
// Locomotor::moveTowardsPositionHorde (0x001E756D) and its 0x001E6007.
//
// The compiler looks at the callees. The PathPoint in the horde step and its
// goal copies get retail's stack slots, load order and registers only when no
// callee can keep their addresses, so the bodies of the callees that take them
// are in this file. Those matched elsewhere claim no row here. The turn step
// has the same body as the matched copy in LocomotorRva001B8400Pivot.cpp.
//
// Path::computePointOnPath, 0x003FD7D0, 940 bytes, is the matched body. It walks
// the optimized path from a cached cursor (node, position, distance along the
// segment) and returns the point one look-ahead distance further on. A segment
// that ends in a waypoint of kind 1 clamps the distance to just before its end;
// one of kind 3 slows the walk by the segment's slope. The loop's null test goes
// through isNode() because retail repeats it on the back edge, where a plain
// `while (current)` lets the compiler drop it.

#include <math.h>
#include <vector>
#define _OPERATOR_NEW_DEFINED_
#include "matrix3d.h"
#pragma intrinsic(atan2, fabs, sqrt, cos, sin)

#include "../../../Include/Common/ScalarTypes.h"

// class-gate: allow Coord2D retail calls Coord2D::normalize (0x0014FF40), which
// the canonical header does not declare.
struct Coord2D
{
	void normalize();

	Real x;
	Real y;
};

// class-gate: allow Coord3D retail inlines the member-wise copy constructor and
// the vector helpers below; the canonical plain struct has neither.
struct Coord3D
{
	Coord3D() {}
	Coord3D( const Coord3D &a ) { x = a.x; y = a.y; z = a.z; }

	void scale( Real s ) { x *= s; y *= s; z *= s; }
	void sub( const Coord3D *a ) { x -= a->x; y -= a->y; z -= a->z; }
	Real length() const { return (Real)sqrt( x * x + y * y + z * z ); }
	void normalize();

	Real x;
	Real y;
	Real z;
};

struct Mat12;
class BfmeQ1282;
class Object;

// A vector of waypoint ids, under the element name the ledger gives it.
struct Gen_t_004019b0_m4pod
{
	Int m_id;
};
typedef _STL::vector< Gen_t_004019b0_m4pod > PortalVector;

enum
{
	INVALID_WAYPOINT_ID = 0x7fffffff
};

class Waypoint
{
public:
	Int getID() const { return m_id; }
	const Coord3D *getLocation() const { return &m_location; }
	Int getType() const { return m_type; }

	void *m_vtable;
	Int m_id;
	Int m_unknown08;
	Coord3D m_location;
	char m_pad18[ 0x60 - 0x18 ];
	Int m_type;
};

class TerrainLogic
{
public:
	virtual void slot000(); virtual void slot001(); virtual void slot002(); virtual void slot003(); virtual void slot004();
	virtual void slot005(); virtual void slot006(); virtual void slot007(); virtual void slot008(); virtual void slot009();
	virtual void slot010(); virtual void slot011(); virtual void slot012(); virtual void slot013(); virtual void slot014();
	virtual void slot015(); virtual void slot016(); virtual void slot017(); virtual void slot018(); virtual void slot019();
	virtual void slot020(); virtual void slot021(); virtual void slot022(); virtual void slot023(); virtual void slot024();
	virtual void slot025(); virtual void slot026(); virtual void slot027(); virtual void slot028(); virtual void slot029();
	virtual void slot030(); virtual void slot031();
	virtual Waypoint *getWaypointByID( Int id );
};

extern TerrainLogic *TheTerrainLogic;

class HordeContainInterface
{
public:
	virtual void slot000(); virtual void slot001(); virtual void slot002(); virtual void slot003(); virtual void slot004();
	virtual void slot005(); virtual void slot006(); virtual void slot007(); virtual void slot008(); virtual void slot009();
	virtual void slot010(); virtual void slot011(); virtual void slot012(); virtual void slot013(); virtual void slot014();
	virtual void slot015();
	virtual void slot016();
	virtual void slot017(); virtual void slot018(); virtual void slot019(); virtual void slot020(); virtual void slot021();
	virtual void slot022(); virtual void slot023(); virtual void slot024(); virtual void slot025(); virtual void slot026();
	virtual void slot027(); virtual void slot028(); virtual void slot029(); virtual void slot030(); virtual void slot031();
	virtual void slot032(); virtual void slot033(); virtual void slot034(); virtual void slot035(); virtual void slot036();
	virtual void slot037(); virtual void slot038(); virtual void slot039(); virtual void slot040(); virtual void slot041();
	virtual void slot042(); virtual void slot043(); virtual void slot044(); virtual void slot045(); virtual void slot046();
	virtual void slot047(); virtual void slot048(); virtual void slot049(); virtual void slot050(); virtual void slot051();
	virtual void slot052(); virtual void slot053(); virtual void slot054(); virtual void slot055(); virtual void slot056();
	virtual void slot057(); virtual void slot058(); virtual void slot059(); virtual void slot060(); virtual void slot061();
	virtual void slot062(); virtual void slot063(); virtual void slot064(); virtual void slot065(); virtual void slot066();
	virtual void slot067(); virtual void slot068(); virtual void slot069(); virtual void slot070(); virtual void slot071();
	virtual void slot072(); virtual void slot073(); virtual void slot074(); virtual void slot075(); virtual void slot076();
	virtual void slot077(); virtual void slot078(); virtual void slot079(); virtual void slot080(); virtual void slot081();
	virtual void slot082(); virtual void slot083(); virtual void slot084(); virtual void slot085(); virtual void slot086();
	virtual void slot087(); virtual void slot088(); virtual void slot089(); virtual void slot090(); virtual void slot091();
	virtual void slot092(); virtual void slot093(); virtual void slot094(); virtual void slot095();
	virtual void slot096( Int value );
	virtual void slot097(); virtual void slot098(); virtual void slot099(); virtual void slot100(); virtual void slot101();
	virtual Bool slot102( Real angle );
	virtual void slot103(); virtual void slot104();
	virtual Bool haveMembersReachedEndOfPath();
	virtual void slot106();
	virtual void slot107( const Coord3D *position, Int waypointID );
};

class ContainModuleInterface
{
public:
	virtual void slot000(); virtual void slot001(); virtual void slot002(); virtual void slot003(); virtual void slot004();
	virtual void slot005(); virtual void slot006(); virtual void slot007(); virtual void slot008(); virtual void slot009();
	virtual void slot010(); virtual void slot011(); virtual void slot012(); virtual void slot013(); virtual void slot014();
	virtual void slot015(); virtual void slot016(); virtual void slot017(); virtual void slot018(); virtual void slot019();
	virtual void slot020(); virtual void slot021(); virtual void slot022(); virtual void slot023(); virtual void slot024();
	virtual void slot025();
	virtual HordeContainInterface *getHordeContainInterface();
};

struct Rva001B7200PathPoint
{
	Int getWaypointID() const { return m_waypointID; }

	Real m_distance;
	Coord3D m_position;
	Real m_nextX;
	Real m_nextY;
	Real m_nextZ;
	Int m_layer;
	Int m_waypointID;
};

class PathNode
{
public:
	const PathNode *getNextOptimized( Coord2D *direction, Real *distance ) const;

	void *m_next;
	void *m_previous;
	const PathNode *m_nextOptimized;
	Coord3D m_position;
	Int m_layer;
	UnsignedInt m_flags1C;
	Int m_waypointID;
};

struct BlockRva003D5C60BlockAssign
{
	UnsignedInt m_dword[ 3 ];
};

class Rva003D5C60BlockAssign
{
public:
	void set( const BlockRva003D5C60BlockAssign &from );

	char m_pad000[ 0x848 ];
	BlockRva003D5C60BlockAssign m_block;
};

class AI
{
public:
	char m_pad00[ 0x0c ];
	Rva003D5C60BlockAssign *m_pathfinder;
};

extern AI *TheAI;

class Rva001B7200Locomotor;

class Path
{
public:
	void computePointOnPath( Object *obj, Rva001B7200Locomotor *loco, Rva001B7200PathPoint *point, Bool advance );

	UnsignedInt m_useCount;
	const PathNode *m_path;
	const PathNode *m_pathTail;
	UnsignedInt m_unknown0C;
	const PathNode *m_cachedNode;
	Coord3D m_cachedPosition;
	Real m_cachedDistance;
};

class Rva00401B10Owner
{
public:
	void update( UnsignedInt waypointID, PortalVector *portals );
};

class AIUpdateInterface
{
public:
	Path *getPath() const { return m_path; }

	virtual void slot000(); virtual void slot001(); virtual void slot002(); virtual void slot003(); virtual void slot004();
	virtual void slot005(); virtual void slot006(); virtual void slot007(); virtual void slot008(); virtual void slot009();
	virtual void slot010(); virtual void slot011(); virtual void slot012(); virtual void slot013(); virtual void slot014();
	virtual void slot015(); virtual void slot016(); virtual void slot017(); virtual void slot018(); virtual void slot019();
	virtual void slot020(); virtual void slot021(); virtual void slot022(); virtual void slot023(); virtual void slot024();
	virtual void slot025(); virtual void slot026(); virtual void slot027(); virtual void slot028(); virtual void slot029();
	virtual void slot030(); virtual void slot031(); virtual void slot032(); virtual void slot033(); virtual void slot034();
	virtual void slot035(); virtual void slot036(); virtual void slot037(); virtual void slot038(); virtual void slot039();
	virtual void slot040(); virtual void slot041(); virtual void slot042(); virtual void slot043(); virtual void slot044();
	virtual void slot045(); virtual void slot046(); virtual void slot047(); virtual void slot048(); virtual void slot049();
	virtual void slot050(); virtual void slot051(); virtual void slot052(); virtual void slot053(); virtual void slot054();
	virtual void slot055(); virtual void slot056(); virtual void slot057(); virtual void slot058(); virtual void slot059();
	virtual void slot060(); virtual void slot061(); virtual void slot062(); virtual void slot063(); virtual void slot064();
	virtual void slot065(); virtual void slot066(); virtual void slot067(); virtual void slot068(); virtual void slot069();
	virtual void slot070(); virtual void slot071(); virtual void slot072(); virtual void slot073(); virtual void slot074();
	virtual void slot075(); virtual void slot076(); virtual void slot077(); virtual void slot078(); virtual void slot079();
	virtual void slot080(); virtual void slot081(); virtual void slot082(); virtual void slot083(); virtual void slot084();
	virtual void slot085(); virtual void slot086(); virtual void slot087(); virtual void slot088(); virtual void slot089();
	virtual void slot090(); virtual void slot091(); virtual void slot092(); virtual void slot093(); virtual void slot094();
	virtual void slot095(); virtual void slot096(); virtual void slot097(); virtual void slot098(); virtual void slot099();
	virtual void slot100(); virtual void slot101(); virtual void slot102(); virtual void slot103(); virtual void slot104();
	virtual void slot105(); virtual void slot106(); virtual void slot107(); virtual void slot108(); virtual void slot109();
	virtual void slot110(); virtual void slot111(); virtual void slot112(); virtual void slot113(); virtual void slot114();
	virtual void slot115(); virtual void slot116(); virtual void slot117(); virtual void slot118(); virtual void slot119();
	virtual void slot120(); virtual void slot121(); virtual void slot122(); virtual void slot123();
	virtual Bool isTurnSlow() const;

	char m_pad004[ 0x140 - 4 ];
	Path *m_path;
};

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	const Overridable *m_nextOverride;
};

class LocomotorTemplate : public Overridable
{
public:
	char m_pad008[ 0x24 - 0x08 ];
	Real m_minSpeed;
	char m_pad028[ 0x38 - 0x28 ];
	Real m_turnRateThreshold;
	char m_pad03C[ 0x40 - 0x3c ];
	UnsignedInt m_acceleration;
	char m_pad044[ 0x4c - 0x44 ];
	UnsignedInt m_braking;
	char m_pad050[ 0x70 - 0x50 ];
	Int m_appearance;
	char m_pad074[ 0x78 - 0x74 ];
	Real m_fullSpeedFraction;
	Real m_slowDownRange;
	Real m_maxTurnWithoutReform;
	char m_pad084[ 0xb8 - 0x84 ];
	Real m_turnPivotOffset;
	char m_pad0BC[ 0xd4 - 0xbc ];
	Int m_canMoveBackward;
	char m_pad0D8[ 0xfd - 0xd8 ];
	Bool m_highSpeedTurnConditions;
};

class ThingTemplate : public Overridable
{
public:
	UnsignedInt isKindOf9() const { return m_kindof & 0x200; }

	char m_pad008[ 0xc8 - 0x08 ];
	UnsignedInt m_kindof;
};

class Thing
{
public:
	void setTransformMatrix( const Matrix3D *m );
	const Coord3D *getUnitDirectionVector2D() const;
	const ThingTemplate *getTemplate() const
	{
		const ThingTemplate *tmpl = m_template;
		if( tmpl && tmpl->m_nextOverride )
			tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}
	const Coord3D *getPosition() const { return &m_cachedPos; }
	Real getOrientation() const { return m_cachedAngle; }

	void *m_vtable;
	const ThingTemplate *m_template;
	Matrix3D m_transform;
	Coord3D m_cachedPos;
	Real m_cachedAngle;
};

enum ModelConditionFlagType
{
	MODELCONDITION_123 = 123,
	MODELCONDITION_TURN_LEFT = 125,
	MODELCONDITION_TURN_RIGHT = 126,
	MODELCONDITION_127 = 127,
	MODELCONDITION_128 = 128,
	MODELCONDITION_TURN_LEFT_HIGH_SPEED = 129,
	MODELCONDITION_TURN_RIGHT_HIGH_SPEED = 130
};

template < int N >
class BitFlags
{
public:
	UnsignedInt test( Int i ) const { return m_bits[ i >> 5 ] & ( 1u << ( i & 31 ) ); }
	void clear( Int i ) { m_bits[ i >> 5 ] &= ~( 1u << ( i & 31 ) ); }
	void set( Int i ) { m_bits[ i >> 5 ] |= ( 1u << ( i & 31 ) ); }

	UnsignedInt m_bits[ N / 32 ];
};

// The constructor of a flag set with two bits, under its ledger name.
class BfmeI1166
{
public:
	BfmeI1166( int tag, unsigned int bitIndex1, unsigned int bitIndex2 );

	unsigned int m_bitWords[ 10 ];
};

class Object : public Thing
{
public:
	void notifyModelConditionChanged();
	void bfmeClearYG( const BitFlags< 320 > &flags );

	__forceinline void clearModelConditionState( Int condition )
	{
		if( m_modelConditionFlags.test( condition ) )
		{
			m_modelConditionFlags.clear( condition );
			notifyModelConditionChanged();
		}
	}
	__forceinline void setModelConditionState( Int condition )
	{
		if( !m_modelConditionFlags.test( condition ) )
		{
			m_modelConditionFlags.set( condition );
			notifyModelConditionChanged();
		}
	}
	const Coord3D *getNextPosition() const { return m_hasNextPosition ? &m_nextPosition : &m_cachedPos; }
	void setNextPosition( const Coord3D *position )
	{
		m_hasNextPosition = true;
		m_nextPosition = *position;
	}
	ContainModuleInterface *getContain() const { return m_contain; }
	AIUpdateInterface *getAI() const { return m_ai; }
	Path *getPath() const { return m_ai ? m_ai->getPath() : 0; }

	char m_pad048[ 0xbc - 0x48 ];
	Real m_boundingCircleRadius;
	char m_pad0C0[ 0x110 - 0xc0 ];
	BitFlags< 320 > m_modelConditionFlags;
	char m_pad138[ 0x178 - 0x138 ];
	Coord3D m_nextPosition;
	char m_pad184[ 0x186 - 0x184 ];
	Bool m_hasNextPosition;
	char m_pad187[ 0x1fc - 0x187 ];
	ContainModuleInterface *m_contain;
	char m_pad200[ 4 ];
	AIUpdateInterface *m_ai;
};

Real normalizeAngle( Real angle );
Real Cos( Real angle );
void *Rva001B4750Get( void *object );

// The locomotor's fields, with the methods that the ledger names on this class.
class BfmeSub1CC_EC3
{
public:
	float effectiveMaxSpeed( void *object );
	float queryDivMin40( void *object );
	float queryDivMin4C( void *object );
	void queryClamp( float speed, void *object );
	void copyMatrixAndGo( Mat12 *object, int goalPosition, int relAngle );

	const LocomotorTemplate *getTemplate() const
	{
		const LocomotorTemplate *tmpl = m_template;
		if( !tmpl )
			return tmpl;
		if( tmpl->m_nextOverride )
			return (const LocomotorTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}
	Bool getFlag( Int i ) const { return ( m_flags >> i ) & 1; }
	void setFlag( Int i, Bool value )
	{
		if( value )
			m_flags |= 1u << i;
		else
			m_flags &= ~( 1u << i );
	}

	void *m_vtable;
	const LocomotorTemplate *m_template;
	char m_pad08[ 0x2c - 0x08 ];
	Real m_maxAcceleration;
	Real m_maxBraking;
	char m_pad34[ 0x3c - 0x34 ];
	Real m_currentSpeed;
	UnsignedInt m_flags;
	char m_pad44[ 0x64 - 0x44 ];
	Matrix3D m_transform;
	Bool m_flag94;
	Bool m_flag95;
	Bool m_flag96;
	char m_pad97[ 0xa4 - 0x97 ];
	Int m_turnDirection;
};

// The same receiver under the other names the ledger gives its methods.
class BfmeA1282 : public BfmeSub1CC_EC3
{
public:
	void bfmeFinish1282( BfmeQ1282 *object, const Coord3D *goal, Real distance, Real desiredSpeed );
};

class Rva001B8400Locomotor : public BfmeSub1CC_EC3
{
public:
	void rva001B8400( Object *obj, const Coord3D *goal, Real maxTurnRate, Real *relAngle );
};

class Rva001BB530Mover : public BfmeSub1CC_EC3
{
public:
	void rva001BB530( Object *obj, const Coord3D *goalPos, Real onPathDistToGoal, Real desiredSpeed );
};

class Locomotor
{
public:
	Real getMaxTurnRate( Object *object ) const;
	Real getPreferredHeight() const;
};

class Rva001B7200IdRecord;

class Rva001B7200Locomotor
{
public:
	Bool rva001B7200( Object *obj, Rva001B7200IdRecord *waypoint );
};

class BfmeHelpD820
{
public:
	void bfmeGoD820( Object *object, const Coord3D *goal, Int value );
};

class Rva001B4A50
{
public:
	void method( float angle );
};

class Rva001B49E0Owner
{
public:
	void setPosition( const Coord3D *position );

	char m_pad00[ 0x70 ];
	Real m_x;
	char m_pad74[ 0x0c ];
	Real m_y;
	char m_pad84[ 0x0c ];
	Real m_z;
};

class BfmeBlockQB;

class Gen_001B51C0
{
public:
	void bfmeSetBlock( const BfmeBlockQB *block );
};

// The callees below are matched in other files, except where noted.

// Helper copy: the retail definition lives in Locomotor_queryDivMin.cpp.
// Inline keeps this one a select-any COMDAT, so the two do not collide.
inline float BfmeSub1CC_EC3::queryDivMin40( void *object )
{
	Real speed = effectiveMaxSpeed( object );
	Real frames = (Real)getTemplate()->m_acceleration;
	Real acceleration = speed / frames;
	if( acceleration > m_maxAcceleration )
		acceleration = m_maxAcceleration;
	return acceleration;
}

// Helper copy: the retail definition lives in Locomotor_queryDivMin.cpp.
// Inline keeps this one a select-any COMDAT, so the two do not collide.
inline float BfmeSub1CC_EC3::queryDivMin4C( void *object )
{
	Real speed = effectiveMaxSpeed( object );
	Real frames = (Real)getTemplate()->m_braking;
	Real braking = speed / frames;
	if( braking > m_maxBraking )
		braking = m_maxBraking;
	return braking;
}

inline __declspec(noinline) void Coord3D::normalize()
{
	Real len = length();
	if( len != 0.0f )
	{
		Real scale = 1.0f / len;
		x *= scale;
		y *= scale;
		z *= scale;
	}
}

inline __declspec(noinline) void Rva003D5C60BlockAssign::set( const BlockRva003D5C60BlockAssign &from )
{
	m_block.m_dword[ 0 ] = from.m_dword[ 0 ];
	m_block.m_dword[ 1 ] = from.m_dword[ 1 ];
	m_block.m_dword[ 2 ] = from.m_dword[ 2 ];
}

// Row 0x001B4750. It stays ahead of its callers and is not inline: only then does
// the compiler know, while it builds the horde step, that no address is kept.
void *Rva001B4750Get( void *object )
{
	AIUpdateInterface *ai = ( (Object *)object )->m_ai;
	if( ai != 0 )
		return ai->m_path;
	return 0;
}

inline __declspec(noinline) void Rva001B49E0Owner::setPosition( const Coord3D *position )
{
	Coord3D local;
	local.x = position->x;
	local.y = position->y;
	local.z = position->z;
	m_x = local.x;
	m_y = local.y;
	m_z = local.z;
}

static inline void setZero(Coord3D &c)
{
	c.x = 0.0f;
	c.y = 0.0f;
	c.z = 0.0f;
}

static inline void setCoord(Coord3D &c, const Coord3D *from)
{
	c.x = from->x;
	c.y = from->y;
	c.z = from->z;
}

static inline void subCoord(Coord3D &c, const Coord3D *by)
{
	c.x -= by->x;
	c.y -= by->y;
	c.z -= by->z;
}

static inline Real coordLength(const Coord3D &c)
{
	return (Real)sqrt(c.x * c.x + c.y * c.y + c.z * c.z);
}

static inline bool isNode(const PathNode *node)
{
	if (node)
		return true;
	return false;
}

// ?computePointOnPath@Path@@QAEXPAVObject@@PAVRva001B7200Locomotor@@PAURva001B7200PathPoint@@_N@Z
__declspec(noinline) void Path::computePointOnPath(Object *, Rva001B7200Locomotor *locomotor,
	Rva001B7200PathPoint *point, bool useCache)
{
	Real distance = 40.0f;
	if (locomotor)
	{
		distance = ((Locomotor *)locomotor)->getPreferredHeight();
		if (distance <= 0.1f)
			distance = useCache ? 0.1f : 1.0f;
	}

	point->m_layer = 1;
	setZero(point->m_position);
	point->m_distance = 0.0f;
	point->m_waypointID = INVALID_WAYPOINT_ID;
	setZero(*(Coord3D *)&point->m_nextX);
	if (!m_path)
		return;

	if (!m_cachedNode)
	{
		m_cachedNode = m_path;
		m_cachedDistance = 0.0f;
		m_cachedPosition = m_path->m_position;
	}

	const PathNode *current = m_cachedNode;
	Real along = m_cachedDistance;
	Real segment = 0.00001f;
	Coord3D position;
	setCoord(position, &m_cachedPosition);
	Coord2D direction;

	while (isNode(current))
	{
		const PathNode *next = current->getNextOptimized(&direction, &segment);
		if (!next)
			break;

		Real scale = 1.0f;
		if (next->m_waypointID != INVALID_WAYPOINT_ID)
		{
			Waypoint *waypoint = TheTerrainLogic->getWaypointByID(next->m_waypointID);
			if (waypoint)
			{
				if (waypoint->m_type == 1 && segment - along > distance)
					distance = (segment - along) - 0.001;
				if (waypoint->m_type == 3)
				{
					scale = segment /
						((Real)fabs(next->m_position.z - current->m_position.z) + 1.0f);
					if (scale > 1.0f)
						scale = 1.0f;
					else if (scale < 0.5f)
						scale *= 0.85f;
				}
			}
		}

		if (segment - along > distance * scale)
		{
			distance *= scale;
			point->m_position = position;
			direction.normalize();
			Coord2D delta;
			delta.x = direction.x * distance;
			delta.y = direction.y * distance;
			point->m_position.x += delta.x;
			point->m_position.y += delta.y;
			point->m_position.z +=
				(next->m_position.z - current->m_position.z) * (distance / segment);
			point->m_distance = segment - along;
			along += distance;
			*(Coord3D *)&point->m_nextX = next->m_position;
			point->m_waypointID = next->m_waypointID;
			point->m_layer = next->m_layer;
			goto finished;
		}

		distance = distance - (segment - along) / scale;
		current = next;
		position = current->m_position;
		along = 0.0f;
	}

	if (m_pathTail)
	{
		point->m_position = m_pathTail->m_position;
		*(Coord3D *)&point->m_nextX = m_pathTail->m_position;
		point->m_waypointID = m_pathTail->m_waypointID;
		point->m_layer = m_pathTail->m_layer;
		current = m_pathTail;
		along = 0.0f;
		point->m_distance = 0.0f;
		Coord3D offset;
		setCoord(offset, &point->m_position);
		subCoord(offset, &m_cachedPosition);
		point->m_distance = coordLength(offset);
	}

finished:
	if (useCache)
	{
		m_cachedNode = current;
		m_cachedDistance = along;
		m_cachedPosition = point->m_position;
		TheAI->m_pathfinder->set(*(const BlockRva003D5C60BlockAssign *)&point->m_position);
	}

	if (current)
	{
		const PathNode *next = current->m_nextOptimized;
		Real remaining = 0.0f;
		while (next)
		{
			point->m_distance = remaining + point->m_distance;
			next = next->getNextOptimized(&direction, &remaining);
		}
	}
}

// As in LocomotorRva001B8400Pivot.cpp, keep both turn tests visible to VC7.1.
// Local radius values in both branches preserve the x87 matrix multiply order.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

inline __declspec(noinline) void Rva001B8400Locomotor::rva001B8400( Object *obj, const Coord3D *goal, Real maxTurnRate, Real *relAngle )
{
	Real angle = obj->getOrientation();
	Real offset = getTemplate()->m_turnPivotOffset;
	Real turnRate = getTemplate()->m_turnRateThreshold;
	if( m_flag95 )
		turnRate *= 0.0625f;
	AIUpdateInterface *ai = obj->getAI();
	Bool slow = ai && ai->isTurnSlow();
	// No code: comparing the flag with an int 1 makes the compiler keep the
	// constant 1 in ebp for the whole function, as retail does.
	{
		Int one = 1;
		if( slow == one )
			_ReadWriteBarrier();
		else
			_ReadWriteBarrier();
	}
	m_turnDirection = 0;
	// No code either: this keeps the store above ahead of the template test.
	if( slow )
		_ReadWriteBarrier();
	else
		_ReadWriteBarrier();
	if( getTemplate()->m_appearance == 5 )
	{
		Real radius = obj->m_boundingCircleRadius;
		Real turnPointOffset = offset * radius;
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
			if( amount > getTemplate()->m_turnRateThreshold )
				m_turnDirection = 1;
			if( amount > maxTurnRate )
				amount = maxTurnRate;
		}
		else
		{
			if( amount < -getTemplate()->m_turnRateThreshold )
				m_turnDirection = -1;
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
		Real radius = obj->m_boundingCircleRadius;
		Real turnPointOffset = offset * radius;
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
				m_turnDirection = 1;
			if( amount > maxTurnRate )
				amount = maxTurnRate;
		}
		else
		{
			if( amount < -turnRate )
				m_turnDirection = -1;
			if( amount < -maxTurnRate )
				amount = -maxTurnRate;
		}
		if( slow )
			amount *= 0.5f;
		Real c = (Real)cos( amount );
		Real s = (Real)sin( amount );
		{
			Matrix3D &m = m_transform;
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
	Real speed = m_currentSpeed;
	Real half = effectiveMaxSpeed( obj ) * 0.5f;
	Bool animate = true;
	if( speed > half && !getTemplate()->m_highSpeedTurnConditions )
		animate = false;
	if( slow )
		animate = false;
	if( !m_flag95 )
	{
		obj->clearModelConditionState( MODELCONDITION_TURN_LEFT );
		obj->clearModelConditionState( MODELCONDITION_TURN_RIGHT );
		obj->clearModelConditionState( MODELCONDITION_TURN_LEFT_HIGH_SPEED );
		obj->clearModelConditionState( MODELCONDITION_TURN_RIGHT_HIGH_SPEED );
	}
	if( animate )
	{
		Int turn = m_turnDirection;
		if( turn == -1 )
		{
			if( speed > half )
				obj->bfmeClearYG( (const BitFlags< 320 > &)BfmeI1166( 0, MODELCONDITION_TURN_RIGHT_HIGH_SPEED,
					MODELCONDITION_TURN_RIGHT ) );
			else
				obj->setModelConditionState( MODELCONDITION_TURN_RIGHT );
		}
		else if( turn == 1 )
		{
			if( speed > half )
				obj->bfmeClearYG( (const BitFlags< 320 > &)BfmeI1166( 0, MODELCONDITION_TURN_LEFT_HIGH_SPEED,
					MODELCONDITION_TURN_LEFT ) );
			else
				obj->setModelConditionState( MODELCONDITION_TURN_LEFT );
		}
	}
}

inline __declspec(noinline) void BfmeSub1CC_EC3::copyMatrixAndGo( Mat12 *object, int goalPosition, int relAngle )
{
	Object *obj = (Object *)object;
	m_transform = obj->m_transform;
	Real maxTurnRate = ( (Locomotor *)this )->getMaxTurnRate( obj );
	( (Rva001B8400Locomotor *)this )->rva001B8400( obj, (const Coord3D *)goalPosition, maxTurnRate, (Real *)relAngle );
}

// ---- 0x001B8D30 ----

static __forceinline Real slowDownDistance( Real speed, Real minSpeed, Real braking )
{
	Real delta = speed - minSpeed;
	if( delta <= 0.0f )
		return 0.0f;
	Real frames = delta / braking;
	frames += 1.0f;
	Real dist = ( delta * 0.5f + minSpeed ) * frames;
	const Real fudge = 1.05f;
	return dist * fudge;
}

void BfmeA1282::bfmeFinish1282( BfmeQ1282 *object, const Coord3D *goal, Real distance, Real desiredSpeed )
{
	Object *obj = (Object *)object;
	Real maxSpeed = effectiveMaxSpeed( obj );
	if( desiredSpeed > maxSpeed )
		desiredSpeed = maxSpeed;
	Real goalSpeed = desiredSpeed;
	Real actualSpeed = m_currentSpeed;
	Real braking = queryDivMin4C( obj );
	Real minSpeed = getTemplate()->m_minSpeed;
	Real slowDownDist = slowDownDistance( actualSpeed, minSpeed, braking );
	if( distance > slowDownDist * 3.0f )
		m_flags &= ~1u;
	if( desiredSpeed < m_currentSpeed - braking )
	{
		goalSpeed = m_currentSpeed - braking;
		if( goalSpeed < braking )
			goalSpeed = braking;
	}
	if( distance < slowDownDist && !getFlag( 4 ) )
	{
		m_flags |= 1;
		goalSpeed = m_currentSpeed - queryDivMin4C( obj );
		if( goalSpeed < braking )
			goalSpeed = braking;
	}
	Rva001B7200PathPoint result;
	result.m_waypointID = INVALID_WAYPOINT_ID;
	const Coord3D *objPos = obj->getPosition();
	Coord3D goalCopy( *goal );
	if( goalSpeed > m_currentSpeed && !getFlag( 0 ) )
		m_currentSpeed += queryDivMin40( obj );
	if( m_currentSpeed > goalSpeed )
	{
		m_currentSpeed -= braking;
		if( m_currentSpeed < goalSpeed )
			m_currentSpeed = goalSpeed;
	}
	Real speed = m_currentSpeed;
	Coord3D pos;
	Path *path = obj->getPath();
	if( path )
	{
		++path->m_useCount;
		path->computePointOnPath( obj, (Rva001B7200Locomotor *)this, &result, true );
		pos = result.m_position;
		path->computePointOnPath( obj, (Rva001B7200Locomotor *)this, &result, false );
		if( path->m_useCount )
			--path->m_useCount;
		Coord3D nextPos( result.m_position );
		obj->setNextPosition( &nextPos );
	}
	else
	{
		goalCopy.sub( objPos );
		pos = *objPos;
		goalCopy.z = 0.0f;
		Real len = (Real)sqrt( goalCopy.y * goalCopy.y + goalCopy.x * goalCopy.x );
		if( speed < 2.0f )
			speed = 2.0f;
		if( speed > len )
			speed = len;
		if( len > 0.001f )
		{
			goalCopy.normalize();
			goalCopy.scale( speed );
			pos.x = goalCopy.x + pos.x;
			pos.y = goalCopy.y + pos.y;
			pos.z = goalCopy.z + pos.z;
		}
	}
	pos.z = objPos->z;
	Coord3D dest( *obj->getNextPosition() );
	dest.z = objPos->z;
	obj->setNextPosition( &dest );
	m_transform.Set_Translation( Vector3( pos.x, pos.y, pos.z ) );
	Real acceleration = m_currentSpeed - actualSpeed;
	Real threshold = getTemplate()->m_fullSpeedFraction * maxSpeed;
	if( acceleration > queryDivMin40( obj ) * 0.4f && actualSpeed < threshold )
	{
		obj->clearModelConditionState( MODELCONDITION_128 );
		if( distance < getTemplate()->m_slowDownRange )
		{
			obj->clearModelConditionState( MODELCONDITION_127 );
			obj->setModelConditionState( MODELCONDITION_123 );
		}
		else
		{
			obj->clearModelConditionState( MODELCONDITION_123 );
			obj->setModelConditionState( MODELCONDITION_127 );
		}
	}
	else if( getFlag( 0 ) && m_currentSpeed < threshold )
	{
		obj->clearModelConditionState( MODELCONDITION_127 );
		if( m_flag94 )
		{
			obj->clearModelConditionState( MODELCONDITION_123 );
			obj->setModelConditionState( MODELCONDITION_128 );
		}
		else
		{
			obj->clearModelConditionState( MODELCONDITION_128 );
			obj->setModelConditionState( MODELCONDITION_123 );
		}
	}
	else
	{
		obj->clearModelConditionState( MODELCONDITION_127 );
		obj->clearModelConditionState( MODELCONDITION_128 );
		if( actualSpeed > threshold )
		{
			if( distance > getTemplate()->m_slowDownRange )
				obj->clearModelConditionState( MODELCONDITION_123 );
			if( !obj->m_modelConditionFlags.test( MODELCONDITION_123 ) )
				m_flag94 = true;
		}
	}
}

// ---- 0x001BB530 ----

void Rva001BB530Mover::rva001BB530( Object *obj, const Coord3D *goalPos, Real onPathDistToGoal, Real desiredSpeed )
{
	ContainModuleInterface *contain = obj->getContain();
	HordeContainInterface *horde = contain ? contain->getHordeContainInterface() : 0;
	Bool onPortal = false;
	Path *aPath = obj->getPath();
	if( aPath )
	{
		Rva001B7200PathPoint result;
		aPath->computePointOnPath( obj, (Rva001B7200Locomotor *)this, &result, false );
		if( m_flag96 )
		{
			if( horde && !horde->haveMembersReachedEndOfPath() )
			{
				( (BfmeHelpD820 *)this )->bfmeGoD820( obj, goalPos, 0 );
				return;
			}
			m_flag96 = false;
		}
		if( result.getWaypointID() != INVALID_WAYPOINT_ID )
		{
			Waypoint *way = TheTerrainLogic->getWaypointByID( result.getWaypointID() );
			if( way )
			{
				onPortal = true;
				Int type = way->getType();
				if( type == 3 )
				{
					if( ( (Rva001B7200Locomotor *)this )->rva001B7200( obj, (Rva001B7200IdRecord *)way ) )
						return;
				}
				else if( type == 4 )
				{
				}
				else if( type == 2 )
				{
					if( horde )
					{
						if( !horde->haveMembersReachedEndOfPath() )
							return;
						Path *path = (Path *)Rva001B4750Get( obj );
						if( !path )
							return;
						PortalVector portals;
						( (Rva00401B10Owner *)path )->update( way->getID(), &portals );
						Int lastID = INVALID_WAYPOINT_ID;
						for( PortalVector::iterator it = portals.begin(); it != portals.end(); ++it )
						{
							Waypoint *portal = TheTerrainLogic->getWaypointByID( it->m_id );
							if( portal )
							{
								horde->slot107( portal->getLocation(), portal->getID() );
								lastID = portal->getID();
							}
						}
						Path *p2 = (Path *)Rva001B4750Get( obj );
						if( !p2 )
							return;
						p2->computePointOnPath( obj, (Rva001B7200Locomotor *)this, &result, false );
						copyMatrixAndGo( (Mat12 *)obj, (int)&result.m_position, 0 );
						Coord3D goal = result.m_position;
						path = (Path *)Rva001B4750Get( obj );
						if( !path )
							return;
						for( Int i = 0; i < 3; ++i )
						{
							queryClamp( effectiveMaxSpeed( obj ), obj );
							path->computePointOnPath( obj, (Rva001B7200Locomotor *)this, &result, true );
						}
						( (Rva001B49E0Owner *)this )->setPosition( &result.m_position );
						m_flag96 = true;
						horde->slot107( &goal, lastID );
						return;
					}
				}
			}
		}
		else if( horde )
			horde->slot096( 0 );
	}
	else if( horde )
		horde->slot096( 0 );

	Real maxSpeed = effectiveMaxSpeed( obj );
	Real maxTurnRate = ( (Locomotor *)this )->getMaxTurnRate( obj );
	if( desiredSpeed > maxSpeed )
		desiredSpeed = maxSpeed;
	Real angle = obj->getOrientation();
	const Coord3D *pos = obj->getPosition();
	Real desiredAngle = (Real)atan2( goalPos->y - pos->y, goalPos->x - pos->x );
	Real relAngle = normalizeAngle( desiredAngle - angle );
	Coord3D goal = *goalPos;
	Bool reverse = false;
	if( getTemplate()->m_canMoveBackward && ( obj->m_modelConditionFlags.m_bits[ 2 ] & 1 ) )
		reverse = true;
	if( m_currentSpeed == 0.0f )
	{
		setFlag( 7, reverse );
		m_flag94 = false;
	}
	if( getFlag( 7 ) )
	{
		if( !reverse )
			setFlag( 7, false );
		else
		{
			desiredAngle = normalizeAngle( desiredAngle - 3.14159265359f );
			relAngle = normalizeAngle( desiredAngle - angle );
			goal = *obj->getPosition();
			goal.scale( 2.0f );
			goal.sub( goalPos );
		}
	}
	Real limit = getTemplate()->m_maxTurnWithoutReform;
	if( Cos( relAngle ) < Cos( limit ) && !onPortal && horde )
	{
		horde->slot015();
		( (Rva001B4A50 *)this )->method( desiredAngle );
		obj->setTransformMatrix( &m_transform );
		horde->slot016();
	}
	if( onPortal )
		goal.z = obj->getPosition()->z;
	( (Rva001B8400Locomotor *)this )->rva001B8400( obj, &goal, maxTurnRate, &relAngle );
	Real speed = m_currentSpeed;
	if( !( effectiveMaxSpeed( obj ) * 0.25f < speed ) && obj->getTemplate()->isKindOf9() && horde && !horde->slot102( desiredAngle ) )
		desiredSpeed *= 0.1f;
	( (BfmeA1282 *)this )->bfmeFinish1282( (BfmeQ1282 *)obj, &goal, onPathDistToGoal, desiredSpeed );
}
