// ?bfmeFinish1282@BfmeA1282@@QAEXPAVBfmeQ1282@@PBUCoord3D@@MM@Z
// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
//
// The speed and position step that every ground mover of the locomotor ends
// with, retail 0x001B8D30 (1676 bytes). It follows Open BFME 2's 0x001E6007.
//
// The compiler looks at the callees. The locals get retail's stack slots and
// registers only when it can see what Path::computePointOnPath and
// Coord3D::normalize do, so their bodies are in this file and claim no row.
// The computePointOnPath body is a reconstruction that is not byte-exact yet.

#include <math.h>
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

class BfmeQ1282;
class Object;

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

class Object : public Thing
{
public:
	void notifyModelConditionChanged();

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
	char m_pad187[ 0x204 - 0x187 ];
	AIUpdateInterface *m_ai;
};

// The locomotor's fields, with the methods that the ledger names on this class.
class BfmeSub1CC_EC3
{
public:
	float effectiveMaxSpeed( void *object );
	float queryDivMin40( void *object );
	float queryDivMin4C( void *object );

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

class Locomotor
{
public:
	Real getMaxTurnRate( Object *object ) const;
	Real getPreferredHeight() const;
};

// The callees below are matched in other files, except where noted.

float BfmeSub1CC_EC3::queryDivMin40( void *object )
{
	Real speed = effectiveMaxSpeed( object );
	Real frames = (Real)getTemplate()->m_acceleration;
	Real acceleration = speed / frames;
	if( acceleration > m_maxAcceleration )
		acceleration = m_maxAcceleration;
	return acceleration;
}

float BfmeSub1CC_EC3::queryDivMin4C( void *object )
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

// ?computePointOnPath@Path@@QAEXPAVObject@@PAVRva001B7200Locomotor@@PAURva001B7200PathPoint@@_N@Z present-unmatched
__declspec(noinline) void Path::computePointOnPath( Object *, Rva001B7200Locomotor *loco, Rva001B7200PathPoint *point, Bool advance )
{
	Real distance = 40.0f;
	if( loco )
	{
		distance = ( (Locomotor *)loco )->getPreferredHeight();
		if( distance <= 0.1f )
			distance = advance ? 0.1f : 1.0f;
	}
	point->m_layer = 1;
	Coord3D &out = point->m_position;
	out.x = out.y = out.z = 0.0f;
	point->m_distance = 0.0f;
	point->m_waypointID = INVALID_WAYPOINT_ID;
	point->m_nextX = point->m_nextY = point->m_nextZ = 0.0f;
	if( !m_path )
		return;
	if( !m_cachedNode )
	{
		m_cachedNode = m_path;
		m_cachedDistance = 0.0f;
		m_cachedPosition = m_path->m_position;
	}
	Coord3D *cached = &m_cachedPosition;
	Real along = m_cachedDistance;
	const PathNode *current = m_cachedNode;
	Coord3D position = *cached;
	Real segment = 0.00001f;
	Coord2D direction;
	while( current )
	{
		const PathNode *next = current->getNextOptimized( &direction, &segment );
		if( !next )
			break;
		Real scale = 1.0f;
		if( next->m_waypointID != INVALID_WAYPOINT_ID )
		{
			Waypoint *waypoint = TheTerrainLogic->getWaypointByID( next->m_waypointID );
			if( waypoint )
			{
				if( waypoint->getType() == 1 && segment - along > distance )
					distance = ( segment - along ) - 0.001;
				if( waypoint->getType() == 3 )
				{
					scale = segment / ( (Real)fabs( next->m_position.z - current->m_position.z ) + 1.0f );
					if( scale > 1.0f )
						scale = 1.0f;
					else if( scale < 0.5f )
						scale *= 0.85f;
				}
			}
		}
		if( segment - along > distance * scale )
		{
			distance *= scale;
			out = position;
			direction.normalize();
			out.x += direction.x * distance;
			out.y += direction.y * distance;
			out.z += ( next->m_position.z - current->m_position.z ) * ( distance / segment );
			point->m_distance = segment - along;
			*(Coord3D *)&point->m_nextX = next->m_position;
			along += distance;
			point->m_waypointID = next->m_waypointID;
			point->m_layer = next->m_layer;
			goto finished;
		}
		Real consumed = ( segment - along ) / scale;
		current = next;
		position = next->m_position;
		along = 0.0f;
		distance -= consumed;
	}
	if( m_pathTail )
	{
		out = m_pathTail->m_position;
		*(Coord3D *)&point->m_nextX = m_pathTail->m_position;
		point->m_waypointID = m_pathTail->m_waypointID;
		point->m_layer = m_pathTail->m_layer;
		current = m_pathTail;
		point->m_distance = 0.0f;
		along = 0.0f;
		position = out;
		position.x -= cached->x;
		position.y -= cached->y;
		position.z -= cached->z;
		point->m_distance = position.length();
	}
finished:
	if( advance )
	{
		m_cachedNode = current;
		m_cachedDistance = along;
		*cached = out;
		TheAI->m_pathfinder->set( *(const BlockRva003D5C60BlockAssign *)&out );
	}
	if( current )
	{
		const PathNode *next = current->m_nextOptimized;
		Real remaining = 0.0f;
		while( next )
		{
			point->m_distance = remaining + point->m_distance;
			next = next->getNextOptimized( &direction, &remaining );
		}
	}
}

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
