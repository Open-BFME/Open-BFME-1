// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: WeaponStore constructor
// SubsystemInterface base, vtbl, zero three dwords at +8/+0xC/+0x10.
// Volatile stores keep vtbl before field zeros.

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/SubsystemInterface.h
class SubsystemInterface
{
public:
	SubsystemInterface();

protected:
	void *m_vtable;

private:
	unsigned int m_name;
};

// Weapon.cpp emits the vtable. Neither class is polymorphic in this view, so
// the constructor can store it by its real name.
extern "C" char __identifier("??_7WeaponStore@@6B@");
#define WeaponStore_vtbl __identifier("??_7WeaponStore@@6B@")

class WeaponStore : public SubsystemInterface
{
public:
	WeaponStore();

private:
	unsigned int m_a;
	unsigned int m_b;
	unsigned int m_c;
};

// ??0WeaponStore@@QAE@XZ
WeaponStore::WeaponStore()
{
	*reinterpret_cast<char *volatile *>(this) = &WeaponStore_vtbl;
	*reinterpret_cast<unsigned int volatile *>(&m_a) = 0;
	*reinterpret_cast<unsigned int volatile *>(&m_b) = 0;
	*reinterpret_cast<unsigned int volatile *>(&m_c) = 0;
}
