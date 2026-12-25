// cl: /DNDEBUG /MD /O2 /EHsc

#include "../../../Include/Common/ScalarTypes.h"


extern Real g_bfmeDefaultBU;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponBonus
{
public:
	Real m_field[6];
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Weapon.h
class WeaponBonusSet
{
	friend void *forceWeaponBonusSetApplyBonuses();
public:
	void bfmeApplyBonuses(UnsignedInt mask, WeaponBonus &bonus) const;

private:
	WeaponBonus m_bfmeBonuses[0x16];
};

// ?bfmeApplyBonuses@WeaponBonusSet@@QBEXIAAVWeaponBonus@@@Z
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in WeaponRva001E9FD0PrivateFire.cpp.
inline __declspec(noinline) void WeaponBonusSet::bfmeApplyBonuses(UnsignedInt mask, WeaponBonus &bonus) const
{
	if (mask != 0)
	{
		int one = 1;

		for (int i = 0; i < 0x16; ++i)
		{
			if (mask & (one << i))
			{
				for (int j = 0; j < 6; ++j)
					bonus.m_field[j] += m_bfmeBonuses[i].m_field[j] - g_bfmeDefaultBU;
			}
		}
	}
}

// ?forceWeaponBonusSetApplyBonuses@@YAPAXXZ absent-from-retail
void *forceWeaponBonusSetApplyBonuses()
{
	void (WeaponBonusSet::*function)(UnsignedInt, WeaponBonus &) const = &WeaponBonusSet::bfmeApplyBonuses;
	return *(void **)&function;
}
