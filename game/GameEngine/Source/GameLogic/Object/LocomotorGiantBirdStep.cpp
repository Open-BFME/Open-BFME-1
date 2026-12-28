// ?locoQuery@Rva002C12E0Locomotor@@QAEEPAXM00@Z
// cl: /DNDEBUG /DWIN32 /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// One step of the giant bird's flight along its curved path, retail 0x001BBC50
// (1791 bytes). It follows Open BFME 2's Locomotor step at 0x001E9A00: advance
// the path distance by the current speed, look ahead and behind for the pitch
// and the heading, turn, adjust the speed, stay above the terrain and drive the
// model condition bits. It returns true once the path has ended.
//
// Two spellings decide the registers and stack slots: the "next" point is
// declared outside the branch, and both arms of the distance test end with
// their own check of bigTurn.

#define _OPERATOR_NEW_DEFINED_
#include <bitset>
#include <math.h>
#include "matrix3d.h"
#pragma intrinsic(fabs, sqrt)

#include "../../../Include/Common/ScalarTypes.h"

// class-gate: allow Coord3D retail inlines member-wise copies, which the
// canonical plain struct does not give.
struct Coord3D
{
	Coord3D() {}
	Coord3D( const Coord3D &a ) { x = a.x; y = a.y; z = a.z; }
	Coord3D &operator=( const Coord3D &a ) { x = a.x; y = a.y; z = a.z; return *this; }

	Real x;
	Real y;
	Real z;
};

template < class T > inline const T &maxOf( const T &a, const T &b ) { return a > b ? a : b; }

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
	char field008[ 0x14 - 8 ];
	Real m_lookAheadMult;
	Bool m_nonDirtyTransform;
};

class GiantBirdAIUpdate
{
public:
	Bool isFar() const { return ( m_flags3F0 >> 7 ) & 1; }
	Real getSpeed() const { return m_speed; }

	char field000[ 0x3f0 ];
	UnsignedInt m_flags3F0;
	char field3f4[ 0x470 - 0x3f4 ];
	Real m_speed;
	Real m_turnRate;
	char field478[ 0x47c - 0x478 ];
	Coord3D m_anchor;
};

class AIUpdateInterface
{
public:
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
	virtual void slot080(); virtual void slot081(); virtual void slot082(); virtual void slot083();
	virtual GiantBirdAIUpdate *getGiantBirdAIUpdate();
};

// The path that the aerial pathfinder samples.
class BfmeObjGK
{
public:
	virtual void slot000(); virtual void slot001();
	virtual void bfmeStartGK( Int a, Int b, Real c, Real d, Int e, Int f );

	char m_pad04[ 0x18 - 4 ];
	Real m_range;
	char m_pad1C[ 0x24 - 0x1c ];
	Bool m_isValid;
	char m_pad25[ 0x48 - 0x25 ];
	Coord3D m_result;
	Coord3D m_goal;
};

class BfmeVec3GK;
// Retail 0x00148800 is matched as bfmeTryGK in BfmeConv2065.cpp (ignores ECX).
extern bool __stdcall bfmeTryGK( BfmeObjGK *path, Real distance, BfmeVec3GK *result );
class AerialPathfinder
{
public:
	Bool rva00148800( BfmeObjGK *path, Real distance, Coord3D *result );
};
typedef Bool (AerialPathfinder::*AerialRangeFn)( BfmeObjGK *, Real, Coord3D * );
static __forceinline AerialRangeFn aerialRangeFn()
{
	union { bool (__stdcall *raw)( BfmeObjGK *, Real, BfmeVec3GK * ); AerialRangeFn member; } u;
	u.raw = bfmeTryGK;
	return u.member;
}

extern AerialPathfinder *TheAerialPathfinder;

class TerrainLogic
{
public:
	virtual void slot00();
	virtual void slot04();
	virtual void slot08();
	virtual void slot0c();
	virtual void slot10();
	virtual void slot14();
	virtual Real getGroundHeight( Real x, Real y, Coord3D *normal ) const;
};

extern TerrainLogic *TheTerrainLogic;

class GeometryInfo
{
public:
	GeometryInfo( const GeometryInfo &other );
	virtual ~GeometryInfo();

	char m_pad04[ 0x14 - 4 ];
	Real m_boundingSphereRadius;
	char m_pad18[ 0x5c - 0x18 ];
};

class Thing
{
public:
	void setTransformMatrix( const Matrix3D *m );
	void rva00132200( const Matrix3D *m );
	Real bfmeRelativeAngleTo( const Coord3D *position ) const;
	const Coord3D *getPosition() const { return &m_cachedPos; }
	Real getOrientation() const { return m_cachedAngle; }
	const Matrix3D *getTransformMatrix() const { return &m_transform; }

	void *m_vtable;
	void *m_template;
	Matrix3D m_transform;
	Coord3D m_cachedPos;
	Real m_cachedAngle;
};

