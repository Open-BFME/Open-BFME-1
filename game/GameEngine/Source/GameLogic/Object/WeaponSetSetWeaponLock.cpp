// ?setWeaponLock@WeaponSet@@QAE_NW4WeaponSlotType@@W4WeaponLockType@@@Z
// cl: /DNDEBUG /MD /EHsc
// WeaponSet::setWeaponLock, retail 0x001EBA30, 214 bytes.
//
// The body is Zero Hour's WeaponSet::setWeaponLock (Generals WeaponSet.cpp)
// with the BFME additions: the set keeps its owner's ObjectID at +0x34 and,
// once the lock is stored, moves the owner's three weapon-slot model conditions
// (bits 0x88, 0x89 and 0x8A) to the current slot. The three per-slot setters
// are one inlined helper; MSVC merges their common tail as retail does.

typedef int Int;
typedef bool Bool;
typedef unsigned int UnsignedInt;

enum ObjectID
{
	INVALID_ID = 0
};

enum WeaponSlotType
{
	PRIMARY_WEAPON = 0,
	SECONDARY_WEAPON = 1,
	TERTIARY_WEAPON = 2
};

enum WeaponLockType
{
	NOT_LOCKED = 0,
	LOCKED_TEMPORARILY = 1,
	LOCKED_PERMANENTLY = 2
};

template <int NUMBITS>
class BitFlags
{
public:
	enum BogusInitType
	{
		kInit = 0
	};

	BitFlags(BogusInitType, Int idx1, Int idx2, Int idx3);

private:
	UnsignedInt m_bits[10];
};

class Object
{
public:
	void clearModelConditionFlags(const BitFlags<304> &clear);
	void notifyModelConditionChanged();

	__forceinline void setModelConditionBit(Int bit)
	{
		UnsignedInt mask = 1 << (bit % 32);
		if ((m_modelConditions[bit / 32] & mask) == 0)
		{
			m_modelConditions[bit / 32] |= mask;
			notifyModelConditionChanged();
		}
	}

	unsigned char m_pad_00[0x110];
	UnsignedInt m_modelConditions[10];
};

class GameLogic
{
public:
	Object *findObjectByID(Int id);
};

extern GameLogic *TheGameLogic;

class Weapon
{
};

class Snapshot
{
public:
	virtual void crc();
	virtual void xfer();
	virtual void loadPostProcess();
};

class WeaponTemplateSet
{
};

class WeaponSet : public Snapshot
{
public:
	Bool setWeaponLock(WeaponSlotType weaponSlot, WeaponLockType lockType);

public:
	const WeaponTemplateSet *m_curWeaponTemplateSet;
	Weapon *m_weapons[4];
	WeaponSlotType m_curWeapon;
	WeaponLockType m_curWeaponLockedStatus;
	UnsignedInt m_filledWeaponSlotMask;
	Int m_totalAntiMask;
	UnsignedInt m_totalDamageTypeMask;
	Bool m_hasPitchLimit;
	Bool m_hasDamageWeapon;
	unsigned char m_pad_2e[0x34 - 0x2e];
	ObjectID m_objectId;
};

Bool WeaponSet::setWeaponLock(WeaponSlotType weaponSlot, WeaponLockType lockType)
{
	Object *owner = TheGameLogic->findObjectByID(m_objectId);

	if (lockType != NOT_LOCKED && m_weapons[weaponSlot] != 0)
	{
		if (lockType == LOCKED_PERMANENTLY)
		{
			m_curWeapon = weaponSlot;
			m_curWeaponLockedStatus = lockType;
		}
		else if (lockType == LOCKED_TEMPORARILY && m_curWeaponLockedStatus != LOCKED_PERMANENTLY)
		{
			m_curWeapon = weaponSlot;
			m_curWeaponLockedStatus = lockType;
		}

		if (owner)
			owner->clearModelConditionFlags(BitFlags<304>(BitFlags<304>::kInit, 0x88, 0x89, 0x8A));

		switch (m_curWeapon)
		{
			case PRIMARY_WEAPON:
				if (owner)
					owner->setModelConditionBit(0x88);
				break;
			case SECONDARY_WEAPON:
				if (owner)
					owner->setModelConditionBit(0x89);
				break;
			case TERTIARY_WEAPON:
				if (owner)
					owner->setModelConditionBit(0x8A);
				break;
		}
		return true;
	}
	return false;
}
