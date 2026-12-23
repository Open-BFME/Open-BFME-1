// cl: /O2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/GameLogic/Object
// stlport
// HordeContain, interface slot 115, retail 0x00247FD0. The method name stays
// address-qualified: no caller names it. It splits a horde that was merged from
// several others. The members are grouped by equivalent template (and by rank
// when the module data asks for that), then each entry of the module data's
// name list builds a new horde object, takes over the matching group and is
// appended to the output vector. Groups without a horde object join the output
// as single members, and the merged horde itself is destroyed at the end.
// The statements follow Open BFME 2's twin at 0x00475F61.
#include <list>
#include <vector>
#include <map>
#include <bitset>
#include <algorithm>
#include <string.h>
#include "ascii_string.h"
#include "Common/LatchRestore.h"

class Object;
class Player;
class Team;
class Matrix3D;
enum WeaponSetType { WEAPONSET_NONE = 0 };
class WeaponSetFlags : public _STL::bitset<32>
{
};
enum CommandSourceType { CMD_FROM_PLAYER = 0 };

// class-gate: allow Coord3D the copy, add and scale order in this function needs plain float members
struct Coord3D
{
	float x, y, z;
	Coord3D &operator=(const Coord3D &other) { x = other.x; y = other.y; z = other.z; return *this; }
	void add(const Coord3D *other) { x += other->x; y += other->y; z += other->z; }
	void scale(float s) { x *= s; y *= s; z *= s; }
};
#define BFME_HAVE_COORD3D

struct TransformRow00247FD0
{
	float m[4];
};
class Matrix3D
{
public:
	__forceinline Matrix3D(const Matrix3D &other)
	{
		Row[0].m[0] = other.Row[0].m[0];
		Row[0].m[1] = other.Row[0].m[1];
		Row[0].m[2] = other.Row[0].m[2];
		Row[0].m[3] = other.Row[0].m[3];
		Row[1].m[0] = other.Row[1].m[0];
		Row[1].m[1] = other.Row[1].m[1];
		Row[1].m[2] = other.Row[1].m[2];
		Row[1].m[3] = other.Row[1].m[3];
		Row[2].m[0] = other.Row[2].m[0];
		Row[2].m[1] = other.Row[2].m[1];
		Row[2].m[2] = other.Row[2].m[2];
		Row[2].m[3] = other.Row[2].m[3];
	}
	TransformRow00247FD0 Row[3];
};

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
	bool isEquivalentTo(const ThingTemplate *other) const;
	ThingTemplate *getFinalOverride();
	const ThingTemplate *getOverride() const
	{
		if (m_nextOverride)
			return m_nextOverride->getFinalOverride();
		return this;
	}
	void *m_vtable;
	ThingTemplate *m_nextOverride;
	unsigned char m_pad08[0xd4 - 8];
	unsigned int m_kindofD4;
};

#define THING_TU_MEMBERS const Coord3D *getUnitDirectionVector2D() const; \
	void setPosition(const Coord3D *position); \
	void rva00132200(const Matrix3D *transform); \
	const ThingTemplate *getTemplateFinal() const \
	{ \
		if (!m_template) \
			return 0; \
		return m_template->getOverride(); \
	}
class AIUpdate00247FD0;
#define OBJECT_TU_MEMBERS Player *getControllingPlayer() const; \
	void bfmeTransferReplacementState(Object *replacement); \
	void *unidentified_001BFE20() const; \
	const WeaponSetFlags &getWeaponSetFlags() const; \
	void setWeaponSetFlag(WeaponSetType flag); \
	int getID() const { return m_id; } \
	float getMajorRadius() const { return *(const float *)&m_geometryInfo[4]; } \
	ExperienceTracker *getExperienceTracker() const { return m_experienceTracker; } \
	AIUpdate00247FD0 *getAI() const { return (AIUpdate00247FD0 *)m_ai; }
#include "object.h"

// Compares a template's name with the string whose address it is given.
class BfmeD975
{
public:
	char bfmeGo975D(int name);
};

class Player
{
public:
	Team *getDefaultTeam() const { return m_defaultTeam; }
	unsigned char m_pad000[0x230];
	Team *m_defaultTeam;
};

template <int N> class BitFlags
{
public:
	_STL::bitset<N> bits;
};

class ThingFactory
{
public:
	ThingTemplate *findTemplate(const AsciiString &name);
	Object *newObject(const ThingTemplate *tmpl, Team *team, const BitFlags<86> &status, unsigned int id);
};

class GameLogic
{
public:
	Object *findObjectByID(int id);
	void destroyObject(Object *object);
};

