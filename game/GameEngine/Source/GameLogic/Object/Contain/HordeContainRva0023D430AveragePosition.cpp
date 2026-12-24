// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// ?rva0023D430@HordeContain@@UAEXPAUCoord3D@@0@Z
// Writes the average position of the horde to `out`: every contained member and
// every member that is only known by ID adds the position of its Drawable. If
// any member has status bit 6 set, z follows the terrain under that point.
// Based on HordeContain::rva0046D4BD in BFME 2's HordeContainAveragePosition.cpp.

#include "../../../../Include/Common/ScalarTypes.h"

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <list>
#include <set>
#include <hash_map>

// class-gate: allow Coord3D inline zero and add order decide the x87 operand order
struct Coord3D
{
	Real x, y, z;
	void zero() { x = y = z = 0.0f; }
	void set( Real a, Real b, Real c ) { x = a; y = b; z = c; }
	void scale( Real s ) { x *= s; y *= s; z *= s; }
};

struct Vector4 { Real X, Y, Z, W; };
class Matrix3D { public: Vector4 Row[3]; };
class Drawable { public: const Matrix3D *getTransformMatrix() const; };

class Object
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
	virtual Drawable *getDrawable();
	UnsignedInt testStatusBit6() const { return m_status & 0x40; }
private:
	char m_head[0x90 - 4];
	UnsignedInt m_status;
};

typedef _STL::hash_map<UnsignedInt, Object *> BfmeObjectPtrHash;
class GameLogic
{
public:
	Object *findObjectByID( UnsignedInt id )
	{
		if( id == 0 )
			return 0;
		BfmeObjectPtrHash::iterator it = m_objectHash.find( id );
		if( it == m_objectHash.end() )
			return 0;
		return (*it).second;
	}
private:
	char m_head[0xb0];
	BfmeObjectPtrHash m_objectHash;
};
extern GameLogic *TheGameLogic;

enum PathfindLayerEnum;
class TerrainLogic
{
public:
	virtual void t0(); virtual void t1(); virtual void t2(); virtual void t3();
	virtual void t4(); virtual void t5(); virtual void t6();
	virtual Real getLayerHeight( Real x, Real y, PathfindLayerEnum layer, Coord3D *normal, Bool clip );
	PathfindLayerEnum getLayerForDestination( Object *obj, const Coord3D *pos );
};
extern TerrainLogic *TheTerrainLogic;

typedef _STL::list<Object *> BfmeMemberList;

template <int N> class Rva0023D430Slots : public Rva0023D430Slots<N - 1>
{
public:
	virtual int unused( char (*)[N] ) = 0;
};
template <> class Rva0023D430Slots<0> {};

class HordeContainModuleBase { public: virtual ~HordeContainModuleBase(); private: char m_head[0x20 - 4]; };
// The +0x20 contain interface; slot 65 returns the contained-items list.
class ContainModuleInterface : public Rva0023D430Slots<65>
{
public:
	virtual const BfmeMemberList *getContainedItemsList() const = 0;
};
class HordeContainBase : public HordeContainModuleBase, public ContainModuleInterface { private: char m_pad24[0xe4 - 0x24]; };
class HordeContainIface0E4 { public: virtual void rva0023D430( Coord3D *out, Coord3D *normal ) = 0; };

class HordeContain : public HordeContainBase, public HordeContainIface0E4
{
public:
	virtual void rva0023D430( Coord3D *out, Coord3D *normal );
private:
	char m_padE8[0x114 - 0xe8];
	_STL::set<UnsignedInt> m_memberIDs;
};

void HordeContain::rva0023D430( Coord3D *out, Coord3D *normal )
{
	Int count = 0;
	const BfmeMemberList *list = getContainedItemsList();
	BfmeMemberList::const_iterator it = list->begin();
	Coord3D sum;
	sum.zero();
	Bool onTerrain = false;
	Coord3D pos;
	while( it != list->end() )
	{
		Object *obj = *it;
		if( obj == 0 )
			continue;
		Drawable *draw = obj->getDrawable();
		if( draw )
		{
			const Matrix3D *mtx = draw->getTransformMatrix();
			Real x = mtx->Row[0].W, y = mtx->Row[1].W, z = mtx->Row[2].W;
			pos.set( x, y, z );
			sum.x = pos.x + sum.x;
			sum.y = pos.y + sum.y;
			sum.z = pos.z + sum.z;
			++count;
		}
		onTerrain = onTerrain || obj->testStatusBit6();
		++it;
	}
	for( _STL::set<UnsignedInt>::iterator k = m_memberIDs.begin(); k != m_memberIDs.end(); ++k )
	{
		Object *obj = TheGameLogic->findObjectByID( *k );
		if( obj )
		{
			Drawable *draw = obj->getDrawable();
			if( draw )
			{
				const Matrix3D *mtx = draw->getTransformMatrix();
				Real x = mtx->Row[0].W, y = mtx->Row[1].W, z = mtx->Row[2].W;
				pos.set( x, y, z );
				sum.x = pos.x + sum.x;
				sum.y = pos.y + sum.y;
				sum.z = pos.z + sum.z;
				++count;
			}
			onTerrain = onTerrain || obj->testStatusBit6();
		}
	}
	sum.scale( 1.0f / (Real)(UnsignedInt)count );
	if( onTerrain )
	{
		PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination( 0, &sum );
		sum.z = TheTerrainLogic->getLayerHeight( sum.x, sum.y, layer, normal, true );
	}
	else if( normal )
	{
		PathfindLayerEnum layer = TheTerrainLogic->getLayerForDestination( 0, &sum );
		TheTerrainLogic->getLayerHeight( sum.x, sum.y, layer, normal, true );
	}
	out->x = sum.x;
	out->y = sum.y;
	out->z = sum.z;
}
