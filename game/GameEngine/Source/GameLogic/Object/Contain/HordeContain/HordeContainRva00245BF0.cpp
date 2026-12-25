// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// stlport
// HordeContain, interface slot 28, retail 0x00245BF0. The method name stays
// address-qualified: no caller names it. It adds an object to a horde. A plain
// unit takes a free place, or the banner carrier's place. Another horde, or a
// unit the module data names, is combined with this one: a new horde object of
// the combined type takes over both member lists, the higher ranked banner
// carrier, the upgrades and the experience, and the old hordes are destroyed.
// The statements follow Open BFME 2's twin at 0x00473212. The two upgrade
// merges need their bodies visible: with them the compiler knows the local
// upgrade words do not escape and schedules the copy as retail does.
#include <list>
#include <bitset>
#include <algorithm>
#include "ascii_string.h"
#include "Common/LatchRestore.h"

class Object;
class Team;
class Matrix3D;
class ProductionUpdateInterface;
enum CommandSourceType { CMD_FROM_PLAYER = 0, CMD_FROM_SCRIPT, CMD_FROM_AI };

class ExperienceTracker
{
public:
	bool gainExpForLevel(int levels, bool canScale, bool feedback);
	int getLevel() const { return m_level; }
	unsigned char m_beforeLevel[0x28];
	int m_level;
};

class ThingTemplate
{
public:
	ThingTemplate *getFinalOverride();
	const ThingTemplate *getOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	void *m_vtable;
	ThingTemplate *m_nextOverride;
	unsigned char m_beforeName[0x20 - 8];
	AsciiString m_name;
	unsigned char m_beforeKindof[0xd4 - 0x24];
	unsigned int m_kindofD4;
};

struct Rva000FA140Source
{
	unsigned int m_word0;
	unsigned int m_word1;
	unsigned int m_word2;
	unsigned int m_word3;
	unsigned int m_word4;
	unsigned int m_word5;
};
struct Rva000F9F20
{
	__declspec(noinline) void merge(const Rva000F9F20 &other)
	{
		m_word0 |= other.m_word0;
		m_word1 |= other.m_word1;
		m_word2 |= other.m_word2;
		m_word3 |= other.m_word3;
		m_word4 |= other.m_word4;
		m_word5 |= other.m_word5;
	}
	unsigned int m_word0;
	unsigned int m_word1;
	unsigned int m_word2;
	unsigned int m_word3;
	unsigned int m_word4;
	unsigned int m_word5;
};
class Rva000FA140
{
public:
	__declspec(noinline) void merge(const Rva000FA140Source &other)
	{
		m_word0 |= other.m_word0;
		m_word1 |= other.m_word1;
		m_word2 |= other.m_word2;
		m_word3 |= other.m_word3;
		m_word4 |= other.m_word4;
		m_word5 |= other.m_word5;
	}

private:
	unsigned char m_unmodelled_000[0x224];
	unsigned int m_word0;
	unsigned int m_word1;
	unsigned int m_word2;
	unsigned int m_word3;
	unsigned int m_word4;
	unsigned int m_word5;
};
class Rva001BF2E0Source
{
public:
	void setAndNotify(int value);
};

enum KindOfType { KINDOF_HORDE = 0x6c };

#define THING_TU_MEMBERS void rva00132200(const Matrix3D *transform); \
	bool isKindOf(KindOfType kind) const; \
	const ThingTemplate *getTemplateFinal() const \
	{ \
		if (!m_template) \
			return 0; \
		return m_template->getOverride(); \
	}
#define OBJECT_TU_MEMBERS ProductionUpdateInterface *getProductionUpdateInterface(); \
	void *unidentified_001BFE20() const; \
	void setStatusBit(int bit, bool value); \
	Team *getTeam() const { return m_team; } \
	int notifyValue() const { return *(const int *)((const char *)this + 0x370); } \
	void setNotify(int v) { ((Rva001BF2E0Source *)this)->setAndNotify(v); } \
	void addUpgrades(const Rva000F9F20 &upgrades) \
	{ \
		((Rva000FA140 *)this)->merge(*(const Rva000FA140Source *)&upgrades); \
	} \
	const Matrix3D *getTransform() const { return (const Matrix3D *)&m_transform; } \
	const Rva000F9F20 &getUpgrades() const { return *(const Rva000F9F20 *)m_objectUpgradesCompleted; } \
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; }
#include "object.h"

template <int N> class BitFlags
{
public:
	_STL::bitset<N> bits;
};

