// cl: /DNDEBUG /MD /EHs-c- /Igame/GameEngine/Source/Common/System
//
// BFME retail's primary FireWeaponWhenDamagedBehavior vtable is at VA
// 0x010A3F04.  Its name slot reaches the literal
// "FireWeaponWhenDamagedBehavior", and its xfer slot reaches RVA 0x001FB270.
// The BFME body deliberately orders the base transfers before its light-CRC
// early-out and version transfer; that differs from the later ZH source.

#include "../../../../../Libraries/Source/xfer/xfer.h"
#include "snapshot.h"

#include "../../../../Include/Common/ScalarTypes.h"

class DamageInfo;
#include "../../../../Include/Common/Enums/BodyDamageType.h"




class Weapon : public Snapshot
{
};

class UpdateModule
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	unsigned char m_bfmeStorage[0x1C];
};

class UpgradeMux
{
protected:
	virtual void upgradeMuxXfer(Xfer *xfer);

private:
	Bool m_upgradeExecuted;
	unsigned char m_bfmePad[3];
};

class BfmeSeedTarget;

class Gen_002D9B90
{
public:
	void bfmeSeed(BfmeSeedTarget *target);
};

class DamageModuleInterface
{
public:
	virtual void onDamage(DamageInfo *damageInfo) = 0;
	virtual void onHealing(DamageInfo *damageInfo) = 0;
	virtual void onBodyDamageStateChange(const DamageInfo *damageInfo,
		BodyDamageType oldState, BodyDamageType newState) = 0;
};

class FireWeaponWhenDamagedBehavior : public UpdateModule,
	public UpgradeMux,
	public DamageModuleInterface
{
protected:
	virtual void xfer(Xfer *xfer);

private:
	Weapon *m_reactionWeaponPristine;
	Weapon *m_reactionWeaponDamaged;
	Weapon *m_reactionWeaponReallyDamaged;
	Weapon *m_reactionWeaponRubble;
	Weapon *m_continuousWeaponPristine;
	Weapon *m_continuousWeaponDamaged;
	Weapon *m_continuousWeaponReallyDamaged;
	Weapon *m_continuousWeaponRubble;
};

extern void j_000044c1();

// ?xfer@FireWeaponWhenDamagedBehavior@@MAEXPAVXfer@@@Z
void FireWeaponWhenDamagedBehavior::xfer(Xfer *xfer)
{
	// retail calls UpdateModule::xfer through ILT 0x000044C1
	union { void (*raw)(); void (UpdateModule::*method)(Xfer *); } base;
	base.raw = j_000044c1;
	(static_cast<UpdateModule *>(this)->*base.method)(xfer);
	reinterpret_cast<Gen_002D9B90 *>(reinterpret_cast<char *>(this) + 0x20)->bfmeSeed(
		reinterpret_cast<BfmeSeedTarget *>(xfer));
	if (xfer->IsLightCRC())
		return;

	Xfer::Version version;
	version.data[0] = 1;
	version.data[1] = 1;
	*xfer == version;

	Bool weaponPresent = m_reactionWeaponPristine != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_reactionWeaponPristine;

	weaponPresent = m_reactionWeaponDamaged != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_reactionWeaponDamaged;

	weaponPresent = m_reactionWeaponReallyDamaged != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_reactionWeaponReallyDamaged;

	weaponPresent = m_reactionWeaponRubble != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_reactionWeaponRubble;

	weaponPresent = m_continuousWeaponPristine != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_continuousWeaponPristine;

	weaponPresent = m_continuousWeaponDamaged != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_continuousWeaponDamaged;

	weaponPresent = m_continuousWeaponReallyDamaged != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_continuousWeaponReallyDamaged;

	weaponPresent = m_continuousWeaponRubble != 0;
	*xfer == weaponPresent;
	if (weaponPresent)
		*xfer == *m_continuousWeaponRubble;
}
