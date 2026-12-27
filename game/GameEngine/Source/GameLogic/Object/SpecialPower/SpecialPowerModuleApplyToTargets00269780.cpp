// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// SpecialPowerModule member at retail 0x00269780 (976 bytes, ret 4): applies the
// power to every object the scan found.  It first drops a special disguise, works out
// until when the anti-category modifiers stay off, then gives each accepted object
// its levels, its attribute modifier, the pool entry and the effects.  The BFME 2
// counterpart is split in two (0x0049402B and ApplyPowerToObject); retail BFME 1
// ends the whole scan at the source object instead of skipping it.
#include "ascii_string.h"

typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;
enum NameKeyType { NAMEKEY_INVALID = 0 };
enum Relationship { ENEMIES = 0, NEUTRAL, ALLIES };

class Overridable
{
public:
	Overridable *friend_getFinalOverride();
	Overridable *nextFinalOverride() { if( m_next ) return m_next->friend_getFinalOverride(); return this; }


	// Two levels of the walk are inline here; the rest calls the function.
	Overridable *finalOverride() { if( m_next ) return m_next->nextFinalOverride(); return this; }

	const Overridable *getFinalOverride() const;

	void *m_vtable;
	Overridable *m_next;
};

class SpecialPowerTemplate : public Overridable
{
public:
	unsigned char m_pad08[0x0c];
	Int getType() const { return m_type; }
	Int m_type;
};

class ThingTemplate : public Overridable
{
public:
	unsigned char m_pad08[0xc4];
	UnsignedInt m_kindOf[3];
};

class ThingTemplateOverride
{
public:
	const ThingTemplate *operator->() const
	{
		if( !m_overridable )
			return 0;
		if( m_overridable->m_next )
			return (const ThingTemplate *)m_overridable->m_next->getFinalOverride();
		return m_overridable;
	}
	const ThingTemplate *m_overridable;
};

class PlayerTemplate
{
public:
	unsigned char m_pad00[0x118];
	Bool m_evil;
};

class Player
{
public:
	const PlayerTemplate *getPlayerTemplate() const { return m_playerTemplate; }
	void *m_vtable;
	PlayerTemplate *m_playerTemplate;
};

class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};
extern NameKeyGenerator *TheNameKeyGenerator;

class GameLogic
{
public:
	UnsignedInt getFrame() const { return m_frame; }
	unsigned char m_pad00[0x3c];
	UnsignedInt m_frame;
};
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheBfmeGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")

class AttributeModifierDefinitionStore
{
public:
	Int indexOf( Int key ) const;
	Int valueAt( Int index ) const;
};
extern AttributeModifierDefinitionStore *TheAttributeModifierDefinitionStore;

class ExperienceTracker
{
public:
	Bool gainExpForLevel( Int levels, Bool canScaleForBonus, Bool provideFeedback );
};
class BfmeThing932D
{
public:
	char bfmeGo932D();
};

class Rva003679B0
{
public:
	void set( Int index, UnsignedInt value );
};
class AttributeModifierPoolUpdate;

class Module;
class Rva00267D00
{
public:
	void m00267D00( char flag );
};

class Object
{
public:
	Player *getControllingPlayer() const;
	Module *findModule( NameKeyType key ) const;
	Bool applyAttributeModifier( const AsciiString &name, Int duration );
	Relationship getRelationship( const Object *other ) const;
	const ThingTemplateOverride &getTemplate() const { return m_template; }
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; }

	void *m_vtable;
	ThingTemplateOverride m_template;
	unsigned char pad008[0x128];
	UnsignedInt m_status;
	unsigned char pad134[0xdc];
	ExperienceTracker *m_experienceTracker;

private:
	friend class SpecialPowerModule;
	AttributeModifierPoolUpdate *findAttributeModifierPoolUpdate() const;
};

class FXList
{
public:
	Bool isEmpty() const;
	void doFXObj( const Object *primary, const Object *secondary ) const;
	static void doFXObj( const FXList *fx, const Object *primary, const Object *secondary )
	{
		if( fx && !fx->isEmpty() )
			fx->doFXObj( primary, secondary );
	}
};

struct ObjectIteratorEntry
{
	Object *m_object;
	float m_numeric;
};
struct ObjectIteratorImpl
{
	ObjectIteratorEntry *m_begin;
	ObjectIteratorEntry *m_end;
	ObjectIteratorEntry *m_capacity;
	ObjectIteratorEntry *m_current;
};
class ObjectIterator
{
public:
	Object *next()
	{
		ObjectIteratorEntry *end = m_impl->m_end;
		if( m_impl->m_current == end )
			return 0;
		return (m_impl->m_current++)->m_object;
	}

	ObjectIteratorImpl *m_impl;
};

