// ?finish@Rva003677B0Entry@@QAEXPBVBfmePointNC@@_N@Z
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// Rva003677B0Entry::finish, retail 0x00367010, 613 bytes: creates the
// objects of the entry's living world armies and orders them to a position.
// Two passes over the armies: templates with the +0xD0 bit 25 first and in full,
// then the others, as many as the player's remaining points pay for.  The caller
// 0x003677B0 passes the entry's own +0x3C position and false.  The spawner
// 0x00363E30 and the count 0x00360F10 take the same receiver.  The class and
// method names are the ones the landed caller 0x003677B0 uses.

#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include <vector>

typedef int Int;
typedef unsigned int UnsignedInt;
typedef bool Bool;

void operator delete( void *, unsigned int );

#include "ascii_string.h"

class ThingTemplate
{
public:
	Bool isSpawnedFirst() const { return ( ( m_kindOf2 >> 25 ) & 1 ) != 0; }
	Int getCommandPointCost() const { return m_commandPointCost; }

private:
	unsigned char m_unmodelled00[ 0xD0 ];
	UnsignedInt m_kindOf2;							// +0xD0
	unsigned char m_unmodelledD4[ 0x4B4 - 0xD4 ];
	Int m_commandPointCost;							// +0x4B4
};

class BfmeThingFactory
{
public:
	const ThingTemplate *findTemplate( const AsciiString &name );
};

class ThingFactory;
extern ThingFactory *TheThingFactory;

class LivingWorldArmy
{
public:
	AsciiString getName() const;
	Int getCount() const { return m_count; }
	unsigned char getFlag() const { return m_flag; }

private:
	unsigned char m_unmodelled00[ 0x34 ];
	Int m_count;									// +0x34
	unsigned char m_flag;							// +0x38
	unsigned char m_unmodelled39[ 0xB4 - 0x39 ];
};

// The matched sort's 0xB4-byte element is this army.
struct Rva00364980HeapElement;
struct Rva00364980HeapCompare
{
};
void rva00366FA0Sort( Rva00364980HeapElement *first, Rva00364980HeapElement *last,
	Rva00364980HeapCompare compare );

class Rva000C7C30Holder
{
public:
	Int get( Int unused ) const;
};

struct Rva00367010Player
{
	unsigned char m_unmodelled00[ 0x30 ];
	Rva000C7C30Holder m_points;						// +0x30
};

struct Rva00367010PlayerList
{
	unsigned char m_unmodelled00[ 0x0C ];
	Rva00367010Player *m_localPlayer;				// +0x0C
};

class PlayerList;
extern PlayerList *ThePlayerList;

class Object;
class BfmeObjectList;
class BfmePointNC;

class Rva00360F10Owner
{
public:
	Int sumInactive();
};

class ArmyObjectSpawner00363E30
{
public:
	void spawn( const LivingWorldArmy *army, Int count, _STL::list<Object *> *output );
};

class BfmeFirstWalkOnArmy
{
public:
	void moveObjects( BfmeObjectList *objects, const BfmePointNC *position, Bool enabled );
};

// The mover: vftable constructor 0x0035FF10, destructor 0x0035FF20.
struct Rva0035FF10
{
	const void *const *m_vtable;

	Rva0035FF10();
};

class Gen_0035ff20
{
public:
	void m();
};

struct Rva00367010Mover
{
	~Rva00367010Mover() { reinterpret_cast<Gen_0035ff20 *>( &m_mover )->m(); }

	Rva0035FF10 m_mover;
};

class Rva003677B0Entry
{
public:
	void finish( const BfmePointNC *position, Bool usePoints );

private:
	void addArmy( const LivingWorldArmy *army, Int count, _STL::list<Object *> *objects )
	{
		reinterpret_cast<ArmyObjectSpawner00363E30 *>( this )->spawn( army, count, objects );
	}

	unsigned char m_lead[ 0x20 ];
	Int m_state;									// +0x20
	unsigned char m_middle[ 0x0C ];
	_STL::vector<LivingWorldArmy> m_armies;			// +0x30
	unsigned char m_position[ 8 ];					// +0x3C
	Int m_survivalThreshold;						// +0x44
};

void Rva003677B0Entry::finish( const BfmePointNC *position, Bool usePoints )
{
	Rva00367010Mover mover;
	_STL::list<Object *> objects;

	const Int threshold = m_survivalThreshold;
	Bool includeFlagged = false;
	if ( threshold > 0
		&& threshold > reinterpret_cast<Rva00360F10Owner *>( this )->sumInactive() )
		includeFlagged = true;

	rva00366FA0Sort( reinterpret_cast<Rva00364980HeapElement *>( m_armies.begin() ),
		reinterpret_cast<Rva00364980HeapElement *>( m_armies.end() ),
		Rva00364980HeapCompare() );

	Int available;
	if ( usePoints )
	{
		Rva00367010Player *player =
			reinterpret_cast<Rva00367010PlayerList *>( ThePlayerList )->m_localPlayer;
		if ( player )
			available = player->m_points.get( 0 );
		else
			available = 0;
	}
	else
		available = 1000000;

	for ( Int pass = 0; pass < 2; ++pass )
	{
		for ( UnsignedInt i = 0; i < m_armies.size(); ++i )
		{
			if ( m_armies[ i ].getFlag() != 0 && !includeFlagged )
				continue;

			const ThingTemplate *thing =
				reinterpret_cast<BfmeThingFactory *>( TheThingFactory )->findTemplate(
					m_armies[ i ].getName() );
			if ( thing == 0 )
				continue;
			if ( thing->isSpawnedFirst() != ( pass == 0 ) )
				continue;

			Int count = m_armies[ i ].getCount();
			const Int cost = thing->getCommandPointCost();
			if ( cost > 0 && pass > 0 )
				count = available / cost;
			if ( count > m_armies[ i ].getCount() )
				count = m_armies[ i ].getCount();
			if ( count > 0 )
			{
				available -= cost * count;
				addArmy( &m_armies[ i ], count, &objects );
			}
		}
	}

	reinterpret_cast<BfmeFirstWalkOnArmy *>( &mover.m_mover )->moveObjects(
		reinterpret_cast<BfmeObjectList *>( &objects ), position, usePoints );
	m_state = 4;
}
