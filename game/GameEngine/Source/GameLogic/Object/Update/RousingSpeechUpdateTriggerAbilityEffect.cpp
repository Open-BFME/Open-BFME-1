// ?triggerAbilityEffect@RousingSpeechUpdate@@MAEXXZ
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/Libraries/Source/WWVegas/WWLib
// stlport
//
// RousingSpeechUpdate::triggerAbilityEffect, retail 0x00265510, 558 bytes.
// Retail's thunk table confirms the name (primary slot 15); the shape follows
// the Open BFME 2 version of the same method.
//
// It collects the units in range, gives each of them every attribute modifier
// of the module data together with the rousing speech model condition and the
// optional effect, and with the level-up option also raises them and the units
// they contain by one level.

#include <list>
#include <vector>
#include <hash_map>
#include <bitset>
#include "ascii_string.h"

#include "../../../../Include/Common/ScalarTypes.h"

typedef Int ObjectID;
const ObjectID INVALID_ID = 0;

// Retail model condition bit; the original constant name is not known.
const Int MODELCONDITION_ROUSED = 191;

class Object;

class ExperienceTracker
{
public:
	bool gainExpForLevel( Int levels, bool canScaleForBonus, bool provideFeedback );
};

typedef void (__cdecl *ContainIterateFunc)( Object *obj, void *userData );
void __cdecl rousingContainedLevelAt00264AF0( Object *object, void *userData );

class ContainModuleInterface
{
public:
#define CONTAIN_SLOT(N) virtual void slot##N();
	CONTAIN_SLOT(00) CONTAIN_SLOT(01) CONTAIN_SLOT(02) CONTAIN_SLOT(03)
	CONTAIN_SLOT(04) CONTAIN_SLOT(05) CONTAIN_SLOT(06) CONTAIN_SLOT(07)
	CONTAIN_SLOT(08) CONTAIN_SLOT(09) CONTAIN_SLOT(10) CONTAIN_SLOT(11)
	CONTAIN_SLOT(12) CONTAIN_SLOT(13) CONTAIN_SLOT(14) CONTAIN_SLOT(15)
	CONTAIN_SLOT(16) CONTAIN_SLOT(17) CONTAIN_SLOT(18) CONTAIN_SLOT(19)
	CONTAIN_SLOT(20) CONTAIN_SLOT(21) CONTAIN_SLOT(22) CONTAIN_SLOT(23)
	CONTAIN_SLOT(24) CONTAIN_SLOT(25) CONTAIN_SLOT(26) CONTAIN_SLOT(27)
	CONTAIN_SLOT(28) CONTAIN_SLOT(29) CONTAIN_SLOT(30) CONTAIN_SLOT(31)
	CONTAIN_SLOT(32) CONTAIN_SLOT(33) CONTAIN_SLOT(34) CONTAIN_SLOT(35)
	CONTAIN_SLOT(36) CONTAIN_SLOT(37) CONTAIN_SLOT(38) CONTAIN_SLOT(39)
	CONTAIN_SLOT(40) CONTAIN_SLOT(41) CONTAIN_SLOT(42) CONTAIN_SLOT(43)
	CONTAIN_SLOT(44) CONTAIN_SLOT(45) CONTAIN_SLOT(46) CONTAIN_SLOT(47)
	CONTAIN_SLOT(48) CONTAIN_SLOT(49) CONTAIN_SLOT(50) CONTAIN_SLOT(51)
	CONTAIN_SLOT(52) CONTAIN_SLOT(53) CONTAIN_SLOT(54) CONTAIN_SLOT(55)
	CONTAIN_SLOT(56) CONTAIN_SLOT(57) CONTAIN_SLOT(58) CONTAIN_SLOT(59)
	CONTAIN_SLOT(60) CONTAIN_SLOT(61) CONTAIN_SLOT(62)
	virtual void iterateContained( ContainIterateFunc func, void *userData, Bool reverse );
#undef CONTAIN_SLOT
};

class Object
{
public:
	bool applyAttributeModifier( const AsciiString &name, Int duration );
	void notifyModelConditionChanged();