class Pathfinder
{
public:
	void addObjectToPathfindMap(Object *object);
	void rva003E5010(Object *object, Coord3D *position, Object *source, bool flag);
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
	void aiIdle(CommandSourceType source);
	void *m_vtable;
};

extern ThingFactory *TheThingFactory;
extern GameLogic *TheGameLogic;
extern AI *TheAI;

typedef _STL::list<Object *> MemberList;
typedef _STL::vector<MemberList> MemberGroups;

class AIModule00247FD0
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual void slot45();
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55();
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60();
	virtual void slot61();
	virtual void slot62();
	virtual void slot63();
	virtual void slot64();
	virtual void slot65();
	virtual void slot66();
	virtual void slot67();
	virtual void slot68();
	virtual void slot69();
	virtual void slot70();
	virtual void slot71();
	virtual void slot72();
	virtual void slot73();
	virtual void slot74();
	virtual void slot75();
	virtual void slot76();
	virtual void slot77();
	virtual void slot78();
	virtual void slot79();
	virtual void slot80();
	virtual void slot81();
	virtual void slot82();
	virtual void slot83();
	virtual void slot84();
	virtual void slot85();
	virtual void slot86();
	virtual void slot87();
	virtual void slot88();
	virtual void slot89();
	virtual void slot90();
	virtual void slot91();
	virtual void slot92();
	virtual void slot93();
	virtual void slot94();
	virtual void slot95();
	virtual void slot96();
	virtual void slot97();
	virtual void slot98();
	virtual void slot99();
	virtual void slot100();
	virtual void slot101();
	virtual void slot102();
	virtual void slot103();
	virtual void slot104();
	virtual void slot105();
	virtual void slot106();
	virtual void slot107();
	virtual void slot108();
	virtual void slot109();
	virtual void slot110();
	virtual void slot111();
	virtual void slot112();
	virtual void slot113();
	virtual void slot114();
	virtual void slot115();
	virtual void slot116();
	virtual void slot117();
	virtual void slot118();
	virtual void slot119();
	virtual void slot120();
	virtual void slot121();
	virtual void slot122();
	virtual void slot123();
	virtual void slot124();
	virtual void slot125();
	virtual void slot126();
	virtual void slot127(int source);
	unsigned char m_pad04[0x20 - 4];
};
class AIUpdate00247FD0 : public AIModule00247FD0, public AICommandInterface
{
};

struct ContainOwner00247FD0
{
	unsigned char m_pad000[0x210];
	bool m_flag210;
};

class FoundContain
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29(const MemberList *members);
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40();
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual void slot45();
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55();
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60();
	virtual void slot61();
	virtual void slot62();
	virtual void slot63();
	virtual void slot64();
	virtual void slot65();
	virtual void slot66();
	virtual void slot67();
	virtual void slot68();
	virtual void slot69();
	virtual void slot70();
	virtual void slot71();
	virtual void slot72();
	virtual void slot73();
	virtual void slot74();
	virtual void slot75();
	virtual void slot76();
	virtual void slot77();
	virtual void slot78();
	virtual void slot79();
	virtual void slot80();
	virtual void slot81();
	virtual void slot82();
	virtual void slot83();
	virtual void slot84();
	virtual void slot85();
	virtual void slot86();
	virtual void slot87();
	virtual void slot88();
	virtual void slot89();
	virtual void slot90();
	virtual void slot91();
	virtual void slot92();
	virtual void slot93();
	virtual void slot94();
	virtual void slot95();
	virtual void slot96();
	virtual void slot97();
	virtual void slot98();
	virtual void slot99();
	virtual void slot100();
	virtual void slot101();
	virtual void slot102();
	virtual void slot103();
	virtual void slot104();
	virtual void slot105();
	virtual void slot106();
	virtual void slot107();
	virtual void slot108();
	virtual void slot109();
	virtual void slot110();
	virtual void slot111();
	virtual void slot112();
	virtual void slot113();
	virtual void slot114();
	virtual void slot115();
	virtual void slot116();
	virtual void slot117();
	virtual void slot118();
	virtual void slot119();
	virtual void slot120();
	virtual void slot121();
	virtual ContainOwner00247FD0 *slot122();
};

struct Rva00226FA0Less
{
	bool operator()(int a, int b) const { return a < b; }
};

struct HordeRank
{
	int key;
	unsigned char m_pad04[0xc];
};

struct HordeSplitName
{
	AsciiString name;
	AsciiString memberName;
	int key;
};

struct HordeModuleData
{
	unsigned char m_pad000[0x23c];
	_STL::vector<HordeSplitName *> m_names;
	unsigned char m_pad248[0x2e8 - 0x248];
	bool m_sameRank;
};

