// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/GameEngine/Source/GameLogic/Object /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Retail 0x00377060, 1009 bytes: CastleBehavior's teardown step, traced by its
// own log line as "Packed(aka:DIE)". It destroys the owned objects in the three
// ObjectID vectors, hands the castle object back to the civilian player, clears
// its status and upgrades, and puts it back on the pathfinding map. The method
// name is not proven (see identity_evidence/00377060.md), so it keeps the
// address.

#define _STLP_USE_NEWALLOC 1
#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <vector>
#include <bitset>
#include "ascii_string.h"

typedef int Int;
typedef float Real;
typedef bool Bool;
enum ObjectID
{
	INVALID_ID = 0,
	FORCE_OBJECTID_TO_LONG_SIZE = 0x7ffffff
};
enum NameKeyType { NAMEKEY_INVALID = 0 };

template <int N>
class BitFlags
{
public:
	enum Init { kInit };
	BitFlags( Init, int bit ) { m_bits.set( bit ); }
private:
	_STL::bitset<N> m_bits;
};
typedef BitFlags<86> ObjectStatusMaskType;

class Object;
class Team;

class Player
{
public:
	Team *getDefaultTeam() const { return m_defaultTeam; }

	unsigned char m_pad000[0x1C];
	AsciiString m_playerName;			// +0x1C
	unsigned char m_pad020[0x230 - 0x20];
	Team *m_defaultTeam;				// +0x230
};

class NameKeyGenerator { public: NameKeyType nameToKey( const char *name ); };
extern NameKeyGenerator *TheNameKeyGenerator;
class PlayerList { public: Player *findPlayerWithNameKey( NameKeyType key ); };
extern PlayerList *ThePlayerList;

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

class Overridable
{
public:
	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0x20 - 0x08];
	AsciiString m_name;					// +0x20
};

typedef _STL::hash_map<int, Object *, _STL::hash<int>, _STL::equal_to<int> > ObjectPtrHash;

class GameLogic
{
public:
	Object *findObjectByID( int id );
	void destroyObject( Object *object );

	unsigned char m_pad000[0x3C];
	Int m_frame;						// +0x3C
	unsigned char m_pad040[0xB0 - 0x40];
	ObjectPtrHash m_objects;			// +0xB0
	unsigned char m_pad0C4[0x1A0 - 0xB0 - sizeof( ObjectPtrHash )];
	Int m_field1A0;						// +0x1A0
};
extern GameLogic *TheGameLogic;

class CRCParameterCheck;
extern CRCParameterCheck *TheCRCParameterCheck;
extern "C" void __cdecl bfmeRetailCritterDesyncLog( void *sink, const char *format, ... );

class BfmeQ1086 { public: void bfmeGo1086A(); };
class Gen_00371120 { public: void bfmeClear(); };

class Drawable
{
	friend class CastleBehavior;
private:
	void applyPendingModelConditionFlags( Bool apply );
};

#define OBJECT_TU_MEMBERS \
	void setStatus( const ObjectStatusMaskType &status, Bool set ); \
	Player *getControllingPlayer() const; \
	void rva001CA2E0(); \
	void rva001C15F0(); \
	void bfmeResetAllUpgrades();
#include "object.h"

class CastleBehavior
{
public:
	void rva00377060();
	void rva00372bd0( Bool killOwnedObjects );
	void rva00375650( Object *object );

private:
	void *m_vtable;
	const void *m_moduleData;
	Object *m_object;					// +0x08
	unsigned char m_pad00C[0xA0 - 0x0C];
	ObjectID m_objectIDA0;				// +0xA0
	unsigned char m_pad0A4[0xAC - 0xA4];
	Bool m_flagAC;						// +0xAC
	unsigned char m_pad0AD[0xB8 - 0xAD];
	_STL::vector<ObjectID> m_ownedB8;	// +0xB8
	_STL::vector<ObjectID> m_ownedC4;	// +0xC4
	_STL::vector<ObjectID> m_ownedD0;	// +0xD0
	_STL::vector<ObjectID> m_ownedDC;	// +0xDC
};

static __forceinline Object *findOwnedObject( ObjectID id )
{
	if( !id )
		return 0;
	ObjectPtrHash &objects = TheGameLogic->m_objects;
	ObjectPtrHash::iterator it = objects.find( id );
	if( it == objects.end() )
		return 0;
	return ( *it ).second;
}

// The matched string setter 0x00413F00, called on the building's drawable.
class Rva00413F00Str;
class Rva00413F00 { public: void set( const Rva00413F00Str &value ); };

void CastleBehavior::rva00377060()
{
	Object *object = m_object;
	if( object == 0 )
		return;

	for( _STL::vector<ObjectID>::iterator it = m_ownedB8.begin(); it != m_ownedB8.end(); ++it )
	{
		Object *owned = findOwnedObject( *it );
		if( owned )
			TheGameLogic->destroyObject( owned );
	}
	m_ownedB8.clear();

	for( _STL::vector<ObjectID>::iterator it = m_ownedC4.begin(); it != m_ownedC4.end(); ++it )
	{
		Object *owned = findOwnedObject( *it );
		if( owned )
		{
			owned->setStatus( ObjectStatusMaskType( ObjectStatusMaskType::kInit, 0x52 ), false );
			TheGameLogic->destroyObject( owned );
		}
	}
	m_ownedC4.clear();

	for( _STL::vector<ObjectID>::iterator it = m_ownedDC.begin(); it != m_ownedDC.end(); ++it )
	{
		Object *owned = findOwnedObject( *it );
		if( owned )
			TheGameLogic->destroyObject( owned );
	}
	m_ownedDC.clear();

	m_flagAC = false;
	rva00372bd0( true );
	( (Gen_00371120 *)this )->bfmeClear();

	GameLogic *logic = TheGameLogic;
	Object *construction = logic->findObjectByID( m_objectIDA0 );
	if( construction )
		logic->destroyObject( construction );
	m_objectIDA0 = INVALID_ID;

	Drawable *drawable = object->getDrawable();
	if( drawable )
		( (Rva00413F00 *)drawable )->set( (const Rva00413F00Str &)AsciiString( "" ) );

	Player *civilian = ThePlayerList->findPlayerWithNameKey( TheNameKeyGenerator->nameToKey( "PlyrCivilian" ) );
	if( civilian )
	{
		Team *team = civilian->getDefaultTeam();
		if( team )
		{
			object->setTeam( team );
			( (BfmeQ1086 *)object )->bfmeGo1086A();
			object->rva001CA2E0();
			object->rva001C15F0();
		}
	}

	rva00375650( object );
	object->bfmeResetAllUpgrades();
	TheAI->pathfinder()->addObjectToPathfindMap( object );
	object->setStatus( ObjectStatusMaskType( ObjectStatusMaskType::kInit, 4 ), false );
	m_object->getDrawable()->applyPendingModelConditionFlags( false );

	if( TheGameLogic->m_field1A0 > 0 && TheCRCParameterCheck )
	{
		const char *callerName = object->getControllingPlayer()->m_playerName.str();
		const Int castleID = object->m_id;
		const ThingTemplate *tmpl = object->m_template;
		if( !tmpl )
			tmpl = 0;
		else if( tmpl->m_nextOverride )
			tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
		const char *castleName = tmpl->m_name.str();
		bfmeRetailCritterDesyncLog( TheCRCParameterCheck, "CAMP: Frame %d: Castle %s(%d) Packed(aka:DIE) called by %s",
			TheGameLogic->m_frame, castleName, castleID, callerName );
	}
}
