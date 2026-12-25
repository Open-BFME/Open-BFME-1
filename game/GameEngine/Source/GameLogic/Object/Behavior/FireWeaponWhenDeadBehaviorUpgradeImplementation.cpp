// cl: /DNDEBUG /MD /EHsc
// FireWeaponWhenDeadBehavior::upgradeImplementation at retail 0x001FBEB0: slot 9 of the UpgradeMux table
// 0x010A3F40, reached only through ILT 0x000455ED (its VA appears once in the image).
// FireWeaponWhenDeadBehavior's registered constructor 0x001FBC70 stores that table. Slot 9 is the
// upgradeImplementation call in UpgradeMux::attemptUpgrade (0x002D9AD0).
// Evidence: targets/game/reverse/identity_evidence/upgrademux-slot9-upgradeimplementation.md
// Zero Hour's FireWeaponWhenDeadBehavior.h defines this override with an empty
// body ("// nothing!"); retail is a single `ret`.

class FireWeaponWhenDeadBehavior
{
	friend void forceFireWeaponWhenDeadBehaviorUpgradeImplementation(FireWeaponWhenDeadBehavior *object);
protected:
	virtual void upgradeImplementation();
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in FireWeaponWhenDeadBehavior.cpp.
inline __declspec(noinline) void FireWeaponWhenDeadBehavior::upgradeImplementation()
{
	// nothing!
}

// ?forceFireWeaponWhenDeadBehaviorUpgradeImplementation@@YAXPAVFireWeaponWhenDeadBehavior@@@Z absent-from-retail
void forceFireWeaponWhenDeadBehaviorUpgradeImplementation(FireWeaponWhenDeadBehavior *object)
{
	object->FireWeaponWhenDeadBehavior::upgradeImplementation();
}