class ThingFactory
{
public:
	ThingTemplate *findTemplate(const AsciiString &name);
	Object *create2(const ThingTemplate *t, Team *team) { BitFlags<86> m; memset(&m, 0, sizeof(m)); return newObject(t, team, m, 0); }
	Object *newObject(const ThingTemplate *tmpl, Team *team, const BitFlags<86> &status, unsigned int id);
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
	void destroyObject(Object *object);
	unsigned char m_pad00[0x90];
	bool getFlag90() const { return m_flag90; }
	void setFlag90(bool v) { m_flag90 = v; }
	bool m_flag90;
};

class Pathfinder
{
public:
	void addObjectToPathfindMap(Object *object);
};

class AI
{
public:
	unsigned char m_beforePathfinder[0xc];
	Pathfinder *pathfinder() const { return m_pathfinder; }
	Pathfinder *m_pathfinder;
};

class AICommandInterface
{
public:
	void rva001F1370(int value, CommandSourceType source);
	void *m_vtable;
};

extern ThingFactory *TheThingFactory;
extern GameLogic *TheGameLogic;
extern AI *TheAI;

typedef _STL::list<Object *> MemberList;

struct Rva00238740Entry
{
	AsciiString m_key;
	AsciiString m_replacement;
};
class Rva00238740Lookup
{
public:
	Rva00238740Entry *find(AsciiString name);
};
class Rva002459D0Owner
{
public:
	void rva002459d0(Object *object, int *slot, int index);
};

class Rva00245B20Owner
{
public:
	void rva00245B20(Object *object, int source, bool flag, bool sync);
};

struct HordeModuleData
{
	unsigned char pad[0x28c];
	unsigned char m_ordinaryNames[0x24];
	unsigned char m_bannerNames[0x20];
	bool m_matchNamed;
	AsciiString m_name;
};

class ProductionModule00245BF0
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
	virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
	virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13();
};

class HordePrimary00245BF0;
class ContainResult00245BF0
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
	virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
	virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31();
	virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
	virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39();
	virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
	virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
	virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51();
	virtual void slot52(); virtual void slot53(); virtual void slot54(); virtual void slot55();
	virtual void slot56(); virtual void slot57(); virtual void slot58(); virtual void slot59();
	virtual void slot60(); virtual void slot61(); virtual void slot62(); virtual void slot63();
	virtual void slot64(); virtual void slot65(); virtual void slot66(); virtual void slot67();
	virtual void slot68(); virtual void slot69(); virtual void slot70(); virtual void slot71();
	virtual void slot72(); virtual void slot73(); virtual void slot74(); virtual void slot75();
	virtual void slot76(); virtual void slot77(); virtual void slot78(); virtual void slot79();
	virtual void slot80(); virtual void slot81(); virtual void slot82(); virtual void slot83();
	virtual void slot84(); virtual void slot85(); virtual void slot86(); virtual void slot87();
	virtual void slot88(); virtual void slot89(); virtual void slot90(); virtual void slot91();
	virtual void slot92(); virtual void slot93(); virtual void slot94(); virtual void slot95();
	virtual void slot96(); virtual void slot97(); virtual void slot98(); virtual void slot99();
	virtual void slot100(); virtual void slot101(); virtual void slot102(); virtual void slot103();
	virtual void slot104(); virtual void slot105(); virtual void slot106(); virtual void slot107();
	virtual void slot108(); virtual void slot109(); virtual void slot110(); virtual void slot111();
	virtual void slot112(); virtual void slot113(); virtual void slot114(); virtual void slot115();
	virtual void slot116(); virtual void slot117(); virtual void slot118(); virtual void slot119();
	virtual void slot120(); virtual void slot121();
	virtual HordePrimary00245BF0 *slot122();
};

class ContainModule00245BF0
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
	virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
	virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25();
	virtual ContainResult00245BF0 *slot26();
};

class PrimaryVtable00245BF0
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
	virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
	virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19();
	virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
	virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27();
	virtual void slot28(); virtual void slot29();
	virtual void slot30(bool reset);
};

