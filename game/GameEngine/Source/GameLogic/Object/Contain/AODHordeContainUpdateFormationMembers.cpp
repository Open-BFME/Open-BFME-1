// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB 
// stlport
// BfmeAODHordeContainOwner::updateFormationMembers, retail 0x00241050 / 1540 bytes
// (ret +0x603, INT3 at +0x604). Identity: the matched AOD formation update at
// 0x00230AE0 calls owner->updateFormationMembers() through ILT 0x00010D6B.
// Receiver is the horde contain module: +4 module data (float at +0x288),
// +8 owner object, +0x38 contained list, +0xE4 secondary interface (slots 7
// and 95), primary slot 33 places a member. Field names below are offsets only.
// The per-member body sits in its own block after the set test: member is then
// loaded outside pos's scope, so the three pos copies load all words first.
// Callee ABIs and the class-key Coord3D binding are independently documented in
// targets/game/reverse/identity_evidence/00241050-formation-members.md.
#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_NEWALLOC 1
#include <list>
#include <set>
#include <map>
#include <hash_map>
// Coord3D as its out-of-line helpers mangle it: struct base, class derived,
// implicit (memberwise) copy; the dot product sums x, z, y as MemberMotion's length does.

#include "../../../../Include/Common/ScalarTypes.h"


class Object;
class BfmeSpotCN;
class Gen_0016E370 { public: Real bfmeDistanceSquared(const BfmeSpotCN *other) const; };
class OpenContain { public: virtual Object *getClosestRider(Object *referenceObject); };
class BfmeSubDSU { public: void **bfmeTwoDSU(void **what); };

class AIUpdateInterface {
public:
	bool bfmeBlocksFormationRefresh();
};
template<int N> class BitFlags { public: UnsignedInt m_bits[(N + 31) / 32]; };

#define THING_TU_MEMBERS Real bfmeRelativeAngleTo(const struct Coord3D *point) const;
// Thing::bfmeRelativeAngleTo (0x00150510) is defined struct-keyed; the calls name it
// through a member pointer.
extern "C" void __identifier("?bfmeRelativeAngleTo@Thing@@QBEMPBUCoord3D@@@Z")(void);
#define OBJECT_TU_MEMBERS int getID() const { return m_id; } void bfmeClearYG(const BitFlags<320> &flags); Real distanceSquared(const Object *other) const { return ((const Gen_0016E370 *)this)->bfmeDistanceSquared((const BfmeSpotCN *)other); }
#include "../object.h"
#include "../../../../../Libraries/Source/WWVegas/WWMath/coord3d.h"
#include <string.h>
#pragma intrinsic(memcpy)
inline Coord3D::Coord3D() {}
inline Coord3D::Coord3D(float ax,float ay,float az) {x=ax;y=ay;z=az;}
inline Coord3D::Coord3D(const Coord3D &other) {x=other.x;y=other.y;z=other.z;}
inline Coord3D::~Coord3D() {}
inline Coord3D &Coord3D::operator=(const Coord3D &o) {memcpy(this,&o,sizeof(*this));return *this;}
static inline void subLocal(Coord3D &a, const Coord3DBase *that) {a.x-=that->x;a.y-=that->y;a.z-=that->z;}
static inline float dotLocal(const Coord3D &a, const Coord3DBase &that) {float v=a.x*that.x;v=v+a.z*that.z;v=v+a.y*that.y;return v;}
inline void Coord3D::add(const Coord3DBase *that) {x+=that->x;y+=that->y;z+=that->z;}
inline void Coord3D::scale(float s) {x*=s;y*=s;z*=s;}

class Pathfinder {
public:
	void Rva003E4190(Object *obj);
	void removeGoal003E3D20(Object *obj);
};
class AI { public: unsigned char pad000[0xc]; Pathfinder *m_pathfinder; };
extern AI *TheAI;
#define BFME_GAMELOGIC_LOOKUP_VISIBLE 1
#include "../../../Common/Thing/GameLogicObjectLookup.h"
extern GameLogic *TheGameLogic;
extern const Real g_rva01075350;

struct ModuleData00241050 { unsigned char pad000[0x288]; Real at288; };
struct Delay00241050 { Coord3D pos; UnsignedInt count; };
typedef _STL::map<int, Delay00241050> DelayMap00241050;
typedef _STL::map<int, int> IndexMap00241050;

template<int N> class Slots00241050 : public Slots00241050<N - 1> { public: virtual void unused(char (*)[N]) = 0; };
template<> class Slots00241050<0> {};
class Primary00241050 : public Slots00241050<33> {
public:
	virtual void placeMember(Object *member, Coord3D *pos, Real angle, bool moving) = 0;
};
class Iface7_00241050 : public Slots00241050<7> {
public:
	virtual void memberPosition(Coord3D *pos, Object *member, Real *angle) = 0;
};
template<int N> class Wide00241050 : public Wide00241050<N - 1> { public: virtual void wide(char (*)[N]) = 0; };
template<> class Wide00241050<0> : public Iface7_00241050 {};
class Iface00241050 : public Wide00241050<87> {
public:
	virtual void abortFormation() = 0;
};

class BfmeAODHordeContainOwner {
public:
	void updateFormationMembers();

