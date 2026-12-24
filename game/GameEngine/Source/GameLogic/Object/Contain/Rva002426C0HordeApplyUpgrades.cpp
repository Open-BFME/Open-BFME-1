// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// stlport
// Body at 0x002426C0 (610 bytes, __thiscall, RET 8), on the horde contain's
// interface at +0xE4: looks up the upgrade of every set bit of a 192-bit mask,
// then gives each upgrade that affects an object to every contained object and
// every member id at +0x114. With a name, only members that carry it take part.
// No caller names the method, so the name is address-derived.
// Structure after the 0x00472444 body in Open-BFME-2.

#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <list>
#include <set>
#include <hash_map>
#include <vector>
#include <bitset>
#include "ascii_string.h"
#include "../../../../Include/Common/NameKeyType.h"

class UpgradeTemplate;

class Object
{
public:
	bool affectedByUpgrade(const UpgradeTemplate *upgradeT) const;
	void giveUpgrade(const UpgradeTemplate *upgradeT);
};

// The matched 0x0010A950 lookup (Rva0010A950UpgradeLookup.cpp).
class Rva0010A950UpgradeTemplate;
class Rva0010A950UpgradeCenter
{
public:
	const Rva0010A950UpgradeTemplate *findByKey(NameKeyType key) const;
};
class UpgradeCenter;
extern UpgradeCenter *TheUpgradeCenter;

typedef _STL::hash<unsigned int> ObjectIDHasher;
typedef _STL::equal_to<unsigned int> ObjectIDEqual;
typedef _STL::hash_map<unsigned int, Object *, ObjectIDHasher, ObjectIDEqual> ObjectPtrHash;

class GameLogic
{
public:
	__forceinline Object *findObjectByID(unsigned int id)
	{
		if (!id)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return it->second;
	}

private:
	char m_unmodelled000[0xB0];
	ObjectPtrHash m_objHash; // +0xB0
};
extern GameLogic *TheGameLogic;

typedef _STL::list<Object *> ContainedItemsList;
typedef _STL::vector<const UpgradeTemplate *> UpgradeTemplates;

// The contain itself; the name test is the matched 0x00242630.
class BfmeHordeContainRoster
{
public:
	bool bfmeMemberNameMatches(Object *member, const AsciiString &name);

	char m_unmodelled000[0x38];
	ContainedItemsList m_containList; // +0x38
};

struct Rva002426C0Mask
{
	bool test(int bit) const { return m_bits._Unchecked_test(bit); }
	_STL::bitset<192> m_bits;
};

// The interface at +0xE4 of the contain.
class Rva002426C0HordeInterface
{
public:
	void rva002426C0(const Rva002426C0Mask &mask, const AsciiString *name);

private:
	__forceinline BfmeHordeContainRoster *getContain()
	{
		return (BfmeHordeContainRoster *)((char *)this - 0xE4);
	}
	ContainedItemsList &getContainList() { return getContain()->m_containList; }

	char m_unmodelled000[0x30];
	_STL::set<unsigned int> m_memberIDs; // +0x30, contain +0x114
};

static __forceinline void giveUpgradesTo(Object *obj, const UpgradeTemplates &upgrades)
{
	for (unsigned int i = 0, count = upgrades.size(); i < count; ++i)
	{
		const UpgradeTemplate *upgrade = upgrades[i];
		if (obj->affectedByUpgrade(upgrade))
			obj->giveUpgrade(upgrade);
	}
}

void Rva002426C0HordeInterface::rva002426C0(const Rva002426C0Mask &mask, const AsciiString *name)
{
	ContainedItemsList::iterator it = getContainList().begin();
	UpgradeTemplates upgrades;
	for (int i = 0; i < 192; ++i)
	{
		if (mask.test(i))
		{
			const UpgradeTemplate *upgrade =
			    (const UpgradeTemplate *)((Rva0010A950UpgradeCenter *)TheUpgradeCenter)
			        ->findByKey((NameKeyType)i);
			upgrades.push_back(upgrade);
		}
	}

	while (it != getContainList().end())
	{
		Object *obj = *it;
		if (name && !getContain()->bfmeMemberNameMatches(obj, *name))
		{
			++it;
			continue;
		}
		giveUpgradesTo(obj, upgrades);
		++it;
	}

	for (_STL::set<unsigned int>::iterator id = m_memberIDs.begin(); id != m_memberIDs.end(); ++id)
	{
		Object *obj = TheGameLogic->findObjectByID(*id);
		if (name && !getContain()->bfmeMemberNameMatches(obj, *name))
			continue;
		giveUpgradesTo(obj, upgrades);
	}
}
