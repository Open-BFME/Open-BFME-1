// cl: /O2 /DNDEBUG /MD /EHsc /Igame/Libraries/Include /Igame/Libraries/Source/WWVegas/WWLib
// stlport
#define _STLP_NO_EXCEPTIONS 1

// Retail RVA 0x002A1780, 175 bytes.
//
// Identity: a niladic __thiscall on the update-module receiver that returns an
// Object*.  Its only caller is retail 0x002A32D0 (RespawnUpdate::update),
// which reaches it through ILT 0x0001DD7C bound as a member pointer on
// (this-16) and uses the Object* it returns as a replacement source.  The
// module's witnessed layout there is vtable+0, module data+4, Object+8 -- the
// same +4/+8 this body reads.  No vtable slot names this body, so the class and
// method keep address-derived names; only the *behaviour* the bytes prove
// (build a two-filter chain, ask the partition for the closest object to
// this+0x38, fall back to the receiver's own Object) is stated.
//
// Callee contract, resolved from the image rather than assumed:
//   +0x22, +0x45  ILT 0x00020824 -> Object::getControllingPlayer() const
//   +0x78         PartitionFilter::link(PartitionFilter *) at retail 0x009F2AE0
//   +0x93         PartitionManager::getClosestObject(const Coord3D *, Real,
//                  Int, PartitionFilter *) at retail 0x009F26A0, via the pinned
//                  global ThePartitionManager 0x012ED5B8.
//
// Retail unwind states invoke the trivial PartitionFilter base cleanup;
// its 7-byte bodies at 0016AA10/00201F10 restore VA 01083B5C and return.
// Native virtual destruction expresses this lifetime; no fake out-of-line
// cleanup body is used to make the caller match.
//
// The 1,000,000.0f radius and the two filters' order are pinned by the byte
// gate; the argument-evaluation order (second argument's call before the
// first argument's add) is what produces retail's call/add/call sequence.

#include "basetype.h"


class Player;

class Object
{
  public:
	Player *getControllingPlayer() const;
};

// Three virtuals this unit references had no body; each is read from the two
// tables this row itself installs (+0x2F loads 0x01097144, +0x5B loads
// 0x010A5158):
//   table 0x00C97144 (VA 0x01097144) slot [1] = 0x00430C6F = ?j_00030c6f onto
//   the rowed 28-byte ?bfmeGoESB@BfmeThingESB@@QAE_NPAVBfmeObjESA@@@Z
//   (0x001DC8B0) -- Rva0016A9F0FunctorValueWrapper::allow;
//   the same table slot [2] = 0x0043A9E0 = ?j_0003a9e0 onto the rowed 14-byte
//   ?getMask@Rva001DC890Owner@@QBEHXZ (0x001DC890) -- its getPlayerMask, so this
//   player filter really does override the mask accessor;
//   table 0x00CA5158 (VA 0x010A5158, Rva00265150RJFilter) slot [2] = 0x0043B9E4
//   = ?j_0003b9e4 onto the rowed 4-byte leaf ?get@Rva000C3BA0@@QAEHXZ
//   (0x000C3BA0) -- the shared base mask.
// All three are virtual spellings with no ledger row, so each override forwards
// into the pinned ILT instead of inventing a body.
extern void j_00030c6f();	// ILT onto Rva0016A9F0FunctorValueWrapper::allow body 0x001DC8B0
extern void j_0003a9e0();	// ILT onto Rva0016A9F0FunctorValueWrapper::getPlayerMask body 0x001DC890
extern void j_0003b9e4();	// ILT onto ?get@Rva000C3BA0@@QAEHXZ (0x000C3BA0)

extern "C" void * const __identifier("??_7PartitionFilter@@6B@");
extern "C" void * const __identifier("??_7Rva0016A9F0FunctorValueWrapper@@6B@");
extern "C" void * const __identifier("??_7Rva00265150RJFilter@@6B@");

// Retail vtable 0x01097144; the matched consumer at 0x0041E9E0 uses the same
// table with the player payload at +8.
class PartitionFilter
{
  public:
	PartitionFilter() : m_next(0) {}
	PartitionFilter(void *vptr) { m_next = 0; m_vptr = vptr; }
	inline ~PartitionFilter()
	{
		m_vptr = const_cast<void *>(static_cast<const void *>(&__identifier("??_7PartitionFilter@@6B@")));
	}
	bool allow(Object *);
	Int getPlayerMask();

	PartitionFilter *link(PartitionFilter *next);

	void *m_vptr;
	PartitionFilter *m_next;
};

// vtable 0x01097144: base vtable, m_next, Player* at +8.
// The private view was earlier named PlayerFilter002A1780 after this row's own RVA;
// dir32_addresses.csv records 0x01097144 as ??_7Rva0016A9F0FunctorValueWrapper@@6B@,
// the spelling AIAttackFireWeaponStateUpdateThunk.cpp and LargeGroupBonusUpdate_update.cpp
// already use for this same filter shape.
class Rva0016A9F0FunctorValueWrapper : public PartitionFilter
{
  public:
	Rva0016A9F0FunctorValueWrapper(Player *p)
		: PartitionFilter(const_cast<void *>(static_cast<const void *>(&__identifier("??_7Rva0016A9F0FunctorValueWrapper@@6B@")))), m_08(p)
	{
	}
	~Rva0016A9F0FunctorValueWrapper() {}
	bool allow(Object *object)
	{
		typedef Bool (__stdcall *Call)(Object *);
		return ((Call)j_00030c6f)(object);
	}
	Int getPlayerMask()
	{
		typedef Int (__fastcall *Call)(void *);
		return ((Call)j_0003a9e0)(this);
	}

	Player *m_08;
};

// Retail vtable 0x010A5158 -- the table the matched 0x00265150 body installs;
// its slot 1 is BfmeThingRJ::bfmeCheckRJ, so the +8/+C/+10 payload shape below
// is that class's own, not an invented one.
class Rva00265150RJFilter : public PartitionFilter
{
  public:
	Rva00265150RJFilter(void *subobject, void *extra, Bool match)
		: PartitionFilter(const_cast<void *>(static_cast<const void *>(&__identifier("??_7Rva00265150RJFilter@@6B@")))), m_subobject(subobject), m_extra(extra), m_match(match)
	{
	}
	~Rva00265150RJFilter() {}
	bool allow(Object *);
	Int getPlayerMask()
	{
		typedef Int (__fastcall *Call)(void *);
		return ((Call)j_0003b9e4)(this);
	}

	void *m_subobject;
	void *m_extra;
	Bool m_match;
};

class PartitionManager
{
  public:
	Object *getClosestObject(const Coord3D *position, Real range,
		Int distanceCalculation, PartitionFilter *filters);
};

extern PartitionManager *ThePartitionManager;

// +4 module data (a record whose +8 is the filter's first operand), +8 Object.
class Rva002A1780Module
{
  public:
	Object *nearestObject002A1780();

  private:
	void *m_vftable;
	char *m_moduleData;
	Object *m_object;
};

Object *Rva002A1780Module::nearestObject002A1780()
{
	Object *object = m_object;
	char *moduleData = m_moduleData;
	Player *player = object->getControllingPlayer();
	Rva0016A9F0FunctorValueWrapper playerFilter(player);
	Rva00265150RJFilter rjFilter((void *)(moduleData + 8),
		object->getControllingPlayer(), 1);
	playerFilter.link(&rjFilter);
	Object *found = ThePartitionManager->getClosestObject(
		(const Coord3D *)((char *)object + 0x38), 1000000.0f, 0, &playerFilter);
	return found ? found : object;
}