class HordeContain
{
public:
	virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
	virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
	virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11();
	virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
	virtual void slot16();
	virtual void slot17(MemberList *members);
	virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21();
	virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25();
	virtual bool slot26(Object *object, int slot, const void *names, bool flag);
	virtual void slot27();
	virtual Object *rva00245BF0(Object *object, const Object *source, bool flag);
	virtual void slot29(MemberList *members);
	virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33();
	virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37();
	virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
	virtual void slot42(); virtual void slot43();
	virtual void slot44(const unsigned int *upgrades, bool flag);
	virtual void slot45(); virtual void slot46(); virtual void slot47(); virtual void slot48();
	virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52();
	virtual void slot53(); virtual void slot54(); virtual void slot55(); virtual void slot56();
	virtual void slot57(); virtual void slot58(); virtual void slot59(); virtual void slot60();
	virtual void slot61(); virtual void slot62(); virtual void slot63(); virtual void slot64();
	virtual void slot65(); virtual void slot66(); virtual void slot67(); virtual void slot68();
	virtual void slot69(); virtual void slot70(); virtual void slot71(); virtual void slot72();
	virtual void slot73(); virtual void slot74(); virtual void slot75(); virtual void slot76();
	virtual void slot77(); virtual void slot78(); virtual void slot79(); virtual void slot80();
	virtual void slot81(); virtual void slot82(); virtual void slot83(); virtual void slot84();
	virtual void slot85(); virtual void slot86(); virtual void slot87(); virtual void slot88();
	virtual void slot89(); virtual void slot90(); virtual void slot91(); virtual void slot92();
	virtual void slot93(); virtual void slot94(); virtual void slot95(); virtual void slot96();
	virtual void slot97(); virtual void slot98(); virtual void slot99(); virtual void slot100();
	virtual void slot101(); virtual void slot102(); virtual void slot103(); virtual void slot104();
	virtual void slot105(); virtual void slot106(); virtual void slot107(); virtual void slot108();
	virtual void slot109(); virtual void slot110(); virtual void slot111(); virtual void slot112();

	Object *getObject() const { return *(Object **)((char *)this - 0xdc); }
	const HordeModuleData *getModuleData() const { return *(const HordeModuleData **)((char *)this - 0xe0); }
	void *getPrimary() { return (char *)this - 0xe4; }

	unsigned char m_pad04;
	bool m_transferring;
	unsigned char m_pad06[0x58 - 6];
	bool m_flag58;
	unsigned char m_pad59[0xd0 - 0x59];
	int m_ordinarySlot;
	int m_ordinaryIndex;
	int m_carrierID;
	unsigned char m_padDC[0x12c - 0xdc];
	bool m_suppress;
};

class HordePrimary00245BF0
{
public:
	void *m_vtable;
	unsigned char m_pad004[0xe4 - 4];
	HordeContain m_horde;
};
static inline bool &latchOf(HordeContain *horde) { return horde->m_suppress; }
static inline bool &suppressLatch(HordePrimary00245BF0 *horde) { return latchOf(&horde->m_horde); }

static inline const int &higher(const int &a, const int &b)
{
	if (a > b)
		return a;
	return b;
}

