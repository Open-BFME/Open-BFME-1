// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// stlport
// Retail 0x0037F280 (459B): RET 12 at 0x0037F448, INT3 at 0x0037F44B.
// ExperienceLevelSystem::update (0x0037F4C0, ExperienceLevelSystemUpdate.cpp)
// calls it through ILT 0x0002B7F6 for each pending level record; the
// receiver keeps the address-derived name pinned at that ILT.
// Byte levers: the tracker string is assigned through AsciiString's inline
// operator= (receiver lea before the argument push) and the first tracker
// store goes through an inline setter; the explicit set() call and a plain
// field store each left one register rotation.
// The ExperienceTracker labels at +0x08/+0x10/+0x14 are inherited bank labels;
// name_oracle has no BFME witness for them.
// Evidence: targets/game/reverse/identity_evidence/0037f280-effect-scope.md.

#define _STLP_NO_EXCEPTIONS 1
#include <hash_map>
#include <list>
#include <vector>

#include "../../Include/Common/ScalarTypes.h"

typedef unsigned int ObjectID;
#include "../../Include/Common/NameKeyType.h"

#include "ascii_string.h"



class Module;
class UpgradeTemplate;

class NameKeyGenerator
{
public:
	NameKeyType nameToKey( const char *name );
};

extern NameKeyGenerator *TheNameKeyGenerator;



extern "C" void __identifier("?rva0037dfd0@@YGXPAURva0037DFD0Container@@PAVObject@@@Z")();

extern "C" void __identifier("?invoke@Rva001BE220@@QAEXXZ")() throw(...);
class BfmeItemRY
{
public:
	__forceinline void bfmeDoRY(void *first, void *second)
	{
		union { void (*symbol)(); void (BfmeItemRY::*member)(void *, void *); } call;
		call.symbol = &__identifier("?invoke@Rva001BE220@@QAEXXZ");
		(this->*call.member)(first, second);
	}
};

class Gen_00283790
{
public:
	void bfmeDispatch( void *key );
};

// BFME model-condition mask: 320 bits in ten words.
template <int NUMBITS> class BitFlags
{
public:
	unsigned int m_bits[ ( NUMBITS + 31 ) / 32 ];
};
typedef BitFlags<320> ModelConditionFlags;

class ExperienceLevelData
{
public:
	char m_base[ 0x0c ];
	AsciiString m_name;
	Int m_requiredExperience;
	Int m_experienceAward;
	Int m_experienceAwardOwnGuysDie;
	_STL::vector<AsciiString> m_targetNames;
	_STL::vector<AsciiString> m_attributeModifiers;
	_STL::vector<AsciiString> m_levelUpFx;
	Int m_levelUpOCL;
	_STL::vector<UpgradeTemplate *> m_upgrades;
	ModelConditionFlags m_modelConditionState;
	char m_unmodelledSelectionDecal[ 0x30 ];
	Bool m_showLevelUpTint;
	char m_unmodelledTint[ 0x23 ];
	Int m_rank;
	Bool m_informUpdateModule;
	Bool m_singlePlayerOnly;
	Bool m_multiPlayerOnly;
	Int m_emotionType;
};

typedef char ExperienceLevelDataSizeMustBeD8[
	sizeof( ExperienceLevelData ) == 0xd8 ? 1 : -1];

class ExperienceTracker
{
public:
	void bfmeSetScalarIndex( Int index );
	void setExperience( Int value ) { m_experience = value; }

	char m_base[ 8 ];
	AsciiString m_name;
	Int m_unmodelled0c;
	Int m_experience;
	Int m_experienceAwardOwnGuysDie;
	char m_unmodelled18[ 8 ];
	Int m_scalarIndex;
};

#define OBJECT_TU_MEMBERS \
 ExperienceTracker *getExperienceTracker() { return m_experienceTracker; } \
 Bool applyAttributeModifier(const AsciiString &, Int); \
 void giveUpgrade(const UpgradeTemplate *); \
 Module *findModule(NameKeyType) const; \
 void clearAndSetModelConditionFlags(const ModelConditionFlags &, const ModelConditionFlags &); \
 void bfmeApplySpecialModelCondition(Int, const void *, Int);
#include "object.h"
// ?bfmeDoRY@BfmeItemRY@@QAEXPAX0@Z is pinned at 0x0002852E (symbols.csv), the five-byte ILT game/gen_small/thunks_019.cpp defines as ?j_0002852e@@YAXXZ (matched gen-thunk, route 0x001BE220); nothing defines the name.