class SpecialPowerModuleData
{
public:
	unsigned char pad000[8];
	SpecialPowerTemplate *m_specialPowerTemplate;
	unsigned char pad00c[0x1c4];
	AsciiString m_attributeModifier;
	float m_attributeModifierRange;
	Bool m_attributeModifierAffectsSelf;
	void *m_attributeModifierAffects;
	const FXList *m_attributeModifierFX;
	Bool m_attributeModifierWeatherBased;
	Int m_antiCategory;
	Bool m_targetEnemy;
	Bool m_targetAllSides;
	Bool m_reEnableAntiCategory;
	const FXList *m_initiateFX;
	const FXList *m_triggerFX;
	const FXList *m_antiFX;
	Int m_setModelCondition;
	float m_setModelConditionTime;
	Int m_giveLevels;
	Bool m_disableDuringAnimDuration;
	Bool m_idleWhenStartingPower;
	Bool m_affectGood;
	Bool m_affectEvil;
	Bool m_affectAllies;
	Bool m_availableAtStart;
};

struct AsciiStringBody
{
	Int m_refCount;
	unsigned short m_length;
};
static inline Bool isEmptyString( const AsciiString &string )
{
	const AsciiStringBody *body = *(const AsciiStringBody *const *)&string;
	return body == 0 || body->m_length == 0;
}

static inline Bool playerIsEvil( const Player *player )
{
	const PlayerTemplate *playerTemplate = player->getPlayerTemplate();
	return playerTemplate ? playerTemplate->m_evil : false;
}

class SpecialPowerModule
{
public:
	void applyRva00269780( ObjectIterator *iter );

private:
	void *m_vtable;
	const SpecialPowerModuleData *m_moduleData;
	Object *m_object;
};

void SpecialPowerModule::applyRva00269780( ObjectIterator *iter )
{
	const SpecialPowerModuleData *data = m_moduleData;
	Object *source = m_object;
	if( ((SpecialPowerTemplate *)data->m_specialPowerTemplate->finalOverride())->getType() == 0x6b
		&& (source->m_status & 0x800) != 0 )
	{
		static NameKeyType key = TheNameKeyGenerator->nameToKey( "SpecialDisguiseUpdate" );
		Rva00267D00 *disguise = (Rva00267D00 *)source->findModule( key );
		if( disguise )
			disguise->m00267D00( false );
	}
	Bool hasModifier = !isEmptyString( data->m_attributeModifier );
	UnsignedInt frame = 0;
	Int category = 7;
	if( data->m_antiCategory != 0 )
	{
		frame = TheBfmeGameLogic->getFrame();
		if( hasModifier )
		{
			UnsignedInt duration = TheAttributeModifierDefinitionStore->valueAt(
				TheAttributeModifierDefinitionStore->indexOf(
					TheNameKeyGenerator->nameToKey( data->m_attributeModifier.str() ) ) );
			if( duration > 0 )
				frame += duration;
			else
				frame += 999999;
		}
		category = data->m_antiCategory;
	}
	Object *obj;
	while( (obj = iter->next()) != 0 )
	{
		if( (obj->getTemplate()->m_kindOf[0] & 0x8000) != 0 )
			continue;
		if( !data->m_attributeModifierAffectsSelf && obj == source )
			break;
		if( data->m_affectGood && playerIsEvil( obj->getControllingPlayer() ) )
			continue;
		if( data->m_affectEvil && !playerIsEvil( obj->getControllingPlayer() ) )
			continue;
		if( !data->m_affectAllies && obj->getControllingPlayer() != source->getControllingPlayer() )
			continue;
		ExperienceTracker *tracker = obj->getExperienceTracker();
		if( tracker )
		{
			Int levels = data->m_giveLevels;
			while( levels > 0 )
			{
				if( ((BfmeThing932D *)tracker)->bfmeGo932D() )
				{
					tracker->gainExpForLevel( 1, true, false );
					--levels;
				}
				else
					levels = 0;
			}
		}
		if( hasModifier )
			obj->applyAttributeModifier( data->m_attributeModifier.str(), -1 );
		if( frame != 0 && category != 7 )
		{
			Rva003679B0 *pool = (Rva003679B0 *)obj->findAttributeModifierPoolUpdate();
			Bool useNow = false;
			if( data->m_reEnableAntiCategory )
			{
				if( data->m_affectEvil && playerIsEvil( obj->getControllingPlayer() ) )
					useNow = true;
				if( data->m_affectGood && !playerIsEvil( obj->getControllingPlayer() ) )
					useNow = true;
				if( !data->m_affectEvil && !data->m_affectGood && source->getRelationship( obj ) == ALLIES )
					useNow = true;
			}
			if( useNow )
				pool->set( category, TheBfmeGameLogic->getFrame() );
			else
				pool->set( category, frame );
			FXList::doFXObj( data->m_antiFX, obj, 0 );
		}
		const FXList *fx = data->m_attributeModifierFX;
		if( fx && (obj->getTemplate()->m_kindOf[2] & 0x1000) == 0 )
			FXList::doFXObj( fx, obj, 0 );
	}
}