Object *HordeContain::rva00245BF0(Object *object, const Object *source, bool flag)
{
	const HordeModuleData *data = getModuleData();
	if (!object)
		return 0;
	if (object->m_containedBy)
		object = object->m_containedBy;
	if (!m_flag58)
		((PrimaryVtable00245BF0 *)getPrimary())->slot30(true);
	m_transferring = true;
	if (!object->m_containedBy && !(object->getTemplateFinal()->m_kindofD4 & 0x1000))
	{
		if (slot26(object, m_ordinarySlot, &data->m_ordinaryNames, false))
		{
			((Rva002459D0Owner *)getPrimary())->rva002459d0(object, &m_ordinarySlot, m_ordinaryIndex);
			return 0;
		}
		if (slot26(object, m_carrierID, &data->m_bannerNames, flag))
		{
			if (flag || getObject()->getExperienceTracker()->getLevel() <= 1)
			{
				((Rva00245B20Owner *)getPrimary())->rva00245B20(object, (int)source, flag, !m_suppress);
				return 0;
			}
		}
		if (!data->m_matchNamed)
			return 0;
	}
	if (!object->unidentified_001BFE20())
	{
		if (!data->m_matchNamed || data->m_name.compare(object->getTemplateFinal()->m_name) != 0)
			return 0;
	}
	Rva00238740Entry *entry = ((Rva00238740Lookup *)getPrimary())->find(object->getTemplateFinal()->m_name);
	if (!entry)
		return 0;
	AsciiString replacement(entry->m_replacement);
	const ThingTemplate *type = TheThingFactory->findTemplate(replacement);
	if (!type)
		return 0;
	Object *created;
	ProductionModule00245BF0 *production = (ProductionModule00245BF0 *)getObject()->getProductionUpdateInterface();
	if (production)
		production->slot13();
	production = (ProductionModule00245BF0 *)object->getProductionUpdateInterface();
	if (production)
		production->slot13();
	slot112();
	MemberList members;
	slot17(&members);
	Object *firstCarrier = TheGameLogic->findObjectByID(m_carrierID);
	Object *firstMember = 0;
	if (firstCarrier)
	{
		MemberList::iterator it = _STL::find(members.begin(), members.end(), firstCarrier);
		if (it != members.end())
			members.erase(it);
		if (!members.empty())
			firstMember = members.front();
	}
	Object *secondCarrier = 0;
	Object *secondMember = 0;
	if (object->isKindOf(KINDOF_HORDE))
	{
		HordePrimary00245BF0 *other = ((ContainModule00245BF0 *)object->m_contain)->slot26()->slot122();
		other->m_horde.slot112();
		other->m_horde.slot17(&members);
		secondCarrier = TheGameLogic->findObjectByID(other->m_horde.m_carrierID);
		if (secondCarrier)
		{
			MemberList::iterator it = _STL::find(members.begin(), members.end(), secondCarrier);
			if (it != members.end())
				members.erase(it);
			if (!members.empty())
				secondMember = members.back();
		}
	}
	else
	{
		if (object->m_ai)
			((AICommandInterface *)((char *)object->m_ai + 0x20))->rva001F1370(0, CMD_FROM_AI);
		members.push_back(object);
	}
	{
		BitFlags<86> status;
		created = TheThingFactory->newObject(type, getObject()->getTeam(), status, 0);
	}
	{
		const Matrix3D *transform = object->getTransform();
		created->rva00132200(transform);
	}
	TheAI->m_pathfinder->addObjectToPathfindMap(created);
	Rva000F9F20 upgrades;
	upgrades = getObject()->getUpgrades();
	upgrades.merge(object->getUpgrades());
	created->addUpgrades(upgrades);
	if (getObject()->m_status[2] & 0x100)
		created->setStatusBit(0x48, true);
	ContainModule00245BF0 *contain = (ContainModule00245BF0 *)created->m_contain;
	ContainResult00245BF0 *result = contain ? contain->slot26() : 0;
	if (!result)
	{
		TheGameLogic->destroyObject(created);
		return 0;
	}
	HordePrimary00245BF0 *combined = result->slot122();
	Object *carrier = 0;
	const Object *member = 0;
	if (firstCarrier && secondCarrier)
	{
		if (firstCarrier->getExperienceTracker()->getLevel() >= secondCarrier->getExperienceTracker()->getLevel())
		{
			carrier = firstCarrier;
			member = firstMember;
			TheGameLogic->destroyObject(secondCarrier);
		}
		else
		{
			carrier = secondCarrier;
			member = secondMember;
			TheGameLogic->destroyObject(firstCarrier);
		}
	}
	else if (firstCarrier)
	{
		carrier = firstCarrier;
		member = firstMember;
	}
	else if (secondCarrier)
	{
		carrier = secondCarrier;
		member = secondMember;
	}
	int ownLevel = getObject()->getExperienceTracker()->getLevel();
	int otherLevel = object->getExperienceTracker()->getLevel();
	int level = higher(ownLevel, otherLevel);
	int gain = level - 1;
	bool saved = TheGameLogic->getFlag90();
	TheGameLogic->setFlag90(false);
	created->getExperienceTracker()->gainExpForLevel(gain, true, false);
	created->setNotify(getObject()->notifyValue());
	if (carrier)
	{
		const Object *added = member;
		if (added)
		{
			LatchRestore<bool> restore(suppressLatch(combined), true);
			combined->m_horde.rva00245BF0(carrier, member, true);
		}
		else
			TheGameLogic->destroyObject(carrier);
	}
	combined->m_horde.slot29(&members);
	TheGameLogic->m_flag90 = saved;
	if (object->isKindOf(KINDOF_HORDE))
		TheGameLogic->destroyObject(object);
	TheGameLogic->destroyObject(getObject());
	combined->m_horde.slot44(created->m_objectUpgradesCompleted, false);
	return created;
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?findTemplate@ThingFactory@@QAEPAVThingTemplate@@ABVAsciiString@@@Z=?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")
#pragma comment(linker, "/alternatename:?getFinalOverride@ThingTemplate@@QAEPAV1@XZ=?getFinalOverride@Overridable@@QBEPBV1@XZ")
#pragma comment(linker, "/alternatename:?rva00245B20@Rva00245B20Owner@@QAEXPAVObject@@H_N1@Z=?rva00245b20@BfmeHordeContainOwner@@QAEXPAVObject@@H_NH@Z")
