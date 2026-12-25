// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /DBFME_STLP_NODE_ALLOC /Iinputs/reference/shims/stlp_nodealloc /Iinputs/reference/shims/sweep /Igame/GameEngine/Source/GameLogic/Object
// stlport
//
// Retail 0x0023F670 (606 bytes, thiscall). A horde with no members left plays its
// Eva message and is destroyed. Otherwise the member list is fetched through the
// interface at +0xE4, and the second interface call runs when either the count is
// within the module limit or, without a limit, all members share one template.
// Owner class and method name are not proven, so the class keeps the address token.

#define _STLP_NO_EXCEPTIONS 1
#define _STLP_USE_STATIC_LIB 1
#include <list>
#include <vector>

typedef bool Bool;
typedef int Int;
typedef unsigned int UnsignedInt;

extern "C" void _WriteBarrier();
#pragma intrinsic(_WriteBarrier)

// Emits nothing. It counts as one more use of a value, which gives the member
// count and the first list node the registers retail holds them in.
#define RVA0023F670_COUNT_USE(value) \
	{ if (value) _WriteBarrier(); else _WriteBarrier(); }

class Object;
struct Coord3D;

class Overridable
{
public:
	virtual void slot00() = 0;
	const Overridable *getFinalOverride() const;
	Overridable *m_nextOverride;
};

class ThingTemplate : public Overridable
{
public:
	Bool isEquivalentTo(const ThingTemplate *other) const;
	const ThingTemplate *resolve() const
	{
		if (m_nextOverride)
			return (const ThingTemplate *)m_nextOverride->getFinalOverride();
		return this;
	}

	unsigned char m_gap08[0xC8 - 8];
	UnsignedInt m_kindFlags[3];				// +0xC8
};

enum KindOfType
{
	Kind0B = 0x0B,
	KindA3 = 0xA3
};

#define THING_TU_MEMBERS Bool isKindOf(KindOfType kind) const;
#include "object.h"

typedef _STL::list<Object *> BfmeMemberList;
typedef _STL::_List_node_base BfmeMemberNode;
typedef BfmeMemberList::const_iterator BfmeMemberIterator;
namespace _STL { template<> _List_base<Object *, allocator<Object *> >::~_List_base(); }
typedef _STL::vector<int> BfmeObjectVector;
namespace _STL { template<> vector<Object *, allocator<Object *> >::~vector(); }

class HordeContainMemberInterface
{
public:
	virtual void slot00(); virtual void slot04(); virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14(); virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24(); virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34(); virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44(); virtual void slot48(); virtual void slot4C();
	virtual void slot50(); virtual void slot54(); virtual void slot58(); virtual void slot5C();
	virtual void slot60(); virtual void slot64(); virtual void slot68(); virtual void slot6C();
	virtual void slot70(); virtual void slot74(); virtual void slot78(); virtual void slot7C();
	virtual void slot80(); virtual void slot84(); virtual void slot88(); virtual void slot8C();
	virtual void slot90(); virtual void slot94(); virtual void slot98(); virtual void slot9C();
	virtual void slotA0(); virtual void slotA4(); virtual void slotA8(); virtual void slotAC();
	virtual void slotB0(); virtual void slotB4(); virtual void slotB8(); virtual void slotBC();
	virtual void slotC0(); virtual void slotC4(); virtual void slotC8(); virtual void slotCC();
	virtual void slotD0(); virtual void slotD4(); virtual void slotD8(); virtual void slotDC();
	virtual void slotE0(); virtual void slotE4(); virtual void slotE8(); virtual void slotEC();
	virtual void slotF0(BfmeMemberList *members);
	virtual void slotF4(); virtual void slotF8(); virtual void slotFC(); virtual void slot100();
	virtual void slot104(); virtual void slot108(); virtual void slot10C(); virtual void slot110();
	virtual void slot114(); virtual void slot118(); virtual void slot11C(); virtual void slot120();
	virtual void slot124(); virtual void slot128(); virtual void slot12C(); virtual void slot130();
	virtual void slot134(); virtual void slot138(); virtual void slot13C(); virtual void slot140();
	virtual void slot144(); virtual void slot148(); virtual void slot14C(); virtual void slot150();
	virtual void slot154(); virtual void slot158(); virtual void slot15C(); virtual void slot160();
	virtual void slot164(); virtual void slot168(); virtual void slot16C(); virtual void slot170();
	virtual void slot174(); virtual void slot178(); virtual void slot17C(); virtual void slot180();
	virtual void slot184(); virtual void slot188(); virtual void slot18C(); virtual void slot190();
	virtual void slot194(); virtual void slot198(); virtual void slot19C(); virtual void slot1A0();
	virtual void slot1A4(); virtual void slot1A8(); virtual void slot1AC(); virtual void slot1B0();
	virtual void slot1B4(); virtual void slot1B8(); virtual void slot1BC(); virtual void slot1C0();
	virtual void slot1C4(); virtual void slot1C8();
	virtual void slot1CC(BfmeObjectVector *members);
	virtual Bool slot1D0();
};