#undef OBJECT_TU_MEMBERS

typedef _STL::hash_map<ObjectID, Object *, _STL::hash<ObjectID>,
	_STL::equal_to<ObjectID> > ObjectPtrHash;

class GameLogic
{
public:
	__forceinline Object *findObjectByID( ObjectID id )
	{
		if ( id == 0 )
			return 0;
		ObjectPtrHash::iterator it = m_objectHash.find( id );
		if ( it == m_objectHash.end() )
			return 0;
		return (*it).second;
	}

	char m_pad000[ 0x3c ];
	unsigned int m_frame;
	char m_pad040[ 0x70 ];
	ObjectPtrHash m_objectHash;
};

// Retail 0x012F0898 is ?TheGameLogic@@3PAVGameLogic@@A (data_rows.csv,
// GameLogic.cpp); TheBfmeGameLogic was only a pin nothing defines.
extern GameLogic *TheGameLogic;
#define TheBfmeGameLogic TheGameLogic

struct PendingExperienceLevel
{
	ObjectID m_objectID;
	ExperienceLevelData *m_level;
	Bool m_showEffect;
};

class ExperienceLevelSystem
{
public:
	virtual void update();

	char m_pad[ 0x18 ];
	_STL::list<PendingExperienceLevel> m_pending;
};

typedef void (ExperienceLevelSystem::*ExperienceLevelEffectCall)(
	ExperienceLevelData *, Object *);

union ExperienceLevelEffectCallValue
{
	void (*freeFunction)();
	ExperienceLevelEffectCall memberFunction;
};

class Gen0002B7F6
{
public:
	void call( ExperienceLevelData *level, Object *object, Bool showEffect );
};

void Gen0002B7F6::call( ExperienceLevelData *level, Object *object,
	Bool showEffect )
{
	for ( unsigned int index = 0;
		index < static_cast<unsigned int>(
			level->m_attributeModifiers.size() ); ++index )
	{
		object->applyAttributeModifier(
			level->m_attributeModifiers.begin()[ index ], -1 );
	}

	for ( unsigned int index = 0;
		index < static_cast<unsigned int>(
			level->m_upgrades.size() ); ++index )
	{
		const UpgradeTemplate *upgrade = level->m_upgrades.begin()[ index ];
		object->giveUpgrade( upgrade );
	}

	unsigned int frame = TheBfmeGameLogic->m_frame;
	if (showEffect && frame >= 10)
	{
		ExperienceLevelEffectCallValue effectCall;
		effectCall.freeFunction = __identifier("?rva0037dfd0@@YGXPAURva0037DFD0Container@@PAVObject@@@Z");
		(reinterpret_cast<ExperienceLevelSystem *>( this )
			->*effectCall.memberFunction)( level, object );
		((BfmeItemRY *)object)->bfmeDoRY( (void *)0xc7, (void *)0xf );
	}

	object->getExperienceTracker()->m_name = level->m_name;
	object->getExperienceTracker()->setExperience( level->m_experienceAward );
	object->getExperienceTracker()->m_experienceAwardOwnGuysDie =
		level->m_experienceAwardOwnGuysDie;
	++object->getExperienceTracker()->m_scalarIndex;
	object->getExperienceTracker()->bfmeSetScalarIndex( level->m_rank );

	unsigned int nonzero = 0;
	for ( unsigned int index = 0; index < 10; ++index )
	{
		if ( level->m_modelConditionState.m_bits[ index ] != 0 )
		{
			nonzero = 1;
			break;
		}
	}
	if ( nonzero != 0 )
	{
		ModelConditionFlags clear = {};
		object->clearAndSetModelConditionFlags( clear, level->m_modelConditionState );
	}

	Int trueValue = 1;
	if ( level->m_informUpdateModule )
	{
		static NameKeyType key = TheNameKeyGenerator->nameToKey(
			"BannerCarrierUpdate" );

		Module *module = object->findModule( key );
		if ( module != 0 )
			((Gen_00283790 *)module)->bfmeDispatch(
				reinterpret_cast<void *>( level->m_rank ) );
	}

	if ( level->m_emotionType != -1 )
		object->bfmeApplySpecialModelCondition( level->m_emotionType, 0, trueValue );
}
