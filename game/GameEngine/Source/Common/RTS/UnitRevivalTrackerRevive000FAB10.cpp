// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// stlport
//
// Retail 0x000FAB10, 921 bytes. The revival tracker embedded in Player at
// +0x684 keeps one 96-byte record per fallen unit (built from the dying Object
// by 0x000FA1B0, appended by 0x000FB2E0). This body finds the record with the
// given key, rebuilds the unit at a position on the player's default team,
// restores the saved experience, upgrades and naming record, grants the two
// spell-book modifiers the player's sciences call for, and drops the record.
// The owner and method names are not proven, so both keep the address.

#define _STLP_NO_EXCEPTIONS 1
#include <vector>
#include <bitset>
#include "ascii_string.h"
#include "unicode_string.h"

// Retail expands UnicodeString assignment and calls
// StringBase<unsigned short>::set (0x00888530) directly, never the
// 0x000680A0 body the out-of-line declaration would bind to.
inline UnicodeString &UnicodeString::operator=(const UnicodeString &that) { ((StringBase<unsigned short> *)this)->set(*(const StringBase<unsigned short> *)&that); return *this; }

// Retail calls releaseBuffer (0x008881D0) directly, not the 0x0005EEA0 stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

typedef unsigned int UnsignedInt;
typedef unsigned char UnsignedByte;
typedef float Real;
typedef int Int;
typedef bool Bool;

#include "../../../../Libraries/Include/Lib/Coord3D.h"

enum NameKeyType { NAMEKEY_INVALID = 0 };
enum ScienceType { SCIENCE_INVALID = -1 };

template <int N>
class BitFlags
{
public:
	BitFlags() {}
	_STL::bitset<N> bits;
};

class Module;
class Object;
class Team;
class Drawable
{
public:
	friend class Rva000FAB10Tracker;
private:
	void applyPendingModelConditionFlags( Bool apply );
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};
extern NameKeyGenerator *TheNameKeyGenerator;

class ScienceStore
{
public:
	ScienceType getScienceFromInternalName( const AsciiString &name ) const;
};
extern ScienceStore *TheScienceStore;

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
	unsigned char m_pad008[0xDC - 0x08];
	UnsignedInt m_flagsDC;
};

class ThingFactory
{
public:
	const ThingTemplate *findTemplate( const AsciiString &name );
	Object *newObject( const ThingTemplate *tmpl, Team *team,
		const BitFlags<86> &status = BitFlags<86>(), UnsignedInt flags = 0 );
};
extern ThingFactory *TheThingFactory;

class GameLogic
{
public:
	unsigned char m_pad00[0x90];
	Bool m_flag90;
};
extern GameLogic *TheGameLogic;

class ExperienceTracker
{
public:
	void addExperiencePoints( Real points, Bool a, Bool b, Bool c, Bool d );
	void bfmeSetScalarBaseCount( Int count );

	unsigned char m_pad00[0x24];
	Bool m_flag24;
};

class Player
{
public:
	Bool hasScience( ScienceType science ) const;

	unsigned char m_pad000[0x230];
	Team *getDefaultTeam() const { return m_defaultTeam; }
	Team *m_defaultTeam;
};

// The record's wide text is a UnicodeString reached through a wrapper, as in
// the matched copy constructor 0x000F9C60; its assignment inlines.
class Rva000F9C60WideText : private UnicodeString
{
public:
	~Rva000F9C60WideText() {}
};

// The 28-byte record the tracker copies out of Object +0x374 and back.
struct Rva000F9C60Naming
{
	Int m_00;
	Int m_04;
	Int m_08;
	Int m_0C;
	Bool m_10;
	Rva000F9C60WideText m_14;
	AsciiString m_18;
};

struct BfmeVecElem_000FAFF0
{
	AsciiString m_templateName;		// +0x00
	Int m_04;
	Real m_experience;				// +0x08
	Int m_0C;
	Int m_scalarBaseCount;			// +0x10
	_STL::bitset<192> m_upgrades;	// +0x14
	Int m_2C;
	Int m_30;
	Int m_34;
	Bool m_restoreExperience;		// +0x38
	Int m_key;						// +0x3C
	Int m_40;
	Rva000F9C60Naming m_naming;		// +0x44

