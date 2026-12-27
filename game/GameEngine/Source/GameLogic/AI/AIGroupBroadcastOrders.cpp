// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB
// stlport
// Open-BFME: the AIGroup orders that walk the member list and hand the same
// instruction to every object in it.
//
//   ?groupSell@                             0x00150E90,  45 bytes
//   ?groupDoCommandButton@                  0x00150F00,  49 bytes
//   ?groupDoCommandButtonAtPosition@        0x00150F40,  54 bytes
//   ?groupDoCommandButtonAtObject@          0x00150F90,  54 bytes
//   ?setAttitude@                           0x00150FE0,  50 bytes
//   ?queueUpgrade@                          0x00151170, 146 bytes
//   ?groupSetEmoticon@                      0x001514C0,  58 bytes
//   ?groupOverrideSpecialPowerDestination@  0x00151510,  62 bytes
//
// Eight bodies, one loop. m_memberList is at this+0x04 and the walk is over the
// STLport sentinel node -- [this+4] is the node pointer, its next is begin,
// itself is end, and the member object is the node's payload at +0x08. Eight
// files each wrote that paragraph out; it is true of all eight and is stated
// once here.
//
// The bodies differ in two ways worth seeing together. Six take the plain
// `++i` walk; groupSell takes a copy of the iterator and advances BEFORE it acts,
// because selling an object removes it from the list it is walking. And most
// reach the member directly, while setAttitude, groupSetEmoticon and
// groupOverrideSpecialPowerDestination first ask the object for a sub-interface
// and skip the member when there is none.
//
// The eight declared Object eight ways and each was a slice of one class:
// nothing at all (groupSell), four ILT-pinned methods (queueUpgrade), a vptr
// chain ending at getDrawable on vtable+0x28 (groupSetEmoticon), and a flat
// 0x204-byte prefix with the AI pointer behind it (setAttitude). The last two
// look contradictory and are not -- the prefix simply swallows the vptr -- so
// the merged class carries the vtable slice AND the field, which is what says
// m_ai is at +0x204 rather than at "0x204 bytes in from wherever this starts".
//
// Three handoffs use the ledger-owned ILT identities. Their measured thiscall
// contracts consume three, four and four stack slots respectively; the upgrade
// predicate returns its bool in AL. The TU-local member views preserve those
// contracts without publishing the pin-only stand-in names.
#define _STLP_NO_EXCEPTIONS 1
#include <list>

#include "../../../Include/Common/ScalarTypes.h"


class AsciiString;
class CommandButton;
class Player;
struct Coord3D;

#include "../command_source_type.h"
#include "../../../Include/Common/Enums/AttitudeType.h"
enum SpecialPowerType { SPECIAL_INVALID = 0 };
#include "../../../Include/Common/Enums/UpgradeType.h"
enum CanMakeType { CANMAKE_QUEUE_FULL = 4 };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/Drawable.h
class Drawable
{
public:
	void setEmoticon(const AsciiString &name, Int duration);	// ILT 0x00001A3C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/AIUpdate.h
class AIUpdateInterface
{
public:
	void setAttitude(AttitudeType tude);			// ILT 0x00030553
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/SpecialPowerUpdateModule.h
class SpecialPowerUpdateInterface
{
public:
	virtual void unusedSlot00();
	virtual void unusedSlot01();
	virtual void unusedSlot02();
	virtual void unusedSlot03();
	virtual void unusedSlot04();
	virtual void setSpecialPowerOverridableDestination(const Coord3D *loc);	// vtable +0x14
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Upgrade.h
class UpgradeTemplate
{
public:
	UpgradeType getUpgradeType(void) const { return m_type; }

private:
	unsigned char m_unmodelled_000[4];
	UpgradeType m_type;					// +0x04
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Module/ProductionUpdate.h
class ProductionUpdateInterface
{
public:
	virtual void unusedSlot00();
	virtual CanMakeType canQueueUpgrade(const UpgradeTemplate *upgrade);		// vtable +0x04
	virtual void unusedSlot02();
	virtual void queueUpgrade(const UpgradeTemplate *upgrade, Bool bfmeFlag);	// vtable +0x0C
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	virtual void unusedSlot00();
	virtual void unusedSlot01();
	virtual void unusedSlot02();
	virtual void unusedSlot03();
	virtual void unusedSlot04();
	virtual void unusedSlot05();
	virtual void unusedSlot06();
	virtual void unusedSlot07();
	virtual void unusedSlot08();
	virtual void unusedSlot09();
	virtual Drawable *getDrawable(void) const;		// vtable +0x28

