// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// stlport
//
// Retail 0x002BA390, 1159 bytes: slot 7 of the FoundationAIUpdate interface
// subobject at +0x20 (vtable 0x010C7254, entry 0x010C7270). It is BFME's
// counterpart of Zero Hour's DozerAIUpdate::construct: same parameter order,
// same spawn, producer, body, model-condition and cost steps, with the castle
// plot handling added. The slot's own name is not proven, so it keeps the
// address. The fifth argument is never read.

#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#define _OPERATOR_NEW_DEFINED_
#include <math.h>
#include "../../../../../../Libraries/Source/math/MathCoord3D.h"
#include "matrix3d.h"

inline Coord3D::~Coord3D() {}
inline Coord3D::Coord3D() {}
inline Coord3D::Coord3D( const Coord3D &that ) { struct Raw { unsigned x, y, z; }; *(Raw *)this = *(const Raw *)&that; }

typedef bool Bool;
typedef float Real;

enum NameKeyType { NAMEKEY_INVALID = 0 };
enum KindOfType { KINDOF_INVALID = -1 };

template <int N>
class BitFlags
{
public:
	BitFlags() {}
	_STL::bitset<N> bits;
};

// The two out-of-line BitFlags<320> constructors, under their ledger names.
class Rva00170C70BitSet
{
public:
	Rva00170C70BitSet( void *unused, unsigned int index );
	unsigned int m_words[10];
};
class BfmeI1166
{
public:
	BfmeI1166( int unused, unsigned int first, unsigned int second );
	unsigned int m_words[10];
};

class Module;
class Object;
class Player;
class Team;
class Dict;
class Drawable
{
	friend class FoundationAIUpdate;
private:
	void applyPendingModelConditionFlags( Bool apply );
};
class Gen_00410d20 { public: void m(); };

class NameKeyGenerator { public: NameKeyType nameToKey( const char *name ); };
extern NameKeyGenerator *TheNameKeyGenerator;

class GameLogic { public: Object *findObjectByID( int id ); };
extern GameLogic *TheGameLogic;
class BfmeGlobFEA { public: void bfmeCallFEA( void *object, int value ); };

class Pathfinder { public: void addObjectToPathfindMap( Object *object ); };
class AI
{
public:
	Pathfinder *pathfinder() { return m_pathfinder; }
private:
	unsigned char m_pad00[0x0C];
	Pathfinder *m_pathfinder;
};
extern AI *TheAI;

class ThingTemplate
{
public:
	int calcCostToBuild( const Player *player, int buildIndex = -1 ) const;
	Real getPlacementViewAngle() const { return m_placementViewAngle; }
private:
	unsigned char m_pad000[0x3B0];
	Real m_placementViewAngle;
};

class ThingFactory
{
public:
	Object *newObject( const ThingTemplate *tmpl, Team *team,
		const BitFlags<86> &status = BitFlags<86>(), unsigned int flags = 0 );
};
extern ThingFactory *TheThingFactory;

class Money { public: unsigned int withdraw( unsigned int amount, Bool playSound = true ); };

class Player
{
public:
	Team *getDefaultTeam() const { return m_defaultTeam; }
	Money *getMoney() { return &m_money; }
	void rva000D4770( Object *builder, Object *structure );
private:
	unsigned char m_pad000[0x48];
	Money m_money;
	unsigned char m_pad049[0x230 - 0x49];
	Team *m_defaultTeam;
};

class BodyModuleInterface
{
public:
	virtual void bodySlot00() = 0;
	virtual void bodySlot04() = 0;
	virtual void bodySlot08() = 0;
	virtual void bodySlot0C() = 0;
	virtual Real getHealth( int unknown = 0 ) const = 0;	// +0x10
	virtual void bodySlot14() = 0;
	virtual void bodySlot18() = 0;
	virtual void bodySlot1C() = 0;
	virtual void bodySlot20() = 0;
	virtual void bodySlot24() = 0;
	virtual void bodySlot28() = 0;
	virtual void bodySlot2C() = 0;
	virtual void bodySlot30() = 0;
	virtual void bodySlot34() = 0;
	virtual void bodySlot38() = 0;
	virtual void bodySlot3C() = 0;
	virtual void bodySlot40() = 0;
	virtual void bodySlot44() = 0;
	virtual void bodySlot48() = 0;
	virtual void bodySlot4C() = 0;
	virtual void bodySlot50() = 0;
	virtual void bodySlot54() = 0;
	virtual void bodySlot58() = 0;
	virtual void bodySlot5C() = 0;
	virtual void bodySlot60() = 0;
	virtual void bodySlot64() = 0;
	virtual void bodySlot68() = 0;
	virtual void bodySlot6C() = 0;
	virtual void bodySlot70() = 0;
	virtual void bodySlot74() = 0;
	virtual void bodySlot78() = 0;
	virtual void bodySlot7C() = 0;
	virtual void internalChangeHealth( Real delta ) = 0;	// +0x80
};

