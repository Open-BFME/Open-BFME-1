// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS
// stlport
// Open-BFME: HordeGarrisonContain die-interface callback, retail 0x00249820
// (409 bytes, RET 4 at +0x196, INT3 after).
//
// Owner and slot (identity_evidence/diemodule-slot0-container-ondie.md):
// ??0HordeGarrisonContain (0x00248F90) installs the die table VA 0x010AFB20
// at complete-object +0x28; its only slot is ILT 0x000097B9 -> 0x00249820.
// ContestableContain inherits the slot. That proof keeps the address-derived
// method name; the receiver is the die subobject (complete+0x28), so the
// callback is declared here as the override of the die interface's slot 0.
//
// Offsets read from this body: the contain list at complete+0x38 (die+0x10,
// copied through the list<Object*> copy constructor at ILT 0x000385F5), the
// +0x20 ContainModuleInterface subobject (slot +0x6C orderAllPassengersToExit,
// slot +0x90 removeFromContain), Object::m_contain at +0x1FC, and the readiness
// predicate Rva00221540::isReady called on the complete object.  The contain
// slot +0x68 and the horde slot +0xEC are spelled as in the matched
// ScriptActions_KillHordeMembers.cpp (0x002FD610), which walks the same pair.
// Object::kill() is pushed as (8, 0): BFME DAMAGE_UNRESISTABLE, DEATH_NORMAL.
//
// Codegen note: the list<Object*> assignment template stays visible in this
// unit (no declaration-only specialization).  Retail keeps the local member
// list's header node in EDI across the out-of-line assignment call and drops
// the zero store of the inline list constructor; a declaration-only
// operator= specialization reloads the header from the frame each time
// (433 bytes, 300 differing).

#include <list>

#include "../../command_source_type.h"

typedef bool Bool;
typedef int Int;

class Object;
class DamageInfo;

typedef _STL::list<Object *> ContainedItemsList;

// Retail 0x00221540 (Rva00221540Ready.cpp): returns int, tested as a byte.
class Rva00221540
{
public:
	Int isReady();
};

class HordeContainInterface
{
public:
#define HORDE_SLOT(N) virtual void hordeSlot##N() = 0;
	HORDE_SLOT(00) HORDE_SLOT(01) HORDE_SLOT(02) HORDE_SLOT(03)
	HORDE_SLOT(04) HORDE_SLOT(05) HORDE_SLOT(06) HORDE_SLOT(07)
	HORDE_SLOT(08) HORDE_SLOT(09) HORDE_SLOT(10) HORDE_SLOT(11)
	HORDE_SLOT(12) HORDE_SLOT(13) HORDE_SLOT(14) HORDE_SLOT(15)
	HORDE_SLOT(16) HORDE_SLOT(17) HORDE_SLOT(18) HORDE_SLOT(19)
	HORDE_SLOT(20) HORDE_SLOT(21) HORDE_SLOT(22) HORDE_SLOT(23)
	HORDE_SLOT(24) HORDE_SLOT(25) HORDE_SLOT(26) HORDE_SLOT(27)
	HORDE_SLOT(28) HORDE_SLOT(29) HORDE_SLOT(30) HORDE_SLOT(31)
	HORDE_SLOT(32) HORDE_SLOT(33) HORDE_SLOT(34) HORDE_SLOT(35)
	HORDE_SLOT(36) HORDE_SLOT(37) HORDE_SLOT(38) HORDE_SLOT(39)
	HORDE_SLOT(40) HORDE_SLOT(41) HORDE_SLOT(42) HORDE_SLOT(43)
	HORDE_SLOT(44) HORDE_SLOT(45) HORDE_SLOT(46) HORDE_SLOT(47)
	HORDE_SLOT(48) HORDE_SLOT(49) HORDE_SLOT(50) HORDE_SLOT(51)
	HORDE_SLOT(52) HORDE_SLOT(53) HORDE_SLOT(54) HORDE_SLOT(55)
	HORDE_SLOT(56) HORDE_SLOT(57) HORDE_SLOT(58)
#undef HORDE_SLOT
	virtual const ContainedItemsList &getMemberList() = 0;			// +0xEC
};

