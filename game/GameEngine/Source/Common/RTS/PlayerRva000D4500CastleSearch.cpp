// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Igame/GameEngine/Source
// stlport
// Retail 0x000D4500, 273 bytes. Player::rva000D4660 pushes this callback
// with the four-word search record { Player *, Bool, Object *best,
// CastleBehavior *bestCastle }. The EA name is not proven, so the
// address-derived symbol stays. Evidence:
// targets/game/reverse/identity_evidence/000d4660-player-castle-search.md
// targets/game/reverse/attempt_support/20261110-000d4500-kindof-word-narrowing.md
//
// MSVC 7.1 narrows a one-use m_kindof[0] load to a byte. The file-local
// kind test reads that word into a local and again directly; a later pass
// deletes the second test, and the load stays the retail dword. It is not
// ThingTemplate::isKindOf: that symbol already owns the 41-byte body at
// 0x000A2CB0, and this spelling must not emit another copy of it.

#define NULL 0

typedef bool Bool;

enum KindOfType
{
	KINDOF_STRUCTURE = 7,			///< retail KindOf name table entry 7
	KINDOF_BASE_FOUNDATION = 103	///< retail KindOf name table entry 103
};

enum NameKeyType
{
	NAMEKEY_INVALID = 0
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );		///< 0x0008FFC0
};
extern NameKeyGenerator *TheNameKeyGenerator;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class Overridable
{
public:
	virtual ~Overridable();

	const Overridable *getFinalOverride( void ) const;	///< ILT thunk at 0x000022BB

	Overridable *m_nextOverride;						///< retail this+0x04
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/ThingTemplate.h
class ThingTemplate : public Overridable
{
public:
	unsigned char m_unreconstructed_08[0xC8 - 0x08];
	unsigned int m_kindof[3];							///< retail this+0xC8
};

// Two reads of the selected word: the named local stops the byte narrowing,
// and the direct read is the use a later pass deletes. One read emits
// `mov r8, byte ptr [tmpl+0xC8]`.
static __forceinline Bool templateHasKind( const ThingTemplate *tmpl, KindOfType t )
{
	unsigned int word = tmpl->m_kindof[(unsigned int)t >> 5];
	unsigned int bit = 1u << ((unsigned int)t & 31);
	return (word & bit) != 0 && (tmpl->m_kindof[(unsigned int)t >> 5] & bit) != 0;
}

class Module;

#define THING_TU_MEMBERS \
	const ThingTemplate *getTemplate( void ) const; \
	Bool isKindOf( KindOfType t ) const;

#define OBJECT_TU_MEMBERS \
	Module *findModule( NameKeyType key ) const;

#include "GameLogic/Object/object.h"

inline const ThingTemplate *Thing::getTemplate( void ) const
{
	const ThingTemplate *tmpl = m_template;
	if( tmpl == 0 )
		return 0;
	if( tmpl->m_nextOverride )
		tmpl = (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
	return tmpl;
}

// Only the owner's object ID at +0xA0 is read here.
class CastleBehavior
{
public:
	Int getOwnerID( void ) const { return m_ownerID; }

private:
	unsigned char m_unmodelled_000[0xA0];
	Int m_ownerID;										///< retail this+0xA0
};

#define BFME_GAMELOGIC_LOOKUP_VISIBLE
#include "Common/Thing/GameLogicObjectLookup.h"
extern GameLogic *TheGameLogic;

int Rva000CDA90Compare( Object *first, CastleBehavior *firstCastle,
	Object *second, CastleBehavior *secondCastle );

class Player;

// The search record Player::rva000D4660 builds on its stack.
struct Rva000D4500CastleSearch
{
	Player *m_player;
	Bool m_skipFlaggedOwner;
	Object *m_bestObject;
	CastleBehavior *m_bestCastle;
};

// ?d_000d4500@@YAHPAVObject@@PAX@Z
int d_000d4500( Object *obj, void *userData )
{
	if( obj == NULL )
		return 1;

	const ThingTemplate *tmpl = obj->getTemplate();
	if( !templateHasKind( tmpl, KINDOF_STRUCTURE ) && !obj->isKindOf( KINDOF_BASE_FOUNDATION ) )
		return 1;

	static NameKeyType key = TheNameKeyGenerator->nameToKey( "CastleBehavior" );
	CastleBehavior *castle = (CastleBehavior *)obj->findModule( key );

	Rva000D4500CastleSearch *search = (Rva000D4500CastleSearch *)userData;
	if( search->m_bestObject &&
			Rva000CDA90Compare( search->m_bestObject, search->m_bestCastle, obj, castle ) >= 0 )
		return 1;

	if( search->m_skipFlaggedOwner )
	{
		if( castle )
		{
			Object *castleOwner = TheGameLogic->findObjectByID( castle->getOwnerID() );
			if( castleOwner )
			{
				if( castleOwner->m_privateStatus & 0x08 )
					return 1;
			}
			else if( obj->m_privateStatus & 0x08 )
				return 1;
		}
		else if( obj->m_privateStatus & 0x08 )
			return 1;
	}

	search->m_bestObject = obj;
	search->m_bestCastle = castle;
	return 1;
}