struct Rva000FA140Source;
class Rva000FA140 { public: void merge( const Rva000FA140Source &source ); };
class BfmePosTP;
class BfmeHostTP { public: void bfmeSetPositionTP( const BfmePosTP *position, bool flag ); };

#define BFME_HAVE_COORD3D
#define THING_TU_MEMBERS \
	Bool isKindOf( KindOfType kind ) const; \
	const ThingTemplate *getTemplate() const; \
	void setOrientation( Real angle );
#define OBJECT_TU_MEMBERS \
	friend class FoundationAIUpdate; \
	const Coord3D *getPosition() const { return &m_cachedPos; } \
	BodyModuleInterface *getBodyModule() const { return m_body; } \
	void setProducer( const Object *producer ); \
	void setStatusBit( int bit, Bool set ); \
	void setConstructionPercent( Real percent ) { m_constructionPercent = percent; } \
	void clearAndSetModelConditionFlags( const BitFlags<320> &clear, const BitFlags<320> &set ); \
	void notifyModelConditionChanged(); \
	void onLevelStart( Dict *dict ); \
	void updateUpgradeModules(); \
	int getField370() const { return *(const int *)( (const char *)this + 0x370 ); } \
protected: \
	Module *findModule( NameKeyType key ) const;
#include "object.h"

Real normalizeAngle( Real angle );

// The pair of ObjectIDs both castle modules keep at +0x14 and +0x18.
class CastleBehavior
{
public:
	Bool isPendingObjectUnavailable() const;

	void *m_vtable;
	const unsigned char *m_moduleData;
	unsigned char m_pad08[0x14 - 0x08];
	int m_objectID14;
	int m_objectID18;
};

class BehaviorModule
{
public:
	virtual void behaviorModuleAnchor() = 0;
protected:
	Object *getObject() const { return m_object; }

	const void *m_moduleData;
	Object *m_object;
};
class BehaviorModuleInterface { public: virtual void behaviorModuleInterfaceAnchor() = 0; };
class UpdateModuleInterface { public: virtual void updateModuleInterfaceAnchor() = 0; };
class UpdateModule : public BehaviorModule, public BehaviorModuleInterface, public UpdateModuleInterface
{
protected:
	unsigned int m_nextCallFrame;
	int m_indexInLogic;
	int m_updateState;
};

class FoundationAIUpdateIface3
{
public:
	virtual void iface3Slot00() = 0;
	virtual void iface3Slot04() = 0;
	virtual void iface3Slot08() = 0;
	virtual void iface3Slot0c() = 0;
	virtual void iface3Slot10() = 0;
	virtual void iface3Slot14() = 0;
	virtual void iface3Slot18() = 0;
	virtual Object *rva002BA390( const ThingTemplate *what, const Coord3D *pos, Real angle,
		Player *owningPlayer, Bool unused, Bool isRebuild ) = 0;
};

class FoundationAIUpdate : public UpdateModule, public FoundationAIUpdateIface3
{
public:
	virtual Object *rva002BA390( const ThingTemplate *what, const Coord3D *pos, Real angle,
		Player *owningPlayer, Bool unused, Bool isRebuild );
};