class ContainModuleInterface
{
public:
#define CONTAIN_SLOT(N) virtual void containSlot##N() = 0;
	CONTAIN_SLOT(00) CONTAIN_SLOT(01) CONTAIN_SLOT(02) CONTAIN_SLOT(03)
	CONTAIN_SLOT(04) CONTAIN_SLOT(05) CONTAIN_SLOT(06) CONTAIN_SLOT(07)
	CONTAIN_SLOT(08) CONTAIN_SLOT(09) CONTAIN_SLOT(10) CONTAIN_SLOT(11)
	CONTAIN_SLOT(12) CONTAIN_SLOT(13) CONTAIN_SLOT(14) CONTAIN_SLOT(15)
	CONTAIN_SLOT(16) CONTAIN_SLOT(17) CONTAIN_SLOT(18) CONTAIN_SLOT(19)
	CONTAIN_SLOT(20) CONTAIN_SLOT(21) CONTAIN_SLOT(22) CONTAIN_SLOT(23)
	CONTAIN_SLOT(24) CONTAIN_SLOT(25)
	virtual HordeContainInterface *getHordeContainInterface() = 0;		// +0x68
	virtual void orderAllPassengersToExit(CommandSourceType commandSource) = 0;	// +0x6C
	CONTAIN_SLOT(28) CONTAIN_SLOT(29) CONTAIN_SLOT(30) CONTAIN_SLOT(31)
	CONTAIN_SLOT(32) CONTAIN_SLOT(33) CONTAIN_SLOT(34) CONTAIN_SLOT(35)
#undef CONTAIN_SLOT
	virtual void removeFromContain(Object *object, Bool exposeStealthUnits) = 0;	// +0x90
};

enum DamageType { DAMAGE_UNRESISTABLE = 8 };
enum DeathType { DEATH_NORMAL = 0 };

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameLogic/Object.h
class Object
{
public:
	ContainModuleInterface *getContain() const { return m_contain; }
	void kill(DamageType damageType = DAMAGE_UNRESISTABLE, DeathType deathType = DEATH_NORMAL);

private:
	unsigned char m_unreconstructed_000[0x1fc];
	ContainModuleInterface *m_contain;	// +0x1FC
};

// The 0x20-byte module head (primary vtable at +0x00).
class BfmeRva249820ModuleHead
{
public:
	virtual void slot00();

private:
	unsigned char m_unreconstructed_04[0x20 - 0x04];
};

// The interface subobject at +0x24, between the contain and die interfaces.
class BfmeRva249820Iface24
{
public:
	virtual void slot00();
};

// The one-method die interface at complete-object +0x28.
class BfmeRva249820DieInterface
{
public:
	virtual void Rva00249820(const DamageInfo *damageInfo) = 0;
};

class HordeGarrisonContain : public BfmeRva249820ModuleHead, public ContainModuleInterface,
	public BfmeRva249820Iface24, public BfmeRva249820DieInterface
{
public:
	virtual void Rva00249820(const DamageInfo *damageInfo);

private:
	unsigned char m_unreconstructed_2C[0x38 - 0x2C];
	ContainedItemsList m_containList;	// +0x38
};

// ?Rva00249820@HordeGarrisonContain@@UAEXPBVDamageInfo@@@Z
void HordeGarrisonContain::Rva00249820(const DamageInfo *)
{
	if ((reinterpret_cast<Rva00221540 *>(this)->isReady() & 0xff) != 0)
	{
		ContainedItemsList members;
		ContainedItemsList riders(m_containList);
		for (ContainedItemsList::iterator it = riders.begin(); it != riders.end(); ++it)
		{
			Object *rider = *it;
			ContainModuleInterface *contain;
			HordeContainInterface *horde;
			if (rider && (contain = rider->getContain()) != 0 && (horde = contain->getHordeContainInterface()) != 0)
			{
				members = horde->getMemberList();
				for (ContainedItemsList::iterator m = members.begin(); m != members.end(); ++m)
				{
					removeFromContain(*m, false);
					(*m)->kill();
				}
			}
			else
			{
				removeFromContain(*it, false);
				(*it)->kill();
			}
		}
	}
	else
	{
		orderAllPassengersToExit(CMD_FROM_AI);
	}
}