enum ModelConditionFlagType
{
	MODELCONDITION_60 = 60,
	MODELCONDITION_71 = 71,
	MODELCONDITION_102 = 102
};

template < int N >
class BitFlags
{
public:
	bool test( Int i ) const { return m_bits.test( i ); }
	void clear( Int i ) { m_bits.reset( i ); }
	void set( Int i ) { m_bits.set( i ); }

	_STL::bitset< N > m_bits;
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
	__forceinline void clearAndSetModelConditionState( Int clearCondition, Int setCondition )
	{
		if( m_modelConditionFlags.test( clearCondition ) || !m_modelConditionFlags.test( setCondition ) )
		{
			m_modelConditionFlags.clear( clearCondition );
			m_modelConditionFlags.set( setCondition );
			notifyModelConditionChanged();
		}
	}
	// Renamed locally to avoid COMDAT conflict with Object::getGeometryInfo.
	const GeometryInfo &getGeometryInfo_LocalView() const { return m_geometryInfo; }
	AIUpdateInterface *getAI() const { return m_ai; }

	char m_pad048[ 0xac - 0x48 ];
	GeometryInfo m_geometryInfo;
	char m_pad108[ 0x110 - 0x108 ];
	BitFlags< 320 > m_modelConditionFlags;
	char m_pad138[ 0x204 - 0x138 ];
	AIUpdateInterface *m_ai;
};

Real normalizeAngle( Real angle );

struct Rva001B46B0Vec3
{
	Real x, y, z;
};
Real Rva001B46B0( const Rva001B46B0Vec3 *a, const Rva001B46B0Vec3 *b );

class BfmeVec3EJ
{
public:
	Real x, y, z;
};

class Gen_000E5A50
{
public:
	float bfmeDistanceSquared( const BfmeVec3EJ *point ) const;

	char m_pad00[ 0x38 ];
	Real x, y, z;
};

class BfmeVec3DG
{
public:
	BfmeVec3DG() {}
	Real length() const { return (Real)sqrt( y * y + z * z + x * x ); }

	Real x, y, z;
};

class Gen_00148990
{
public:
	BfmeVec3DG bfmeDelta( const BfmeVec3DG *point ) const;

	char m_pad00[ 0x38 ];
	Real x, y, z;
};

struct Rva001B3F60Payload
{
	UnsignedInt m_first;
	UnsignedInt m_second;
	UnsignedInt m_third;
};

struct Rva001B3F60Target
{
	void copy( Rva001B3F60Payload *source );

	char m_pad000[ 0x178 ];
	Rva001B3F60Payload m_payload;
	char m_pad184[ 2 ];
	Bool m_enabled;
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

class Rva001B4A50
{
public:
	void method( float angle );
};

struct Rva001B59ScaleContext;
class Rva001B59FloatView
{
public:
	float getScaledFirst( const Rva001B59ScaleContext *context ) const;
};

class BfmeSub1CC_EC3
{
public:
	float effectiveMaxSpeed( void *object );
	float queryDivMin40( void *object );
	float queryDivMin4C( void *object );
};

class Locomotor
{
public:
	Real getMaxTurnRate( Object *object ) const;
};

class Rva002C12E0Locomotor
{
public:
	unsigned char locoQuery( void *object, float goalSpeed, void *distance, void *path );

	Real getMaxTurnRate( Object *obj ) const { return ( (const Locomotor *)this )->getMaxTurnRate( obj ); }
	Real getMaxSpeed( Object *obj ) { return ( (BfmeSub1CC_EC3 *)this )->effectiveMaxSpeed( obj ); }
	Real getMinSpeed( Object *obj ) { return ( (Rva001B59FloatView *)this )->getScaledFirst( (Rva001B59ScaleContext *)obj ); }
	Real getAcceleration( Object *obj ) { return ( (BfmeSub1CC_EC3 *)this )->queryDivMin40( obj ); }
	Real getBraking( Object *obj ) { return ( (BfmeSub1CC_EC3 *)this )->queryDivMin4C( obj ); }
	const LocomotorTemplate *getTemplate() const
	{
		const LocomotorTemplate *tmpl = m_template;
		if( tmpl && tmpl->m_nextOverride )
			tmpl = (const LocomotorTemplate *)tmpl->m_nextOverride->getFinalOverride();
		return tmpl;
	}