	ObjectID getID() const { return m_id; }
	ContainModuleInterface *getContain() const { return m_contain; }
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; }

	void setModelCondition( Int bit )
	{
		if( !m_modelConditionFlags.test( bit ) )
		{
			m_modelConditionFlags.set( bit );
			notifyModelConditionChanged();
		}
	}

	unsigned char m_00_to_74[0x74];
	ObjectID m_id;									// +0x74
	unsigned char m_78_to_110[0x110 - 0x78];
	_STL::bitset<320> m_modelConditionFlags;		// +0x110
	unsigned char m_138_to_1fc[0x1fc - 0x138];
	ContainModuleInterface *m_contain;				// +0x1fc
	unsigned char m_200_to_210[0x210 - 0x200];
	ExperienceTracker *m_experienceTracker;			// +0x210
	unsigned char m_214_to_360[0x360 - 0x214];
	ObjectID m_rousingSpeakerID;					// +0x360
};

class FXList
{
public:
	bool bfmeIsBlocked() const;
	void doFXObj( const Object *primary, const Object *secondary ) const;

	static void doFXObj( const FXList *fx, const Object *primary, const Object *secondary )
	{
		if( fx && !fx->bfmeIsBlocked() )
			fx->doFXObj( primary, secondary );
	}
};

typedef _STL::hash_map<Int, Object *, _STL::hash<Int>, _STL::equal_to<Int> > ObjectPtrHash;

class GameLogic
{
public:
	Object *findObjectByID( ObjectID id )
	{
		if( id == INVALID_ID )
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find( id );
		if( it == m_objHash.end() )
			return 0;
		return (*it).second;
	}

private:
	unsigned char m_00_to_b0[0xb0];
	ObjectPtrHash m_objHash;						// +0xb0
};

extern GameLogic *TheGameLogic;

class RousingSpeechUpdateModuleData
{
public:
	unsigned char m_00_to_264[0x264];
	const FXList *m_fxList;							// +0x264
	unsigned char m_268_to_270[0x270 - 0x268];
	_STL::vector<AsciiString> m_modifiers;			// +0x270
	Bool m_levelUp;									// +0x27c
};

// Address-derived names of the two methods called on this same object:
// SpecialAbilityUpdate::triggerAbilityEffect and the target search.
class Rva0025EF90Owner
{
public:
	void callAt002A9850();
};

class Rva00265150Owner
{
public:
	void callAt00265150();
};

class RousingSpeechUpdate
{
protected:
	virtual void triggerAbilityEffect();

private:
	const RousingSpeechUpdateModuleData *getRousingSpeechUpdateModuleData() const { return m_moduleData; }
	Object *getObject() const { return m_object; }

	const RousingSpeechUpdateModuleData *m_moduleData;	// +0x04
	Object *m_object;								// +0x08
	unsigned char m_0c_to_e8[0xe8 - 0x0c];
	_STL::list<ObjectID> m_affectedIDs;				// +0xe8
};

void RousingSpeechUpdate::triggerAbilityEffect()
{
	const RousingSpeechUpdateModuleData *data = getRousingSpeechUpdateModuleData();

	((Rva0025EF90Owner *)this)->callAt002A9850();
	((Rva00265150Owner *)this)->callAt00265150();
	if( m_affectedIDs.empty() )
		return;

	_STL::vector<AsciiString> modifiers( data->m_modifiers );
	for( _STL::vector<AsciiString>::const_iterator modifier = modifiers.begin(); modifier != modifiers.end(); ++modifier )
	{
		for( _STL::list<ObjectID>::iterator it = m_affectedIDs.begin(); it != m_affectedIDs.end(); ++it )
		{
			Object *target = TheGameLogic->findObjectByID( *it );
			if( target )
			{
				target->applyAttributeModifier( *modifier, -1 );
				target->setModelCondition( MODELCONDITION_ROUSED );
				target->m_rousingSpeakerID = getObject()->getID();
				FXList::doFXObj( data->m_fxList, target, 0 );
			}
		}
	}

	if( data->m_levelUp )
	{
		for( _STL::list<ObjectID>::iterator it = m_affectedIDs.begin(); it != m_affectedIDs.end(); ++it )
		{
			Object *target = TheGameLogic->findObjectByID( *it );
			if( target )
				target->getExperienceTracker()->gainExpForLevel( 1, true, false );

			// Retail reads the contain module without testing the object.
			ContainModuleInterface *contain = target->getContain();
			if( contain )
				contain->iterateContained( rousingContainedLevelAt00264AF0, 0, true );
		}
	}
}