	~BfmeVecElem_000FAFF0() {}
};

#define OBJECT_TU_MEMBERS \
	Module *findModule( NameKeyType key ) const; \
	void rva001CA2E0(); \
	void updateShroudNow(); \
	Bool applyAttributeModifier( const AsciiString &name, Int duration ); \
	void bfmeStartAllSpecialPowerRecharges() const;
#include "object.h"

class BfmePosTP;
class BfmeHostTP { public: void bfmeSetPositionTP( const BfmePosTP *position, bool flag ); };
class Rva001BF2E0Source { public: void setAndNotify( int value ); };

class Rva000FAB10Tracker
{
public:
	Player *getPlayer() const { return m_player; }
	Object *revive000FAB10( Int key, const Coord3D *position );

private:
	void *m_00;
	_STL::vector<BfmeVecElem_000FAFF0> m_records;	// +0x04
	Player *m_player;								// +0x10
};

static inline const ThingTemplate *finalTemplate( const Object *object )
{
	const ThingTemplate *tmpl = *(const ThingTemplate *const *)( (const char *)object + 4 );
	if( tmpl && tmpl->m_nextOverride )
		return (const ThingTemplate *)tmpl->m_nextOverride->getFinalOverride();
	return tmpl;
}

Object *Rva000FAB10Tracker::revive000FAB10( Int key, const Coord3D *position )
{
	for( _STL::vector<BfmeVecElem_000FAFF0>::iterator it = m_records.begin();
		it != m_records.end(); ++it )
	{
		if( it->m_key != key )
			continue;

		const ThingTemplate *tmpl = TheThingFactory->findTemplate( it->m_templateName );
		if( tmpl == 0 )
			break;

		Object *object = TheThingFactory->newObject( tmpl, m_player->getDefaultTeam(), BitFlags<86>(), 0 );
		( (BfmeHostTP *)object )->bfmeSetPositionTP( (const BfmePosTP *)position, false );
		( (Rva001BF2E0Source *)object )->setAndNotify( it->m_40 );
		*(Rva000F9C60Naming *)( (char *)object + 0x374 ) = it->m_naming;
		object->rva001CA2E0();
		object->updateShroudNow();

		if( it->m_restoreExperience )
		{
			Bool saved = TheGameLogic->m_flag90;
			TheGameLogic->m_flag90 = false;
			ExperienceTracker *tracker = object->m_experienceTracker;
			tracker->addExperiencePoints( it->m_experience - 1.0f, false, false, false, false );
			ExperienceTracker *scalarTracker = object->m_experienceTracker;
			scalarTracker->bfmeSetScalarBaseCount( it->m_scalarBaseCount );
			object->m_experienceTracker->m_flag24 = it->m_naming.m_10;
			*(_STL::bitset<192> *)object->m_objectUpgradesCompleted |= it->m_upgrades;
			TheGameLogic->m_flag90 = saved;
		}

		static NameKeyType respawnUpdateKey = TheNameKeyGenerator->nameToKey( "RespawnUpdate" );
		Module *respawn = object->findModule( respawnUpdateKey );
		if( respawn )
		{
			Bool flag = !it->m_restoreExperience;
			*( (Bool *)respawn + 0x41 ) = flag;
		}

		if( object->getDrawable() )
			object->getDrawable()->applyPendingModelConditionFlags( true );

		ScienceType science = TheScienceStore->getScienceFromInternalName(
			AsciiString( "SCIENCE_GandalftheWhite" ) );
		if( m_player->hasScience( science ) && ( finalTemplate( object )->m_flagsDC & 0x40 ) )
		{
			object->applyAttributeModifier( AsciiString( "SpellBookGandalfWhite" ), -1 );
			object->bfmeStartAllSpecialPowerRecharges();
		}

		science = TheScienceStore->getScienceFromInternalName( AsciiString( "SCIENCE_Anduril" ) );
		if( m_player->hasScience( science ) && ( finalTemplate( object )->m_flagsDC & 0x80 ) )
			object->applyAttributeModifier( AsciiString( "SpellBookAnduril" ), -1 );

		m_records.erase( it );
		return object;
	}
	return 0;
}