enum EvaMessage
{
	RVA_EVA_MESSAGE = 0
};

class Eva
{
public:
	Bool setShouldPlay(EvaMessage message, const Coord3D *position);
};

class GameLogic
{
public:
	void destroyObject(Object *object);
};

extern Eva *TheEva;
extern GameLogic *TheGameLogic;

struct Rva0023F670ModuleData
{
	unsigned char m_unreconstructed000[0x2E4];
	Int m_evaMessage;						// +0x2E4
	Int m_unreconstructed2E8;
	Int m_memberLimit;						// +0x2EC
	Int getMemberLimit() const { return m_memberLimit; }
};

class Rva0023F670
{
public:
	Bool method();

private:
	const Rva0023F670ModuleData *getModuleData() const { return m_moduleData; }
	Bool hasMemberLimit() const { return getModuleData()->getMemberLimit() > 0; }

	void *m_vtable;
	const Rva0023F670ModuleData *m_moduleData;	// +0x04
	Object *m_object;						// +0x08
	unsigned char m_unreconstructed00C[0x38 - 0x0C];
	BfmeMemberList m_members;				// +0x38
	unsigned char m_unreconstructed03C[0x118 - 0x3C];
	UnsignedInt m_pendingCount;				// +0x118
};

static __forceinline const ThingTemplate *getTemplate(const Object *object)
{
	const ThingTemplate *thing = object->m_template;
	if (thing == 0)
		return 0;
	return thing->resolve();
}

static inline BfmeMemberNode *headerOf(const BfmeMemberList &members)
{
	return *(BfmeMemberNode *const *)&members;
}

static inline BfmeMemberNode *nextOf(const BfmeMemberNode *node)
{
	return node->_M_next;
}

static inline bool notAtEnd(const BfmeMemberIterator &it, const BfmeMemberList &members)
{
	return it._M_node != *(BfmeMemberNode *volatile *)&members;
}

static __forceinline Bool allShareOneTemplate(const BfmeMemberList &members,
	BfmeMemberNode *header)
{
	BfmeMemberIterator it;
	it._M_node = header->_M_next;
	const ThingTemplate *first = 0;
	if (it != members.end())
		do {
			Object *current = (Object *)*it;
			if (current == 0 || current->isKindOf(KindA3))
				goto next;
			if (first == 0) {
				const ThingTemplate *found = getTemplate(current);
				first = found;
			} else {
				const ThingTemplate *other = getTemplate(current);
				if (other != 0 && !first->isEquivalentTo(other))
					return false;
			}
next:
			++it;
		} while (notAtEnd(it, members));
	return true;
}

Bool Rva0023F670::method()
{
	Object *member = m_object;
	Bool result = false;

	if (((unsigned char)member->m_status[0] & 4) == 0
		&& m_members.empty()
		&& m_pendingCount == 0) {
		TheEva->setShouldPlay((EvaMessage)m_moduleData->m_evaMessage, 0);
		TheGameLogic->destroyObject(member);
	} else {
		HordeContainMemberInterface *memberInterface =
			(HordeContainMemberInterface *)((char *)this + 0xE4);
		if (memberInterface->slot1D0()) {
			if ((getTemplate(member)->m_kindFlags[2] & 0x10000000) == 0
				&& !member->isKindOf(Kind0B))
				return false;

			BfmeMemberList members;
			memberInterface->slotF0(&members);

			size_t count(0);
			BfmeMemberNode *const &header = headerOf(members);
			BfmeMemberNode *const &begin = nextOf(header);
			RVA0023F670_COUNT_USE(begin)
			for (BfmeMemberNode *node = begin; node != header; node = node->_M_next)
				++count;
			RVA0023F670_COUNT_USE(count)

			if (hasMemberLimit()) {
				if (count <= (UnsignedInt)getModuleData()->getMemberLimit()) {
					_STL::vector<Object *> selected;
					memberInterface->slot1CC((BfmeObjectVector *)&selected);
					result = true;
				}
			} else {
				if (count > 0) {
					RVA0023F670_COUNT_USE(begin)
					if (allShareOneTemplate(members, header)) {
						BfmeObjectVector selected;
						memberInterface->slot1CC(&selected);
						result = true;
					}
				}
			}
		}
	}
	return result;
}