Object *FoundationAIUpdate::rva002BA390( const ThingTemplate *what, const Coord3D *pos, Real angle,
	Player *owningPlayer, Bool unused, Bool isRebuild )
{
	if( what == 0 || pos == 0 || owningPlayer == 0 )
		return 0;

	Object *self = m_object;
	const UnsignedInt status = self->m_status[0];
	if( status & 1 )
		return 0;

	static NameKeyType castleMemberKey = TheNameKeyGenerator->nameToKey( "CastleMemberBehavior" );
	CastleBehavior *member = (CastleBehavior *)self->findModule( castleMemberKey );
	if( !isRebuild && member && member->m_objectID14 && member->isPendingObjectUnavailable() )
		return 0;

	Object *object = TheThingFactory->newObject( what, owningPlayer->getDefaultTeam() );
	Real placeAngle = angle;
	object->setProducer( self );

	if( object->isKindOf( (KindOfType)0xA2 ) )
	{
		static NameKeyType plotMemberKey = TheNameKeyGenerator->nameToKey( "CastleMemberBehavior" );
		CastleBehavior *plot = (CastleBehavior *)self->findModule( plotMemberKey );
		if( plot == 0 )
			goto oriented;

		int centerID = plot->m_objectID14;
		GameLogic *logic = TheGameLogic;
		Object *center = logic->findObjectByID( centerID );
		if( center == 0 )
			goto oriented;

		int castleID = plot->m_objectID18;
		Object *castle = logic->findObjectByID( castleID );
		if( castle )
		{
			static NameKeyType castleKey = TheNameKeyGenerator->nameToKey( "CastleBehavior" );
			CastleBehavior *behavior = (CastleBehavior *)castle->findModule( castleKey );
			if( behavior && behavior->m_moduleData[0x78] )
				goto oriented;
		}
		Coord3D delta;
		delta.x = self->m_cachedPos.x;
		delta.y = self->m_cachedPos.y;
		delta.z = self->m_cachedPos.z;
		delta -= *center->getPosition();
		placeAngle = normalizeAngle( (Real)atan2( delta.y, delta.x ) );
		placeAngle += object->getTemplate()->getPlacementViewAngle();
	}
	else if( object->isKindOf( (KindOfType)0x68 ) )
	{
		Real viewAngle = object->getTemplate()->getPlacementViewAngle();
		placeAngle = self->m_transform.Get_Z_Rotation() + viewAngle;
	}

oriented:
	if( !isRebuild && object->isKindOf( (KindOfType)0x68 ) && !object->isKindOf( (KindOfType)0x67 ) )
	{
		object->setConstructionPercent( 0.0f );
		object->setStatusBit( 2, true );
		object->clearAndSetModelConditionFlags(
			(const BitFlags<320> &)Rva00170C70BitSet( 0, 0x42 ),
			(const BitFlags<320> &)BfmeI1166( 0, 0x43, 0x44 ) );
		BodyModuleInterface *body = object->getBodyModule();
		body->internalChangeHealth( -body->getHealth() + 1.0f );
	}

	object->getDrawable()->applyPendingModelConditionFlags( true );
	( (BfmeHostTP *)object )->bfmeSetPositionTP( (const BfmePosTP *)pos, false );
	object->setOrientation( placeAngle );
	( (BfmeHostTP *)object )->bfmeSetPositionTP( (const BfmePosTP *)pos, false );
	Drawable *drawable = object->getDrawable();
	if( drawable )
		( (Gen_00410d20 *)drawable )->m();

	owningPlayer->rva000D4770( getObject(), object );

	if( isRebuild )
	{
		if( *(const UnsignedByte *)&object->m_modelConditionFlags[2] & 0x10 )
		{
			object->m_modelConditionFlags[2] &= ~0x10;
			object->notifyModelConditionChanged();
		}
		object->setConstructionPercent( -1.0f );
	}
	object->onLevelStart( 0 );

	if( !object->isKindOf( (KindOfType)0x3B ) )
		TheAI->pathfinder()->addObjectToPathfindMap( object );

	CastleBehavior *newMember = (CastleBehavior *)object->findModule( castleMemberKey );
	CastleBehavior *oldMember = (CastleBehavior *)getObject()->findModule( castleMemberKey );
	if( newMember && oldMember )
	{
		newMember->m_objectID14 = oldMember->m_objectID14;
		newMember->m_objectID18 = oldMember->m_objectID18;
		if( !isRebuild )
		{
			unsigned int cost = what->calcCostToBuild( owningPlayer );
			owningPlayer->getMoney()->withdraw( cost );
			*(Real *)( (char *)object + 0x258 ) = (Real)cost;
		}
	}

	Object *producer = getObject();
	if( producer && producer->getField370() != -1 )
		( (BfmeGlobFEA *)TheGameLogic )->bfmeCallFEA( object, producer->getField370() );
	( (Rva000FA140 *)object )->merge( *(const Rva000FA140Source *)producer->m_objectUpgradesCompleted );
	object->updateUpgradeModules();
	return object;
}