	void *vtable000;
	ModuleData00241050 *m_moduleData;
	Object *m_object;
	unsigned char pad00c[0x38 - 0xc];
	_STL::list<Object *> m_list038;
	unsigned char pad03c[0x114 - 0x3c];
	_STL::set<int> m_set114;
	unsigned char pad120[0x144 - 0x120];
	DelayMap00241050 m_map144;
	int m_id150;
	int m_id154;
	BitFlags<320> m_flags158;
	BitFlags<320> m_flags180;
	IndexMap00241050 m_map1a8;
	unsigned char pad1b4[0x208 - 0x1b4];
	int m_id208;
	unsigned char pad20c[0x214 - 0x20c];
	Coord3D m_pos214;
	bool m_flag220;

	Iface00241050 *iface() { return (Iface00241050 *)((char *)this + 0xe4); }
	Primary00241050 *primary() { return (Primary00241050 *)this; }
	Object *closestRider(Object *member) { return ((OpenContain *)this)->OpenContain::getClosestRider(member); }
	int &indexOf(const int &id) { return *(int *)((BfmeSubDSU *)&m_map1a8)->bfmeTwoDSU((void **)&id); }
};

void BfmeAODHordeContainOwner::updateFormationMembers()
{
	_STL::list<Object *>::iterator it = m_list038.begin();
	Object *owner = m_object;
	TheAI->m_pathfinder->Rva003E4190(owner);
	Real orient = owner->m_cachedAngle;
	AIUpdateInterface *ai = owner->m_ai;
	if (!ai)
		return;
	if (!ai->bfmeBlocksFormationRefresh())
		TheAI->m_pathfinder->removeGoal003E3D20(owner);
	ModuleData00241050 *data = m_moduleData;
	if (!data)
		return;
	Object *target = TheGameLogic->findObjectByID(m_id208);
	while (it != m_list038.end()) {
		Object *member = *it;
		++it;
		if (m_set114.find(member->getID()) == m_set114.end()) {
			Coord3D pos;
			Real angle = 0.0f;
			union { void (*raw)(void); Real (Thing::*member)(const Coord3D *) const; } angleCall;
			angleCall.raw = __identifier("?bfmeRelativeAngleTo@Thing@@QBEMPBUCoord3D@@@Z");
			iface()->memberPosition(&pos, member, &angle);
			angle += orient;
			if (!m_map1a8.empty()) {
				if (member->m_modelConditionFlags[5] & 1) {
					iface()->abortFormation();
					return;
				}
				Object *a = TheGameLogic->findObjectByID(m_id154);
				Object *b = TheGameLogic->findObjectByID(m_id150);
				if (!b || !a) {
					iface()->abortFormation();
					return;
				}
				const Coord3D *aPos = (const Coord3D *)a->m_cachedPos;
				const Coord3D *bPos = (const Coord3D *)b->m_cachedPos;
				Real dx = aPos->x - bPos->x;
				Real dy = aPos->y - bPos->y;
				Real distSq = dx * dx + dy * dy;
				if (member == a) {
					if (distSq < 410.0f) {
						member->bfmeClearYG(m_flags158);
						angle = (member->*angleCall.member)(bPos) + member->m_cachedAngle;
					}
				} else if (member == b) {
					if (distSq < 410.0f)
						member->bfmeClearYG(m_flags158);
					pos = *(const Coord3D *)member->m_cachedPos;
					subLocal(pos, aPos);
					pos.normalize();
					pos.scale(20.0f);
					pos.add(aPos);
					angle = (member->*angleCall.member)(aPos) + member->m_cachedAngle;
				} else if (distSq < 410.0f) {
					int index = indexOf(member->getID());
					member->bfmeClearYG(m_flags180);
					angle = (member->*angleCall.member)(aPos) + member->m_cachedAngle;
					pos = *(const Coord3D *)member->m_cachedPos;
					subLocal(pos, aPos);
					pos.normalize();
					pos.scale((Real)index);
					pos.add(aPos);
					Object *rider = closestRider(member);
					if (rider && member->distanceSquared(rider) < 55.0f) {
						Coord3D up(0.0f, 0.0f, 1.0f);
						Coord3D diff = *(const Coord3D *)member->m_cachedPos;
						diff -= *aPos;
						Coord3D side;
						side.CrossProduct(up, diff);
						Coord3D toRider = *(const Coord3D *)rider->m_cachedPos;
						toRider -= *(const Coord3D *)member->m_cachedPos;
						side.normalize();
						int offset = (dotLocal(toRider, side) > g_rva01075350) ? -4 : 4;
						side *= (Real)offset;
						pos.add(&side);
					}
				}
			} else if (!m_map144.empty()) {
				DelayMap00241050::iterator found = m_map144.find(member->getID());
				if (found != m_map144.end()) {
					if (target && data->at288 != g_rva01075350) {
						Coord3D delta = *(const Coord3D *)member->m_cachedPos;
						subLocal(delta, (const Coord3D *)target->m_cachedPos);
						Real len = delta.length();
						if (len < data->at288 * 0.9) {
							pos = delta;
							pos.normalize();
							pos.scale(5.0f);
							pos += *(const Coord3D *)member->m_cachedPos;
						} else if (len < data->at288) {
							pos = *(const Coord3D *)member->m_cachedPos;
						}
					} else {
						Delay00241050 &delay = found->second;
						if (delay.count <= 0) {
							pos = delay.pos;
						} else {
							delay.count--;
							continue;
						}
					}
				}
				if (target)
					angle = (member->*angleCall.member)((const Coord3D *)target->m_cachedPos) + member->m_cachedAngle;
			} else if (m_flag220) {
				angle = (member->*angleCall.member)(&m_pos214) + member->m_cachedAngle;
			}
			primary()->placeMember(member, &pos, angle, !ai->bfmeBlocksFormationRefresh());
		}
	}
}
