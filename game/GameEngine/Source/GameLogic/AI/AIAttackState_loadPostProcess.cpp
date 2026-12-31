// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// BFME AIAttackState::loadPostProcess, retail 0x0016F9E0.

#include "../../../Include/Common/ScalarTypes.h"

class Object;
class Team;
class Weapon;
#include "../../../Include/Common/Enums/WeaponSlotType.h"

#include "../../../../Libraries/Source/string/StringBase.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/AsciiString.h
#include "../../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

class Rva0016F9E0SourceLockShim
{
public:
	Bool isCurWeaponLocked() const;
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002443d@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?isCurWeaponLocked@Rva0016F9E0SourceLockShim@@QBE_NXZ=?j_0002443d@@YAXXZ")
};

class Rva0016F9E0WeaponNameShim
{
public:
	AsciiString getName() const;
	// Nothing defines this name; its pin is the five-byte ILT ?j_00027a48@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?getName@Rva0016F9E0WeaponNameShim@@QBE?AVAsciiString@@XZ=?j_00027a48@@YAXXZ")
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/StateMachine.h
class StateMachine
{
public:
	Object *getGoalObject();

	char m_unreconstructed_00[ 0x10 ];
	Object *m_owner;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	Weapon *getCurrentWeapon( WeaponSlotType *slot );

	Team *getTeam() const { return m_team; }

private:
	char m_unreconstructed_000[ 0x23C ];
	Team *m_team;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class Weapon
{
public:
	AsciiString getName() const;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/AIStateMachine.h
class AIAttackState
{
protected:
	// The virtual slot is inherited through State in retail.  Keeping it here
	// preserves the State subobject's machine pointer at +0x1C.
	virtual void loadPostProcess();

private:
	char m_statePrefix[ 0x18 ];
	StateMachine *m_machine;
      char m_attackFields[ 0x10 ];
	Team *m_victimTeam;
	char m_originalVictimPos[ 0x0C ];
	AsciiString m_lockedWeaponOnEnter;
};

// ?loadPostProcess@AIAttackState@@MAEXXZ
void AIAttackState::loadPostProcess()
{
	Object *victim = m_machine->getGoalObject();
	if (victim)
		m_victimTeam = victim->getTeam();

      Object *source = m_machine->m_owner;
      Rva0016F9E0SourceLockShim *lockSource =
          reinterpret_cast<Rva0016F9E0SourceLockShim *>( source );
      if (lockSource->isCurWeaponLocked())
      {
          if (source->getCurrentWeapon( 0 ))
          {
              m_lockedWeaponOnEnter =
                  reinterpret_cast<Rva0016F9E0WeaponNameShim *>(
                      source->getCurrentWeapon( 0 ))->getName();
          }
          else
          {
              m_lockedWeaponOnEnter.~AsciiString();
          }
      }
      else
      {
          m_lockedWeaponOnEnter.~AsciiString();
      }
}
