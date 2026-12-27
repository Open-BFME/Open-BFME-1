// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHs-c-
// Open-BFME5: BFME's WeaponSet has four weapon slots, placing its current
// lock state at WeaponSet+0x1c rather than Zero Hour's three-slot offset.

#include "../../../Include/Common/ScalarTypes.h"

extern "C" void __identifier("?m@Gen_001eaf40@@QAEHXZ")() throw(...);
class BFMEWeaponSetLockShim
{
public:
	__forceinline int getCurWeaponLockedStatus() const
	{
		union { void (*symbol)(); int (BFMEWeaponSetLockShim::*member)() const; } call;
		call.symbol = &__identifier("?m@Gen_001eaf40@@QAEHXZ");
		return (this->*call.member)();
	}
// Nothing defines this name; its pin is the five-byte ILT ?j_000201e4@@YAXXZ
// (game/gen_small/thunks_015.cpp, matched gen-thunk, target 0x005eaf40), so bind it there.

};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	Bool isCurWeaponLocked() const;
};

// ?isCurWeaponLocked@Object@@QBE_NXZ
Bool Object::isCurWeaponLocked() const
{
	const BFMEWeaponSetLockShim *weaponSet =
		reinterpret_cast<const BFMEWeaponSetLockShim *>(
			reinterpret_cast<const char *>(this) + 0x264);

	if (weaponSet->getCurWeaponLockedStatus())
		return true;
	return false;
}
