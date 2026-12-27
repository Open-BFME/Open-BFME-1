// ?bfmeComputeStatus@Weapon@@ABE?AW4WeaponStatus@@PA_N@Z
// Weapon::bfmeComputeStatus, retail RVA 0x001E5550 (208 bytes).
// Identity is proven by the named Weapon callers and the adjacent landed
// Weapon methods.  The barrier is compiler-only: it preserves the retail
// shared READY return block without adding an instruction.
// cl: /O2 /Ob0 /DNDEBUG /MD

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// 0x0001b9a0 is the ILT the retail body calls for its ammo-readiness test;
// it is named here directly instead of through a linker alias.
extern "C" void __identifier("?bfmeGoFBD@BfmeThingFBD@@QAE_NXZ")();

#include "../../../Include/Common/ScalarTypes.h"


enum WeaponStatus
{
	READY_TO_FIRE = 0,
	OUT_OF_AMMO = 1,
	PRE_ATTACK = 4,
	BFME_STATUS_5 = 5
};

class GameLogic
{
public:
	unsigned char m_pad[0x3c];
	UnsignedInt m_frame;
};

extern GameLogic *TheGameLogic;

class BfmeHostERT
{
public:
	char bfmeQueryERT();
	int m_bfmeIndexERT;
};
typedef BfmeHostERT BfmeAmmoDescriptor;

class WeaponTemplate
{
public:
	unsigned char m_pad00[0x68];
	int m_flag68;
	unsigned char m_pad6c[0x4e8 - 0x6c];
	BfmeAmmoDescriptor m_ammo;
};

class Weapon
{
public:
	virtual void unused();
	UnsignedInt getRemainingAmmo(Bool countReloadingAsEmpty) const;

private:
	WeaponStatus bfmeComputeStatus(Bool *valid) const;

	WeaponTemplate *m_template;
	unsigned char m_pad08[0x08];
	WeaponStatus m_status;
	unsigned char m_pad14[4];
	UnsignedInt m_whenWeCanFireAgain;
	UnsignedInt m_whenPreAttackFinished;
	UnsignedInt m_whenStatus5;
};

WeaponStatus Weapon::bfmeComputeStatus(Bool *valid) const
{
	UnsignedInt now = TheGameLogic->m_frame;
	if (now < m_whenPreAttackFinished)
	{
		if (valid)
			*valid = false;
		return PRE_ATTACK;
	}
	if (now < m_whenStatus5)
	{
		if (valid)
			*valid = false;
		return BFME_STATUS_5;
	}

	WeaponTemplate *tmpl = m_template;
	int flag = tmpl->m_flag68;
	if (flag >= 0)
	{
		if (now < m_whenWeCanFireAgain)
		{
			if (!tmpl->m_ammo.bfmeQueryERT())
				return m_status;
		}

		if (getRemainingAmmo(false) > 0)
		{
			_ReadWriteBarrier();
			return READY_TO_FIRE;
		}
		if (now < m_whenWeCanFireAgain)
			return OUT_OF_AMMO;
		WeaponTemplate *templateForAmmo = m_template;
		typedef Bool (Weapon::*AmmoReadyFn)() const;
		union { void (*fn)(); AmmoReadyFn call; } ammoReady = { __identifier("?bfmeGoFBD@BfmeThingFBD@@QAE_NXZ") };
		if (!templateForAmmo->m_ammo.bfmeQueryERT() || !(this->*ammoReady.call)())
			return OUT_OF_AMMO;
		return READY_TO_FIRE;
	}

	if (now < m_whenWeCanFireAgain)
	{
		if (!tmpl->m_ammo.bfmeQueryERT())
			return m_status;
	}

	return getRemainingAmmo(false) > 0 ? READY_TO_FIRE : OUT_OF_AMMO;
}