	void doCommandButtonAtObject(const CommandButton *commandButton, Object *targetObject, CommandSourceType commandSource, Bool bfmeFlag);	// ILT 0x00033AA0
	SpecialPowerUpdateInterface *findSpecialPowerWithOverridableDestinationActive(SpecialPowerType spType) const;	// ILT 0x00039766
	Player *getControllingPlayer(void) const;					// ILT 0x00020824
	Bool hasUpgrade(const UpgradeTemplate *upgrade) const;				// ILT 0x0000BA37
	Bool affectedByUpgrade(const UpgradeTemplate *upgrade) const;			// ILT 0x000077B6
	ProductionUpdateInterface *getProductionUpdateInterface(void);			// ILT 0x00003B52

	AIUpdateInterface *getAIUpdateInterface(void) { return m_ai; }

private:
	unsigned char m_unmodelled_004[0x204 - 4];
	AIUpdateInterface *m_ai;				// +0x204
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/BuildAssistant.h
class BuildAssistant
{
public:
	virtual void unusedSlot00();
	virtual void unusedSlot01();
	virtual void unusedSlot02();
	virtual void unusedSlot03();
	virtual void unusedSlot04();
	virtual void unusedSlot05();
	virtual void unusedSlot06();
	virtual void unusedSlot07();
	virtual void unusedSlot08();
	virtual void unusedSlot09();
	virtual void unusedSlot10();
	virtual void unusedSlot11();
	virtual void unusedSlot12();
	virtual void unusedSlot13();
	virtual void unusedSlot14();
	virtual void unusedSlot15();
	virtual void unusedSlot16();
	virtual void unusedSlot17();
	virtual void sellObject(Object *obj);			// vtable +0x48
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Upgrade.h
class UpgradeCenter {};

extern "C" void __identifier("?doCommandButton@Object@@QAEXPBVCommandButton@@W4CommandSourceType@@_N@Z")() throw(...);
extern "C" void __identifier("?doCommandButtonAtPosition@Object@@QAEXPBVCommandButton@@PBVCoord3D@@W4CommandSourceType@@_N@Z")() throw(...);
extern "C" void __identifier("?canAffordUpgrade@UpgradeCenter@@QBE_NPAVPlayer@@PBVUpgradeTemplate@@PBVThingTemplate@@_N@Z")() throw(...);

extern BuildAssistant *TheBuildAssistant;
extern UpgradeCenter *TheUpgradeCenter;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AI.h
class AIGroup
{
public:
	void groupSell(CommandSourceType commandSource);
	void groupDoCommandButton(const CommandButton *commandButton, CommandSourceType commandSource);
	void groupDoCommandButtonAtPosition(const CommandButton *commandButton, const Coord3D *position, CommandSourceType commandSource);
	void groupDoCommandButtonAtObject(const CommandButton *commandButton, Object *targetObject, CommandSourceType commandSource);
	void setAttitude(AttitudeType attitude);
	void queueUpgrade(const UpgradeTemplate *upgrade, Bool bfmeFlag);
	void groupSetEmoticon(const AsciiString &name, Int duration);
	void groupOverrideSpecialPowerDestination(SpecialPowerType specialPowerType, const Coord3D *destination, CommandSourceType commandSource);

private:
	unsigned char m_unmodelled_000[4];			// this+0x00, untouched
	_STL::list<Object *> m_memberList;			// this+0x04
};

// The only member that mutates the list it is walking, which is why it copies
// the iterator and advances before it acts.
void AIGroup::groupSell( CommandSourceType commandSource )
{
	_STL::list<Object *>::iterator i, thisIterator;
	Object *memberObject;

	for( i = m_memberList.begin(); i != m_memberList.end(); /*empty*/ )
	{

		// work off of 'thisIterator' as we may change the contents of this list
		thisIterator = i;
		++i;

		// get object
		memberObject = *thisIterator;

		// try to sell object
		TheBuildAssistant->sellObject( memberObject );

	}  // end for, i

}

// The reference's body with one BFME change: the per-object command carries a
// third argument, and this loop passes it zero -- the same shape the two
// AtPosition/AtObject loops below have, one argument narrower.
void AIGroup::groupDoCommandButton( const CommandButton *commandButton, CommandSourceType commandSource )
{
	_STL::list<Object *>::iterator i;
	Object *source;

	for( i = m_memberList.begin(); i != m_memberList.end(); ++i )
	{

		// get object
		source = *i;

		union {
			void (*raw)();
			void (Object::*member)(const CommandButton *, Int, Int);
		} handoff = { __identifier("?doCommandButton@Object@@QAEXPBVCommandButton@@W4CommandSourceType@@_N@Z") };
		(source->*handoff.member)( commandButton, commandSource, 0 );
	}  // end for, i
}

// The reference's body with one BFME change: the per-object command carries a
// fourth argument, and this loop passes it false. commandSource and position are loop
// invariant and live in ebx/ebp; the button is reloaded each turn because the
// call clobbers eax.
void AIGroup::groupDoCommandButtonAtPosition( const CommandButton *commandButton, const Coord3D *position, CommandSourceType commandSource )
{
	_STL::list<Object *>::iterator i;
	Object *source;

	for( i = m_memberList.begin(); i != m_memberList.end(); ++i )
	{

		// get object
		source = *i;

		union {
			void (*raw)();
			void (Object::*member)(const CommandButton *, const Coord3D *, CommandSourceType, Bool);
		} handoff = { __identifier("?doCommandButtonAtPosition@Object@@QAEXPBVCommandButton@@PBVCoord3D@@W4CommandSourceType@@_N@Z") };
		(source->*handoff.member)( commandButton, position, commandSource, false );
	}  // end for, i
}

void AIGroup::groupDoCommandButtonAtObject( const CommandButton *commandButton, Object *targetObject, CommandSourceType commandSource )
{
	_STL::list<Object *>::iterator i;
	Object *source;

	for( i = m_memberList.begin(); i != m_memberList.end(); ++i )
	{

		// get object
		source = *i;

		source->doCommandButtonAtObject( commandButton, targetObject, commandSource, false );
	}  // end for, i
}

void AIGroup::setAttitude( AttitudeType attitude )
{
	_STL::list<Object *>::iterator memberIterator;
	for( memberIterator = m_memberList.begin(); memberIterator != m_memberList.end(); ++memberIterator )
	{
		AIUpdateInterface *memberAIUpdate = (*memberIterator)->getAIUpdateInterface();
		if (memberAIUpdate)
		{
			memberAIUpdate->setAttitude( attitude );
		}
	}
}

// The reference's body with one BFME change carried all the way through: the
// method takes a second argument, and it is handed both to canAffordUpgrade --
// which grows to four arguments, the reference's FALSE staying last -- and to
// the production update's queueUpgrade. The reference's canProduceUpgrade check
// is gone.
void AIGroup::queueUpgrade( const UpgradeTemplate *upgrade, Bool bfmeFlag )
{
	if (!upgrade)
		return;

	_STL::list<Object *>::iterator memberIterator;
	for( memberIterator = m_memberList.begin(); memberIterator != m_memberList.end(); ++memberIterator )
	{
		Object *thisMember = (*memberIterator);
		union {
			void (*raw)();
			Bool (UpgradeCenter::*member)(Player *, const UpgradeTemplate *, Bool, Bool) const;
		} handoff = { __identifier("?canAffordUpgrade@UpgradeCenter@@QBE_NPAVPlayer@@PBVUpgradeTemplate@@PBVThingTemplate@@_N@Z") };
		if( ! (TheUpgradeCenter->*handoff.member)( thisMember->getControllingPlayer(), upgrade, bfmeFlag, false ) )
		{
			continue;
		}
		if( upgrade->getUpgradeType() == UPGRADE_TYPE_OBJECT )
		{
			if( thisMember->hasUpgrade( upgrade ) || !thisMember->affectedByUpgrade( upgrade ) )
				continue;
		}

		// producer must have a production update
		ProductionUpdateInterface *productionUpdate = thisMember->getProductionUpdateInterface();
		if( productionUpdate == 0 )
			continue;

		if ( productionUpdate->canQueueUpgrade( upgrade ) == CANMAKE_QUEUE_FULL )
			continue;

		// queue the upgrade "research"
		productionUpdate->queueUpgrade( upgrade, bfmeFlag );
	}
}

void AIGroup::groupSetEmoticon( const AsciiString &name, Int duration )
{
	_STL::list<Object *>::iterator memberIterator;
	for( memberIterator = m_memberList.begin(); memberIterator != m_memberList.end(); ++memberIterator )
	{
		Object *memberObject = (*memberIterator);
		Drawable *memberDrawable = memberObject->getDrawable();
		if( memberDrawable )
		{
			memberDrawable->setEmoticon( name, duration );
		}
	}
}

void AIGroup::groupOverrideSpecialPowerDestination( SpecialPowerType specialPowerType, const Coord3D *destination, CommandSourceType commandSource )
{
	_STL::list<Object *>::iterator memberIterator;
	for( memberIterator = m_memberList.begin(); memberIterator != m_memberList.end(); ++memberIterator )
	{
		Object *memberObject = (*memberIterator);
		if( memberObject )
		{
			SpecialPowerUpdateInterface *spuInterface = memberObject->findSpecialPowerWithOverridableDestinationActive( specialPowerType );
			if( spuInterface )
			{
				spuInterface->setSpecialPowerOverridableDestination( destination );
			}
		}
	}
}