class HordeContain
{
public:
	virtual void slot0();
	virtual void slot1();
	virtual void slot2();
	virtual void slot3();
	virtual void slot4();
	virtual void slot5();
	virtual void slot6();
	virtual void slot7();
	virtual void slot8();
	virtual void slot9();
	virtual void slot10();
	virtual void slot11();
	virtual void slot12();
	virtual void slot13();
	virtual void slot14();
	virtual void slot15();
	virtual void slot16();
	virtual void slot17();
	virtual void slot18();
	virtual void slot19();
	virtual void slot20();
	virtual void slot21();
	virtual void slot22();
	virtual void slot23();
	virtual void slot24();
	virtual void slot25();
	virtual void slot26();
	virtual void slot27();
	virtual void slot28();
	virtual void slot29();
	virtual void slot30();
	virtual void slot31();
	virtual void slot32();
	virtual void slot33();
	virtual void slot34();
	virtual void slot35();
	virtual void slot36();
	virtual void slot37();
	virtual void slot38();
	virtual void slot39();
	virtual void slot40(Object *member);
	virtual void slot41();
	virtual void slot42();
	virtual void slot43();
	virtual void slot44();
	virtual void slot45();
	virtual void slot46();
	virtual void slot47();
	virtual void slot48();
	virtual void slot49();
	virtual void slot50();
	virtual void slot51();
	virtual void slot52();
	virtual void slot53();
	virtual void slot54();
	virtual void slot55();
	virtual void slot56();
	virtual void slot57();
	virtual void slot58();
	virtual void slot59();
	virtual void slot60(MemberList *members);
	virtual void slot61();
	virtual void slot62();
	virtual void slot63();
	virtual void slot64();
	virtual void slot65();
	virtual void slot66();
	virtual void slot67();
	virtual void slot68();
	virtual void slot69();
	virtual void slot70();
	virtual void slot71();
	virtual void slot72();
	virtual void slot73();
	virtual void slot74();
	virtual void slot75();
	virtual void slot76();
	virtual void slot77();
	virtual void slot78();
	virtual void slot79();
	virtual void slot80();
	virtual void slot81();
	virtual void slot82();
	virtual void slot83();
	virtual void slot84();
	virtual void slot85();
	virtual void slot86();
	virtual void slot87();
	virtual void slot88();
	virtual void slot89();
	virtual void slot90();
	virtual void slot91();
	virtual void slot92();
	virtual void slot93();
	virtual void slot94();
	virtual void slot95();
	virtual void slot96();
	virtual void slot97();
	virtual void slot98();
	virtual void slot99();
	virtual void slot100();
	virtual void slot101();
	virtual void slot102();
	virtual void slot103();
	virtual void slot104();
	virtual void slot105();
	virtual void slot106();
	virtual void slot107();
	virtual void slot108();
	virtual void slot109();
	virtual void slot110();
	virtual void slot111();
	virtual void slot112();
	virtual void slot113();
	virtual void slot114();
	virtual void rva00247FD0(_STL::vector<Object *> &out);

private:
	Object *getObject() const { return *(Object **)((char *)this - 0xdc); }
	const HordeModuleData *getModuleData() const { return *(const HordeModuleData **)((char *)this - 0xe0); }

	unsigned char m_pad04[0x3c - 4];
	_STL::map<int, int, Rva00226FA0Less> m_indices;
	_STL::vector<HordeRank> m_ranks;
	unsigned char m_pad54[0xd8 - 0x54];
	int m_heldID;
};

// STLport's own clear() orders the empty test and the start pointer the other way
// round; retail keeps the start pointer as the result and only moves on a tail.
struct ObjectVectorView
{
	Object **m_start;
	Object **m_finish;
	Object **m_endOfStorage;
};
static inline void *moveTail(const void *first, const void *last, void *result)
{
	if (last != first)
		result = (char *)memmove(result, first, (const char *)last - (const char *)first) +
			((const char *)last - (const char *)first);
	return result;
}
static inline Object **moveTail(Object **first, Object **last, Object **result)
{
	return (Object **)moveTail((const void *)first, (const void *)last, (void *)result);
}
static inline Object **eraseRange(ObjectVectorView &v, Object **first, Object **last)
{
	Object **finish = moveTail(last, v.m_finish, first);
	v.m_finish = finish;
	return first;
}