	void *m_next;
	const LocomotorTemplate *m_template;
	char field008[ 0x64 - 8 ];
	Matrix3D m_transform;
};

unsigned char Rva002C12E0Locomotor::locoQuery( void *object, float goalSpeed, void *distance, void *curve )
{
	Object *obj = (Object *)object;
	if( !obj )
		return false;
	Real *pathDistance = (Real *)distance;
	BfmeObjGK *path = (BfmeObjGK *)curve;
	Real lookAhead = obj->getGeometryInfo_LocalView().m_boundingSphereRadius * 0.5f;
	if( getTemplate()->m_lookAheadMult > 1.0f )
		lookAhead *= getTemplate()->m_lookAheadMult;
	AIUpdateInterface *ai = obj->getAI();
	if( !ai )
		return false;
	GiantBirdAIUpdate *bird = ai->getGiantBirdAIUpdate();
	if( !bird )
		return false;
	m_transform = *obj->getTransformMatrix();
	Real speed = bird->getSpeed();
	*pathDistance += speed;
	Coord3D next;
	Coord3D pos;
	if( (TheAerialPathfinder->*aerialRangeFn())( path, *pathDistance, &pos ) )
	{
		( (Rva001B49E0Owner *)this )->setPosition( &pos );
		Bool isFar = bird->isFar();
		if( !isFar )
		{
			Coord3D anchor( bird->m_anchor );
			isFar = ( (Gen_000E5A50 *)obj )->bfmeDistanceSquared( (const BfmeVec3EJ *)&anchor ) > 70.0f * 70.0f;
		}
		if( isFar )
			obj->setModelConditionState( MODELCONDITION_60 );
		else
			obj->clearModelConditionState( MODELCONDITION_60 );

		Real angle = 0.0f;
		Real count = 0.0f;
		Real pitch = 0.0f;
		if( getTemplate()->m_nonDirtyTransform )
			obj->setTransformMatrix( &m_transform );
		Coord3D behind;
		if( (TheAerialPathfinder->*aerialRangeFn())( path, *pathDistance - lookAhead, &behind ) )
		{
			pitch = Rva001B46B0( (const Rva001B46B0Vec3 *)&behind, (const Rva001B46B0Vec3 *)&pos );
			angle = normalizeAngle( obj->bfmeRelativeAngleTo( &behind ) + 3.1415927f );
			count = 1.0f;
		}
		Coord3D ahead;
		if( (TheAerialPathfinder->*aerialRangeFn())( path, *pathDistance + lookAhead, &ahead ) )
		{
			pitch += Rva001B46B0( (const Rva001B46B0Vec3 *)&pos, (const Rva001B46B0Vec3 *)&ahead );
			angle += obj->bfmeRelativeAngleTo( &ahead );
			count += 1.0f;
		}
		if( count > 0.0f )
		{
			Real scale = 1.0f / count;
			angle *= scale;
			pitch *= scale;
		}
		Real turnRate = bird->m_turnRate;
		Real maxTurn = getMaxTurnRate( obj );
		Bool bigTurn = fabs( angle ) > maxTurn * 3.0f;
		Real turn = MIN( MAX( angle, -maxTurn ), maxTurn );
		bird->m_turnRate = turnRate * 0.8f + turn * 0.2f;
		Real newAngle = normalizeAngle( obj->getOrientation() + turn );
		( (Rva001B4A50 *)this )->method( newAngle );
		Real dist;
		{
			BfmeVec3DG toGoal = ( (Gen_00148990 *)obj )->bfmeDelta( (const BfmeVec3DG *)&path->m_goal );
			dist = toGoal.length();
		}
		if( dist < bird->getSpeed() * 4.0f )
		{
			if( pitch < 0.0f )
			{
				pitch *= -1.0f;
				goto done;
			}
			if( !bigTurn )
				goto done;
		}
		else if( !bigTurn )
			goto done;
		pitch += 1.5f;
done:
		if( speed < goalSpeed )
			speed += getAcceleration( obj );
		else if( speed > goalSpeed )
			speed -= getBraking( obj );
		speed *= 1.0f - pitch * 0.4f;
		if( getMaxSpeed( obj ) < speed )
			speed = getMaxSpeed( obj );
		else if( getMinSpeed( obj ) > speed )
			speed = getMinSpeed( obj );
		bird->m_speed = speed;

		Vector3 position = m_transform.Get_Translation();
		Real height = TheTerrainLogic->getGroundHeight( position.X, position.Y, 0 );
		{
			GeometryInfo geom( obj->getGeometryInfo_LocalView() );
			Real minZ = geom.m_boundingSphereRadius * 0.25f + height;
			position.Z = maxOf( position.Z, minZ );
			m_transform.Set_Translation( position );
			if( pitch > 0.3f )
				obj->clearAndSetModelConditionState( MODELCONDITION_71, MODELCONDITION_102 );
			else if( pitch < -0.6f )
				obj->clearAndSetModelConditionState( MODELCONDITION_102, MODELCONDITION_71 );
			else
			{
				obj->clearModelConditionState( MODELCONDITION_71 );
				obj->clearModelConditionState( MODELCONDITION_102 );
			}
			obj->rva00132200( &m_transform );
			next = *obj->getPosition();
			if( (TheAerialPathfinder->*aerialRangeFn())( path, *pathDistance + bird->getSpeed(), &next ) )
				( (Rva001B3F60Target *)obj )->copy( (Rva001B3F60Payload *)&next );
		}
		return false;
	}
	obj->clearModelConditionState( MODELCONDITION_60 );
	obj->clearModelConditionState( MODELCONDITION_102 );
	obj->clearModelConditionState( MODELCONDITION_71 );
	return true;
}
