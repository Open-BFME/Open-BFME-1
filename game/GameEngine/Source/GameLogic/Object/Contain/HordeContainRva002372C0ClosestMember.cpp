// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB
// stlport
// ?rva002372C0@HordeContain@@UAEXPAVObject@@@Z
// Finds the centre of the horde's members, then moves the given object to the
// member position closest to it and gives it that member's layer. Contained
// members only count where the pathfinder accepts the spot for the object.
// Based on HordeContain::rva0046BEAC in BFME 2's HordeContainIface11CSlots.cpp.

#include "../../../../Include/Common/ScalarTypes.h"

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <list>
#include <set>
#include <hash_map>

// class-gate: allow Coord3D inline vector helpers decide the x87 operand order
struct Coord3D
{
	Real x, y, z;
	Coord3D() {}
	void zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
	void set( const Coord3D *a ) { x = a->x; y = a->y; z = a->z; }
	void add( const Coord3D *a ) { x += a->x; y += a->y; z += a->z; }
	void sub( const Coord3D *a ) { x -= a->x; y -= a->y; z -= a->z; }
	void scale( Real s ) { x *= s; y *= s; z *= s; }
};

enum PathfindLayerEnum { PATHFIND_LAYER_GROUND = 1 };

class LocomotorSet { public: char m_head[0x10]; UnsignedInt m_validLocomotorSurfaces; };
class AIUpdateInterface
{
public:
	const LocomotorSet &getLocomotorSet() const { return m_locomotorSet; }
private:
	char m_head[0x1a8];
	LocomotorSet m_locomotorSet;
};

class Object
{
public:
	Int getLayer() const;
	void setLayer( PathfindLayerEnum layer );
	void setPosition( const Coord3D *pos );
	const Coord3D *getPosition() const { return &m_cachedPos; }
	AIUpdateInterface *getAI() const { return m_ai; }
private:
	char m_head[0x38];
	Coord3D m_cachedPos;
	char m_pad44[0x204 - 0x44];
	AIUpdateInterface *m_ai;
};
class Gen_001C5BE0 { public: unsigned char bfmeIsClear() const; };

class Pathfinder { public: Bool validMovementPosition( const Coord3D *pos, PathfindLayerEnum layer, UnsignedInt surfaces, Object *obj ); };
class AI
{
public:
	Pathfinder *pathfinder() const { return m_pathfinder; }
private:
	char m_head[0xc];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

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

typedef _STL::list<Object *> BfmeMemberList;

template <int N> class Rva002372C0PrimarySlots : public Rva002372C0PrimarySlots<N - 1>
{
public:
	virtual int unused( char (*)[N] ) = 0;
};
template <> class Rva002372C0PrimarySlots<0> {};

class HordeContainModuleBase { public: virtual ~HordeContainModuleBase(); private: char m_head[0x20 - 4]; };
// The +0x20 contain interface; slot 65 returns the contained-items list.
class ContainModuleInterface : public Rva002372C0PrimarySlots<65>
{
public:
	virtual const BfmeMemberList *getContainedItemsList() const = 0;
};
class HordeContainBase : public HordeContainModuleBase, public ContainModuleInterface { private: char m_pad24[0xe4 - 0x24]; };
class HordeContainIface0E4 { public: virtual void rva002372C0( Object *obj ) = 0; };

class HordeContain : public HordeContainBase, public HordeContainIface0E4
{
public:
	virtual void rva002372C0( Object *obj );
private:
	char head[0x114 - 0xe8];
	_STL::set<UnsignedInt> m_memberIDs;
};

void HordeContain::rva002372C0( Object *obj )
{
	Coord3D center;
	center.zero();
	Int count = 0;
	Int layer = PATHFIND_LAYER_GROUND;
	for( _STL::set<UnsignedInt>::iterator k = m_memberIDs.begin(); k != m_memberIDs.end(); ++k )
	{
		Object *member = TheGameLogic->findObjectByID( *k );
		if( member && ((Gen_001C5BE0 *)member)->bfmeIsClear() )
		{
			center.add( member->getPosition() );
			++count;
		}
	}
	const BfmeMemberList *list = getContainedItemsList();
	for( BfmeMemberList::const_iterator it = list->begin(); it != list->end(); ++it )
	{
		Object *member = *it;
		if( member )
		{
			center.add( member->getPosition() );
			++count;
		}
	}
	if( count > 0 )
	{
		Real bestDist = -1.0f;
		center.scale( 1.0f / count );
		Coord3D bestPos;
		bestPos.set( obj->getPosition() );
		for( _STL::set<UnsignedInt>::iterator k = m_memberIDs.begin(); k != m_memberIDs.end(); ++k )
		{
			Object *member = TheGameLogic->findObjectByID( *k );
			if( member && ((Gen_001C5BE0 *)member)->bfmeIsClear() )
			{
				Coord3D pos;
				pos.set( member->getPosition() );
				Coord3D delta;
				delta.set( &pos );
				delta.sub( &center );
				if( bestDist < 0.0f || (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z) < bestDist )
				{
					bestPos = pos;
					bestDist = (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z);
					layer = member->getLayer();
				}
			}
		}
		for( BfmeMemberList::const_iterator it = list->begin(); it != list->end(); ++it )
		{
			Object *member = *it;
			Coord3D pos;
			pos.set( member->getPosition() );
			UnsignedInt surfaces = obj->getAI()->getLocomotorSet().m_validLocomotorSurfaces;
			if( TheAI->pathfinder()->validMovementPosition( &pos, (PathfindLayerEnum)obj->getLayer(), surfaces, obj ) )
			{
				Coord3D delta;
				delta.set( &pos );
				delta.sub( &center );
				if( bestDist < 0.0f || (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z) < bestDist )
				{
					bestPos = pos;
					bestDist = (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z);
					layer = member->getLayer();
				}
			}
		}
		obj->setPosition( &bestPos );
		obj->setLayer( (PathfindLayerEnum)layer );
	}
}