void HordeContain::rva00247FD0(_STL::vector<Object *> &out)
{
	ObjectVectorView &output = (ObjectVectorView &)out;
	eraseRange(output, output.m_start, output.m_finish);
	slot112();
	Object *self = getObject();
	Matrix3D transform(*(const Matrix3D *)self->m_transform);
	MemberGroups groups;
	groups.erase(groups.begin(), groups.end());
	MemberList members;
	slot60(&members);
	Object *held = TheGameLogic->findObjectByID(m_heldID);
	if (held)
	{
		MemberList::iterator it = _STL::find(members.begin(), members.end(), held);
		if (it != members.end())
			members.erase(it);
		TheGameLogic->destroyObject(held);
	}
	int level = getObject()->getExperienceTracker()->getLevel();
	Coord3D offset;
	offset = *getObject()->getUnitDirectionVector2D();
	offset.scale(getObject()->getMajorRadius() * 0.5f);
	for (MemberList::iterator it = members.begin(); it != members.end(); ++it)
	{
		Object *obj = *it;
		if (obj->getAI())
			obj->getAI()->slot127(0);
		bool found = false;
		for (unsigned int i = 0; i < groups.size(); ++i)
		{
			Object *first = groups[i].front();
			bool equal = first->getTemplateFinal()->isEquivalentTo(obj->getTemplateFinal());
			if (equal && getModuleData()->m_sameRank)
			{
				int firstRank = m_ranks[m_indices[first->getID()]].key;
				int objRank = m_ranks[m_indices[obj->getID()]].key;
				if (firstRank != objRank)
					equal = false;
			}
			if (equal)
			{
				groups[i].push_back(obj);
				found = true;
				break;
			}
		}
		if (!found)
		{
			MemberList group;
			group.push_back(obj);
			groups.push_back(group);
		}
		slot40(obj);
	}
	const _STL::vector<HordeSplitName *> &names = getModuleData()->m_names;
	for (_STL::vector<HordeSplitName *>::const_iterator it = names.begin(); it != names.end(); ++it)
	{
		HordeSplitName *entry = *it;
		bool used = false;
		const ThingTemplate *tmpl = TheThingFactory->findTemplate(entry->name);
		Object *replacement = 0;
		if (tmpl->m_kindofD4 & 0x1000)
		{
			Team *team = getObject()->getControllingPlayer()->getDefaultTeam();
			replacement = TheThingFactory->newObject(tmpl, team, BitFlags<86>(), 0);
		}
		if (replacement)
		{
			if (self->m_status[1] & 0x20000000)
				self->bfmeTransferReplacementState(replacement);
			Coord3D pos;
			pos = getObject()->m_cachedPos;
			pos.add(&offset);
			offset.scale(-1.0f);
			TheAI->pathfinder()->rva003E5010(replacement, &pos, getObject(), true);
			replacement->setPosition(&pos);
			transform.Row[0].m[3] = pos.x;
			transform.Row[1].m[3] = pos.y;
			transform.Row[2].m[3] = pos.z;
		}
		bool weaponFlag = false;
		for (unsigned int i = 0; i < groups.size(); ++i)
		{
			Object *first = groups[i].front();
			char equal = ((BfmeD975 *)first->getTemplateFinal())->bfmeGo975D((int)&entry->memberName);
			if (equal && getModuleData()->m_sameRank)
			{
				int rank = m_ranks[m_indices[first->getID()]].key;
				if (rank != entry->key)
					equal = false;
			}
			if (equal)
			{
				FoundContain *contain = replacement ? (FoundContain *)replacement->unidentified_001BFE20() : 0;
				if (contain && replacement)
				{
					Object *member = groups[i].front();
					if (member)
						weaponFlag = member->getWeaponSetFlags().test(24);
					int gain = level - replacement->getExperienceTracker()->getLevel();
					replacement->getExperienceTracker()->gainExpForLevel(gain, true, false);
					contain->slot29(&groups[i]);
					ContainOwner00247FD0 *owner = contain->slot122();
					{
						LatchRestore<bool> restore(owner->m_flag210, true);
						if (weaponFlag)
							replacement->setWeaponSetFlag((WeaponSetType)0x18);
					}
					used = true;
				}
				else
				{
					for (MemberList::iterator m = groups[i].begin(); m != groups[i].end(); ++m)
					{
						Object *member = *m;
						member->getAI()->aiIdle((CommandSourceType)2);
						out.push_back(member);
					}
				}
				break;
			}
		}
		if (used && replacement)
		{
			replacement->rva00132200(&transform);
			replacement->getAI()->aiIdle((CommandSourceType)2);
			TheAI->pathfinder()->addObjectToPathfindMap(replacement);
			out.push_back(replacement);
		}
		else if (replacement)
			TheGameLogic->destroyObject(replacement);
	}
	TheGameLogic->destroyObject(getObject());
}
